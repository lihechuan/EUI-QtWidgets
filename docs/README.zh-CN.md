# EUI-QtWidgets

[English](../README.md) | 简体中文 | [更新记录](../CHANGELOG.md)

EUI-QtWidgets 是面向 Qt Widgets 桌面应用的 C++17 组件库，提供表单、数据表格、导航、图表、图片对比、事件排程、任务看板、富文本编辑和统一的明暗主题。Gallery 包含交互示例、可复制的 C++ 源码和 C++ 接口声明。

原 EUI Gallery 的 152 个条目均已有 Widgets 分组示例，共 864 组可运行用例，附可复制 C++ 源码和接口声明。Windows Qt 5.15 / Qt 6.8 构建及记录的检查已通过；全部平台、属性组合和动画帧的完整等价仍待验证，详见[迁移状态](migration.zh-CN.md)和[152 个组件清单](component-alignment.zh-CN.md)。

## 界面预览

![Qt Widgets Gallery](screenshots/gallery-zh.png)

## 构建和运行

准备包含 Widgets、Network、PrintSupport、WebEngineWidgets 和 MultimediaWidgets 的桌面 Qt Kit，以及匹配的 C++ 编译器、CMake 3.20 或更新版本和 Ninja。在编译器开发者终端中执行：

```powershell
$qtKit = 'D:/Qt/your-desktop-kit'
$env:PATH = "$qtKit/bin;" + $env:PATH
cmake -S . -B build/local -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$qtKit"
cmake --build build/local --parallel
& ./bin/Release/example.exe --language zh
```

Qt Creator 中打开根目录 `CMakeLists.txt`，选择匹配的桌面 Kit，构建并运行 `example` 目标。无需 QML 引擎或原 EUI 插件。

工程构建组件库和 Gallery，应用运行目标为 `example`。

## 使用组件

将仓库通过 `add_subdirectory` 加入工程并链接 `EUI::Widgets`；也可安装组件库后使用 `find_package(EUIQtWidgets CONFIG REQUIRED)`。支持 `<EButton.h>` 等独立公共头文件和 `<EUI.h>` 总入口。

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

[使用指南](guide.zh-CN.md)包含完整 CMake 接入、主题、表单、可选模块和测试说明。独立接入示例位于 `example/integration/`。

## 许可证

EUI-QtWidgets 采用 [MIT 许可证](../LICENSE)。第三方软件保留各自许可，见 [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)。
