# EInputTag 成对检查

三个独立开发目标均链接正式 Widgets 主库：

```text
input_tag original-import-directory output-directory
input_tag_layout original-import-directory output-directory
input_tag_safety output-directory case
```

两套 Qt 标准缩放各通过：

- 36 项成对行为：添加/去空白/去重、最大数量与负数上限、删除与重复项、移动与无效索引、禁用/不可关闭、清空及通知顺序、分隔符与上限、Return/Enter/自定义触发键、退格、折叠和 Unicode。拖动使用真实鼠标事件，核对正常移动、关闭 draggable 和释放到区域外的值及 reordered 通知。
- 20 项独立生命周期与所有权场景：通知销毁、委托销毁/抛出/重入/重复返回/返回前缀、外部删除标签、旧标签关闭/拖动事件、隐藏回调重入、sizeHint 回调销毁/重入，以及前后插槽接收祖先/内部输入框。拖动销毁专项直接调用实际 eventFilter 路径，不代表 Qt 任意原生事件栈都支持同步销毁。
- 72 张布局整图：明暗主题、三尺寸、150/320 宽度，覆盖空值与占位文字、前后插槽、大尺寸自定义委托、折叠一个/两个标签和换行，同时核对自然高度。每通道容差 1；保留全部成对图片。
- 既有 64 项外观：明暗主题、交互状态及基础变体。

修复前，`tag-destroyed` 已复现访问异常；工厂销毁后返回独立控件、重入、重复控件、返回前缀及旧拖动事件均未通过。补查还复现旧标签 closed 误删新数据、隐藏回调重入遗漏旧标签回收。现在用 QPointer 保存标签与布局项，以刷新版本终止过期重建；先退役全部旧标签、断开内部通知并安排回收，再执行可能重入的隐藏操作。工厂保留本地副本，拒绝已有内部控件与重复返回，销毁后的独立返回对象安排回收；布局计算在自定义回调后检查生命周期与刷新版本。

Qt 6 修复前布局检查有 16 项失败，均是折叠汇总标签随小/大输入框缩放。原 QML 汇总 ETag 使用默认尺寸；移除错误的尺寸覆盖后，两套 Qt 各 72/72。前后插槽的祖先与内部控件保护也包含在本轮，未修改其他表单控件。

125% 下两套 Qt 的 72 项高度全部一致。Qt 6 原始整图 13 项不同，其中一个深色大尺寸窄框的底边 178 像素为已确认修复的原版漏涂：严格限定在内边缘、Widgets 等于正确 surface 色、原版等于父级底色，单独记 approvedGapPixels，保留原始 difference 和 originalMatched。扣除该已确认修复后仍有 12 项占位文字差异；Qt 5 仍有 72 项整图不同。未扩大文字/圆角容差，也未以区域排除将其标记通过。EInputTag 保持 in-progress，高 DPI、输入法及更多原生组合待验收，共享输入框差异见 [EInput 记录](input-README.md)。

证据（N 为 5/6）：

- `build/input-tag-behavior-accepted-qtN/report.json`：36 项行为。
- `build/input-tag-safety-accepted-qtN/report.json`：20 项汇总；单项在 `build/input-tag-accepted-CASE-qtN`。
- `build/input-tag-layout-accepted-qtN/report.json`：72 项标准缩放布局与图片。
- `build/appearance-input-tag-accepted-qtN/report.json`：64 项基础外观。
- `build/input-tag-layout-approved-dpr1.25-qtN/report.json`：125% 结果与原始差异。
- `build/input-tag-before-CASE-qt6.log`、`build/input-tag-pre-final-retired-close-qt6/report.json`、`build/input-tag-pre-final-hide-reentry-qt6/report.json` 和 `build/input-tag-layout-before-qt6/report.json`：修复前证据。
