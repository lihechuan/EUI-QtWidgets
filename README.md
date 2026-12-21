# EUI-QtWidgets

English | [简体中文](docs/README.zh-CN.md) · [Changelog](CHANGELOG.md)

EUI-QtWidgets is a Qt Widgets component library for desktop applications, with forms, data tables, navigation, charts, image comparison, a scheduler, a task board, a rich text editor, and shared light and dark themes. The Gallery provides interactive examples, copyable C++ source, and API references.

## Preview

![EUI-QtWidgets Gallery showing button progress, theme switching and C++ source](docs/screenshots/gallery-demo-en.gif)

Start a task in the button example, switch between light and dark themes, and open the example's C++ source. See [all screenshots](docs/screenshots/README.md) for more components.

## Try the Gallery

The Qt Widgets edition of EUI 1.4.1 is available as source. [Build and run the Gallery](#build-from-source) to explore 152 component pages and 872 interactive examples.

Search for a component, try its examples, and select **Show source** or **Copy source**. The API section lists the component's public declarations. Use the controls at the top right to switch languages and themes.

## Build from source

The following commands use Windows x64, Developer PowerShell, CMake 3.20+, Ninja, and a C++17 compiler matching your desktop Qt Kit. The project has been tested with Qt 5.15.2 and 6.8.3 on Windows.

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

## Use in your application

1. Place this repository under `third_party/EUI-QtWidgets` in your project. Use the same Qt Kit and build configuration as your application.
2. Add the library with CMake and link `EUI::Widgets`. A subdirectory build skips the Gallery by default.
3. Apply the theme and create widgets in your `QApplication`. You do not need a QML engine or an EUI plugin.

Create this `CMakeLists.txt` next to `main.cpp`. If your Kit only has the required modules, pass the same two `OFF` options when configuring your project.

```cmake
cmake_minimum_required(VERSION 3.20)
project(MyApp LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
add_subdirectory(third_party/EUI-QtWidgets)
add_executable(MyApp main.cpp)
target_link_libraries(MyApp PRIVATE EUI::Widgets)
```

Save the following code as `main.cpp` to display a button that counts clicks.

```cpp
#include <EUI.h>
#include <QApplication>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    EUI::ETheme::instance()->apply();
    EUI::EButton button(QStringLiteral("Clicks: 0"));
    button.setStyleType(EUI::EStyle::Primary);
    QObject::connect(&button, &QPushButton::clicked, &button, [&button, clicks = 0]() mutable {
        button.setText(QStringLiteral("Clicks: %1").arg(++clicks));
    });
    button.show();
    return app.exec();
}
```

To share an SDK between applications, follow the [installation guide](docs/guide.en.md#3-application-integration) and replace `add_subdirectory(...)` with `find_package(EUIQtWidgets CONFIG REQUIRED)`. The [standalone consumer](example/integration/) uses this approach.

## More components

![Task board in the dark theme](docs/screenshots/gallery-taskboard-dark.png)

![Drag the divider to compare images](docs/screenshots/compare-en.png)

![Line and area charts](docs/screenshots/chart-en.png)

![Monthly scheduler](docs/screenshots/scheduler-en.png)

![Step-by-step wizard](docs/screenshots/wizard-en.png)

See [all screenshots](docs/screenshots/README.md) or open a C++ declaration from the [component index](docs/component-alignment.en.md). The [usage guide](docs/guide.en.md) and [example sources](example/) cover more controls.

The [migration notes](docs/migration.en.md) describe differences from Qt Quick. For Qt Quick applications, see [EUI for C++](https://github.com/lihechuan/EUI) or [EUI for Python](https://github.com/lihechuan/EUI-PySide6). The [website](https://easy-ui.cn/en/versions.html#qtwidgets) links to each edition.

## Feedback

- **Email: [xiaojiaqaq@gmail.com](mailto:xiaojiaqaq@gmail.com)**

See [CONTRIBUTING.md](CONTRIBUTING.md) for contribution guidelines.

## License

EUI-QtWidgets uses the [MIT License](LICENSE). Third-party software and assets retain their own licenses. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
