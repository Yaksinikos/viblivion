# Builds dksh_pack when its sources change, then runs it with the args after --.
#   python -I toolchain/tools/dksh_pack/build.py [--out DIR] [--depfile FILE --dep-target PATH] [-- <dksh_pack args>]
# DIR defaults to build/switch/dksh_pack. Windows uses MSVC, else $CXX or c++.
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
SRC = os.path.join(ROOT, 'src')
SOURCES = [os.path.join(HERE, 'dksh_pack.cpp'), os.path.join(SRC, 'RHI', 'Deko3d', 'DkGlsl.cpp'),
           os.path.join(SRC, 'RHI', 'Vulkan', 'DxsoTranslator.cpp'),
           os.path.join(SRC, 'RHI', 'Vulkan', 'VkFixedFunction.cpp')]
INCLUDE_DIRS = [SRC, os.path.join(SRC, 'RHI', 'Vulkan'), os.path.join(HERE, 'posix')]
INCLUDE_RE = re.compile(r'\s*#\s*include\s*([<"])([^>"]+)[>"]')


def inputs():
    """SOURCES and every repository header they include, transitively, whatever the preprocessor conditions."""
    seen = set()
    todo = list(SOURCES)
    while todo:
        f = todo.pop()
        if f in seen:
            continue
        seen.add(f)
        with open(f, encoding='utf-8', errors='replace') as h:
            for line in h:
                m = INCLUDE_RE.match(line)
                if not m:
                    continue
                dirs = ([os.path.dirname(f)] if m.group(1) == '"' else []) + INCLUDE_DIRS
                for d in dirs:
                    p = os.path.normpath(os.path.join(d, m.group(2)))
                    if os.path.isfile(p):
                        todo.append(p)
                        break
    return sorted(seen)


def write_depfile(path, target, files):
    esc = lambda p: p.replace('\\', '/').replace(' ', '\\ ')
    with open(path, 'w', newline='\n') as f:
        f.write(esc(target) + ':' + ''.join(' \\\n  ' + esc(p) for p in files) + '\n')


def msvc_env():
    vswhere = os.path.join(os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)'),
                           'Microsoft Visual Studio', 'Installer', 'vswhere.exe')
    vs = subprocess.run([vswhere, '-latest', '-products', '*', '-requires',
                         'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-property', 'installationPath'],
                        capture_output=True, text=True).stdout.strip()
    if not vs:
        sys.exit('dksh_pack build: no Visual Studio with the C++ tools (vswhere)')
    bat = os.path.join(vs, 'VC', 'Auxiliary', 'Build', 'vcvarsall.bat')
    out = subprocess.run('"%s" x64 >nul && set' % bat, shell=True, capture_output=True, text=True).stdout
    env = dict(l.split('=', 1) for l in out.splitlines() if '=' in l and not l.startswith('='))
    if 'VCToolsInstallDir' not in env:
        sys.exit('dksh_pack build: vcvarsall x64 failed')
    return env


def main():
    argv = sys.argv[1:]
    run_args = None
    if '--' in argv:
        run_args = argv[argv.index('--') + 1:]
        argv = argv[:argv.index('--')]
    out = os.path.join(ROOT, 'build', 'switch', 'dksh_pack')
    if '--out' in argv:
        out = os.path.abspath(argv[argv.index('--out') + 1])
    os.makedirs(out, exist_ok=True)
    win = sys.platform == 'win32'
    exe = os.path.join(out, 'dksh_pack.exe' if win else 'dksh_pack')
    files = inputs()
    if '--depfile' in argv:
        write_depfile(argv[argv.index('--depfile') + 1], argv[argv.index('--dep-target') + 1], files)
    newest = max(os.path.getmtime(f) for f in files)
    if not os.path.exists(exe) or os.path.getmtime(exe) < newest:
        if win:
            env = msvc_env()
            cl = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64', 'cl.exe')
            args = [cl, '/nologo', '/std:c++17', '/O2', '/EHsc', '/MT', '/W3', '/DNOMINMAX', '/DWIN32_LEAN_AND_MEAN',
                    '/I' + SRC, '/I' + os.path.join(SRC, 'RHI', 'Vulkan'), '/Fo' + out + os.sep, '/Fe' + exe] + SOURCES
        else:
            env = None
            cxx = os.environ.get('CXX', 'c++')
            args = [cxx, '-std=c++17', '-O2', '-pthread', '-DNOMINMAX', '-I' + SRC,
                    '-I' + os.path.join(SRC, 'RHI', 'Vulkan'), '-I' + os.path.join(HERE, 'posix'),
                    '-o', exe] + SOURCES
        r = subprocess.run(args, env=env, cwd=out)
        if r.returncode != 0:
            sys.exit(r.returncode)
    print('built', exe)
    if run_args is not None:
        sys.exit(subprocess.run([exe] + run_args).returncode)


if __name__ == '__main__':
    main()
