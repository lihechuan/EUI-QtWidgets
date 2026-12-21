# Local and GitHub releases

[简体中文](release-process.zh-CN.md) | English · [Usage guide](guide.en.md) · [GitHub Releases](https://github.com/lihechuan/EUI-QtWidgets/releases)

The version comes from `project(EUI-QtWidgets VERSION X.Y.Z LANGUAGES CXX)` in the root `CMakeLists.txt`. Update [CHANGELOG.md](../CHANGELOG.md), both README download tables, and the screenshot directory for each new version. The release uses the numbered Chinese list under that version, with one short feature or fix per item.

| Target | Qt | Installer | Portable |
| --- | --- | --- | --- |
| Windows x64 | 5.15.2 | `*-windows-x64-qt5-setup.exe` | `*-windows-x64-qt5-portable.zip` |
| Windows x86 | 5.15.2 | `*-windows-x86-qt5-setup.exe` | `*-windows-x86-qt5-portable.zip` |
| macOS Apple Silicon | 6.8.3 | `*-macos-arm64-qt6.dmg` | `*-macos-arm64-qt6-portable.zip` |
| macOS Intel | 6.8.3 | `*-macos-x64-qt6.dmg` | `*-macos-x64-qt6-portable.zip` |

Package names start with `EUI-QtWidgets-Gallery-VERSION`. The Gallery includes the Qt runtime. For development, [add the source tree or install the static library](guide.en.md#3-application-integration).

## Local builds

Use Python 3.12, CMake 3.20+, Ninja, and a [full Qt Kit](guide.en.md#1-prerequisites). Run the checks from the repository root.

```sh
python -m unittest discover -s packaging -p "test_*.py" -v
python cmake/check.py
git diff --check
```

Windows builds need the MSVC 2019 toolset, Inno Setup 6.5+, and OpenSSL 1.1.1w DLLs for the target architecture. Open a matching Visual Studio developer PowerShell and adjust the paths. For x86, switch the shell architecture, Qt Kit, OpenSSL path, and target to `windows-x86`.

```powershell
$env:ISCC_EXE = 'C:/Program Files (x86)/Inno Setup 6/ISCC.exe'
$env:EUI_OPENSSL_DIR = 'D:/OpenSSL/openssl-1.1/x64/bin'
python packaging/package.py --qt-dir D:/Qt/5.15.2/msvc2019_64 --target windows-x64
```

On macOS, install the Xcode command line tools and use native Python. Run this on Apple Silicon or use `macos-x64` on an Intel Mac.

```sh
python3 packaging/package.py --qt-dir "$HOME/Qt/6.8.3/macos" --target macos-arm64
```

Each build writes an installer, a portable ZIP, and a checksum manifest for the current architecture to `dist/`. Save the manifest before switching architectures. Windows installers have no Authenticode signature. macOS bundles use ad hoc signing without Developer ID or notarization.

## GitHub releases

1. Every push to `master` starts the [workflow](../.github/workflows/build.yml). It checks documentation and release scripts, then builds all four targets in parallel. Pull requests and manual runs also produce packages for 14 days. Version tags must match the project version.
2. Each job installs the SDK into a temporary directory and builds the [standalone CMake example](../example/integration/) against it. It uses the Gallery updater to verify and extract the ZIP, removes the development Qt paths, and renders a table in the background. Windows jobs silently install the EXE and compare files. macOS jobs check the DMG, bundle signature, and version fields.
3. Once all jobs pass, the release job collects eight packages and `SHA256SUMS.txt` for an unpublished version. It uploads the files to a draft, downloads and verifies each file, and publishes `vX.Y.Z`. Previously published files stay intact.
4. Push a fix to retry a failed build. For interrupted uploads, rerun the release job for the same commit. A conflicting tag or draft stops publication. After publication, check all nine links and every SHA-256 digest.

## Gallery updates

Keep the name `EUI-QtWidgets-Gallery-VERSION-PLATFORM-ARCH-qtMAJOR-portable.zip`. The Windows ZIP contains `EUI-QtWidgets-Gallery/EUI-QtWidgets-Gallery.exe`, `qt.conf`, `platforms/qwindows.dll`, and the runtime libraries under the same root. The macOS ZIP preserves `EUI Qt Widgets Gallery.app/Contents/MacOS/example` and framework symlinks. Updates use the Widgets build for the current system, architecture, and Qt major version.
