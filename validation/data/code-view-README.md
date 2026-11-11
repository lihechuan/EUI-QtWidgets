# CodeView 成对回归

以 `D:/code/EUI` 的 `ECodeView.qml` 与 `ECodeTools.cpp` 为基准，使用相同 Qt SDK、字体、尺寸、主题和输入，比较完整渲染图（每通道允许 1 色值的取整差）、原始代码、行数、实际内容高度、选区、滚动位置、复制返回值和通知次数，以及复制按钮的可访问名称。

```powershell
cmake --build build/data-qt6 --target code_view_parity
build/data-qt6/code_view_parity.exe D:/code/EUI/build/doc-refresh/qt6/bin build/code-view-accepted-qt6
build/data-qt6/code_view_parity.exe D:/code/EUI/build/doc-refresh/qt6/bin build/code-view-guards-final-qt6 guards
```

构建配置见本目录 `CMakeLists.txt`，`EUI_WIDGETS_LIBRARY` 指向同一 SDK 构建的 `EUIWidgets.lib`。Qt 5 使用对应的构建及 imports 路径，并设置 `QV4_FORCE_INTERPRETER=1`。测试使用 `QT_QPA_PLATFORM=offscreen`、`QT_QPA_FONTDIR=C:/Windows/Fonts` 和 `QT_FORCE_STDERR_LOGGING=1`，不显示前台窗口。

2026-11-09，最终主库在 Qt 5.15.2 / Qt 6.8.3 各通过 110/110 项成对检查、5/5 项生命周期检查，两个 Gallery 例程均构建成功。报告为 `build/code-view-accepted-qt5|qt6/report.json`、`build/code-view-guards-final-qt5|qt6/report.json`。

110 项为明暗主题各 55 组输入，覆盖：

- 空、默认、禁用、行号/复制按钮开关、窄/短/奇数/零宽、缩放及主题切换。
- QML/JavaScript 的关键字、成员、属性、类型、数字、中文、转义字符串、跨行反引号字符串和注释；关闭高亮、大小写语言、未知语言、C++ 的普通文本，以及部分语法颜色覆盖。
- CRLF、CR、Tab、行尾空格、空行、长行、多行；整数/分数/小行高、像素字体、字体族与完整 point-size 字体赋值。
- 不透明、透明和半透明背景；代码替换与同值赋值、复制函数和按钮点击、中英文可访问名称。
- 垂直/水平/Shift/像素滚轮、行号区滚轮、任意位置及滚动到底部、重置。
- 程序选区、实际拖动、双击选词、全选、焦点离开、不同字号选区；保留原版富文本选区的 NBSP 与 LineSeparator。

生命周期检查覆盖 copied、剪贴板 dataChanged、textChanged、滚动回调同步销毁，以及 textChanged 中重入替换原始代码。`setCode` 在原生文本更新结束后通知调用方；旧版本的通知栈销毁崩溃和重入问题已被回归锁定。复制按钮始终复制保留 CRLF/Tab 的原始代码。

首轮 64 项全部失败，记录在 `build/code-view-before-qt6`。原生按行滚动范围、复制按钮位置、着色规则、空文本高度、Tab、选区及背景混色均曾有实际差异。透明背景扩展首轮 4/4 失败，修复保留 alpha 并移除重复底色绘制后 4/4 通过。Point-size 字体通过完整 QFont 赋值对照；单独设置 QML pointSize 与原有 pixelSize 会产生 Qt 警告，不作为相同输入。

Widgets 保留 `QPlainTextEdit` 接口和文本游标，使用 `QTextDocument` 复用富文本布局、命中与绘制，并将滚动范围映射为像素。`contentHeight()` 返回 `qreal`，避免丢失分数行高。Point-size 到 QML pixelSize 的截断遵循 [Qt 5 源码](https://github.com/qt/qtdeclarative/blob/v5.15.2/src/quick/util/qquickvaluetypes.cpp#L677) 和 [Qt 6 源码](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/util/qquickvaluetypes.cpp#L1085)。

本轮未完整验收 DPR、其他平台/渲染后端、配置提供器的所有组合、拖动越界自动滚动、原生菜单及全部键盘选择组合。共享覆盖式滚动条的悬停/拖动动画也仍需后续验收。
