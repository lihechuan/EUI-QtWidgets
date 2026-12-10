# EUI-QtWidgets

English | [简体中文](docs/README.zh-CN.md) | [Changelog](CHANGELOG.md)

EUI-QtWidgets is a C++17 component library for Qt Widgets desktop applications. It provides forms, tables, navigation, charts, image comparison, scheduling, task boards, rich text editing, and light and dark themes. The Gallery contains interactive examples, copyable C++ source, and C++ API declarations.

All 152 entries from the EUI Gallery have grouped Widgets examples: 864 runnable cases with copyable C++ source and API declarations. Windows Qt 5.15 / Qt 6.8 builds and the documented checks pass. Full equivalence across every platform, property combination, and animation frame remains unverified; see the [migration status](docs/migration.en.md) and [152-component inventory](docs/component-alignment.en.md).

## Preview

![Qt Widgets Gallery](docs/screenshots/gallery-en.png)

## Build and run

Install a desktop Qt Kit with Widgets, Network, PrintSupport, WebEngineWidgets, and MultimediaWidgets, plus a matching C++ compiler, CMake 3.20+, and Ninja. In a compiler developer shell:

```powershell
$qtKit = 'D:/Qt/your-desktop-kit'
$env:PATH = "$qtKit/bin;" + $env:PATH
cmake -S . -B build/local -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$qtKit"
cmake --build build/local --parallel
& ./bin/Release/example.exe --language en
```

Open the root `CMakeLists.txt` in Qt Creator and select the matching desktop Kit. Build and run the `example` target. No QML engine or original EUI plugin is required.

The project builds the component library and Gallery, with `example` as its application run target.

## Use the components

Add the repository as a subdirectory and link `EUI::Widgets`, or install the library and use `find_package(EUIQtWidgets CONFIG REQUIRED)`. Individual public headers such as `<EButton.h>` and the umbrella `<EUI.h>` are available.

```cpp
#include <EUI.h>
#include <QApplication>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    EUI::ETheme::instance()->apply();
    EUI::EButton button("Save");
    button.setStyleType(EUI::EStyle::Primary);
    button.show();
    return app.exec();
}
```

See the [usage guide](docs/guide.en.md) for complete CMake integration, themes, forms, optional modules, and testing. A separate consumer project is included in `example/integration/`.

## License

EUI-QtWidgets uses the [MIT license](LICENSE). Third-party software retains its own licenses; see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
