# 本地与 GitHub 发布流程

简体中文 | [English](release-process.en.md) · [使用指南](guide.zh-CN.md) · [GitHub Releases](https://github.com/lihechuan/EUI-QtWidgets/releases)

根目录 `CMakeLists.txt` 中的 `project(EUI-QtWidgets VERSION X.Y.Z LANGUAGES CXX)` 定义版本号。发布新版本时，同步更新 [CHANGELOG.md](../CHANGELOG.md)、中英文 README 的下载表和截图目录。发行说明取自对应版本的中文编号列表，每项简述一项功能或修复。

| 目标 | Qt | 安装包 | 免安装包 |
| --- | --- | --- | --- |
| Windows x64 | 5.15.2 | `*-windows-x64-qt5-setup.exe` | `*-windows-x64-qt5-portable.zip` |
| Windows x86 | 5.15.2 | `*-windows-x86-qt5-setup.exe` | `*-windows-x86-qt5-portable.zip` |
| macOS Apple Silicon | 6.8.3 | `*-macos-arm64-qt6.dmg` | `*-macos-arm64-qt6-portable.zip` |
| macOS Intel | 6.8.3 | `*-macos-x64-qt6.dmg` | `*-macos-x64-qt6-portable.zip` |

文件名前缀为 `EUI-QtWidgets-Gallery-VERSION`。运行 Gallery 无需安装 Qt SDK。开发应用请按[接入指南](guide.zh-CN.md#3-接入自己的应用)使用源码或安装静态库。

## 本地构建

使用 Python 3.12、CMake 3.20+、Ninja 和[完整 Qt Kit](guide.zh-CN.md#1-环境准备)。在仓库根目录执行检查。

```sh
python -m unittest discover -s packaging -p "test_*.py" -v
python cmake/check.py
git diff --check
```

Windows 需要 MSVC 2019 工具集、Inno Setup 6.5+ 和与目标架构匹配的 OpenSSL 1.1.1w 动态库。打开相应的开发者 PowerShell，替换下列目录。构建 x86 时同时切换终端架构、Qt Kit、OpenSSL 目录和 `--target windows-x86`。

```powershell
$env:ISCC_EXE = 'C:/Program Files (x86)/Inno Setup 6/ISCC.exe'
$env:EUI_OPENSSL_DIR = 'D:/OpenSSL/openssl-1.1/x64/bin'
python packaging/package.py --qt-dir D:/Qt/5.15.2/msvc2019_64 --target windows-x64
```

macOS 使用 Xcode 命令行工具和原生架构的 Python，在 Apple Silicon 上运行以下命令。Intel 机器改用 `macos-x64`。

```sh
python3 packaging/package.py --qt-dir "$HOME/Qt/6.8.3/macos" --target macos-arm64
```

每次本地构建在 `dist/` 中生成当前架构的安装包、免安装包和校验清单。切换架构前请保存该清单。Windows 安装包未使用 Authenticode 签名，macOS 应用使用临时签名，未使用 Developer ID 签名或公证。

## GitHub 发布

1. 推送到 `master` 后，[工作流](../.github/workflows/build.yml)检查文档与发布脚本，并行构建四个目标。PR 和手动运行也会打包，产物保留 14 天。推送的版本标签必须与项目版本匹配。
2. 每个目标将 SDK 安装到临时目录，编译并链接[独立 CMake 示例](../example/integration/)。用 Gallery 自带的更新脚本校验并解压 ZIP，移除开发环境的 Qt 路径后在后台渲染表格。Windows 作业还会静默安装 EXE 并比对文件。macOS 作业验证 DMG、应用签名和版本字段。
3. 全部成功后，若当前版本尚未公开，发布作业汇总八个包及 `SHA256SUMS.txt`，创建草稿，上传并重新下载逐一校验，最后公开 `vX.Y.Z`。已公开的同版本附件保持不变。
4. 打包失败可以修复后再推送。上传中断时优先重跑同一提交的发布作业。已有标签或草稿指向其他提交时流程会停止。发布后检查下载表中的九个链接和全部 SHA-256。

## Gallery 更新

保留 `EUI-QtWidgets-Gallery-VERSION-PLATFORM-ARCH-qtMAJOR-portable.zip` 文件名。Windows ZIP 的根目录为 `EUI-QtWidgets-Gallery`，包含 `EUI-QtWidgets-Gallery.exe`、`qt.conf`、`platforms/qwindows.dll` 和配套运行库。macOS ZIP 保留 `EUI Qt Widgets Gallery.app/Contents/MacOS/example` 和框架符号链接。更新器只使用当前架构和 Qt 主版本对应的 Widgets 包。
