# EUI-QtWidgets

[English](../README.md) | 简体中文 · [更新记录](../CHANGELOG.md)

EUI-QtWidgets 是面向 Qt Widgets 桌面应用的组件库，提供表单、数据表格、导航、图表、图片对比、事件排程、任务看板、富文本编辑和统一的明暗主题。Gallery 包含交互示例、可复制的 C++ 源码和 API 参考。

## 界面预览

![EUI-QtWidgets Gallery 交互演示，展示按钮进度、明暗主题切换和 C++ 源码](screenshots/gallery-demo-zh.gif)

在按钮示例中启动任务，切换明暗主题，再展开示例的 C++ 源码。更多组件见[全部截图](screenshots/README.md)。

## 体验 Gallery

Qt Widgets 版 1.4.1 提供源码。按[从源码运行](#从源码运行)构建并启动 Gallery，即可浏览 152 个组件页面和 872 组交互示例。

搜索组件并操作示例，点击“显示源代码”或“复制源码”。页面下方的 API 列出组件的公开接口，右上角可以切换中英文和明暗主题。

## 从源码运行

下面的命令适用于 Windows x64 的开发者 PowerShell，需安装 CMake 3.20 及以上版本、Ninja 和与桌面 Qt Kit 匹配的 C++17 编译器。已在 Windows 上验证 Qt 5.15.2 和 6.8.3。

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

## 接入自己的应用

1. 将仓库放到应用工程的 `third_party/EUI-QtWidgets` 目录，选择与应用一致的 Qt Kit 和构建配置。
2. 使用 CMake 引入组件库并链接 `EUI::Widgets`。通过 `add_subdirectory` 接入时默认只构建组件库。
3. 在 `QApplication` 中应用主题并创建组件，无需加载 QML 引擎或 EUI 插件。

在 `main.cpp` 旁创建以下 `CMakeLists.txt`。如果只安装了必需模块，配置应用时也要传入上面的两个 `OFF` 参数。

```cmake
cmake_minimum_required(VERSION 3.20)
project(MyApp LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
add_subdirectory(third_party/EUI-QtWidgets)
add_executable(MyApp main.cpp)
target_link_libraries(MyApp PRIVATE EUI::Widgets)
```

将以下内容保存为 `main.cpp`，即可显示一个点击计数按钮。使用 MSVC 时，将文件保存为带 BOM 的 UTF-8，或为应用目标启用 `/utf-8`。

```cpp
#include <EUI.h>
#include <QApplication>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    EUI::ETheme::instance()->apply();
    EUI::EButton button(QStringLiteral("点击次数：0"));
    button.setStyleType(EUI::EStyle::Primary);
    QObject::connect(&button, &QPushButton::clicked, &button, [&button, clicks = 0]() mutable {
        button.setText(QStringLiteral("点击次数：%1").arg(++clicks));
    });
    button.show();
    return app.exec();
}
```

多个应用共用 SDK 时，按[接入指南](guide.zh-CN.md#3-接入自己的应用)安装组件库，将 `add_subdirectory(...)` 换成 `find_package(EUIQtWidgets CONFIG REQUIRED)`。仓库提供了可独立构建的[接入示例](../example/integration/)。

## 更多组件

![任务看板的深色主题](screenshots/gallery-taskboard-dark-zh.png)

![拖动分隔线对比图片](screenshots/compare-zh.png)

![折线图与面积图](screenshots/chart-zh.png)

![按月查看日程](screenshots/scheduler-zh.png)

![分步向导](screenshots/wizard-zh.png)

查看[全部截图](screenshots/README.md)，或从[组件目录](component-alignment.zh-CN.md)打开各组件的 C++ 声明。更多用法见[使用指南](guide.zh-CN.md)和[示例源码](../example/)。

[迁移说明](migration.zh-CN.md)介绍 Qt Widgets 与 Qt Quick 版的差异。Qt Quick 项目可使用 [C++ 版 EUI](https://github.com/lihechuan/EUI) 或 [Python 版 EUI](https://github.com/lihechuan/EUI-PySide6)。[官网](https://easy-ui.cn/versions.html#qtwidgets)提供各版本的接入入口。

## 问题反馈

- **联系邮箱：[xiaojiaqaq@gmail.com](mailto:xiaojiaqaq@gmail.com)**

贡献规范见 [CONTRIBUTING.md](../CONTRIBUTING.md)。

## 许可证

EUI-QtWidgets 采用 [MIT 许可证](../LICENSE)。第三方软件和资源保留各自许可，见 [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)。
