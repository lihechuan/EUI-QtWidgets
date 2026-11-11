# EUI-QtWidgets usage guide

English | [简体中文](guide.zh-CN.md)

## 1. Prerequisites

Use C++17, CMake 3.20+, Ninja, and a desktop Qt Kit. Qt 5.15 and Qt 6 are supported. Match the compiler and architecture to the Kit.

Widgets, Network, and PrintSupport are required. Default builds also use WebEngineWidgets (Apache ECharts), MultimediaWidgets (media player). Qt Quick, a QML engine, Python, and the original EUI plugin are not required.

## 2. Build the library

Run in a compiler developer shell, replacing the Qt Kit path:

```powershell
$qtKit = 'D:/Qt/your-desktop-kit'
$env:PATH = "$qtKit/bin;" + $env:PATH
cmake -S . -B build/local -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$qtKit"
cmake --build build/local --parallel
```

Outputs include the `EUIWidgets` static library, the Gallery at `bin/Release/example.exe`. Set `-DCMAKE_RUNTIME_OUTPUT_DIRECTORY=...` to separate executable directories when building multiple Qt versions.

| Option | Default | Purpose |
| --- | --- | --- |
| `EUI_BUILD_EXAMPLES` | ON | Build the Gallery |
| `EUI_WITH_WEBENGINE` | ON | Build Apache ECharts; disabled builds show a module notice in that widget |
| `EUI_WITH_MULTIMEDIA` | ON | Build the media player; disabled builds show a module notice in that widget |

Ordinary Widgets controls do not require WebEngine. Disable the two optional modules when only forms, tables, and similar controls are needed.

## 3. Application integration

Integrate the source directly:

```cmake
cmake_minimum_required(VERSION 3.20)
project(MyApp LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(EUI_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(path/to/EUI-QtWidgets eui)
add_executable(MyApp main.cpp)
target_link_libraries(MyApp PRIVATE EUI::Widgets)
```

Alternatively, install the library and consume its CMake package:

```powershell
cmake --install build/local --prefix D:/SDK/EUI-QtWidgets
cmake -S example/integration -B build/consumer -G Ninja `
    "-DCMAKE_PREFIX_PATH=$qtKit;D:/SDK/EUI-QtWidgets"
cmake --build build/consumer
```

Include `<EUI.h>` for all components, or individual headers such as `<EButton.h>`. Types use the `EUI` namespace and QWidget ownership and Qt signals. Let layouts manage widget geometry rather than changing positions manually.

## 4. Themes, forms, and common features

Call `ETheme::instance()->apply()` after application creation. Use `setDark(true)` for dark mode or `setPrimary(QColor(...))` for the primary color. `EThemeSwitch` toggles the application theme.

```cpp
auto *form = new EUI::EForm(parent);
auto *field = new EUI::EFormItem(form);
field->setField("name", "Name", new EUI::EInput(field));
field->setRequired(true);
form->addField(field);
QObject::connect(saveButton, &QPushButton::clicked, form, &EUI::EForm::submit);
QObject::connect(form, &EUI::EForm::submitted, form,
    [](bool valid, const QVariantMap &model) { /* Save after validation */ });
```

`ETable` accepts column keys and `QVariantList` rows, with native selection, sorting, and cell editing. Task boards use `{key,title,status}` records. Scheduling uses `{key,title,start,end}` records with `QDateTime` values. Duplicate keys, invalid statuses, and invalid time ranges are rejected.

For `EUpload`, call `addFiles()`, set an HTTP/HTTPS destination with `setAction()`, and call `submit()`. Signals report progress, success, and failure. The example does not upload automatically to a public service.

`EAnimation::effects()` returns 83 preset names. Use `play(widget, "fadeIn", 450)` and `stop(widget)`. Drawing transforms leave layout geometry intact. QWidget allows one graphics effect at a time; animation returns a null pointer and preserves an existing effect such as a shadow.

### Text and typography

Default text follows the original Gallery's font selection: on Windows it prefers Microsoft YaHei UI, then Microsoft YaHei, then Segoe UI, and otherwise uses the system interface font. The global stylesheet preserves the family, pixel size, and weight supplied through `setFont()`. `EText::setSize()` uses 12px for Small and 14px for Medium and Large. `ETypography::setLevel()` matches the original heading levels; `setHeading()` remains available.

```cpp
auto *text = new EUI::EText(QStringLiteral("Make information easy to read"), parent);
auto font = text->font();
font.setPixelSize(26);
font.setWeight(QFont::DemiBold);
text->setFont(font);
text->setWordWrap(true);
text->setLineHeight(1.6);
text->setLineClamp(2);

auto *status = new EUI::EText(QStringLiteral("Operation succeeded"), parent);
status->setType("success");
```

`setTruncated(true)` enables single-line end elision. `setLineClamp(n)` limits visible lines and elides the final line. `setLineClamp(0)` removes the limit and disables wrapping; call `setWordWrap(true)` afterwards for ordinary wrapping. Semantic colors include primary, success, warning, danger, and info; use `setColor()` for a custom color. Enable rich text with `setTextFormat(Qt::RichText)`.

### Button content and loading

`setAutoInsertSpace(true)` inserts a space only when the label contains exactly two Chinese characters. `text()` retains the input; `displayText()` returns the displayed label. `setLink(true)` enables the button's link appearance. `setIconContent()` takes ownership of a custom QWidget icon and deletes the previous content when replaced or cleared; use `setIconSource()` for an ordinary icon.

```cpp
auto *button = new EUI::EButton(QStringLiteral("Save"), parent);
button->setAutoInsertSpace(true);
button->setLeftIcon(true);
auto *icon = new EUI::EIcon(button);
icon->setIconSize(16);
icon->setIconSource(int(EUI::EIcons::IconType::CHECK));
button->setIconContent(icon);
button->setLoadingIconSource(int(EUI::EIcons::IconType::ARROW_ROTATE_RIGHT));
button->setDuration(2600);
button->setLoading(true);
```

Loading blocks pointer and keyboard activation; `setLoading(false)` restores custom icon content. The default spinner follows the original arc-growth and rotation curves; `setStrokeWidth()` adjusts its stroke. `setProgress()` controls the bottom progress bar, hidden for negative values.

### Inherited configuration and application services

`EConfigProvider` resolves configuration along QObject parents, with explicit local settings taking priority. `setLocale()` accepts a language name or `{name, texts}` map. Default labels use the reference Chinese/English catalogs. Controls support dynamic provider changes and reparenting; some policies are resolved when an operation runs.

```cpp
auto *app = new EUI::EApp(parent);
app->setControlSize(EUI::ESize::Small);
app->setLocale(QStringLiteral("en"));
app->setLinkDefaults({{"type", "primary"}, {"underline", "always"}});
app->setTableDefaults({{"showOverflowTooltip", true}, {"tooltipEffect", "light"}});
app->setMessageConfig({{"duration", 1500}, {"grouping", true}, {"max", 3}});
app->setDialogConfig({{"draggable", true}, {"alignCenter", true}});
app->message()->open(QStringLiteral("Saved"));
app->modal()->confirm(QStringLiteral("Continue?"), QStringLiteral("Confirm"));
```

`useApp()` returns the current `EApp`. `message()`, `notification()`, `modal()`, and `dialog()` return services owned by that application. `setValueOnClear()`, `setEmptyValues()`, and `setZIndex()` provide shared defaults; explicit control settings override inherited values.

## 5. Use the Gallery

Run `example` and search by Chinese, English, or type name. The top right controls switch language and theme. Examples include C++ usage and the component's public declarations; inherited QWidget APIs are documented by Qt.

All 152 pages provide grouped examples, with 864 cases covering C++ counterparts of the reference static and dynamic examples. Source panels start collapsed: choose Show source to inspect C++, or copy it directly. See the migration status for verification coverage.

```powershell
& ./bin/Release/example.exe --language zh --component ETable
& ./bin/Release/example.exe --language en --dark --component ETaskBoard
```

Use `--screenshot <file.png>` or `--render-all <directory>` for hidden-window rendering. On Windows, `QT_QPA_PLATFORM=windows` uses system fonts; `offscreen` requires a valid font directory.

Open the root `CMakeLists.txt` in Qt Creator, choose `example` as the run target, and optionally set `--language en` as the arguments. The project uses C++ and Qt Widgets.

### Gallery updates

Check for updates uses GitHub release metadata and displays status/progress. It downloads matching Widgets portable packages, verifies SHA-256, stages files, and restarts; missing startup acknowledgement triggers rollback. Assets must use `EUI-QtWidgets-Gallery-VERSION-PLATFORM-ARCH-qtMAJOR-portable.zip`. Windows packages require the root directory `EUI-QtWidgets-Gallery`, executable `EUI-QtWidgets-Gallery.exe`, matching Qt runtime libraries, `platforms/qwindows.dll`, and `qt.conf`. Development output directories are protected from in-place update. Original QML Gallery packages are excluded.

No release assets have been built or published in this task. Real updates require matching packages and checksums; installation and rollback were exercised only in local temporary directories.

## 6. Troubleshooting

- Missing Qt module: install it or disable the corresponding optional module above.
- Missing DLL or platform plugin: prepend the matching Kit's `bin` to PATH; use its `windeployqt` / `macdeployqt` when deploying.
- Mixed Qt 5 / Qt 6: use separate build directories, executable directories, and runtime environments.
- Running `example.exe` alone fails: build output has not been deployed with Qt runtime libraries; use a Kit environment or the deployment script.
- QML properties cannot be used directly: this edition exposes C++ / QWidget APIs. See the [migration status](migration.en.md).
