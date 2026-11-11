# Appearance comparison / 外观对照

This optional developer tool renders the original EUI QML control and the independent Widgets control with identical properties, captures both, and checks every pixel and the natural width and height. Differences produce a nonzero exit code. Production components and the Gallery do not use this target or the original QML plugin.

此可选开发工具以相同属性分别渲染原 EUI QML 控件与独立 Widgets 控件，捕获图像，逐像素比较并检查自然宽度和高度。出现差异时返回非零退出码。正式组件和 Gallery 不依赖此目标或原 QML 插件。

The current matrix contains 2,408 cases for 43 component types: EButton, ESwitch, EThemeSwitch, ECheckBox, ERadio, EInput, ETag, ECheckBoxButton, ERadioButton, EAvatar, ECard, EProgress, EIcon, ESlider, EText, ELink, ETextButton, ECopyableText, ESelect, EInputOtp, EInputTag, ETextArea, EChip, EBadge, EEmpty, EResult, ESkeleton, EStatistic, ECountdown, ERate, EKnob, EDivider, ESkeletonItem, ERectangle, EAdvancedRectangle, ECircleProgress, ETypography, EBreadcrumb, ESegmented, ESteps, EBacktop, ECollapse, ETimeline. It covers light/dark themes, normal/hover/pressed/disabled states, and the sizes and variants specified in `main.cpp`. Both documented Qt kits pass all 2,408 cases. All 160 EText cases and 56 ETypography cases pass on both documented Qt kits; these include custom fonts and weights, Chinese, wrapping, elision, line limits, line height, and rich text. This matrix does not certify every property, interaction, animation frame, or the remaining Gallery components.

当前矩阵包含上述 43 类组件的 2,408 个场景，覆盖明暗主题、正常/悬停/按下/禁用状态，以及 `main.cpp` 中列出的尺寸和变体。两套 Qt 环境均为 2,408 / 2,408 个场景通过。EText 的 160 个场景和 ETypography 的 56 个场景在下述两套 Qt 环境均通过，覆盖自定义字体与字重、中文、换行、省略、行数限制、行高和富文本。这不表示已验证全部属性、交互、动画帧或其余 Gallery 组件。

A separate Gallery header comparison captures the complete 40-pixel app bar in its normal state. All 16 captures match pixel for pixel across the two documented Qt kits, Chinese / English, light / dark themes, and 820 / 1280 pixel widths. These captures are separate from the 2,408 component cases and do not verify every app bar interaction or updater behavior.

另行对照 Gallery 完整的 40 像素顶部栏常态：两套 Qt、中英文、明暗主题及 820 / 1280 像素宽度共 16 组截图逐像素一致。此项独立于上述 2,408 个组件场景，不代表已验证顶部栏的全部交互或更新器行为。

For image-backed `EIcon`, compare its resolved natural width: its text-based `implicitWidth` can be zero while the image still occupies space. Both images are captured at the same logical size; failing dimensions or pixels are not normalized away.

对于使用图像资源的 `EIcon`，比较实际解析的自然宽度：其文字 `implicitWidth` 可能为零，但图像仍占有宽度。两张图像使用相同逻辑尺寸捕获，不通过缩放消除尺寸或像素差异。


## Run / 运行

Use the same desktop Qt version and architecture for the reference plugin, installed Widgets library, and comparison tool. Local runs use Qt 5.15.2 and Qt 6.8.3 on Windows x64, software rendering, device pixel ratio 1, and the original font selection order for ordinary text. Qt 5 uses Microsoft YaHei UI; the Qt 6 offscreen font database falls back to Segoe UI. Font and rendering backend differences can change pixels. Each kit uses its matching reference plugin; a Qt 5 plugin cannot be loaded into a Qt 6 process. Qt 6 reference rendering explicitly selects the Basic Controls style.

参考插件、已安装 Widgets 库和对照工具必须使用相同桌面 Qt 版本与架构。本地对照环境为 Windows x64、Qt 5.15.2 / Qt 6.8.3、软件渲染、设备像素比 1，普通文字沿用原版字体选择顺序。Qt 5 使用 Microsoft YaHei UI；Qt 6 的 offscreen 字体库回退到 Segoe UI。字体和渲染后端差异会影响像素。每套 Qt 使用对应的参考插件，Qt 6 进程不能加载 Qt 5 插件；Qt 6 参考渲染明确使用 Basic Controls 样式。

From the repository root, in a compiler developer shell, replace the paths with matching local installations:

在仓库根目录的编译器开发者终端中执行，并替换为本机匹配的路径：

```powershell
$qtKit = 'D:/Qt/5.15.2/msvc2019_64'
$originalPlugin = 'D:/original-EUI/bin/euiplugin.dll'
$env:PATH = "$qtKit/bin;" + $env:PATH
$env:QT_PLUGIN_PATH = "$qtKit/plugins"
$env:QT_QPA_PLATFORM = 'offscreen'
$env:QT_SCALE_FACTOR = '1'
$env:QT_FORCE_STDERR_LOGGING = '1'
cmake --install build/local --prefix build/appearance-install
$widgetsInstall = (Resolve-Path build/appearance-install).Path
cmake -S validation/appearance -B build/appearance -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$widgetsInstall;$qtKit"
cmake --build build/appearance --parallel
& ./build/appearance/eui_appearance_parity.exe $originalPlugin build/appearance-report
```

The plugin's EUI import module must be available beside its directory or in `QML2_IMPORT_PATH`. Windows font loading is configured before QApplication starts. Output includes paired `*-original.png` / `*-widgets.png` images and `report.json`. An optional last argument, for example `EIcon`, runs only that component.

插件对应的 EUI 导入模块必须位于插件目录附近或 `QML2_IMPORT_PATH` 中。Windows 字体目录在 QApplication 创建前配置。输出包含成对的 `*-original.png` / `*-widgets.png` 与 `report.json`。最后可加组件名，例如 `EIcon`，只运行该组件。


## Inventory / 全部条目盘点

The inventory target captures the default state of every public Gallery entry in both themes. Default matches require separate review; nonvisual types and types that require a model or owner need explicit fixtures. Every inventory entry keeps `verifiedEquivalent: false`. The source audit lists directly declared original properties, signals, and functions; inherited APIs still require inspection.

盘点目标捕获全部公开 Gallery 条目的明暗主题默认状态。默认画面一致仍需单独复核；非可视类型以及需要模型或宿主的类型需补充专用场景。盘点条目均保留 `verifiedEquivalent: false`。源码审计列出原类型直接声明的属性、信号和函数，继承接口仍需继续核对。

```powershell
& ./build/appearance/eui_appearance_inventory.exe $originalPlugin build/component-inventory
python validation/component_audit.py D:/original-EUI --report build/appearance-qt5/report.json --qt6-report build/appearance-qt6/report.json
```

See the generated [English inventory](../../docs/component-alignment.en.md), [中文清单](../../docs/component-alignment.zh-CN.md), and [JSON data](../component-coverage.json). Reports and paired images remain under the selected output directory.

生成的中英文清单和 JSON 均覆盖 152 个公开条目；报告和成对图像保存在所选输出目录。


## ERectangle / EAdvancedRectangle

`eui_rectangle_parity imports output [variant]` 在相同宿主中对照原版与 Widgets 的两类矩形，比较完整物理截图及自然尺寸。Qt 5 使用 QQuickRenderControl，Qt 6 使用 grabToImage，逐通道容差 1，失败返回非零退出码。默认只保存失败图；`EUI_SAVE_IMAGES=1` 可保存全部成对截图。

每档 194 项覆盖明暗主题、填色/透明度、半径与半径列表（空、短、三项、四项、超长、负值、重叠、动态修改/清空）、普通/小数/超宽/透明边框、全部 Qt::PenStyle、自定义虚线、基础矩形渐变与渐变边框、尺寸/位置/主题变化，以及正负方向、隐藏/删除/移动/缩放、嵌套/层叠/普通父项裁剪、零尺寸、透明/半透明子项。两套 Qt 在 100% / 125% / 150% / 200% 各 194/194。

修复 EAdvancedRectangle 的主题快照、透明边框内缩、空半径列表残留与物理纹理采样；修复基础渐变边框。ERectangle 保留普通 QWidget 父项裁剪，通过私有绘制效果还原未裁剪的矩形子树溢出，并保护效果替换、销毁与重入，保留调用方已有图形效果。

`eui_rectangle_input imports output` 通过真实 QWindow 输入对照原版 MouseArea，23 场景分别使用两类根矩形，共 46 项。覆盖内部/正负越界/嵌套命中、层叠遮挡、禁用/隐藏、普通父项裁剪、移动、按下后移入/移出、点击/按下/滚轮/悬停回调销毁、滚轮及悬停离开。两套四档每档 46/46。`eui_rectangle_safety output mode` 对 ERectangle 验证 11 个独立模式：delete、effect-delete、remove-child、move-inside、hide-child、release-delete、release-reenter、foreign-effect、foreign-remove、reparent、animation，两套全部通过。

ERectangle 的实际动画另以普通、越界、嵌套越界三类内容覆盖 83 效果、两主题、六个时刻、四档 DPR，每套共 11,952 帧全部匹配，详见 [效果验证](../effects/README.md)。这些动画场景使用基础 ERectangle，不代表已经验证 EAdvancedRectangle 的全部变换。两套完整既有外观矩阵各 2408/2408，通过标准为零不同像素及原版自然尺寸四舍五入后相等。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/rectangle-images-final-dprS-qtN/report.json`：194 项。
- `build/rectangle-input-final-dprS-qtN/report.json`：46 项。
- `build/rectangle-safety-final-MODE-qtN/report.json`：11 个独立模式。
- `build/appearance-rectangle-final-qtN/report.json`：完整 2408 项。
- `build/rectangle-radius-list-before-qt6/report.json`：空/清空半径列表的四项原始失败。
- `build/rectangle-visual-final-qt5`：125% 不对称圆角的成对截图，已人工检查。

主库和 Gallery 两套构建通过。EAdvancedRectangle 的动画/变换、更多外部效果与重挂载、原生触摸/笔输入、复杂继承属性及其他后端仍待验收。
