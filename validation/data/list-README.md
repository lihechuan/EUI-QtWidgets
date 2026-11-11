# List / Listy 对照记录

基准：`D:/code/EUI/source/qt5/imports/eui/controls/data/EList.qml` 与 `EListy.qml`。本轮未修改基准。最终结果来自当前静态主库，覆盖 Windows、Qt 5.15.2 / Qt 6.8.3、软件渲染与 100% 缩放。

## 结果

两套 Qt 结果一致：

- 176 项成对画面、自然尺寸、滚动位置、返回值及通知检查：174 项通过。EList 为 86/86；EListy 为 88/90。
- 原有 5 项生命周期检查和新增 9 项安全、上下文及异常恢复检查：14/14 通过。
- 默认分页按钮的三种尺寸、明暗主题：6/6 通过。
- 最终主库的分页键盘、连续激活、焦点保持、边界页及自定义文字原生检查通过，失败数为 0；隔离桌面运行，用户前台焦点未改变。
- 主库与示例构建通过；共享头文件重新编译后，CodeView、ListItem 的默认场景各 2/2 通过。

证据：`build/list-accepted-full-qtN/report.json`、`build/list-accepted-guards-qtN/report.json`、`build/list-accepted-safety-*-qtN/report.json`、`build/list-pagination-default-accepted-qtN/report.json` 和 `build/list-final-pagination-native-qtN.log`，其中 `N` 为 `5` 或 `6`。

## 修复与覆盖

- 恢复背景、边框、分隔线、空状态、分页、网格、数据替换、点击及禁用控件行为。
- 页眉、页脚分别支持文字与自定义内容并存；自定义内容可用固定高度，文字顺序与原版一致。
- 网格列数按原版向下取整；无效页大小归一为 1。
- 标量分组区分布尔、数字、字符串；整数与小数视作同一数字 key。恢复 `null` 标签、空对象、假值标题及分组标题。
- 恢复吸顶标题交接位置、空标题遮盖，以及按 key / groupKey 滚动时对分组标题的包含关系。
- 滚动配置按原版转换 `null`、空白字符串与十六进制字符串，拒绝非有限值、无效对齐和重复 key。
- 自定义项获得 `itemData`、`itemIndex`、`itemKey`、`groupKey`、`listControl`；自定义分组标题获得 `groupKey`、`groupTitle`。
- 保护分页、分组与工厂回调中的销毁和重入；清理工厂返回的孤立对象，拒绝祖先与内部保留控件；旧工厂异常不覆盖新模型，错误通知不重复。
- 加载空列表、加载已有行和运行中切换各覆盖两个主题；画面比较固定在动画 0 ms。完整加载动画属于独立 Loading 验证范围。

## 已确认的剩余差异

`listy-light-sticky`、`listy-dark-sticky` 各有 100 个物理像素不同，均位于滚动条。文字、吸顶标题、滚动位置与返回值一致。

同一测试数据的实际总高度为 852。原版虚拟 ListView 以已加载项平均尺寸估算未加载部分，当前得到 916；Widgets 使用实际高度 852。关闭虚拟化后的吸顶交接场景，两边高度均为 852，画面完全匹配。独立证据见 `build/list-estimate-evidence-qtN/report.json`。

Qt 的估算逻辑见 [QQuickListView 源码](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/items/qquicklistview.cpp)：`updateAverage()` 将已实例化行及其内联分组标题纳入平均值，`lastPosition()` 用该平均值推算剩余行。本轮保留这两项失败，等待确定是否需要复现这项引擎估算行为，未降低像素容差。

更多 DPR、复杂父级变换、对象身份类型的分组 key、可变高度内容连续变化和完整原生键鼠组合尚未验收。因此本组件仍标记为 `in-progress`。

## 复验

```powershell
cmd /c build\avatar-main-qt5.cmd
cmd /c build\avatar-main-qt6.cmd
cmd /c build\list-static-test-qt5.cmd
cmd /c build\list-static-test-qt6.cmd
& build/list-final-run.ps1 -Kit 5
& build/list-final-run.ps1 -Kit 6
cmd /c build\list-pagination-build-qt5.cmd
cmd /c build\list-pagination-build-qt6.cmd
python build/agent-native.py build/list-final-pagination-native-qt5.cmd build/list-final-pagination-native-qt5.log
python build/agent-native.py build/list-final-pagination-native-qt6.cmd build/list-final-pagination-native-qt6.log
```

`list-final-run.ps1` 设置对应 Qt 的 `PATH`、`QT_QPA_PLATFORM=offscreen`、字体目录和 Qt 5 解释器选项，调用 `validation/data` 目标；不直接编译生产源码到测试中。完整矩阵当前预期以 2 项已知差异返回非零，需读取各报告，不能用脚本最后一个子进程的退出码代替全部结果。
