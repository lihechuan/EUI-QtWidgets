# EUI-QtWidgets

English · [简体中文](docs/README.zh-CN.md) · [Guide](docs/guide.en.md) · [Components](docs/component-alignment.en.md) · [Changelog](CHANGELOG.md) · [Website](https://easy-ui.cn/en/versions.html#qtwidgets)

Build C++17 desktop applications with native Qt Widgets. EUI-QtWidgets provides forms, editable tables, navigation, charts, a scheduler, a task board, and shared light and dark themes. Link the static library with `EUI::Widgets`. Your application needs no QML engine or EUI plugin.

The bilingual Gallery includes **152 components and 864 interactive examples**. Search for a class such as `ETable`, try an example, then select **Show source** to see the C++ code. Each page also lists the component's public API.

![The Qt Widgets Gallery with an input, an editable table and a theme switch](docs/screenshots/gallery-en.png)

[View the task board in dark mode](docs/screenshots/gallery-taskboard-dark.png) · [Browse the examples](example/) · [Compare with the QML edition](docs/migration.en.md)

## Build the Gallery

Version **1.4.1** is available as source. The following commands use Windows x64, Developer PowerShell, CMake 3.20+, Ninja, and a C++17 compiler matching your desktop Qt Kit. The project has been tested with Qt 5.15.2 and 6.8.3 on Windows.

| Feature | Qt modules | CMake setting |
| --- | --- | --- |
| Core widgets | Widgets, Network, PrintSupport | Required |
| Apache ECharts | WebEngineWidgets, WebChannel | `EUI_WITH_WEBENGINE=ON` by default |
| Media player | MultimediaWidgets | `EUI_WITH_MULTIMEDIA=ON` by default |

Clone the repository and set `$qtKit` to your Qt directory. This build runs with only the three core modules. Omit the two `OFF` options to include ECharts and media playback.

```powershell
git clone https://github.com/lihechuan/EUI-QtWidgets.git
Set-Location EUI-QtWidgets
$qtKit = 'D:/Qt/6.8.3/msvc2022_64'
$env:PATH = "$qtKit/bin;" + $env:PATH
cmake -S . -B build/local -G Ninja -DCMAKE_BUILD_TYPE=Release `
    "-DCMAKE_PREFIX_PATH=$qtKit" -DEUI_WITH_WEBENGINE=OFF -DEUI_WITH_MULTIMEDIA=OFF
cmake --build build/local --target example --parallel
& ./bin/Release/example.exe --language en --component ETable
```

In Qt Creator, open the root `CMakeLists.txt`, select a desktop Kit, configure the same options, and run the `example` target. See the [build guide](docs/guide.en.md#2-build-the-library) for the full configuration.

## Add a widget to your application

Place this repository under `third_party/EUI-QtWidgets` in your project. Use the following `CMakeLists.txt` next to `main.cpp`. A subdirectory build skips the Gallery by default.

```cmake
cmake_minimum_required(VERSION 3.20)
project(MyApp LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
add_subdirectory(third_party/EUI-QtWidgets)
add_executable(MyApp main.cpp)
target_link_libraries(MyApp PRIVATE EUI::Widgets)
```

Pass the same two `OFF` options when configuring your application if your Kit only has the core modules.

```cpp
#include <EUI.h>
#include <QApplication>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    EUI::ETheme::instance()->apply();
    EUI::EButton button(QStringLiteral("Save"));
    button.setStyleType(EUI::EStyle::Primary);
    button.show();
    return app.exec();
}
```

To share an SDK between applications, follow the [installation guide](docs/guide.en.md#3-application-integration) and replace `add_subdirectory(...)` with `find_package(EUIQtWidgets CONFIG REQUIRED)`. The [standalone consumer](example/integration/) uses this approach.

## Resources

- [Usage guide](docs/guide.en.md) covers themes, forms, configuration, deployment and troubleshooting.
- [Component index](docs/component-alignment.en.md) links each class to its declaration. The [migration report](docs/migration.en.md) describes what has been checked against QML.
- [Contributing](CONTRIBUTING.md) explains how to validate a change and submit a pull request.
- For Qt Quick applications, see [EUI for C++](https://github.com/lihechuan/EUI) or [EUI for Python](https://github.com/lihechuan/EUI-PySide6).

## License

EUI-QtWidgets is available under the [MIT license](LICENSE). See [third-party notices](THIRD_PARTY_NOTICES.md) for Qt and bundled dependencies.
