# EForm / EFormItem 成对核对

正式程序链接主库，原版从实际安装目录加载。Qt5 使用原软件场景图 renderer 的物理像素目标，Qt6 使用窗口抓图；固定 Windows 字体目录、96DPI、Basic style 和离屏后台。

`form_rule_parity imports output` 覆盖 174 项内置规则/类型/enum、11 项异步回调、8 项模型路径与更新操作，共 193 项。两套 Qt 的正式结果均为 189 项匹配和 4 项原始差异，程序保留退出码 1。四项为 `enum-array`、`enum-object`、`model-model-update`、`model-clear`；用户已选择保留 Widgets 的集合内容比较及模型同步字段行为，四项另有 `extensionMatched=true` 断言，未将原版差异重写为匹配。报告为 `build/form-rules-production-qtN/report.json`。

修复 primitive enum 混淆：布尔、字符串必须同类型，整数和浮点保留 JavaScript Number 的比较语义。相同正式入口的修复前基线每套 174 项有 10 项失败；之后仅余用户选择的两项集合差异。异步检查包含成功、错误、false、重复回调、清除/重置/字段更新取消、第二轮验证、成功/无效状态与等待期间禁用。

`form_callback_safety output mode` 提供 11 个独立进程入口，覆盖 message/euiInvalid 回调删除 owner、字段与消息控件、校验完成删除和重入清除。修复前相同入口每套有 6 次访问异常和 1 项重入失败；修复后两套各 11/11。动态属性回调后检查 QPointer 与验证版本，旧结果不覆盖重入后的状态。正式汇总为 `build/form-safety-production-qtN-matrix.json`，原始 baseline 汇总和日志保留。

`form_appearance imports output [variant]` 覆盖 22 类 × 明暗主题共 44 项，包含必填星号顺序、labelPosition/labelWidth、suffix、help/error/success/warning、换行消息、大小、隐藏消息、自然宽字段、无字段及显示后两种尺寸切换。最终正式主库两套 Qt 四档 DPR 共 352 项画面RGBA与几何精确匹配，报告为 `build/form-appearance-glyph-final-production-dprS-qtN/report.json`，逐项验证 `matched=true`、`largestDelta=0`、`geometry=true`，PNG独立逐通道复核见 `build/input-form-final-independent-audit.json`。此前40项矩阵和旧输入路径下各非标准档38/40失败的原始报告继续保留。

修复复用 ELabel/EText，label/asterisk 使用私有 QHBoxLayout，保留 QLabel buddy。消息显式颜色不再被 Qt6 主题 QSS 覆盖。核心填满宽度配置按原 Gallery 的 `width:parent.width`；自然宽度另有独立 variant。早期缺少这一参考配置的默认宽比较报告保留，但未计为 38 个组件缺陷。

动态尺寸切换新增的4项在旧入口中全部失败；`EFormItem::setSize` 重新计算标签行与必填星号布局后通过。同步字段配置改用弱指针快照，防止字段属性回调删除下一个字段后继续访问。相同回调入口旧Qt5程序已复现访问异常；三项 owner删除/下一字段删除/重入清除在两套均通过，报告为 `build/form-size-safety-weak-fields-final-qtN-matrix.json`。加上既有11项，每套14项独立安全入口通过。

最终规则/异步/模型193项、字段通知30项及输入安全19项重新运行，汇总为 `build/form-glyph-final-production-qtN-summary.json`；规则仍明确保留上述4项用户选择差异和原始退出码1。字段 validateEvent 开关见 [字段自动校验](form-events-README.md)。完整 EForm 宿主排版、任意异步/重入组合、更多自定义内容与其他后端仍待验收。
