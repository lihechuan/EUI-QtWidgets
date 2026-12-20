# ETour 原版对照验证

本目录比较原版QML ETour与Widgets ETour的公开状态、布局、实际窗口输入和逐像素图像。它不改变生产库对QtQuick的依赖；QtQuick与QtTest只用于验证程序。

## 正式库验证

Windows 下使用 Qt 5.15.2 和 Qt 6.8.3，分别安装 Widgets 库并从外部应用链接。每个版本在 100%、125%、150%、200% 缩放下各对照 140 个场景，共 1,120 组，图像、焦点、点击、滚动与几何均匹配。每版另通过 254 项行为检查、40 项回调安全检查和 5 项自定义内容复用检查。

Debian 12 虚拟机上使用 Qt 5.15.8 和离屏软件渲染，在 100% 缩放下通过 140 组对照，最大通道色差为 0。行为、回调安全、自定义内容复用、属性通知和下述两类延后通知的结果与 Windows 一致。

- `start()` 从第 0 步开始。`setCurrentStep()` 保留传入索引，越界时 `step` 无效。要校验范围并接收 `changed(int)`，使用 `goTo()`。
- 默认阻止对目标的点击。启用 `targetAreaClickable` 后，目标边缘也能点击，卡片与目标重叠处由卡片接收输入。关闭或销毁导览时清理高亮边框与临时滚动效果。
- 导览打开时替换当前目标，下一次布局会滚到新目标。紧接着更新同一个目标的标题会保留这次滚动。步骤设置 `scrollIntoViewOptions: false` 或在布局前关闭导览时，原滚动位置保持不变。
- 28 个自有属性均声明了 `NOTIFY`。38 组操作的即时值、稳定值和最终通知次数与 QML 一致。每版另对每个通知分别测试删除导览、删除所属窗口和回调重入，共 84 项。
- 其中 36 组操作的即时通知次数也与 QML 一致。外部移动目标或调整目标尺寸时，Widgets 可以立即读取新坐标，在事件返回后再发出几何通知。这样可避免回调删除窗口后，Qt 继续操作已经销毁的控件。报告中的 `countsMatched` 保留原始时序比较，`deliveryMatched` 额外检查这两组操作在事件派发期间没有发出几何通知。

## 程序与覆盖

| 程序 | 内容 |
| --- | --- |
| tour_parity / tour_candidate | 每轴140帧；两主题、12种placement、长/空内容、目标和owner变化、槽、按钮覆盖、真实鼠标/键盘、即时及180ms滚动 |
| tour_behavior / tour_behavior_candidate | 254项原始值、方法边界、动态steps、按钮严格布尔、派生查询和元属性校验 |
| tour_safety_parity / tour_safety | 40个独立进程的删除、重入、异常和回调生命周期检查 |
| tour_slot_reuse / tour_slot_reuse_candidate | 5个无关刷新后的内容实例和编辑值复用检查 |
| tour_input_tab | 不创建Tour，单独验证共享EInput的真实Tab/X路由与四个焦点断言 |
| tour_focus_restore / tour_focus_restore_candidate | 单后端进程的Popup关闭焦点恢复 |
| tour_interaction | 零间距边缘点击、切换步骤、移动通知、连续替换目标、删除目标和滚动效果还原 |
| tour_notify_parity | 28 个属性的元信息及 38 组操作的即时与稳定值、通知次数 |
| tour_notify_safety_parity | 每个属性对应三种独立回调测试 |
| tour_notify_reference | 仅链接QtQuick/Test的原版28个NOTIFY元属性及18种动作探针 |
| tour_examples | 八份 Gallery 复制代码与实际预览逐字一致后，编译 16 个中英文变体及 Catalog 示例 |
| tour_surface_probe | 普通Rectangle与不透明子分隔线的最小绘制诊断，不包含Tour |

不带candidate或before的主要目标直接链接正式EUIWidgets库，不用源文件覆盖已归档实现。candidate目标的ETOUR_CANDIDATE_SOURCE默认也是正式源；本地实验通过CMake参数显式指定build目录中的候选。before目标只在完整旧源、匹配旧库和旧头快照都存在时启用，不应把当前Button新ABI头与旧库混用。

## 构建和运行

先构建对应Qt版本的正式库，然后指定库和SDK位置：

~~~powershell
cmake -S validation/tour -B build/tour-qt6 -G Ninja -DCMAKE_PREFIX_PATH="<Qt6 SDK>" -DEUI_WIDGETS_LIBRARY="<Widgets repository>/build/qt6/source/EUIWidgets.lib"
cmake --build build/tour-qt6 --target tour_parity tour_behavior tour_safety_parity tour_slot_reuse tour_interaction tour_notify_parity tour_notify_safety_parity
validation/tour/run-matrix.ps1 -QtVersions 6 -Target tour_parity -Stage formal
validation/tour/run-behavior.ps1 -QtVersions 6 -Target tour_behavior -Stage formal
validation/tour/run-safety.ps1 -QtVersions 6 -Target tour_safety_parity -Stage formal
validation/tour/run-notify.ps1 -QtVersions 6 -Target tour_notify_parity -Stage formal
build/tour-qt6/tour_interaction.exe
~~~

run-matrix.ps1默认检查两Qt与DPR 1、1.25、1.5、2，并要求每轴恰有140帧。run-behavior.ps1默认DPR 1，检查254项。报告保留原始退出码；任何缺报告、报告时间早于运行开始、计数不符或单项失败都会使驱动失败。设置EUI_SAVE_IMAGES=1可保存全部PNG。

所有窗口强制使用offscreen QPA，使用Tool与零透明度窗口，不抢占用户桌面。输入通过真实QWindow分发，不直接调用按钮click()。参考窗口先完成输入并立即记录焦点，再切换原生窗口，避免两窗口竞争逻辑焦点。

## 精确比较及夹具边界

图像要求RGBA逐像素完全相等，differentPixels与maxDelta均为0；没有容差、裁图或像素补丁。滚动和派生几何使用原始qreal值；不能将整数QScrollBar代理当作完整真实滚动状态。

Qt6使用public QQuickView::grabWindow()。fractional DPR下，grabToImage对owner resize 690×470会把863个物理像素按863/690重新缩放，因此不能用于真实1.25 DPR的整窗对照。Qt5的public grabWindow在该offscreen软件后端返回空图，验证端复用仓库TextArea/Rate的QSGSoftwareRenderer抓取实际物理像素；私有Qt依赖仅存在于测试目标。

以下旧运行属于夹具诊断，不计作生产缺陷或修复证明：

- Qt5 RenderControl没有真实窗口焦点；布局首次polish之前读取导航点也会得到过时位置。
- owner使用WA_DontShowOnScreen时，Qt5可报告focusWidget但丢失后续字符；改用offscreen真实窗口、WA_ShowWithoutActivating和零透明度后恢复实际分发。
- target位于x20、宽181，而普通父QWidget宽200时，Native会裁掉超出的1px，原版Item默认不裁剪。禁用Tour的对照仍有相同52个物理像素差异；双方无视觉父宽改为250后，目标尺寸和比较范围不变即可完全一致。
- API动作后尚未polish时，QML卡片仍为初始padding高度；相应早期报告保留，但稳定状态查询会在事件循环之后比较。

Qt5关闭Popup后将焦点给window.contentItem；Qt6会恢复此前活动控件。这已用单后端进程验证，并与[Qt5源码](https://github.com/qt/qtquickcontrols2/blob/v5.15.2/src/quicktemplates2/qquickpopup.cpp)和[Qt6源码](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quicktemplates/qquickpopup.cpp)中的finalizeExitTransition核对。正式库按各版本行为处理。

## 红基线与归档

build/tour-production-before-api/manifest.json冻结最初生产ETour.cpp、EData.h、两份Gallery文件和两Qt库的SHA。原始ETour.cpp仍在build/tour-before/ETour.cpp。后续旧头快照位于build/tour-baseline-headers，含匹配旧库的原Tour头和Button ABI更新前的basic头。

最新有效旧生产140×8矩阵共1120帧，八个进程都保留raw exit1。每轴图像有128/140不一致、状态有6/140不一致；12个派生元属性缺失使总验收140/140失败，不能将总失败数说成图像失败数。见build/tour-valid-full-before5/6-matrix.json。238项扩展API旧生产两Qt各238项失败，报告见build/tour-behavior-extended-old-production5/6-matrix.json。

原始resolver-owner、旧槽destroyed回调的实际崩溃，以及执行中的std::function被自身setter提前析构的红证据均已保留。新Button通知接入之后，未经保护的Tour按钮配置在两Qt六种删除场景全部真实崩溃；修复在每个可能触发用户回调的步骤后检查QPointer，并停止失效的后续访问。不能把旧程序偶尔未崩溃当成安全证明。
