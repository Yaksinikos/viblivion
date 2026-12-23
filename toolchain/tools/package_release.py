# Release archive of one platform's build: the binary, the libraries it loads and the licence texts they require.
#
#   python3 -I toolchain/tools/package_release.py <platform> <version> [--out dist] [--extra FILE ...]
#
# Platforms: windows-x64 (build/x64, toolchain/ffmpeg), linux-x86_64 and linux-aarch64 (build/linux,
# toolchain/ffmpeg-linux-<arch>), macos-arm64 (build/macos, toolchain/ffmpeg-macos-arm64, Homebrew).
# --extra adds run-time files built elsewhere (Windows: shaderc_shared.dll and the VC++ runtime DLLs it imports).
# Linux and macOS link SDL2, OpenAL Soft and glslang statically (toolchain/tools/build_deps.sh): Linux needs only glibc
# 2.35, macOS 13.3. macOS bundles MoltenVK as libvulkan.1.dylib (the loader finds no ICD on a Mac without Homebrew) and
# any other Homebrew dylib the binary links, with install names rewritten to @loader_path.
# Writes <out>/viblivion-<version>-<platform>.zip (.tar.gz on Linux), laid out to extract straight into the game folder:
# Oblivion64.exe (Oblivion64 on Linux and macOS), its libraries, VIBLIVION-README.txt and viblivion-licenses/.
# Windows DLLs go in viblivion/, the only folder besides System32 the exe loads DLLs from.
import argparse, glob, hashlib, os, re, shutil, subprocess, sys, tarfile, tempfile, urllib.request, zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TC = os.path.join(ROOT, 'toolchain')
TP = os.path.join(ROOT, 'src', 'ThirdParty')
PLATFORMS = ('windows-x64', 'linux-x86_64', 'linux-aarch64', 'macos-arm64')

# What a player does with the archive, per platform.
HOW_TO = {
    'windows': """viblivion {version}

Needs the original 2006 Oblivion, not Oblivion Remastered.

1. Extract this archive into your Oblivion folder, next to Oblivion.exe and Data.
2. Run Oblivion64.exe.

Saves are the original game's. Needs Vulkan 1.2.
""",
    'linux': """viblivion {version}

Needs the original 2006 Oblivion, not Oblivion Remastered.

1. Extract this archive into your Oblivion folder, next to Data:
     tar -xzf viblivion-{version}-{platform}.tar.gz -C /path/to/Oblivion
2. Run ./Oblivion64 in that folder.

Saves are the original game's in a Steam install (its Proton prefix), otherwise in the game folder.
Needs glibc 2.35 or newer (Ubuntu 22.04, Debian 12, Fedora 36) and Vulkan 1.2.
""",
    'macos': """viblivion {version}

Needs the original 2006 Oblivion, not Oblivion Remastered.

1. Extract this archive into a folder holding the game's Data.
2. Run this once in Terminal:
     xattr -dr com.apple.quarantine /path/to/that/folder
3. Double-click Oblivion64.

Saves go in the game folder. Needs macOS 13.3 or newer.
""",
}

# shaderc_shared links glslang and SPIRV-Tools statically; their licence texts at the versions in Vulkan SDK 1.3.296.
SHADERC_LICENSES = {
    'shaderc-LICENSE.txt': ('https://raw.githubusercontent.com/google/shaderc/v2024.3/LICENSE',
                            'c71d239df91726fc519c6eb72d318ec65820627232b2f796219e87dcf35d0ab4'),
    'glslang-LICENSE.txt': ('https://raw.githubusercontent.com/KhronosGroup/glslang/15.0.0/LICENSE.txt',
                            'adb783e734e906d1f46db5df29991dbde84bdb0ceab502ac2febb44fe3c2b5f4'),
    'SPIRV-Tools-LICENSE.txt': ('https://raw.githubusercontent.com/KhronosGroup/SPIRV-Tools/v2024.4/LICENSE',
                                'cfc7749b96f63bd31c3c42b5c471bf756814053e847c10f3eb003417bc523d30'),
}


def run(*cmd):
    return subprocess.run(cmd, check=True, capture_output=True, text=True).stdout


def mit_notice(header):
    """The MIT notice (copyright line to the disclaimer's end) from a vendored header's comment block."""
    lines = open(header, encoding='utf-8').read().splitlines()
    p = next(i for i, l in enumerate(lines) if 'Permission is hereby granted' in l)
    start = max(i for i in range(p) if 'Copyright' in lines[i])
    end = next(i for i in range(p, len(lines)) if re.search(r'\bSOFTWARE\.\s*$', lines[i]))
    return '\n'.join(re.sub(r'^\s*(//|\*)? ?', '', l) for l in lines[start:end + 1]) + '\n'


def fetch(url, sha):
    data = urllib.request.urlopen(url).read()
    if hashlib.sha256(data).hexdigest() != sha:
        sys.exit(f'SHA-256 mismatch for {url}')
    return data


def copy(src, dst):
    shutil.copyfile(src, dst)   # follows symlinks: one file per soname
    shutil.copymode(src, dst)
    os.chmod(dst, os.stat(dst).st_mode | 0o200)


def macho_deps(path):
    """Non-system load commands of a Mach-O file."""
    out = run('otool', '-L', path).splitlines()[1:]
    deps = [l.strip().split(' (')[0] for l in out]
    return [d for d in deps if not d.startswith(('/usr/lib/', '/System/', '@'))]


def keg_licenses(dylib, lic):
    """Licence texts from the Homebrew keg that holds dylib (<Cellar>/<formula>/<version>/lib/...)."""
    real = os.path.realpath(dylib)
    keg = os.path.dirname(os.path.dirname(real))
    name = os.path.basename(os.path.dirname(keg))
    found = [f for f in sorted(os.listdir(keg)) if re.match(r'(LICEN[CS]E|COPYING)', f, re.I)]
    if not found:
        sys.exit(f'no licence text in {keg}')
    for f in found:
        shutil.copyfile(os.path.join(keg, f), os.path.join(lic, f'{name}-{f}' + ('' if '.' in f else '.txt')))


def bundle_macos(stage, lic):
    brew = lambda f: run('brew', '--prefix', f).strip()
    moltenvk = os.path.join(brew('molten-vk'), 'lib', 'libMoltenVK.dylib')
    copy(moltenvk, os.path.join(stage, 'libvulkan.1.dylib'))
    keg_licenses(moltenvk, lic)
    # Bundle every Homebrew dylib the binary and the bundled dylibs link, and point them at @loader_path.
    todo = [os.path.join(stage, f) for f in os.listdir(stage) if f == 'Oblivion64' or f.endswith('.dylib')]
    for f in todo:
        if f.endswith('.dylib'):
            run('install_name_tool', '-id', '@loader_path/' + os.path.basename(f), f)
    while todo:
        f = todo.pop()
        for dep in macho_deps(f):
            leaf = os.path.basename(dep)
            dst = os.path.join(stage, leaf)
            if not dep.startswith(('/opt/homebrew/', '/usr/local/')):
                sys.exit(f'{os.path.basename(f)} links {dep}, not from Homebrew')
            if not os.path.exists(dst):
                copy(dep, dst)
                keg_licenses(dep, lic)
                run('install_name_tool', '-id', '@loader_path/' + leaf, dst)
                todo.append(dst)
                # sdl2-compat loads SDL3 at run time from @loader_path/libSDL3.dylib.
                if 'sdl2-compat' in os.path.realpath(dep):
                    sdl3 = os.path.join(brew('sdl3'), 'lib', 'libSDL3.0.dylib')
                    copy(sdl3, os.path.join(stage, 'libSDL3.dylib'))
                    keg_licenses(sdl3, lic)
                    run('install_name_tool', '-id', '@loader_path/libSDL3.dylib', os.path.join(stage, 'libSDL3.dylib'))
                    todo.append(os.path.join(stage, 'libSDL3.dylib'))
            run('install_name_tool', '-change', dep, '@loader_path/' + leaf, f)
    # install_name_tool invalidates the signatures; arm64 needs at least an ad-hoc one.
    for f in sorted(os.listdir(stage)):
        if f == 'Oblivion64' or f.endswith('.dylib'):
            run('codesign', '--force', '--sign', '-', os.path.join(stage, f))


def anonymous(info):
    info.uid = info.gid = 0
    info.uname = info.gname = ''
    return info


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('platform', choices=PLATFORMS)
    ap.add_argument('version')
    ap.add_argument('--out', default=os.path.join(ROOT, 'dist'))
    ap.add_argument('--extra', action='append', default=[])
    a = ap.parse_args()
    if not re.fullmatch(r'[\w.+-]+', a.version):
        sys.exit(f'bad version {a.version!r}')
    name = f'viblivion-{a.version}-{a.platform}'
    family = a.platform.split('-')[0]
    exe = 'Oblivion64.exe' if family == 'windows' else 'Oblivion64'
    tmp = tempfile.mkdtemp(prefix='package-')
    stage = os.path.join(tmp, name)
    lic = os.path.join(stage, 'viblivion-licenses')
    os.makedirs(lic)
    try:
        notices = {'volk': 'volk/volk.h', 'VulkanMemoryAllocator': 'vma/vk_mem_alloc.h'}
        if a.platform in ('linux-aarch64', 'macos-arm64'):
            notices['sse2neon'] = 'sse2neon/sse2neon.h'
        for n, h in notices.items():
            open(os.path.join(lic, n + '-LICENSE.txt'), 'w', newline='\n').write(mit_notice(os.path.join(TP, h)))
        fsr = os.path.join(ROOT, 'src', 'RHI', 'Vulkan', 'VkFsrGlsl.h')   # the FSR 1 shaders port AMD's MIT code
        open(os.path.join(lic, 'AMD-FSR-LICENSE.txt'), 'w', newline='\n').write(mit_notice(fsr))
        if a.platform == 'windows-x64':   # shaderc_shared.dll; Linux and macOS link glslang
            for fn, (url, sha) in SHADERC_LICENSES.items():
                open(os.path.join(lic, fn), 'wb').write(fetch(url, sha))

        if a.platform == 'windows-x64':
            build, ffmpeg = os.path.join(ROOT, 'build', 'x64'), os.path.join(TC, 'ffmpeg')
            files = [os.path.join(build, 'Oblivion.exe')]
            files += [os.path.join(build, 'viblivion', f) for f in ('SDL2.dll', 'OpenAL32.dll')]
            files += sorted(glob.glob(os.path.join(ffmpeg, 'bin', '*.dll')))
            deps = os.path.join(TC, 'deps')
            shutil.copyfile(os.path.join(deps, 'SDL2-2.30.12', 'LICENSE.txt'), os.path.join(lic, 'SDL2-LICENSE.txt'))
            shutil.copyfile(os.path.join(deps, 'openal-soft-1.25.2-bin', 'COPYING'),
                            os.path.join(lic, 'openal-soft-COPYING.txt'))
        else:
            build = os.path.join(ROOT, 'build', 'linux' if a.platform.startswith('linux') else 'macos')
            ffmpeg = os.path.join(TC, 'ffmpeg-' + a.platform)
            soname = r'lib\w+\.so\.\d+' if a.platform.startswith('linux') else r'lib\w+\.\d+\.dylib'
            files = [os.path.join(build, 'Oblivion')]
            files += sorted(p for p in glob.glob(os.path.join(ffmpeg, 'lib', 'lib*'))
                            if re.fullmatch(soname, os.path.basename(p)))
        shutil.copyfile(os.path.join(ffmpeg, 'LICENSE.txt'), os.path.join(lic, 'FFmpeg-LICENSE.txt'))
        if family != 'windows':
            deps = os.path.join(ROOT, 'build', family + '-deps', 'licenses')   # the static libraries' texts
            if not os.path.isdir(deps):
                sys.exit(f'missing {deps}: run toolchain/tools/build_deps.sh {family}')
            for f in sorted(os.listdir(deps)):
                shutil.copyfile(os.path.join(deps, f), os.path.join(lic, f))
        for f in files + a.extra:
            if not os.path.isfile(f):
                sys.exit(f'missing {f}')
            leaf = os.path.basename(f)
            if leaf in ('Oblivion.exe', 'Oblivion'):
                copy(f, os.path.join(stage, exe))
            elif family == 'windows':
                os.makedirs(os.path.join(stage, 'viblivion'), exist_ok=True)
                copy(f, os.path.join(stage, 'viblivion', leaf))
            else:
                copy(f, os.path.join(stage, leaf))
        shutil.copytree(os.path.join(TC, 'glyphs'), os.path.join(stage, 'Glyphs'))   # controller prompt art
        open(os.path.join(stage, 'VIBLIVION-README.txt'), 'w', newline='\r\n' if family == 'windows' else '\n').write(
            HOW_TO[family].format(version=a.version, platform=a.platform))

        if a.platform.startswith('linux'):
            run('strip', os.path.join(stage, exe))
        elif a.platform == 'macos-arm64':
            run('strip', '-S', os.path.join(stage, exe))   # debug map: object paths of the build machine
            bundle_macos(stage, lic)

        os.makedirs(a.out, exist_ok=True)
        if a.platform.startswith('linux'):
            archive = os.path.join(a.out, name + '.tar.gz')
            with tarfile.open(archive, 'w:gz') as t:
                for f in sorted(os.listdir(stage)):
                    t.add(os.path.join(stage, f), f, filter=anonymous)
        else:
            archive = os.path.join(a.out, name + '.zip')
            with zipfile.ZipFile(archive, 'w', zipfile.ZIP_DEFLATED) as z:
                for d, _, fs in sorted(os.walk(stage)):
                    for f in sorted(fs):
                        p = os.path.join(d, f)
                        z.write(p, os.path.relpath(p, stage).replace(os.sep, '/'))
        for d, _, fs in sorted(os.walk(stage)):
            for f in sorted(fs):
                p = os.path.join(d, f)
                print(f'  {os.path.relpath(p, stage):40s} {os.path.getsize(p):>11,}')
        print('wrote', archive)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    main()
