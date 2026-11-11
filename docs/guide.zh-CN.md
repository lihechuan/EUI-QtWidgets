# EUI-QtWidgets 使用指南

[English](guide.en.md) | 简体中文

## 1. 环境准备

使用 C++17、CMake 3.20+、Ninja 和桌面 Qt Kit。支持 Qt 5.15 和 Qt 6，使用与 Qt Kit 匹配的编译器和架构。

必需模块为 Widgets、Network 和 PrintSupport。默认还构建 WebEngineWidgets（Apache ECharts）、MultimediaWidgets（媒体播放器）。无需 Qt Quick、QML 引擎、Python 或原 EUI 插件。

## 2. 构建组件库

在编译器开发者终端中运行，替换 Qt Kit 路径：

```powershell
$qtKit = 'D:/Qt/your-desktop-kit'
$env:PATH = "$qtKit/bin;" + $env:PATH
cmake -S . -B build/local -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$qtKit"
cmake --build build/local --parallel
```

构建产物为静态库 `EUIWidgets` 和 Gallery `bin/Release/example.exe`。多套 Qt 同时构建时，通过 `-DCMAKE_RUNTIME_OUTPUT_DIRECTORY=...` 指定不同输出目录。

| 选项 | 默认值 | 作用 |
| --- | --- | --- |
| `EUI_BUILD_EXAMPLES` | ON | 构建 Gallery |
| `EUI_WITH_WEBENGINE` | ON | 构建 Apache ECharts，关闭后对应控件显示模块说明 |
| `EUI_WITH_MULTIMEDIA` | ON | 构建媒体播放器，关闭后对应控件显示模块说明 |

普通 Widgets 组件不依赖 WebEngine。仅使用表单、表格等组件时，可以关闭两项可选模块。

## 3. 接入自己的应用

工程内直接接入：

```cmake
cmake_minimum_required(VERSION 3.20)
project(MyApp LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(EUI_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(path/to/EUI-QtWidgets eui)
add_executable(MyApp main.cpp)
target_link_libraries(MyApp PRIVATE EUI::Widgets)
```

也可先安装组件库，然后使用 CMake 包：

```powershell
cmake --install build/local --prefix D:/SDK/EUI-QtWidgets
cmake -S example/integration -B build/consumer -G Ninja `
    "-DCMAKE_PREFIX_PATH=$qtKit;D:/SDK/EUI-QtWidgets"
cmake --build build/consumer
```

使用 `<EUI.h>` 引入全部组件，或使用 `<EButton.h>` 等独立头文件。所有类型位于 `EUI` 命名空间中，遵循 QWidget 的父子对象所有权及 Qt 信号连接方式。创建布局时，将控件交给布局管理，避免同时手动改变其位置。

## 4. 主题、表单与常用功能

应用启动后调用 `ETheme::instance()->apply()`，通过 `setDark(true)` 切换暗色主题，或通过 `setPrimary(QColor(...))` 设置主色。`EThemeSwitch` 可直接切换应用主题。

```cpp
auto *form = new EUI::EForm(parent);
auto *field = new EUI::EFormItem(form);
field->setField("name", QStringLiteral("姓名"), new EUI::EInput(field));
field->setRequired(true);
form->addField(field);
QObject::connect(saveButton, &QPushButton::clicked, form, &EUI::EForm::submit);
QObject::connect(form, &EUI::EForm::submitted, form,
    [](bool valid, const QVariantMap &model) { /* 根据校验结果保存数据 */ });
```

`ETable` 接收列键和 `QVariantList` 行数据，支持原生选择、排序和单元格编辑。任务看板使用 `{key,title,status}` 数据；排程使用 `{key,title,start,end}` 数据，并用 `QDateTime` 表示时间。它们会拒绝重复键、无效状态或时间范围。

`EUpload` 先调用 `addFiles()` 添加本地文件，再用 `setAction()` 设置 HTTP/HTTPS 地址，最后调用 `submit()`。可通过信号获取上传进度、成功或失败；演示不会向公共服务自动上传文件。

`EAnimation::effects()` 返回 83 个预设名称，`play(widget, "fadeIn", 450)` 播放动画，`stop(widget)` 停止。绘制变换不修改布局几何。QWidget 一次只支持一个图形效果，已附加阴影等效果时，动画返回空指针并保留现有效果。

### 文本与排版

默认文字沿用原版 Gallery 的字体选择：Windows 依次优先使用 Microsoft YaHei UI、Microsoft YaHei、Segoe UI，不可用时回退到系统界面字体。全局样式不会覆盖 `setFont()` 设置的字体、字号和字重。`EText::setSize()` 对应 Small 为 12px，Medium 和 Large 为 14px；`ETypography::setLevel()` 对应原版标题级别，并保留 `setHeading()` 调用方式。

```cpp
auto *text = new EUI::EText(QStringLiteral("让信息更易读"), parent);
auto font = text->font();
font.setPixelSize(26);
font.setWeight(QFont::DemiBold);
text->setFont(font);
text->setWordWrap(true);
text->setLineHeight(1.6);
text->setLineClamp(2);

auto *status = new EUI::EText(QStringLiteral("操作成功"), parent);
status->setType("success");
```

`setTruncated(true)` 开启单行末尾省略，`setLineClamp(n)` 限制可见行数并在末尾省略。`setLineClamp(0)` 取消行数限制并恢复不换行，随后可用 `setWordWrap(true)` 开启正常换行。语义颜色支持 primary、success、warning、danger、info，也可用 `setColor()` 指定颜色。富文本使用 `setTextFormat(Qt::RichText)`。

### 按钮内容与加载

`setAutoInsertSpace(true)` 仅为两个汉字的按钮文字插入空格，`text()` 保留原值，`displayText()` 返回显示值。`setLink(true)` 使用按钮的链接外观。`setIconContent()` 接收自定义 QWidget 图标内容并接管所有权，替换或清空时销毁旧内容；普通图标使用 `setIconSource()`。

```cpp
auto *button = new EUI::EButton(QStringLiteral("保存"), parent);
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

加载期间阻止鼠标和键盘激活；`setLoading(false)` 恢复图标内容。默认加载器使用原版的弧段伸缩与旋转曲线，`setStrokeWidth()` 调整线宽。`setProgress()` 控制底部进度条，负值隐藏。

### 配置继承与应用服务

`EConfigProvider` 的配置沿 QObject 父链查找，局部显式设置优先。`setLocale()` 接收语言名或 `{name, texts}` 映射；默认文案使用原版中英文目录。控件可随 Provider 动态更新及重新挂载，部分配置按实际操作时解析。

```cpp
auto *app = new EUI::EApp(parent);
app->setControlSize(EUI::ESize::Small);
app->setLocale(QStringLiteral("zh"));
app->setLinkDefaults({{"type", "primary"}, {"underline", "always"}});
app->setTableDefaults({{"showOverflowTooltip", true}, {"tooltipEffect", "light"}});
app->setMessageConfig({{"duration", 1500}, {"grouping", true}, {"max", 3}});
app->setDialogConfig({{"draggable", true}, {"alignCenter", true}});
app->message()->open(QStringLiteral("已保存"));
app->modal()->confirm(QStringLiteral("继续操作？"), QStringLiteral("确认"));
```

`useApp()` 返回当前 `EApp`。`message()`、`notification()`、`modal()` 和 `dialog()` 返回同一应用持有的服务，避免每次调用重新创建管理器。`setValueOnClear()`、`setEmptyValues()` 和 `setZIndex()` 提供公共默认策略；具体控件的显式设置覆盖继承值。

## 5. 使用 Gallery

运行 `example`，在左侧搜索中文、英文名称或类型名称。右上角切换语言和明暗主题。示例下方提供 C++ 用法和该组件的公开接口声明；继承的标准 QWidget 接口见 Qt 文档。

全部 152 页提供分组示例，共 864 组，包含原版静态与动态示例的 C++ 对应实现。预览下方的源码栏默认折叠，点击“展开源码”查看 C++，也可直接复制源码。验证范围见迁移状态。

```powershell
& ./bin/Release/example.exe --language zh --component ETable
& ./bin/Release/example.exe --language en --dark --component ETaskBoard
```

文档截图和渲染检查可通过 `--screenshot <file.png>` 或 `--render-all <directory>` 在隐藏窗口中执行。Windows 应使用 `QT_QPA_PLATFORM=windows` 以获得系统字体；`offscreen` 模式需要有效的字体目录。

Qt Creator 打开根目录 `CMakeLists.txt` 后，在运行配置中选择 `example`，参数可填 `--language zh`。项目为纯 C++ / Qt Widgets 工程。

### Gallery 更新

右上角“检查更新”使用 GitHub 发布元数据，显示状态和进度；可下载匹配的 Widgets 免安装包、验证 SHA-256、暂存并重启。重启未确认成功时回滚。资源名必须为 `EUI-QtWidgets-Gallery-VERSION-PLATFORM-ARCH-qtMAJOR-portable.zip`，Windows 包根目录为 `EUI-QtWidgets-Gallery`，入口为 `EUI-QtWidgets-Gallery.exe`，并包含匹配 Qt 主版本的运行库、`platforms/qwindows.dll` 和 `qt.conf`。源码构建输出受开发目录保护，不能直接原地安装更新。原 QML Gallery 包不会被选作 Widgets 更新。

当前未生成或发布发行附件，真实更新需要发布符合要求的包及校验和；本轮只在本地临时目录验证安装与回滚。

## 6. 常见问题

- 找不到 Qt 模块：补装对应模块，或关闭上表中的可选模块。
- 找不到 DLL 或平台插件：将匹配 Qt Kit 的 `bin` 加入 PATH；部署时使用该 Kit 的 `windeployqt` / `macdeployqt`。
- 混用 Qt 5 / Qt 6：使用各自的构建目录、运行目录和依赖环境。
- 单独运行 `example.exe` 失败：构建输出尚未部署 Qt 运行库，应在 Kit 环境中启动，或执行部署脚本。
- QML 属性不能直接使用：本版使用 C++ / QWidget API，完整差异见[迁移状态](migration.zh-CN.md)。
