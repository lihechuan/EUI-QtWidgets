# 参与贡献 / Contributing

[中文使用指南](docs/guide.zh-CN.md) · [English guide](docs/guide.en.md) · [Pull requests](https://github.com/lihechuan/EUI-QtWidgets/pulls)

如需反馈问题或提出功能建议，请联系 [xiaojiaqaq@gmail.com](mailto:xiaojiaqaq@gmail.com)。

Email [xiaojiaqaq@gmail.com](mailto:xiaojiaqaq@gmail.com) to report a problem or suggest a feature.

## 定位问题 / Reproduce the problem

在 Gallery 中按类名搜索组件，记录具体示例、复现步骤、预期和实际结果。若只在自己的应用中复现，可从[独立接入示例](example/integration/)精简出最小工程。请注明系统、Qt Kit、编译器、构建类型和可选模块。界面问题请附主题、缩放比例及截图，移除个人信息和密钥。

Find the class in the Gallery and identify the example, steps, expected behavior and actual result. If the issue only occurs in your application, start with the [standalone consumer](example/integration/) and reduce it to a minimal project. Include the OS, Qt Kit, compiler, build type and optional modules. For visual issues, include the theme, display scale and a screenshot. Remove personal data and credentials.

## 验证修改 / Verify a change

按[构建指南](docs/guide.zh-CN.md#2-构建组件库)配置 `build/local`，在同一开发者 PowerShell 中执行以下命令。Python 3 用于检查组件清单和文档链接。把 `ETable` 换成受影响的类名，截图会写入 `build/`。

Configure `build/local` using the [build guide](docs/guide.en.md#2-build-the-library) and run these commands in the same developer PowerShell. The catalog and documentation link check uses Python 3. Replace `ETable` with the affected class name. The screenshots are saved under `build/`.

```powershell
python cmake/check.py
cmake --build build/local --target example --parallel
& ./bin/Release/example.exe --language en --component ETable --screenshot build/table-light.png
& ./bin/Release/example.exe --language zh --dark --component ETable --screenshot build/table-dark.png
git diff --check
```

[专项验证](validation/)按组件分目录构建。请阅读相关目录的 README，部分对照测试还依赖 Qt Quick、Qt Test 和原版 EUI 的 QML 模块。涉及安装或接入的改动，还需使用安装后的 SDK 构建独立接入示例。

The [component checks](validation/) have separate build directories. Read the relevant README for prerequisites. Some comparisons also use Qt Quick, Qt Test and the original EUI QML module. For changes to integration or installation, build the standalone consumer against the installed SDK.

## 提交修改 / Open a pull request

每个合并请求聚焦一个问题。说明行为变化、验证命令和未覆盖的平台。公开接口变化请同步更新 Gallery 示例和中英文文档。引入第三方代码或资源时请保留来源与许可说明。

Keep each pull request focused on one problem. Describe the behavior change, commands you ran and any untested platforms. Update the Gallery and both language guides when changing a public API. Include the source and license notices for any third-party code or assets.
