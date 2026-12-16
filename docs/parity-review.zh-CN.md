# 与原 EUI 一致性复核（2026-10-28）

当前结论：本次复核记录的 **11 类问题已修复**，Qt 5.15.2 和 Qt 6.8.3 的专项回归、整体检查、示例编译及完整静态矩阵均通过。这些结果只证明记录场景已修正，**仍不表示全部组件与原版完全等价**。

本次复核对照原版 [EUI](https://github.com/lihechuan/EUI) 和 EUI-QtWidgets。`build/` 下的探针结果、日志和截图由本地验证生成，未随仓库分发。

## 修复与回归结果

| 原问题 | 修复结果 | 主要验证 |
| --- | --- | --- |
| 1. 只读表格右键删除 | 默认编辑、插入和删除菜单遵循 editable；删除以右键目标行的业务键为准 | 只读时禁用且保留两行；可编辑时删除右键行，不误删原选中行 |
| 2. 虚拟列表工厂全量实例化 | 自定义行及分组标题按视口和 overscan 创建，滚动离开后释放 | 10,000 条数据初次仅创建 11 个行 QWidget；末页定位、释放、分页、分组、网格与工厂异常检查通过 |
| 3. 列表 title 回退 | 默认文本支持 title 回退 | 与实际 QML delegate 成对读取，均显示 Only title |
| 4. 数值输入边界 | 对齐负数半值舍入、默认 editable=false 及反向业务范围；直接需要输入的调用方显式启用 editable | 三个原始成对场景通过；额外检查按钮/键盘步进、readOnly、反向步进和小数边界 |
| 5. 清空回调 | 增加 EValueOnClear 回调及统一解析，应用于配置继承、选择、日期、时间、颜色和数值输入 | 回调值、调用次数、继承、异常及回调内销毁检查通过 |
| 6. 滚动通知 | 增加 scrolled(top,left)、endReached(direction)、distance 和边界跃迁去重 | 成对查询信号存在；底部/右侧阈值、离开后再次进入、重复通知及非有限 distance 检查通过 |
| 7. 图像错误占位 | Error 状态不再显示加载 placeholder，使用错误内容路径 | 不存在的图片触发 Error，placeholder 隐藏；原生明暗主题截图检查通过 |
| 8. 菜单关闭策略 | 根菜单策略传给新建和已存在的子菜单 | 子菜单属性及运行中更新通过；隐藏原生窗口上的合成外部点击检查通过 |
| 9. 通知进入计时 | 进入动画完成后才启动 duration | 进入 190ms 时 opacity=1；随后正常关闭，duration=0 保持显示 |
| 10. 图表色序 | 显式按 Primary、Success、Warning、Danger、Info 发布主题色 | 检查桥接层实际发出的五色数组，第 3—5 项符合预期 |
| 11. 表格键盘与清空 | keyboardNavigation 默认 false；Delete/Backspace 经模型批量清空可编辑单元格并记录 clear 历史；补齐相关导航按键 | 选区清空、不可编辑列保护、undo/redo、只读保护及 Tab/Backtab 检查通过 |

- 修复前两套 Qt 的原始 11 个探针均不匹配，结果见 `build/parity-review-before-qt5.json`、`build/parity-review-before-qt6.json`。修复后均为 **11/11 匹配**：`build/parity-fix-runtime-qt5.json`、`build/parity-fix-runtime-qt6.json`。这 11 个探针包含数值输入的三个独立场景；图表色序、表格键盘等通过额外边界断言验证，不与探针条目一一对应。
- 其中 6 个探针实际运行原版 QML 与 Widgets；另 5 个执行 Widgets 路径并对照原版源码契约。新增边界断言继续采用此范围，不声称完成通知的原版成对交互计时。`build/parity-fix-check-qt5.log`、`build/parity-fix-check-qt6.log` 均包含 `parity fix edge checks passed`。
- 两套 Qt 的整体临时检查均输出 `inspection passed`，各导出 864 段示例；这些示例分别编译通过。整体检查见 `build/parity-fix-full-qt5.log`、`build/parity-fix-full-qt6.log`，示例编译见 `build/fill-family-snippets-qt5.log`、`build/fill-family-snippets-qt6.log`。整体检查后只追加了列表自定义行背景绘制修正；最终代码已通过专项、原生截图及完整静态矩阵。
- 最终代码的完整静态尺寸/像素矩阵，两套各 **2408/2408**，覆盖 43 类组件：`build/parity-fix-pixels-qt5/report.json`、`build/parity-fix-pixels-qt6/report.json`。
- 后台 Windows 原生窗口分别生成 10 张明暗主题专项截图，涵盖虚拟列表首尾页、数值输入、图片错误和菜单，共 20 张；截图检查发现并修正自定义行与原生文本叠画。原生检查见 `build/parity-fix-native-qt5.log`、`build/parity-fix-native-qt6.log`。窗口使用 WA_DontShowOnScreen，不作为真实桌面焦点、多屏或系统级外部点击的验收证据。

`ESpinBox::editable` 与 `readOnly` 分开：默认禁止直接文本输入，按钮和步进仍可用；需要用户输入文本时调用 `setEditable(true)`。原有 `setRange` 等 Qt 风格接口继续可用。`EValueOnClear` 是 `std::function<QVariant()>`，相关控件和配置器可直接接受 lambda；回调抛异常时不应用新的清空值。

以下编号段落记录**修复前**的行为。链接指向对应源码文件，文中行号仅用于标识复核时的位置。

## 初次复核证据（修复前）

- Qt 5.15.2 和 Qt 6.8.3 的临时 inspection 均编译、正常运行退出；两套各完成 11 个差异场景，结果均为不一致。**退出码 0 表示探针执行完毕，不表示两版一致。**
- 其中 6 个场景在同一进程实际构造原版 QML 与 Widgets 并读取结果：ESpinBox 三个、ESelect 清空回调、EScrollbar 信号、EListy 标题回退。
- 另外 5 个场景实际执行 Widgets 路径，并以原版源码契约为预期：EListy 自定义工厂计数、ETable 只读右键删除、EImage 失败占位、EMenu 子菜单关闭策略、ENotification 进入期间退出。这 5 个没有声称完成原版 UI 的成对交互计时。
- 机器结果：`build/parity-review-before-qt5.json`、`build/parity-review-before-qt6.json`；运行日志：`build/parity-review-runtime-qt5.log`、`build/parity-review-runtime-qt6.log`。
- 探针使用 offscreen 平台，日志有字体目录和不支持 raise/keyboard grab 的平台提示。因此本轮不据其判断文本像素、真实外部点击或多屏行为。

## 1. [P1] 只读 ETable 的默认右键菜单允许删除数据

触发：保持默认 `editable=false`，有两条数据，选中第一条后触发右键菜单的 remove。

原版在 [TableTools.qml:203](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/data/private/TableTools.qml) 禁用删除项。Widgets [ETable.cpp:606](../source/controls/data/ETable.cpp) 创建菜单时没有依 editable 设置 enabled，remove 又走选中集合删除路径。

两套运行结果：菜单 remove 为 enabled，调用 QAction::trigger 后数据由 2 条变为 1 条。只读表格可从默认 UI 修改数据，需要优先修正菜单权限和操作目标行语义。不能将程序化 API 是否允许管理数据与菜单是否允许用户编辑混为一谈。

## 2. [P2] EListy virtual 不虚拟化自定义行 QWidget

原版 [EListy.qml:169](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/data/EListy.qml) 使用 ListView 的 reuseItems 和 cacheBuffer，行 Loader 随视口实例化。

Widgets [EList.cpp:407](../source/controls/data/EList.cpp) 在重建数据时逐项调用 m_factory 并 setItemWidget；setVirtual 只切换布局模式。

两套运行结果：`setVirtual(true)`、10,000 条数据、计数行工厂，setModelData 返回前工厂均调用 **10,000 次**。因此自定义行没有原版按视口创建与复用的生命周期。未测量耗时和内存倍数。

## 3. [P2] EListy 默认文本不支持 title 回退

原版 [EListy.qml:277](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/data/EListy.qml) 取 label，否则取 title；Widgets [EList.cpp:397](../source/controls/data/EList.cpp) 取 text 后直接 QVariant::toString，没有 title。

成对运行输入 `{key:1,title:"Only title"}`：原版可视子项显示 `Only title`，Widgets 行文本为空。原版探针将控件挂在 offscreen QQuickWindow 后遍历实际可视子项，避免把未创建 delegate 的空结果误认为一致。

## 4. [P2] ESpinBox 三个边界行为不同

两套 Qt 均得到以下成对运行结果：

| 场景 | 原版 | Widgets |
|---|---|---|
| precision=1、stepStrictly=true、step=1、value=-1.5 | -1 | -2 |
| 默认实例调用 commitInput("12") | false，值保持 0，editable=false | true，值变为 12 |
| precision=1、numberFrom=10、numberTo=0，再赋值 5 | 5 | 0 |

原因分别为：

- 原版 [ESpinBox.qml:66](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/form/ESpinBox.qml) 使用 Math.round；Widgets [ESpinBox.cpp:282](../source/controls/form/ESpinBox.cpp) 使用 std::round，负数半值取整规则不同。
- 原版 [ESpinBox.qml:89](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/form/ESpinBox.qml) 的 commitInput 校验 editable；Widgets [ESpinBox.cpp:301](../source/controls/form/ESpinBox.cpp) 仅校验 enabled/readOnly，默认可输入。
- Widgets [ESpinBox.cpp:174](../source/controls/form/ESpinBox.cpp) 把业务 from/to 分别写进 QDoubleSpinBox minimum/maximum，失去原版反向范围语义。

## 5. [P2] ESelect 缺少回调形式的 valueOnClear

原版 [ESelect.qml:88](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/form/ESelect.qml) 遇到 function 会执行回调。Widgets [ESelect.cpp:355](../source/controls/form/ESelect.cpp) 直接将 valueOnClear 交给 setValue，没有回调解析或专门工厂接口。

成对运行：原版清空回调返回 Orange，结果为 Orange；Widgets 传入 QVariant 包装的 std::function，工厂调用次数为 0，结果为空。这里确认的是原有动态回调能力没有迁移，不要求 C++ 保留 JavaScript 对象类型。其他清空控件有相似直接取值路径，但本轮未逐一动态复现，不能直接扩大已验证影响范围。

## 6. [P2] EScrollbar 缺少边界通知契约

原版 [EScrollbar.qml:28](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/basic/EScrollbar.qml) 提供 endReached(direction) 和 scrolled(top,left)，在 [notifyScroll](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/basic/EScrollbar.qml) 中按 distance 和边界跃迁发送方向通知。

Widgets [ELayout.h:223](../source/controls/layout/ELayout.h) 只有滚动位置、always 和遮罩接口，没有相应方向边界通知。成对元对象查询确认 endReached(QString) 在原版存在、Widgets 不存在。原生 QScrollBar::valueChanged 不能直接替代包含阈值与去重语义的契约。

## 7. [P2] EImage 失败后继续显示加载占位

原版 [EImage.qml:191](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/data/EImage.qml) 在 Error 时选择 errorDelegate，默认 null，显示默认错误文案。Widgets [EImage.cpp:178](../source/controls/data/EImage.cpp) 在 Error 且没有 errorWidget 时仍显示 placeholder。

两套运行：设置 QLabel placeholder、加载不存在的本地图片，状态已是 Error，但 placeholder 仍可见。不透明的自定义占位会遮住错误提示。

## 8. [P2] EMenu 弹出子菜单没有继承 closeOnClickOutside=false

原版 [MenuBranch.qml:67](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/navigation/private/MenuBranch.qml) 从共同 owner 读取关闭策略。Widgets [EMenu.cpp:934](../source/controls/navigation/EMenu.cpp) 创建新的 EMenu，只传 effect/items，没有传递关闭策略。

两套运行：根菜单设置 false 并打开横向子菜单，实际生成 popup 的 closeOnClickOutside 均为 true。参数传递错误已确认；真实桌面外部点击行为本轮未验收，offscreen 平台不支持原生 keyboard grab。

## 9. [P2] ENotification 在进入完成前消耗 duration

原版 [NotificationCard.qml:104](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/private/NotificationCard.qml) 在进入动画 onFinished 后启动倒计时。Widgets [EFeedback.cpp:262](../source/controls/feedback/EFeedback.cpp) 在开始进入时立即 restartTimer。

两套运行：animationDuration=240ms、duration=80ms、pauseOnHover=false，在 190ms 采样时通知已经进入退出淡出，opacity 分别约 0.82/0.73。原版通知进入过程中 opacity 保持 1，正常计时应在 240ms 后启动。采样透明度随调度有所浮动，不作为像素基线；原始数据见两套 JSON。此前尝试等待 closed 信号不足以定位退出开始，最终探针改为读取实际 opacity。

## 10. [P2，源码确认] EECharts 默认系列色顺序错误

原版 [EEChartsBridge.cpp:204](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/component/EEChartsBridge.cpp) 明确为 Primary、Success、Warning、Danger、Info。Widgets [EEChartsBridge.cpp:234](../source/controls/data/EEChartsBridge.cpp) 遍历 1..5，但其枚举为 Primary、Success、Info、Warning、Danger。

使用默认主题的第 3—5 个系列颜色将错位。该结论来自主题数组与枚举对应关系，本轮未新增 WebEngine 图表截图。

## 11. [P2，源码确认] ETable 键盘开关与清空选区操作没有对齐

原版 [ETable.qml:106](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/data/ETable.qml) 的 keyboardNavigation 默认 false，Widgets [EData.h:596](../source/controls/data/EData.h) 默认为 true。

原版 [ETable.qml:1155](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/data/ETable.qml) 专门实现 Delete/Backspace 对可编辑 cellArea 的批量清空，并记录 clear 操作。Widgets [ETable.cpp:2960](../source/controls/data/ETable.cpp) 没有对应分支，回退原生表格按键处理，无法保证同一模型更新与历史记录语义。此项未完成成对按键运行复现，勿与上面已执行的右键删除场景混用证据。

## 待确认的平台适配

EImageViewer 原版是宿主 Overlay 全覆盖并随宿主大小变化；Widgets 默认独立 800×600 QDialog（[EImage.cpp:589](../source/controls/data/EImage.cpp)、[sizeHint:768](../source/controls/data/EImage.cpp)）。两者的显示范围不同，本轮未将其计入上述运行差异。

## 之前结果可以证明什么

现有全量统计确认为 152 个组件页、864 组 Widgets 示例，原版 804 组；没有页面的 Widgets 示例数低于原版。但数量不能证明逐例行为和内容相同。

现有 Qt 5/6 静态矩阵各 2408/2408，覆盖 43 类组件的既定静态尺寸/像素场景；不覆盖其余组件的全部行为、自定义行生命周期、异步失败、弹层策略和动画计时。因此这些通过记录与本次发现并不矛盾，不能据此推断完整等价。

本轮抽查表单、配置、布局、复杂数据、导航、反馈、图像与效果调用链，没有逐个属性和每段动画完成全量认证。ETree、ETaskBoard、EScheduler 等本轮没有发现同等置信的新问题，也不表示已证明完全一致。macOS/Linux、多 DPR、多屏、真实 IME 等仍未验收。

上述修复及最小回归均已完成，两套 Qt 的结果见文首。EImageViewer 的宿主覆盖层与独立窗口差异保留；跨平台、多 DPR、多屏、真实 IME、系统级外部点击与完整动画帧仍未验收。
