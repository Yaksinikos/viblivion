# Reads SwitchProfile.bin (SWITCH_PROFILE=1 on the Switch) against the Switch ELF: self and inclusive time per
# function for each sampled thread, and the heaviest call stacks.
# usage: python3 -I switch_profile.py SwitchProfile.bin build/switch/Oblivion.elf [--top 30] [--from s] [--to s]
#        [--depth 6] [--folded out.txt]
# --from/--to keep samples in a time window (seconds since the profiler started); --folded writes stacks in the
# folded format flamegraph tools read, one file per thread (out.<thread>.txt).
import argparse, bisect, collections, os, struct, subprocess, sys

ap = argparse.ArgumentParser()
ap.add_argument('profile')
ap.add_argument('elf')
ap.add_argument('--top', type=int, default=30)
ap.add_argument('--from', dest='t0', type=float, default=None)
ap.add_argument('--to', dest='t1', type=float, default=None)
ap.add_argument('--depth', type=int, default=6, help='frames shown per stack')
ap.add_argument('--folded', default=None)
ap.add_argument('--nm', default=None, help='nm for aarch64 ELF (default: devkitA64, then llvm-nm)')
a = ap.parse_args()

data = open(a.profile, 'rb').read()
if data[:8] == b'SWPROF2\0':
    n, depth, base, nthreads = struct.unpack_from('<4Q', data, 8)
    off = 40
    names = []
    for i in range(nthreads):
        names.append(data[off:off + 16].split(b'\0')[0].decode(errors='replace') or f'thread{i}')
        off += 16
    words = depth + 1
    tagged = True
else:   # the first format: main thread only, no tag word
    n, depth, base = struct.unpack_from('<3Q', data, 0)
    off, names, words, tagged = 24, ['main'], depth, False
n = min(n, (len(data) - off) // (8 * words))
samples = struct.unpack_from(f'<{n * words}Q', data, off)

# symbols: function starts in the ELF, linked at 0
nm = a.nm
if not nm:
    for c in ('/opt/devkitpro/devkitA64/bin/aarch64-none-elf-nm', '/opt/homebrew/opt/llvm/bin/llvm-nm', 'llvm-nm', 'nm'):
        if os.path.isabs(c) and os.path.exists(c) or not os.path.isabs(c):
            nm = c
            break
out = subprocess.run([nm, '-C', '-n', '--defined-only', a.elf], capture_output=True, text=True, errors='replace').stdout
syms = []
for line in out.splitlines():
    parts = line.split(' ', 2)
    if len(parts) == 3 and parts[1] in 'TtWw':
        syms.append((int(parts[0], 16), parts[2]))
syms.sort()
addrs = [s[0] for s in syms]
cache = {}

def name(addr):
    r = cache.get(addr)
    if r is None:
        i = bisect.bisect_right(addrs, addr) - 1
        r = syms[i][1] if i >= 0 else f'?{addr:#x}'
        cache[addr] = r
    return r

def short(s, w=110):
    return s if len(s) <= w else s[:w - 3] + '...'

threads = collections.defaultdict(lambda: {'n': 0, 'self': collections.Counter(), 'incl': collections.Counter(),
                                           'stacks': collections.Counter(), 'folded': collections.Counter(),
                                           'outside': 0})
span = [None, None]
for s in range(n):
    rec = samples[s * words:(s + 1) * words]
    if tagged:
        slot, t = rec[0] & 0xFF, (rec[0] >> 8) / 1e6
        frames = rec[1:]
    else:
        slot, t, frames = 0, None, rec
    if t is not None:
        if (a.t0 is not None and t < a.t0) or (a.t1 is not None and t > a.t1):
            continue
        span[0] = t if span[0] is None else min(span[0], t)
        span[1] = t if span[1] is None else max(span[1], t)
    th = threads[names[slot] if slot < len(names) else f'thread{slot}']
    th['n'] += 1
    stack = []
    for i, pc in enumerate(frames):
        if not pc:
            break
        rel = pc - base
        if rel < 0 or rel > (addrs[-1] + (1 << 24) if addrs else 0):
            if i == 0:
                stack.append('[outside module]')   # a system module or the kernel
            continue
        # return addresses point after the call; step back into the calling instruction
        stack.append(name(rel if i == 0 else rel - 4))
    # pc and lr both land in a leaf: collapse consecutive repeats
    dedup = [f for k, f in enumerate(stack) if k == 0 or f != stack[k - 1]]
    if not dedup:
        th['outside'] += 1
        continue
    th['self'][dedup[0]] += 1
    for f in set(dedup):
        th['incl'][f] += 1
    th['stacks'][' <- '.join(short(f, 60) for f in dedup[:a.depth])] += 1
    th['folded'][';'.join(reversed(dedup))] += 1

print(f'{a.profile}: {n} samples, threads {", ".join(names)}', end='')
if span[0] is not None:
    print(f', {span[0]:.1f}-{span[1]:.1f} s', end='')
print()
for tname, th in threads.items():
    total = max(th['n'], 1)
    print(f'\n== {tname}: {th["n"]} samples (about {th["n"]} ms of wall time at 1 kHz)')
    print('-- self')
    for f, c in th['self'].most_common(a.top):
        print(f'{100.0 * c / total:6.2f}%  {short(f)}')
    print('-- inclusive')
    for f, c in th['incl'].most_common(a.top):
        print(f'{100.0 * c / total:6.2f}%  {short(f)}')
    print(f'-- stacks (innermost {a.depth} frames)')
    for st, c in th['stacks'].most_common(min(a.top, 20)):
        print(f'{100.0 * c / total:6.2f}%  {st}')
    if a.folded:
        root, ext = os.path.splitext(a.folded)
        with open(f'{root}.{tname.replace(" ", "_")}{ext or ".txt"}', 'w') as fo:
            for st, c in th['folded'].items():
                fo.write(f'{st} {c}\n')
