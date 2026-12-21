import argparse
import json
import os
import platform
import plistlib
import re
import shutil
import subprocess
import tempfile
import zipfile
from pathlib import Path

from github_release import digest, package_names, read_version


ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / 'dist'
WINDOWS_DIR = 'EUI-QtWidgets-Gallery'
MAC_APP = 'EUI Qt Widgets Gallery.app'


def run(*arguments, **options):
    subprocess.run(list(map(str, arguments)), check=True, **options)


def licenses(destination, windows):
    destination.mkdir(parents=True)
    for source, name in (
        ('LICENSE', 'EUI-LICENSE.txt'),
        ('THIRD_PARTY_NOTICES.md', 'THIRD_PARTY_NOTICES.md'),
        ('assets/font/icons/LICENSE', 'Skill-Icons-LICENSE.txt'),
        ('source/thirdparty/echarts/LICENSE', 'ECharts-LICENSE.txt'),
        ('source/thirdparty/echarts/NOTICE', 'ECharts-NOTICE.txt'),
    ):
        shutil.copy2(ROOT / source, destination / name)
    for file in (ROOT / 'packaging/licenses').glob('*.txt'):
        if windows or file.name != 'OpenSSL-LICENSE.txt':
            shutil.copy2(file, destination)
    source = (ROOT / 'source/thirdparty/qrcodegen/qrcodegen.hpp').read_text(encoding='utf-8')
    (destination / 'QR-Code-generator-LICENSE.txt').write_text(
        re.match(r'/\*.*?\*/', source, re.S).group(), encoding='utf-8')


def build_gallery(qt, target, build):
    options = ['-DCMAKE_BUILD_TYPE=Release', f'-DCMAKE_PREFIX_PATH={qt}',
               f'-DCMAKE_RUNTIME_OUTPUT_DIRECTORY={build / "bin"}',
               '-DEUI_BUILD_EXAMPLES=ON', '-DEUI_WITH_WEBENGINE=ON', '-DEUI_WITH_MULTIMEDIA=ON']
    if target.startswith('macos-'):
        arch = 'arm64' if target.endswith('arm64') else 'x86_64'
        options += [f'-DCMAKE_OSX_ARCHITECTURES={arch}', '-DCMAKE_OSX_DEPLOYMENT_TARGET=12.0']
    run('cmake', '-S', ROOT, '-B', build, '-G', 'Ninja', *options)
    run('cmake', '--build', build, '--target', 'example', '--parallel', min(os.cpu_count() or 2, 8))


def package_windows(stage, build, qt, arch, version, installer, portable):
    folder = stage / WINDOWS_DIR
    folder.mkdir()
    executable = folder / (WINDOWS_DIR + '.exe')
    shutil.copy2(build / 'bin/example.exe', executable)
    run(qt / 'bin/windeployqt.exe', '--release', '--no-compiler-runtime', '--no-virtualkeyboard',
        '--svg', '--multimedia', executable)
    shutil.copy2(qt / 'plugins/platforms/qoffscreen.dll', folder / 'platforms')
    redist = Path(os.environ['VCToolsRedistDir']) / arch
    crt = next(redist.glob('Microsoft.VC*.CRT'))
    for library in crt.glob('*.dll'):
        shutil.copy2(library, folder)
    ssl = Path(os.environ['EUI_OPENSSL_DIR'])
    suffix = '-x64' if arch == 'x64' else ''
    for name in ('libssl', 'libcrypto'):
        shutil.copy2(ssl / f'{name}-1_1{suffix}.dll', folder)
    (folder / 'qt.conf').write_text(
        '[Paths]\nPrefix=.\nPlugins=.\nTranslations=translations\nData=.\n', encoding='ascii')
    licenses(folder / 'licenses', True)
    with zipfile.ZipFile(portable, 'w', zipfile.ZIP_DEFLATED) as archive:
        for file in sorted(folder.rglob('*')):
            if file.is_file():
                archive.write(file, file.relative_to(stage))
    compiler = os.environ.get('ISCC_EXE') or shutil.which('ISCC') or (
        Path(os.environ['ProgramFiles(x86)']) / 'Inno Setup 6/ISCC.exe')
    run(compiler, '/Qp', f'/DAppVersion={version}', f'/DPackageDir={folder}',
        f'/DOutputDir={OUTPUT}', f'/DAppArchitecture={arch}', ROOT / 'packaging/windows.iss')
    verify_windows(stage, folder, arch, version, installer, portable, suffix)


def verify_windows(stage, folder, arch, version, installer, portable, suffix):
    with installer.open('rb') as stream:
        if stream.read(2) != b'MZ':
            raise ValueError('Invalid Windows installer.')
    workspace = stage / '.eui-widgets-update-check'
    workspace.mkdir()
    job = workspace / 'job.json'
    job.write_text(json.dumps({'target': str(folder), 'qtMajor': 5, 'version': version,
                               'sha256': digest(portable)}), encoding='utf-8')
    shutil.copy2(portable, workspace / 'package.zip')
    run('powershell.exe', '-NoProfile', '-NonInteractive', '-ExecutionPolicy', 'Bypass', '-File',
        ROOT / 'example/update/Update.ps1', 'prepare', job, stdout=subprocess.DEVNULL)
    extracted = workspace / WINDOWS_DIR
    for name in ('Qt5Widgets.dll', 'Qt5WebEngineCore.dll', 'Qt5Multimedia.dll', 'QtWebEngineProcess.exe',
                 'resources/qtwebengine_resources.pak', 'translations/qtwebengine_locales/en-US.pak',
                 'platforms/qoffscreen.dll', 'imageformats/qsvg.dll', 'mediaservice/wmfengine.dll',
                 'msvcp140.dll', 'vcruntime140.dll', 'licenses/Qt-LGPL-3.0.txt',
                 f'libcrypto-1_1{suffix}.dll', f'libssl-1_1{suffix}.dll'):
        if not (extracted / name).is_file():
            raise ValueError('Missing Windows runtime file: ' + name)
    executable = extracted / (WINDOWS_DIR + '.exe')
    with executable.open('rb') as stream:
        stream.seek(60)
        stream.seek(int.from_bytes(stream.read(4), 'little'))
        machine = b'\x64\x86' if arch == 'x64' else b'\x4c\x01'
        if stream.read(6) != b'PE\0\0' + machine:
            raise ValueError('Wrong Windows architecture.')
    verify_startup(executable, stage)
    if os.environ.get('GITHUB_ACTIONS') == 'true':
        installed = stage / 'Installed Gallery'
        run(installer, '/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART', '/NOICONS', f'/DIR={installed}')
        for file in extracted.rglob('*'):
            if file.is_file() and digest(file) != digest(installed / file.relative_to(extracted)):
                raise ValueError('Installer and portable files differ: ' + file.name)
        verify_startup(installed / executable.name, stage)


def package_macos(stage, build, qt, arch, version, installer, portable):
    app = stage / MAC_APP
    shutil.copytree(build / 'bin/example.app', app, symlinks=True)
    resources = app / 'Contents/Resources'
    licenses(resources / 'licenses', False)
    (resources / 'qt.conf').write_text('[Paths]\nPlugins=PlugIns\n', encoding='ascii')
    plugins = [qt / 'plugins/platforms' / name for name in ('libqcocoa.dylib', 'libqoffscreen.dylib')]
    for group in ('imageformats', 'iconengines', 'networkinformation', 'tls', 'printsupport', 'multimedia'):
        plugins.extend(file for file in (qt / 'plugins' / group).glob('*.dylib')
                       if not file.name.endswith('_debug.dylib'))
    executables = []
    for file in plugins:
        destination = app / 'Contents/PlugIns' / file.relative_to(qt / 'plugins')
        destination.parent.mkdir(exist_ok=True, parents=True)
        shutil.copy2(file, destination)
        executables.append('-executable=' + str(destination))
    run(qt / 'bin/macdeployqt', app, '-always-overwrite', '-no-plugins', '-codesign=-', *executables)
    run('lipo', app / 'Contents/MacOS/example', '-verify_arch', 'arm64' if arch == 'arm64' else 'x86_64')
    run('codesign', '--verify', '--deep', '--strict', app)
    run('ditto', '-c', '-k', '--norsrc', '--keepParent', app, portable)
    image = stage / 'dmg'
    image.mkdir()
    shutil.copytree(app, image / MAC_APP, symlinks=True)
    (image / 'Applications').symlink_to('/Applications')
    run('hdiutil', 'create', '-volname', 'EUI Qt Widgets Gallery', '-srcfolder', image,
        '-format', 'UDZO', '-ov', installer)
    run('hdiutil', 'verify', installer)
    mount = stage / 'mounted'
    run('hdiutil', 'attach', '-readonly', '-nobrowse', '-mountpoint', mount, installer)
    try:
        run('codesign', '--verify', '--deep', '--strict', mount / MAC_APP)
        verify_startup(mount / MAC_APP / 'Contents/MacOS/example', stage)
    finally:
        run('hdiutil', 'detach', mount)
    workspace = stage / '.eui-widgets-update-check'
    workspace.mkdir()
    job = workspace / 'job.json'
    job.write_text(json.dumps({'target': str(app), 'version': version}), encoding='utf-8')
    shutil.copy2(portable, workspace / 'package.zip')
    run('/bin/sh', ROOT / 'example/update/Update.sh', 'prepare', job, app, os.getpid(),
        version, digest(portable), 'en', 'light')
    bundle = workspace / MAC_APP / 'Contents'
    with (bundle / 'Info.plist').open('rb') as stream:
        info = plistlib.load(stream)
    if any(info[key] != version for key in ('CFBundleVersion', 'CFBundleShortVersionString')):
        raise ValueError('Incorrect macOS bundle version.')
    for name in ('PlugIns/platforms/libqcocoa.dylib', 'PlugIns/platforms/libqoffscreen.dylib',
                 'PlugIns/imageformats/libqsvg.dylib', 'Frameworks/QtWebEngineCore.framework/QtWebEngineCore',
                 'Frameworks/QtMultimedia.framework/QtMultimedia', 'Resources/licenses/Qt-LGPL-3.0.txt'):
        if not (bundle / name).is_file():
            raise ValueError('Missing macOS runtime file: ' + name)
    verify_startup(bundle / 'MacOS/example', stage)


def verify_startup(executable, stage):
    environment = {k: v for k, v in os.environ.items()
                   if not k.startswith(('QT_', 'QML', 'DYLD_', 'LD_LIBRARY_PATH'))}
    if os.name == 'nt':
        windows = Path(os.environ['WINDIR'])
        environment['PATH'] = os.pathsep.join(map(str, [windows / 'System32', windows]))
    else:
        environment['PATH'] = '/usr/bin:/bin:/usr/sbin:/sbin'
    environment.update(QT_QPA_PLATFORM='offscreen', QT_FORCE_STDERR_LOGGING='1',
                       QTWEBENGINE_CHROMIUM_FLAGS='--disable-gpu')
    screenshot = stage / 'table.png'
    screenshot.unlink(missing_ok=True)
    run(executable, '--language', 'en', '--component', 'ETable', '--screenshot', screenshot,
        cwd=stage, env=environment, timeout=60)
    if screenshot.stat().st_size < 10000 or not screenshot.read_bytes().startswith(b'\x89PNG\r\n\x1a\n'):
        raise ValueError('The packaged Gallery did not render a table screenshot.')


def main():
    parser = argparse.ArgumentParser(description='Build and verify the Qt Widgets Gallery.')
    parser.add_argument('--target', choices=('windows-x64', 'windows-x86', 'macos-x64', 'macos-arm64'),
                        required=True)
    parser.add_argument('--qt-dir', type=Path, required=True)
    args = parser.parse_args()
    system, arch = args.target.split('-')
    qt = args.qt_dir.resolve()
    if system == 'windows':
        if os.name != 'nt' or os.environ.get('VSCMD_ARG_TGT_ARCH') != arch:
            parser.error('Use a matching Visual Studio developer shell.')
        package = package_windows
    else:
        if platform.system() != 'Darwin' or platform.machine() != {'arm64': 'arm64', 'x64': 'x86_64'}[arch]:
            parser.error('Build on the matching macOS architecture.')
        package = package_macos
    version = read_version((ROOT / 'CMakeLists.txt').read_text(encoding='utf-8'))
    build = ROOT / 'build' / (args.target + '-package')
    build_gallery(qt, args.target, build)
    OUTPUT.mkdir(exist_ok=True)
    files = [OUTPUT / name for name in package_names(version) if '-' + args.target + '-' in name]
    installer, portable = files
    with tempfile.TemporaryDirectory(dir=build, prefix='stage-') as directory:
        package(Path(directory).resolve(), build, qt, arch, version, installer, portable)
    checksums = ''.join(digest(file) + '  ' + file.name + '\n' for file in files)
    (OUTPUT / 'SHA256SUMS.txt').write_text(checksums, encoding='ascii')
    print(checksums)


if __name__ == '__main__':
    main()
