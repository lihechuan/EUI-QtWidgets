# ETextArea 还原验证

## 范围

生产实现位于 `source/controls/form/EFormFields.cpp` 的 `ETextArea` 段，声明位于 `EFormControls.h` 的同名类。`EMention` 只检查继承后的单行/多行切换和编辑，没有扩展其候选列表功能。共享 `EControlStyle` 的字形及选择绘制由库本身提供；正式目标只链接主库，不额外编译任何生产 `.cpp`。

以只读原版 `D:/code/EUI/source/qt5/imports/eui/controls/basic/ETextArea.qml` 为参考，运行 Qt 5.15.2 和 Qt 6.8.3，DPR 为 1、1.25、1.5、2。固定 `C:/Windows/Fonts`、96 DPI、软件渲染、Basic、英文环境，并断言普通字形实际存在、两端物理尺寸及 DPR 一致。每张图均记录实际字体、像素字号、文档尺寸、焦点、悬停、选择、文本和字数。Qt 5 用实际 DPR 的软件场景渲染，Qt 6 用 `grabToImage()`。

## 公开接口对照

| 原 QML 接口 | Widgets 接口 | 验证 |
| --- | --- | --- |
| `text`、`readOnly`、`placeholderText` | `text` 属性、`setPlainText()`、继承的 `setReadOnly()` / `setPlaceholderText()` | 空值、键盘输入、换行、撤销/重做、只读、占位省略及焦点 |
| 文本光标、选择、`selectByMouse` | 继承的 `QTextCursor`、鼠标/键盘选择 | 跨行、换行、RTL、选择替换、Shift 导航和 Ctrl+A |
| `maximumLength`、`wordCount` | 同名属性、`setMaximumLength()`、`wordCount()` | 负值、0、UTF-16 代理对边界、输入触发截断；字数把完整代理对计为一个字符 |
| `rows`、`autosize`、`adaptiveHeight` | 同名属性，`setRows()`、`setAutosize(QVariant/bool/min,max)`、`setAdaptiveHeight()` | 布尔/对象/未设置、空值、异常文本、负值及小数、字符串小数、实际高度 |
| `lineHeight`、`minimumRows`、`maximumRows`、`automaticHeight` | 同名只读属性和 getter | 主字体、字体回退、自动换行和窄/零宽；2.2/2.5/2.8 的最小行数截断及 4.2/4.5/4.8 的最大行数保留小数 |
| `resize` | `resize` / `resizeMode` 属性、`setResizeMode()` | 四个合法模式的真实拖动；空串、未知值、大小写不同的值不改变尺寸 |
| `showWordLimit` | 同名属性、`setShowWordLimit()` | 计数与下边距、Unicode 和最大长度提示 |
| `size`、`styleType`、`textColor` | 同名属性、`setSize()` / `setStyleType()` / `setTextColor()` | 三种大小、语义色、深浅主题、带 alpha 与透明回退、禁用 |
| `validationState`、`validationMessage`、`hasValidationError` | 同名属性及 setter/getter | 成功/警告/错误边框、禁用、描述文本及关联 Tooltip |
| `validateEvent` | 同名属性、`setValidateEvent()` | 默认值及关闭后保留原版 Tooltip 条件 |
| `textChanged` 等编辑通知 | 继承 `QTextEdit::textChanged`、`cursorPositionChanged`、`selectionChanged` | 正常编辑、自动截断后的同步重入、延迟删除 |

原版的 `enforceLength()` / `updateAdaptiveHeight()` 是内部维护函数；移植端由相关 setter、编辑通知和文档尺寸通知自动执行。原 `resize` 名称通过 Qt 属性保留，C++ 使用 `setResizeMode()`，避免与 `QWidget::resize()` 冲突。

## 样式与输入覆盖

`main.cpp` 每轴 55 个变体 × 3 种大小 × 2 个主题，共 330 对图；八轴共 2640 对。包含空文本、单/多行、换行、窄/零宽、零高、Unicode、RTL、混合回退、选择、只读/禁用、焦点、悬停、各语义色、透明色、字数限制、行数/自动高度、三种拖动手柄、主题/字体切换、IME preedit/隐藏光标/自定义格式/提交，以及视口溢出。RGBA 四通道逐像素比较，阈值为 1；没有屏蔽差异区域。

`behavior.cpp` 每轴 50 项状态/API 检查，共 400 项。原版最小行数的整数绑定采用截断；`maximumRows` 保留小数。`timeline.cpp` 使用真实 400ms cursorFlashTime，在 0/100/250/450/650ms 采样，并确认两端至少两次真实变化。通过绝对 `QElapsedTimer` 调度扣除截图、扫描和保存耗时，报告保留实际捕获起止时间。

`run-safety.ps1` 默认运行普通截断、`deleteLater`、回调修改最大长度和回调重新写文本，每 Qt 4 项。`safety.cpp` 另外保留同步 `delete` 的原始失败用例：在 `textChanged` 中直接删除 `QTextEdit`，Qt 5/6 的纯原生 `setPlainText()` 和 `QTextCursor::removeSelectedText()` 同样出现访问异常。该路径不宣称安全，不改写 Qt 信号引擎；调用方使用 `deleteLater()`。

## 当前证据

- 冻结旧库用同一 330 变体、字体与八轴重测：`build/text-area-verified-baseline-matrix.json`，504/2640 图通过，656 项状态失败。
- 正式主库：`build/text-area-formal-matrix.json`，2636/2640 图通过；这 2636 对图的 RGBA 最大差值全部为 0，2640 项状态全部通过。失败项只包含下文列明的 4 项原 Qt 6 黑缝；候选阶段同样结果保留在 `build/text-area-candidate4-matrix.json`。
- 正式主库状态/API：`build/text-area-formal-behavior-matrix.json`，400/400。
- 真实光标：`build/text-area-timeline-absolute-matrix.json`，48/48，全部 `maxRgbaDelta=0`；Qt 6 DPR2 另两次复跑各 6/6。旧 `formal-timeline` 的 47/48 报告保留，原夹具按相邻标称时间等待，累计扫描/存图时间，最后一帧曾跨过 blink 相位。
- 正式主库安全：`build/text-area-safety-formal-matrix.json`，8/8。
- 正式主库 Windows 隔离桌面首次 focus-error：`build/text-area-native-focus-font-verified-matrix.json`，8/8；0/150ms 隐藏，350/550ms 显示，anchor 持续有焦点，popup 不成为 activeWindow。每个 `.launcher.json` 记录 `foregroundUnchanged=true`、`desktopSwitched=false`。
- `build/text-area-formal-provenance.json` 保存参考源码、类实现/声明段、夹具、主库和正式可执行文件的 SHA256。图像、日志和原始失败报告均保留在各报告目录。

## 两项明确边界

1. **原 Qt 6 软件 Rectangle 的不透明填充缝。** DPR1.25、medium、wrap/selection-wrap 的两主题共 4 对图，在背景底边内侧出现 117 像素横线。原版 light 为不透明黑色，Widgets 为连续背景；其余文字、边框和状态一致。纯 `QtQuick.Rectangle`（无 EUI/TextArea/Widgets）在相同 95×166 尺寸可复现，两种抓图均得到 RGBA `[0,0,0,255]`。保持几何不变，仅将 fill alpha 从 255 改为 254，或 radius 从 0 改为 1，黑缝消失。证据为 `build/text-area-rectangle-opaque-isolated-qt6-dpr1.25.json` 和两种 PNG。原始矩阵仍以非零退出码记录这 4 项，没有补黑像素、忽略区域或把它们改判 PASS。

   [Qt 6.8.3 Rectangle 软件节点](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/scenegraph/adaptations/software/qsgsoftwareinternalrectanglenode.cpp) 将 radius0 且填充/边框不透明的节点视为 opaque；[软件渲染列表优化](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/scenegraph/adaptations/software/qsgabstractsoftwarerenderer.cpp) 剔除被 opaque 节点遮挡的下层区域。结合 alpha 对照实验，填充舍入缝与不透明遮挡剔除相互作用是受到证据支持的解释。

2. **Tooltip 共享控件另行验收。** `tooltip.cpp` 保留实际 300ms 延时、可见状态及原始 popup 图像。offscreen 首次显示会把 QGui focusWindow 转到 popup，继而让 owner/area 收到 WindowDeactivate、FocusOut(reason=3)，然后按控件条件隐藏；Qt 6 同进程参考窗也会因此失焦。这些原始失败不计入 Windows 功能通过数。真实 Windows 隔离桌面无论是否设置 `WA_ShowWithoutActivating` 均保持焦点与正常显示，因此没有把该属性的试验当作已证实修复，也未加入 `WindowDoesNotAcceptFocus`。共享 Widgets Tooltip 的外框目前比原版宽/高各 12px，raw 图与尺寸留在 `tooltip-*` 报告，不能据本页 TextArea 主体结果宣称其 popup 像素已对齐。

## 复跑

先完成与头文件一致的 EUIWidgets 主库构建。配置示例（Qt6，Qt5 换 SDK 及主库路径）：

```powershell
cmake -S validation/text-area -B build/text-area-qt6 -G Ninja `
  -DCMAKE_BUILD_TYPE=Release `
  -DCMAKE_PREFIX_PATH=D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64 `
  -DEUI_WIDGETS_LIBRARY=D:/code/EUI-QtWidgets/build/qt6/source/EUIWidgets.lib
cmake --build build/text-area-qt6 --target text_area_parity text_area_behavior text_area_timeline text_area_safety text_area_native_focus

./validation/text-area/run.ps1 -Phase formal -Target text_area_parity
./validation/text-area/run.ps1 -Phase formal-behavior -Target text_area_behavior
./validation/text-area/run.ps1 -Phase timeline-absolute -Target text_area_timeline
./validation/text-area/run-safety.ps1 -Phase formal
./validation/text-area/run-native.ps1 -Phase formal
```

以本机 `CMakeCache.txt` 的 `EUI_WIDGETS_LIBRARY` 为准；不得用类字段修改前的主库实例化新头文件对象。默认正式目标只链接主库；`*_candidate`、`*_probe` 为独立诊断，不纳入正式主库证据。旧库及旧声明快照存在时可构建 `text_area_baseline`；缺失快照时不会生成该目标。

所有普通图像/编辑测试在 offscreen 后台运行。原生焦点测试由 `run-native.py` 创建独立 Windows desktop，既不切换桌面也不显示到用户桌面；只允许带 `EUI_ISOLATED_DESKTOP=1` 的该测试进程运行。无需剪贴板内容或网络资源。
