# ETour 原版对照验证

本目录比较原版QML ETour与Widgets ETour的公开状态、布局、实际窗口输入和逐像素图像。它不改变生产库对QtQuick的依赖；QtQuick与QtTest只用于验证程序。

## 当前状态

当前正式源仍为分阶段整合状态：已加入12个只读元属性和getter，并同步Gallery；完整绘制、滚动及内容生命周期修复仍在build/tour-candidate/ETour.cpp中验证，尚未整体替换生产ETour.cpp。

已确认的候选结果：

- 两Qt各238项行为/API对照全部通过，包括12个只读元属性、空/标量步骤、负数与越界currentStep、按钮严格布尔及文本转换、gap与effective原始值。
- 两Qt各40项安全过程全部通过，包括回调删除/重入/抛异常、自替换函数对象、旧槽析构回调，以及新Button的text/size/styleType通知同步删除Tour或owner。
- 两Qt各5项内容复用对照全部通过：type、showClose、theme及同值current/steps更新均保留同一步自定义EInput实例和Edited内容。
- 最新140×两Qt×四DPR的完整图像矩阵正在复验，不能以此前的局部结果代替它。
- 28个自有元属性的NOTIFY尚未整合。独立QML探针已确认原版通知契约；头文件计划保存在build/tour-notify-minimal-plan.md。
- targetAreaClickable=true的原版整窗Popup仍拦截目标，Widgets保留当前可点击路径；已向用户说明这一差异，尚待选择。严格报告不忽略该差异。

当前候选API报告为build/tour-behavior-main5-guardedN-matrix.json，安全报告为build/tour-safety-main5-guardedN-matrix.json，内容复用报告为build/tour-slots-main5-guarded-qtN/report.json，其中N为5或6。它们都是候选证据，不是正式库完整还原的声明。

## 程序与覆盖

| 程序 | 内容 |
| --- | --- |
| tour_parity / tour_candidate | 每轴140帧；两主题、12种placement、长/空内容、目标和owner变化、槽、按钮覆盖、真实鼠标/键盘、即时及180ms滚动 |
| tour_behavior / tour_behavior_candidate | 238项原始值、方法边界、动态steps、按钮严格布尔、派生查询和元属性校验 |
| tour_safety_parity / tour_safety | 40个独立进程的删除、重入、异常和回调生命周期检查 |
| tour_slot_reuse / tour_slot_reuse_candidate | 5个无关刷新后的内容实例和编辑值复用检查 |
| tour_input_tab | 不创建Tour，单独验证共享EInput的真实Tab/X路由与四个焦点断言 |
| tour_focus_restore / tour_focus_restore_candidate | 单后端进程的Popup关闭焦点恢复 |
| tour_notify_reference | 仅链接QtQuick/Test的原版28个NOTIFY元属性及18种动作探针 |
| tour_examples | 五份Gallery复制代码与实际预览逐字一致后，编译10个中英文变体及Catalog示例 |
| tour_surface_probe | 普通Rectangle与不透明子分隔线的最小绘制诊断，不包含Tour |

不带candidate或before的主要目标直接链接正式EUIWidgets库，不用源文件覆盖已归档实现。candidate目标的ETOUR_CANDIDATE_SOURCE默认也是正式源；本地实验通过CMake参数显式指定build目录中的候选。before目标只在完整旧源、匹配旧库和旧头快照都存在时启用，不应把当前Button新ABI头与旧库混用。

## 构建和运行

先构建对应Qt版本的正式库，然后指定库和SDK位置：

~~~powershell
cmake -S validation/tour -B build/tour-qt6 -G Ninja -DCMAKE_PREFIX_PATH="<Qt6 SDK>" -DEUI_WIDGETS_LIBRARY="<Widgets repository>/build/qt6/source/EUIWidgets.lib"
cmake --build build/tour-qt6 --target tour_parity tour_behavior tour_safety_parity
validation/tour/run-matrix.ps1 -QtVersions 6 -Target tour_parity -Stage formal
validation/tour/run-behavior.ps1 -QtVersions 6 -Target tour_behavior -Stage formal
validation/tour/run-safety.ps1 -QtVersions 6 -Target tour_safety_parity -Stage formal
~~~

run-matrix.ps1默认检查两Qt与DPR 1、1.25、1.5、2，并要求每轴恰有140帧。run-behavior.ps1默认DPR 1，检查238项。报告保留原始退出码；任何缺报告、报告时间早于运行开始、计数不符或单项失败都会使驱动失败。设置EUI_SAVE_IMAGES=1可保存全部PNG。

所有窗口强制使用offscreen QPA，使用Tool与零透明度窗口，不抢占用户桌面。输入通过真实QWindow分发，不直接调用按钮click()。参考窗口先完成输入并立即记录焦点，再切换原生窗口，避免两窗口竞争逻辑焦点。

## 精确比较及夹具边界

图像要求RGBA逐像素完全相等，differentPixels与maxDelta均为0；没有容差、裁图或像素补丁。滚动和派生几何使用原始qreal值；不能将整数QScrollBar代理当作完整真实滚动状态。

Qt6使用public QQuickView::grabWindow()。fractional DPR下，grabToImage对owner resize 690×470会把863个物理像素按863/690重新缩放，因此不能用于真实1.25 DPR的整窗对照。Qt5的public grabWindow在该offscreen软件后端返回空图，验证端复用仓库TextArea/Rate的QSGSoftwareRenderer抓取实际物理像素；私有Qt依赖仅存在于测试目标。

以下旧运行属于夹具诊断，不计作生产缺陷或修复证明：

- Qt5 RenderControl没有真实窗口焦点；布局首次polish之前读取导航点也会得到过时位置。
- owner使用WA_DontShowOnScreen时，Qt5可报告focusWidget但丢失后续字符；改用offscreen真实窗口、WA_ShowWithoutActivating和零透明度后恢复实际分发。
- target位于x20、宽181，而普通父QWidget宽200时，Native会裁掉超出的1px，原版Item默认不裁剪。禁用Tour的对照仍有相同52个物理像素差异；双方无视觉父宽改为250后，目标尺寸和比较范围不变即可完全一致。
- API动作后尚未polish时，QML卡片仍为初始padding高度；相应早期报告保留，但稳定状态查询会在事件循环之后比较。

Qt5关闭Popup后将焦点给window.contentItem；Qt6会恢复此前活动控件。这已用单后端进程验证，并与[Qt5源码](https://github.com/qt/qtquickcontrols2/blob/v5.15.2/src/quicktemplates2/qquickpopup.cpp)和[Qt6源码](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quicktemplates/qquickpopup.cpp)中的finalizeExitTransition核对。候选按各版本行为处理。

## 红基线与归档

build/tour-production-before-api/manifest.json冻结最初生产ETour.cpp、EData.h、两份Gallery文件和两Qt库的SHA。原始ETour.cpp仍在build/tour-before/ETour.cpp。后续旧头快照位于build/tour-baseline-headers，含匹配旧库的原Tour头和Button ABI更新前的basic头。

最新有效旧生产140×8矩阵共1120帧，八个进程都保留raw exit1。每轴图像有128/140不一致、状态有6/140不一致；12个派生元属性缺失使总验收140/140失败，不能将总失败数说成图像失败数。见build/tour-valid-full-before5/6-matrix.json。238项扩展API旧生产两Qt各238项失败，报告见build/tour-behavior-extended-old-production5/6-matrix.json。

原始resolver-owner、旧槽destroyed回调的实际崩溃，以及执行中的std::function被自身setter提前析构的红证据均已保留。新Button通知接入之后，未经保护的Tour按钮配置在两Qt六种删除场景全部真实崩溃；修复在每个可能触发用户回调的步骤后检查QPointer，并停止失效的后续访问。不能把旧程序偶尔未崩溃当成安全证明。
