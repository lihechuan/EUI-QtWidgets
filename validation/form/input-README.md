# EInput 对照与回调安全

`input_parity original-import-directory output-directory [filter]` 对比明暗主题、三个尺寸和 13 种状态，共 78 项：文字、占位、密码、禁用文字/占位、选区、长文本首尾、RTL、混合字形、焦点、预编辑和只读。每项检查整图以及文字、光标位置、选中文字与焦点。参考窗口透明、不接受系统焦点；Widgets 使用 WA_DontShowOnScreen。显示后稳定场景尺寸，再通过 QApplication 的逻辑活动窗口设置输入焦点，不激活用户桌面窗口。

早期回调守护版本：Qt 6 标准缩放 58/78 图像通过、125% 为 6/78；Qt 5 标准缩放 48/78、125% 为 0/78。两套 Qt 的上述各 78 项状态均匹配，见 `build/input-guarded-dprS-qtN/report.json`。Qt 6 另保留首轮 150/200% 失败报告，见 `build/input-baseline-dprS-qt6`；当时回调修复不改变绘制。后续文字绘制与输入映射修复的正式结果见文末，以上原始失败报告保留。

`input_safety output-directory case` 提供以下 19 个独立进程检查：

```text
normal editing-normal parser-error formatter-error parser-unknown formatter-unknown
parser-delete parser-delete-throw editing-delete formatter-delete formatter-delete-throw
parser-replace formatter-replace formatter-updated failure-delete
clear-notification clear-text clear-normal password-normal
```

Qt 5.15.2 / Qt 6.8.3 各 19/19 通过，汇总为 `build/input-safety-accepted-qtN/report.json`。原实现已复现 parser-delete-throw、editing-delete、clear-notification、clear-text 的访问异常；parser-replace / formatter-replace 的回调捕获对象在执行途中提前析构，检查返回失败。失败日志保存在 `build/input-safety-before-CASE-qt6.log`。

修复只在 EInput 的格式化、编辑完成和清空后续路径检查生命周期，并在调用解析/格式化函数时保留当前函数对象。解析回调对 formatter 的更新仍在本次格式化中生效，与原 QML 的调用顺序一致；销毁后不再发出格式化错误通知或继续操作控件。异常原样保留输入并发送一次 formatFailed，正常输入与密码切换保持原有行为。

editing-delete 直接调用 Qt 的 editingFinished 信号，清空检查直接进入控件的鼠标处理函数；它们验证业务回调之后的本组件路径，不证明原生 Qt 所有事件内部都支持同步删除。这批检查不覆盖完整输入法、系统焦点、任意字体/语言与全部插槽。后续真实鼠标输入及四档缩放结果见文末；EInput 保持 in-progress。


## 2026-11-10：文字布局与自然宽度

正式入口校正 Qt5 高DPI抓图为实际软件 renderer 的物理像素目标，并显式验证 Windows 字体环境。新增 EUI/W 自然宽度、起始/末尾光标三类，每档 96 项。自然宽度参考明确清空 placeholder，避免 Hello EUI 占位文本使宽度被错误扩大；早期未清空占位的报告保留作诊断，不作为紧宽度修复证据。

QLineEdit 原生绘制的整数基线与游标预留像素无法保持 Qt Quick 的小数布局，现用公开 QTextLayout 及既有 drawTextLine/drawGlyphRuns 绘制文字、选区与预编辑，保留 QLineEdit 编辑引擎。浮点滚动跟随原版，文字裁剪包含游标占用的右侧一列；图标使用真实文本行居中，避免宽度向上取整导致分数DPR偏移。未新增私有 Qt 生产依赖。

中间版本 `build/input-layout-production-dprS-qtN/report.json`：按 1/1.25/1.5/2 顺序，Qt5 为 96/80/82/94（每档共96项），Qt6为96/92/94/96；全部768项文字、选区、光标位置和焦点状态匹配。当时未通过的38项均为少量字形边缘，原始非零退出码继续保留。相同紧宽度入口旧源码两套合计仅166/768画面匹配，中间版本为730/768。

当时每套19项格式化/销毁回归全部通过，报告 `build/input-safety-layout-production-MODE-qtN/report.json`；后续扩展使用独立报告，没有覆盖这些历史结果。

## 2026-11-10：最终扩展矩阵与实际输入

正式入口扩展至每档168项，新增空值预编辑、清除/提交/赋新值、隐藏光标/格式化预编辑、焦点选区、混合/RTL选区与显式对齐。Qt 5.15.2 / Qt 6.8.3、DPR 1/1.25/1.5/2 共1344项整图RGBA、文字/选区/焦点状态及光标矩形全部精确相同，报告为 `build/input-glyph-final-production-checked-dprS-qtN/report.json`。虽然底层历史图像阈值仍为1，本轮驱动额外要求 `largestDelta=0`，并离线逐通道复核全部PNG，汇总见 `build/input-form-final-independent-audit.json`。

绘制、输入和输入法矩形查询共用实际 style 内容区、textMargins 与浮点滚动计算。鼠标事件映射到 QLineEdit 的编辑坐标，保留其编辑和选区引擎；112项真实QWindow点击、正反拖选、Shift和双击组合涵盖普通/长/混合/RTL文字与四种对齐，两套四档共896项全部匹配。报告为 `build/input-pointer-glyph-final-production-dprS-qtN/report.json`。旧原生坐标路径在相同修正夹具下每套56/112失败；早期非对称设置对齐的报告只作夹具诊断。

剩余字形边缘根因为同字体的分段 glyph run 被分别裁剪；共享绘制仅按 rawFont 和完整 flags 合并片段，保留原裁剪规则。私有 alpha bounding box 与公开 rawFont 度量一致的诊断证伪了早期猜测，原始诊断和源文件哈希链见 `build/input-glyph-bounds/README.md`。生产没有新增 Qt 私有依赖。光标矩形新增断言的旧版红基线有每套168项失败，保留原图像入口退出0与新增几何断言退出1的区别，见 `build/input-cursor-geometry-red-audit.json`。

最终每套19项输入安全、29项OTP、30项字段通知回归通过；表单每档44项合计352图/几何精确一致。完整既有43类控件外观两套各2408/2408、图标每档118/118通过。完整原生IME、触摸/笔、任意继承字体与插槽、系统焦点和其他后端仍待验收。

## 2026-11-10：公开坐标查询

`EInput::cursorPositionAt` 复用文字布局和浮点滚动，将预编辑区域映射回已提交文本的位置。原版 [Qt5 positionAt](https://raw.githubusercontent.com/qt/qtdeclarative/v5.15.2/src/quick/items/qquicktextinput.cpp) 和 [Qt6 positionAt](https://raw.githubusercontent.com/qt/qtdeclarative/v6.8.3/src/quick/items/qquicktextinput.cpp) 使用相同的预编辑映射规则；生产实现只用公开Qt接口。

设置 `EUI_INPUT_POSITION_QUERY=1` 后，`input_pointer` 改为只查询位置，不发送鼠标事件。九类文本/echo/预编辑状态、四种对齐和11个内外边界点，每档396项；两套四档共3168项全部匹配。相同入口旧原生查询每档134项失败、八档共1072项失败，退出码1和旧可执行文件保留。正式报告为 `build/input-position-production-dprS-qtN/report.json`，原始扩展红基线为 `build/input-position-extended-before-dprS-qtN/report.json`。调用者通过 `EInput` 类型使用新查询；Qt自身和静态类型为 `QLineEdit` 的调用仍由基类处理。

## 2026-11-10：原生清空通知中的同步销毁边界

新共享绘制版本的最终回归中，旧 `clear-text` 在 Qt6 出现访问异常，`build/input-safety-shared-radio-final-clear-text-qt6.log` 保留该次失败。独立、完全不链接EUI的 `QLineEdit::clear()` / `setText("")`，在 `textChanged` 中立即删除自身时，同一环境分别45/50、43/50次访问异常；EInput旧入口为24/50。Qt6异常栈位于 `QMetaObject::activate` 与 `QWidgetLineControl::finishChange`，见 `build/input-native-clear-matrix.json` 和 `build/input-native-clear-stacks`。Qt5本轮相同各50次未崩，不能由这组结果推导原生同步销毁普遍安全。

旧19项中 `clear-text` 的偶然退出0只代表当次运行结果，不能再作为稳定安全保证。现另外提供 `clear-text-deferred`，通过 `deleteLater()` 等清空、`cleared` 通知均执行后再销毁；两套各50/50独立进程通过，见 `build/input-clear-deferred-regression-matrix.json`。每套其余18项可控回调检查与这一正常延迟删除入口重新通过，汇总 `build/form-shared-normal-final-qtN-normal-safety-summary.json`。旧同步删除入口及原始失败保留；生产没有阻塞或重发Qt通知。
