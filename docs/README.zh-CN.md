# EUI-QtWidgets

[English](../README.md) · 简体中文 · [使用指南](guide.zh-CN.md) · [组件目录](component-alignment.zh-CN.md) · [更新记录](../CHANGELOG.md) · [官网](https://easy-ui.cn/versions.html#qtwidgets)

EUI-QtWidgets 是用于桌面应用的 C++17 原生 Qt Widgets 组件库，提供表单、可编辑表格、导航、图表、日程、任务看板和统一的明暗主题。通过 CMake 链接静态库 `EUI::Widgets` 即可使用，无需加载 QML 引擎或 EUI 插件。

中英文 Gallery 包含 **152 个组件、864 组交互示例**。搜索 `ETable` 等类名，试用组件后点击“展开源码”，即可查看或复制 C++ 示例。每页还列出了该组件的公开接口。

![Qt Widgets 组件演示工作台，展示输入框、表格和主题切换](screenshots/gallery-zh.png)

[查看深色任务看板](screenshots/gallery-taskboard-dark-zh.png) · [浏览示例源码](../example/) · [了解与 QML 版的差异](migration.zh-CN.md)

## 构建并运行 Gallery

**1.4.0** 提供源码。下面的命令适用于 Windows x64 的开发者 PowerShell，需安装 CMake 3.20 及以上版本、Ninja 和与桌面 Qt Kit 匹配的 C++17 编译器。已在 Windows 上验证 Qt 5.15.2 和 6.8.3。

| 功能 | Qt 模块 | CMake 配置 |
| --- | --- | --- |
| 基础组件 | Widgets、Network、PrintSupport | 必需 |
| Apache ECharts 图表 | WebEngineWidgets、WebChannel | 默认开启 `EUI_WITH_WEBENGINE=ON` |
| 媒体播放器 | MultimediaWidgets | 默认开启 `EUI_WITH_MULTIMEDIA=ON` |

克隆仓库后，把 `$qtKit` 换成实际的 Qt 目录。以下命令仅需三个必需模块。要使用 ECharts 和媒体播放，请安装对应模块并去掉两个 `OFF` 参数。

```powershell
git clone https://github.com/lihechuan/EUI-QtWidgets.git
Set-Location EUI-QtWidgets
$qtKit = 'D:/Qt/6.8.3/msvc2022_64'
$env:PATH = "$qtKit/bin;" + $env:PATH
cmake -S . -B build/local -G Ninja -DCMAKE_BUILD_TYPE=Release `
    "-DCMAKE_PREFIX_PATH=$qtKit" -DEUI_WITH_WEBENGINE=OFF -DEUI_WITH_MULTIMEDIA=OFF
cmake --build build/local --target example --parallel
& ./bin/Release/example.exe --language zh --component ETable
```

使用 Qt Creator 时，打开根目录的 `CMakeLists.txt`，选择桌面 Kit，设置相同的构建选项，再运行 `example` 目标。完整配置见[构建指南](guide.zh-CN.md#2-构建组件库)。

## 在自己的应用中使用组件

将仓库放到应用工程的 `third_party/EUI-QtWidgets` 目录，在 `main.cpp` 旁创建以下 `CMakeLists.txt`。以子目录方式引入时，默认只构建组件库。

```cmake
cmake_minimum_required(VERSION 3.20)
project(MyApp LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
add_subdirectory(third_party/EUI-QtWidgets)
add_executable(MyApp main.cpp)
target_link_libraries(MyApp PRIVATE EUI::Widgets)
```

如果 Qt Kit 只有三个必需模块，配置应用工程时也要传入上面的两个 `OFF` 参数。在 `main.cpp` 中创建一个按钮。使用 MSVC 编译中文源码时，将文件保存为带 BOM 的 UTF-8，或为应用目标启用 `/utf-8`。

```cpp
#include <EUI.h>
#include <QApplication>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    EUI::ETheme::instance()->apply();
    EUI::EButton button(QStringLiteral("保存"));
    button.setStyleType(EUI::EStyle::Primary);
    button.show();
    return app.exec();
}
```

多个应用共用 SDK 时，按[接入指南](guide.zh-CN.md#3-接入自己的应用)安装组件库，将 `add_subdirectory(...)` 换成 `find_package(EUIQtWidgets CONFIG REQUIRED)`。仓库提供了可独立构建的[接入示例](../example/integration/)。

## 更多资料

- [使用指南](guide.zh-CN.md)介绍主题、表单、配置、部署和常见问题。
- [组件目录](component-alignment.zh-CN.md)可直接打开每个类的声明。[迁移报告](migration.zh-CN.md)记录了与 QML 版对照验证的范围。
- [贡献指南](../CONTRIBUTING.md)介绍如何验证修改和提交合并请求。
- 使用 Qt Quick 开发时，可查看 [C++ 版 EUI](https://github.com/lihechuan/EUI) 或 [Python 版 EUI](https://github.com/lihechuan/EUI-PySide6)。

## 许可证

EUI-QtWidgets 采用 [MIT 许可证](../LICENSE)。Qt 和随仓库提供的第三方依赖见[第三方许可说明](../THIRD_PARTY_NOTICES.md)。
