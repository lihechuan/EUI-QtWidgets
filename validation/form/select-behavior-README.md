# ESelect 模型、回调及弹层对照

`select_behavior original-import-directory output-directory [case]` 链接正式静态库。默认对照原版 QML 的 16 组模型快照，检查返回值、值、选中项、查询词、空状态、标签、可见选项及业务信号次数；覆盖单选、禁用、多选上限、重复项移除、分组、默认/自定义筛选、创建项、保留查询词、清空、自定义 role 和对象键。

额外模式：

- `navigation`：10 项，与 QML 对照初始向上、前后导航、边界、步长及确认选择。
- `remote`：10 项，其中 6 项与 QML 对照同步结果、异步等待、过期结果、当前结果、拒绝与抛出；其余检查原生完成回调的单次交付、外部更新后丢弃旧结果、工作线程交付和控件销毁后完成。
- `derived`：TimeSelect 范围、编辑提交、错误输入，以及 TreeSelect/Cascader 的值、标签及共享弹层，共 10 项基础兼容检查，不证明三个派生组件完整等价。

本轮修复：重复值一次性移除；数组/对象标签和异常模型转换遵循原版；与分组标题同名时不额外创建选项；导航不在初始向上时跳到末尾，并使用实际步长。筛选/标签工厂保留调用快照，重入使旧刷新失效后按最新状态重建。工厂返回内部/祖先/重复控件时回退默认标签，已销毁标签由 QPointer 识别；新增孤立标签在所属控件已销毁时回收。选择、移除、清空、加载、弹层和刷新路径在外部回调后检查生命周期。

Qt 5.15.2、Qt 6.8.3 的上述 46 项均通过。另有以下 26 个独立 `safety-` 模式，两套 Qt 均通过：

```text
select-value remove-value remove-notification clear-loading options-loading
remote-loading clear-query clear-notification popup-open popup-close
filter-delete tag-delete filter-reentry tag-reentry tag-replace tag-destroyed
native-deferred header-ancestor footer-ancestor header-internal footer-internal
ensure-filter tag-orphan header-viewport footer-viewport content-viewport
```

修改前记录保留了删除回调的访问异常、祖先插槽造成的超时、重入状态错误、标签悬空、孤立标签未回收和 viewport 被误设为插槽等失败。`safety-native-index` 仍是已知失败诊断：直接在 QComboBox 的同步索引通知中删除控件，会令 Qt 自身的信号发送路径继续使用已销毁对象。此处保留同步 API；相应 `native-deferred` 检查使用 `deleteLater()`。该原生路径未计入 26 项通过结果。

正式结果：`build/select-behavior-accepted-{models,remote,navigation,derived}-qtN/report.json`、`build/select-safety-accepted-CASE-qtN/report.json`，26 项安全结果汇总为 `build/select-safety-accepted-qtN/report.json`。测试目标及构建链接见本目录 CMakeLists.txt。

## 弹层画面

`select_popup original-import-directory output-directory [filter]` 对照明暗主题、三个尺寸，以及常规选项、选中、多选、分组、空列表、加载、无匹配和筛选结果，共 48 项。改用项目共享的圆角表面和文字绘制，并按 QML 恢复 1 像素左右边距、固定搜索框字号、选项行高、选中底色/字重/颜色、分组颜色与覆盖列表的状态文字。多选项使用原版的选中高亮；原生复选框不再作为默认选项画面。

两套 Qt 的 100% 各 48/48，通过整幅 RGBA 每通道容差 1 比较，报告为 `build/select-popup-accepted-dpr1-qtN/report.json`。Qt 6 的 125/150/200% 仍各 48 项失败，差异集中在共享 EInput 搜索文字的垂直排版；125% 的四个分组场景原有底边填充间隙，现已按用户确认修复并重新生成截图，见 [表面记录](surface-README.md)。Qt 5 高 DPI 另有离屏采样差异，保留失败报告。没有放宽容差或忽略搜索框。

参考图从完整 QML 场景裁切，避免软件渲染后端在高 DPI 直接抓取弹层子项时遗漏被裁剪的 ListView。两端统一取消搜索框焦点；此矩阵不证明焦点、光标、输入法、动画或原生桌面画面等价。Qt 5 显示后恢复固定场景尺寸，防止缩放事件改变抓图比例。

尚未验收：普通模式仍使用原生 QComboBox 弹层；完整鼠标/键盘路径、长列表滚动、自定义 delegate/header/footer、动态模型与更多字体/语言组合，以及共享 EInput 的高 DPI 排版。ESelect 保持 `in-progress`。
