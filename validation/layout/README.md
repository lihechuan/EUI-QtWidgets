# 布局成对验证

## Gallery 属性表

`gallery_api_resize` 在中文和英文导览属性页上分别将窗口宽度依次调到 997、540、760、1280、540、997 像素。每次调整后，检查表格和视口的宽高一致，内部滚动条没有多余的滚动范围。窗口缩小时曾经会裁掉末行，放大时则可能留下大块空白。现在在滚动区完成宽度调整后，按最新的视口宽度重新计算行高。

Windows 的 Qt 5.15.2、Qt 6.8.3 和 Debian 12 虚拟机的 Qt 5.15.8 均通过上述检查。另在 Windows 分别检查 152 个属性页，每页覆盖中文浅色和英文深色两种显示方式及六次宽度调整。每版共 1,824 次布局检查、27,708 行内容检查，未发现内容截断。

## ESpace

`space_parity original-import-directory output-directory [case-filter]` 对照原版 ESpace 的子项几何、显示状态、自然尺寸和原始填充比例。两套 Qt 各 78 项通过：74 项成对场景与 4 项保留原生 QBoxLayout 扩展的对照。覆盖默认/横纵/换行与取消换行、纵向限制高度、起点/中间/末端/stretch、单独横纵间隔、填充/0/超范围比例、空/单个/隐藏/零宽子项、宽度/间隔/子项尺寸/显示/删除/填充/stretch/方向动态切换，以及显式拉伸因子和固定 spacer 项。

`space_images original-import-directory output-directory [case-filter]` 保存明暗主题下 24 组成对整图，覆盖换行、纵向换列、拉伸、字符串分隔符及其层叠、填充、末端对齐和奇数高度。Qt 5 使用公开 QQuickRenderControl 按实际 DPR 抓图，Qt 6 使用 grabToImage；后台运行且每通道差值容差为 1。

修复取消换行后错误压缩子项、纵向有限高度不换列、stretch 未拉伸、默认纵向对齐及自然尺寸过时；原始 fillRatio 保留有限输入值，实际布局再限制到 0–100，非有限输入沿用原有 100 回退。保留显式拉伸因子及原生 spacer 项的 QBoxLayout 语义。分隔文字使用原版默认字号，并在按需创建的透明绘制层中位于内容之上；额外绘制层不接收鼠标事件。

两套 Qt 的标准缩放均 24/24 整图通过，125%、150%、200% 均为 22/24。剩余两项为明暗主题下奇数高度子项居中：QML 可使用半像素，普通 QWidget 几何为整数；当前采用标准整数舍入，未隐藏高 DPI 整图失败。任意图形效果、更多高度随宽度变化的控件、复杂生命周期和可访问性仍未完整验收，字符串之外的 Component 分隔符尚未提供对应接口。

调用方回归：两套 Dock 各 48 项、Breadcrumb 各 50 项及完整基础外观各 2,408 项全部通过。主库和 Gallery 构建通过。未将这些样本推导为所有布局或 FloatButtonGroup 的完整验收。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/space-accepted-qtN/report.json`：78 项。
- `build/space-images-accepted-dprS-qtN/report.json`：24 张整图，S>1 时保留两项失败。
- `build/dock-after-space-qtN/report.json`、`build/breadcrumb-after-space-qtN/report.json`：48/50 项调用方回归。
- `build/appearance-space-final-qtN/report.json`：2,408 项。
- `build/space-baseline-corrected-qt6/report.json`：修复前 58 项有 22 项失败。
- `build/space-expanded-before-default-qt6/report.json`：默认纵向对齐与原始填充比例修复前 74 项有 6 项失败。
- `build/space-images-first-qt6/report.json`：分隔字体/层叠及奇数几何修复前 24 项有 6 项失败。

## ERow / ECol

`row_parity original-import-directory output-directory [case-filter]` 使用真实 ERow/ECol QML 与原生 Widgets 行列比较。两套 Qt 各 55 项通过，布局逻辑坐标误差限为 `1e-6`，另检查 QWidget 实际几何符合整数舍入。覆盖换行、横纵 gutter、六种 justify、顶部/居中/底部对齐、offset/push/pull、零跨度、零行宽、隐藏/空行、子项删除与尺寸动态变化；13 个 viewport 值覆盖 768/992/1200/1920 断点的前后与边界，验证规则累积、规则清除、窗口默认宽度、窗口缩放、重新挂载、显式 viewport 覆盖和恢复默认。另有两项使用实际 ECol 内容布局及其动态高度。

修复默认响应式断点错误使用行宽，以及零跨度或零行宽后仍保留旧 QWidget 列宽。默认 viewport 现在采用顶层窗口宽度，窗口缩放或重新挂载后刷新布局；显式 viewport 继续优先。

`row_images original-import-directory output-directory [case-filter]` 保存明暗主题下 28 组成对整图，实际 ECol 内有颜色子项，覆盖换行、gutter、偏移、对齐、零跨度及奇数宽度。标准缩放两套均 28/28；125%、150%、200% 分别为 18/28、16/28、18/28，保留所有失败图。Qt 5 使用实际 DPR 的 QQuickRenderControl，Qt 6 使用 grabToImage，单通道容差维持 1。差异集中于分数位置/尺寸：例如 offset 第一列逻辑 x 为 12.5，两边逻辑值一致，QWidget 实际 x 为 13，在 200% 下产生一个物理像素偏移。

这些检查未覆盖所有属性组合。ECol 超范围原始值存储、更多响应式数据类型、复杂重挂载/生命周期、原生最小最大尺寸约束和分数坐标绘制仍待验收；没有将布局坐标通过等同于全部高 DPI 画面通过。ECol 不在 152 项 Gallery 清单中，作为 ERow 的直接依赖一起验证。

证据：

- `build/row-before-expanded-qt6/report.json`：修复前 50 项有 6 项失败。
- `build/row-accepted-qtN/report.json`：当前 55 项均通过，N 为 5/6。
- `build/row-images-dprS-qtN/report.json`：S 为 1/1.25/1.5/2，整图及失败统计如上。
- 新增验证对象的 Ninja 头文件依赖已确认有效，未复用缺少依赖的旧对象。

## EFlex / EFlexItem

`flex_parity original-import-directory output-directory [case-filter]` 对照子项可见性、精确逻辑几何、实际 QWidget 整数几何、自然尺寸和 heightForWidth。两套 Qt 各 58 项通过，覆盖横纵方向、反向、换行、主轴/交叉轴分布、padding、横纵 gap、空/隐藏/单个/零尺寸、grow/shrink/basis/min/max/权重/order/alignSelf/混合子项及动态修改、删除和切换。普通内容提供稳定 implicitWidth/implicitHeight，避免将 QML 拉伸后的高度再次用作固有高度；只设置 width/height 的原版反馈行为仍需单独处理，不能从本组通过推导其正确。

修复换行自然尺寸忽略当前宽高；非换行主轴仍报告自然总长，换行交叉轴按实际空间测量。EFlex 直接提供布局自然 sizeHint，避免 QFrame 将测量结果再按无限宽度改写。弹性项目的几何保留小数到 euiLayoutRect，实际 QWidget 尺寸向上取整以匹配标准缩放边缘。Gallery 两份 API 文本同时更新 EFlex/ESpace 的 sizeHint 声明。

`flex_images original-import-directory output-directory [case-filter]` 保存两套各 30 组明暗整图，包含动态修改溢出内容颜色。标准缩放 30/30；125%、150%、200% 均 22/30，保留弹性小数宽度、分布和奇数高度居中的 8 项失败，不扩大每通道 1 的容差。

超出 EFlex 的子项按需在父级补绘，补绘区域采用子项减去布局本体的区域，并保持与布局相邻的层叠顺序；没有超出内容时不创建额外绘制层。转发溢出区域的鼠标、滚轮、右键及提示事件；Qt 遍历子对象期间的重挂载/层叠变更延后到当前事件结束，避免破坏绘制遍历。窗口更新时同步重绘补绘区域，阻止自己再次触发重绘循环。

`flex_overflow output-directory` 两套各 18 项通过，覆盖溢出区域悬停/按下/点击、按下后移出释放、隐藏时穿透、兄弟层叠与 raise、布局移动和重挂载、点击时删除子项/布局、滚轮/右键/提示、空闲不持续重绘和内容更新能触发补绘。输入通过后台 offscreen QWindow 发送；两窗口均保留后台 backing store，避免 Qt 5 在 DontShowOnScreen 窗口间移动鼠标时丢失模拟输入。

仍未完成：分数坐标的逐像素绘制、任意层级的非裁切祖先/完全位于布局外的持续内容更新、复杂图形效果、原生 spacer/最小最大尺寸扩展、拖放/触摸/可访问性及无稳定固有尺寸内容。当前只接入 EFlex，未宣称 ESpace/ERow 的全部溢出行为同时解决。

证据：

- `build/flex-baseline-corrected-qt6/report.json`：修复前 58 项有 9 项自然尺寸失败。
- `build/flex-images-first-qt6/report.json`：修复前标准整图有 6 项失败。
- `build/flex-overflow-before-qt6/report.json`：溢出交互修复前 9 项有 8 项失败。
- `build/flex-overflow-idle-qt6/report.json`：空闲重绘回归修复前有 1 项失败。
- `build/flex-final-qtN/report.json`、`build/flex-overflow-final-qtN/report.json`：当前 58/18 项均通过。
- `build/flex-images-final-dprS-qtN/report.json`：四档 DPI 整图，N 为 5/6，S 为 1/1.25/1.5/2。
- `build/space-after-flex-qtN/report.json`、`build/row-after-flex-qtN/report.json`：共享源文件的 78/55 项回归。
- `build/appearance-flex-final-qtN/report.json`：两套各 2,408 项完整基础外观通过；主库和 Gallery 均构建通过。

## ESplitter / ESplitterPanel

`splitter_parity original-import-directory output-directory [case-filter]` 两套各 38 项布局通过，覆盖横纵方向、默认前部自然尺寸与末部填充、指定/百分比尺寸、最小最大/百分比约束、固定面板、空间不足、空/单个/隐藏/零尺寸、handle 尺寸、折叠/恢复/无权折叠、动态尺寸/约束/父尺寸/方向/显示和删除。Qt 5 的 SplitView 在空间不足时保留前部 preferred size，Qt 6 则先为后部 minimum size 预留空间；分别按本机对应 Qt 的真实原版结果对齐。

修复 QSplitter 按比例分配全部面板、默认内容边距与最小尺寸、百分比不随父尺寸更新、方向切换未刷新、末面板折叠不能留下原版空白等差异。ESplitterPanel 新增 resizable、原始尺寸/约束 getter 和 sizeUpdated；ESplitter 的 resizePanels、collapsePanel 与 resizeStart/resized/resizeEnd/collapsed 对应原版操作及通知。`resized` 对应 QML `resize`，避免遮蔽 QWidget 的 resize 重载。实际面板几何与原生 QSplitter 状态同步，普通 QWidget 子项仍使用原生路径，直接将面板放入原生 QSplitter 的既有尺寸/约束路径也保留。

`splitter_input` 两套各 8 项成对鼠标拖动通过：横纵、实时/延后、正负移动，核对拖动中和结束的三块面板几何、resizeStart/resized/resizeEnd 次数/索引/尺寸参数及 sizeUpdated 次数/值。原版延后拖动不发中间 sizeUpdated，已按实测对齐；本机 Qt 事件返回后再通知 sizeUpdated，避免回调直接删除布局时打断尺寸处理。

`splitter_collapse` 两套各 8 项通过，覆盖两侧、横纵、分隔条内外的按钮完整点击范围及点击后再恢复，并比较 collapsed 通知。折叠按钮复用 ETextButton 交互，handle 仅扩大事件/绘制范围并通过 mask 保留实际分隔条宽度，不增加面板，不改变子项顺序。

`splitter_guards output-directory [case]` 两套各 17 项通过，覆盖非法索引、非有限/极大正负增量、最小最大夹取、禁止调整、折叠权限/恢复、基类读回尺寸、原生 QSplitter 与普通 QWidget 扩展、箭头不改变面板数及空闲不重绘循环。另各 4 项独立进程覆盖 resizeStart、sizeUpdated、resizeEnd、collapsed 回调中删除拥有者；窗口输入在 offscreen 后台执行，避免 Qt 5 QWidget 级模拟鼠标移动不投递的测试差异。

`splitter_images original-import-directory output-directory [case-filter]` 两套四档 DPI 各 50 组成对整图全部通过，单通道容差维持 1。覆盖明暗主题、横纵方向、handle 尺寸、两侧按钮/折叠恢复、悬停/按住/实时和延后拖动、透明面板下的主色 0.6 透明度指示条，以及 min/max。启用 Qt Quick Controls 的桌面 hover 行为并检查真实按下状态，Qt 5 在 QQuickRenderControl 的实际 DPR 窗口中重放输入，防止移入抓图窗口后丢失 pressed 状态。失败基线图和当前修正图均保留。

仍待验收：带小数的百分比/坐标、任意动态插入顺序和隐藏面板相邻拖动、约束改变与拖动交错、原生 QSplitter 基类指针在末面板留白/极端约束下的全部读写路径、复杂自定义面板尺寸和更多重入/生命周期。通过的 50 组画面不等同于所有属性组合和平台已完成。

证据：

- `build/splitter-baseline-qt6/report.json`：修复前 29 项有 27 项布局失败。
- `build/splitter-input-baseline-qt6/report.json`：修复前 8 项拖动全部失败。
- `build/splitter-collapse-before-qt6/report.json`：修复前 4 项按钮外侧点击失败。
- `build/splitter-images-before-qt6/report.json`：修复前 38 项画面有 10 项失败。
- `build/splitter-images-transparent-before-qt6/report.json`：透明面板下 4 项指示条失败。
- `build/splitter-final-qtN/report.json`、`splitter-input-final-qtN`、`splitter-collapse-final-qtN`、`splitter-guards-final-qtN`：38/8/8/17 项。
- `build/splitter-safety-final-delete-CASE-qtN/report.json`：CASE 为 start/size/end/collapse。
- `build/splitter-images-full-dprS-qtN/report.json`：S 为 1/1.25/1.5/2，各 50 项。
- `build/space-after-splitter-qtN/report.json`、`row-after-splitter-qtN`、`flex-after-splitter-qtN`、`flex-overflow-after-splitter-qtN`：78/55/58/18 项共享布局回归；标准画面另为 24/28/30 项，均通过。
- `build/appearance-splitter-full-qtN/report.json`：完整基础外观两套各 2,408 项通过；当前主库和 Gallery 构建通过。

## 本机依赖记录

新布局验证目录、原版参考库目录和旧 Dock 验证目录的 CMake `/showIncludes` 前缀存在乱码，导致 Ninja 没有记录头文件依赖。已修正本地构建缓存并清理重建对应目标，验证 Ninja 对布局对象、Dock 对象记录了数百项有效头文件依赖。Widgets 主库以及当前 Icon/Link/Appearance 验证原已有正确依赖；其余旧验证目录须在使用前检查，不能直接复用可能过期的对象。

原版两套 euiplugin 均已完整重建，导入目录中的 DLL 与主产物 SHA-256 一致。参考库重建后，当前 78/24/48/50/2,408 项均已重新运行。此处理只修改本机生成文件和构建脚本，没有改动原 EUI 的产品代码。
## EScrollbar

`scrollbar_parity imports output [case-filter]` 两套 Qt 各 20 项通过，比较上下/左右位置、范围、全部 scrolled 参数序列和 endReached 顺序。覆盖空/小/等大/横纵内容、正常/超范围滚动、距离阈值、重复与离开后重入、父尺寸/内容尺寸/内容替换、隐藏恢复，以及 scrolled 和 endReached 回调中再次滚动。通知现在仅随真实位置变化发出，并在回调之后计算边界，保留原版的重入顺序。

`scrollbar_input` 两套各 8 项，覆盖横纵、正常/极小视口、滑块拖动和轨道点击，核对按下状态及拖动中/释放后的位置。可用长度不足时，最小滑块限制到可用长度的 90%；交互与绘制共用滑块几何，轨道点击按原版移动到指针位置，横向滚动条保留交叠处的上层顺序。

`scrollbar_opacity` 两套各 41 项：40 张明暗主题固定透明度帧加 1 项立即移入/移出回归。原版帧通过关闭 Behavior 并固定内容 opacity，原生侧暂停真实 QVariantAnimation 并设置 0/30/60/90/120 ms；核对 120 ms 线性过渡、悬停/按住/离开/禁用和另一方向滚动条的活动透明度。Qt 5 禁用后清除悬停，Qt 6 保留本机参考行为。此检查验证固定帧和参数，不代表所有实际帧调度/滚动惯性已经验收。

`scrollbar_safety output mode` 各 5 个独立进程通过：scrolled、endReached、横纵拖动回调中删除窗口，以及交替调用 setAlways 100 次。修复刷新期间改变子对象层叠顺序导致遍历失效；同一组场景切换的整图进程也正常退出。验证脚本运行前移除同路径旧 report.json，并同时检查进程退出码和新报告。

`scrollbar_images` 两套四档 DPI 各 26 张整图通过，单通道容差维持 1。覆盖明暗、横纵、极小视口、小/等大内容、滚动到中间/末端、遮罩/小遮罩/零遮罩、always 和禁用。未完整覆盖：可配置 minSize/maxHeight、单方向遮罩、负 distance 原始值、RTL、触摸/惯性/滚轮与键盘的全部路径、更多原生 QAbstractScrollArea 及生命周期组合。

证据：

- `build/scrollbar-accepted-qtN/report.json`：20 项。
- `build/scrollbar-input-accepted-qtN/report.json`：8 项。
- `build/scrollbar-opacity-accepted-qtN/report.json`：41 项。
- `build/scrollbar-safety-MODE-qtN/report.json`：MODE 为 scrolled/end/drag-vertical/drag-horizontal/always。
- `build/scrollbar-images-accepted-dprS-qtN/report.json`：S 为 1/1.25/1.5/2，N 为 5/6，各 26 项。
- `build/scrollbar-reenter-before-qt6/report.json`：重入修复前，4 项中有 2 项通知顺序失败。
- `build/scrollbar-opacity-before-qt6/report.json`：动画实现前 40 项失败。
- `build/scrollbar-exit-debug6-qt6.log`：多场景崩溃定位到 setAlways 的子对象遍历；`scrollbar-iteration-fixed-qt6` 及上述最终整图进程退出正常。

## EFieldset

`fieldset_parity imports output` 两套各 16 项通过：15 项成对状态/信号/返回值检查，以及 1 项 toggled 回调删除控件。新增 toggle()，仅当 enabled 且 toggleable 时切换并报告 collapsed；直接 setCollapsed 不再冒充用户切换通知。标题点击复用同一入口。

修复原生 QGroupBox 内容边距叠加组件布局边距造成内容高度为 0；样式/字体变化后仍维持组件内容边距。标题背景使用固定的主题面板色与直角矩形，主题刷新同步更新；宽标题按原版保留自然宽度，通过现有溢出绘制/输入层显示在组件之外。不透明标题从圆角背景的绘制区域排除，避免分数 DPI 下的裁剪取样差异。Gallery 两份公开 API 文本同步加入 toggle()。

`fieldset_images imports output [case-filter]` 两套四档 DPI 各 30 张整图通过，同时比较自然高度。覆盖明暗、默认/可折叠/折叠/禁用、空标题/空内容、长标题/窄宽度、自定义边距、悬停/按住，以及主题、标题、折叠和恢复的动态修改。原生颜色块明确声明不透明，与参考 Rectangle 的实际属性一致；每通道容差仍为 1。

证据：

- `build/fieldset-before-qt6/report.json`：最小信号基线 9 项有 8 项失败。
- `build/fieldset-accepted-qtN/report.json`：16 项。
- `build/fieldset-images-accepted-dprS-qtN/report.json`：四档 DPI 各 30 项。
- `build/fieldset-images-fonts-before-qt6/report.json`：内容与长标题修复前的完整画面失败保留。
- `build/fieldset-opaque-title-dpr1.25-qt6/report.json`：最终明确排除标题前，30 项中仍有 6 项圆角失败；最终报告全部通过。

任意多内容布局、更多继承的 QGroupBox 配置、复杂重挂载/删除和其他平台未完整验收；没有把当前样本通过标记为完整组件等价。

共享回归：两套 ESpace 78、ERow 55、EFlex 58、溢出输入 18、Splitter 38/8/8/17 均通过；最终主库和 Gallery 构建通过，完整基础外观各 2,408 项通过（`build/appearance-scrollbar-fieldset-accepted-qtN/report.json`）。

## EFocusTrap

`focus_trap imports output` 两套各 54 项通过：25 个成对场景各比较焦点/返回值与自然尺寸，另有 4 个原生扩展/生命周期检查。覆盖前进/后退与首尾循环、从外部进入、隐藏/禁用父级、可聚焦父项及 focus proxy、停用/禁用/隐藏根、空/全隐藏子项、真实 Tab/Shift+Tab、子项 raise、父布局中手动子项尺寸变化、显式 QWidget::setTabOrder，以及切换焦点时删除控件。

补齐公开 focusNext(reverse)，停用/禁用时返回 false；焦点遍历跳过可聚焦父项内部的子项，保留原生显式 Tab 顺序并避免 raise 改变焦点顺序。键盘循环在空集合时仍消费 Tab，防止退出活动约束区；停用时继续原生键盘遍历。默认内容边距与间距归零；使用原生布局时沿用布局自然尺寸，手动子项采用包含隐藏子项的几何包围盒，移动/缩放/增删后通知父布局重新测量。Gallery 两份 API 文本同步。

证据：

- `build/focus-trap-before-qt6/report.json`：原实现 28 项有 18 项失败。
- `build/focus-trap-expanded-first-qt6/report.json`：空集合键盘/隐藏根/动态自然尺寸回归的失败基线。
- `build/focus-trap-order-before-qt6/report.json`：raise 和显式原生 Tab 顺序修复前的两项失败。
- `build/focus-trap-accepted-qtN/report.json`：54 项全部通过，N 为 5/6。
- `build/image-viewer-focus-trap-final-qtN/report.json`：直接调用方各 180 项整图/行为回归。
- `build/image-viewer-focus-trap-guards-final-qtN/report.json`：直接调用方各 11 项，含连续 Tab 约束及关闭后焦点恢复。

主库和 Gallery 两套构建通过。复杂焦点代理链、嵌套约束区与原生窗口、触摸/可访问性和其他平台尚未完整验收；上述检查没有将本组件标记为完全等价。

## EStaggeredLayout / MasonryLayout

`masonry_parity imports output [case-filter]` 两套各 31 项通过：25 项成对布局和 6 项原生扩展。覆盖单/多/超上限列数、正/零/负间距、零/极小/奇数行宽、隐藏/零高度/空/单子项、动态宽度/高度/显隐/列数/间距/删除/插入、零高度恢复和原生 heightForWidth；同时核对精确逻辑几何、QWidget 实际舍入和自然高度。原生扩展验证内容边距、显式自动列和列宽、takeAt/非法索引及 spacer。

修复隐藏和零高度子项仍占位、负间距未正确归零、空间不足时强制保留 1 像素列宽、显式列数未限制到 64，以及 addItem/takeAt 后布局未失效；内容边距纳入排列和高度测量。Gallery API 文本同步新增 setSpacing(int)。Qt 5 的 QLayout::setSpacing 非虚函数，派生接口直接调用时归零负值；Qt 6 同签名也覆盖虚接口。Qt 5 通过基类设置负间距的全部路径尚未验证。

`masonry_images` 两套四档 DPI 各 24 张整图，22/24 通过。失败始终为明暗主题的 301 像素宽度：逻辑列坐标为小数，Widgets 实际位置取整数导致 2 项边缘差异；失败图完整保留，不扩大容差。其他覆盖列数、间距、隐藏/零高度、极小宽度及动态显隐/高度/列数/颜色。

默认列数兼容性选择仍待用户回复：原版默认 3 列，Widgets 当前默认按 180 像素列宽自动计算。本批保留当前默认及显式 setColumns(0)/setColumnWidth() 扩展，尚未修改待确认行为。更多 fractional heightForWidth、原生最小最大尺寸、复杂生命周期/重入和任意变换/溢出交互仍待验收。

证据：

- `build/masonry-before-qt6/report.json`：原实现 19 项有 7 项失败。
- `build/masonry-accepted-qtN/report.json`：31 项，N 为 5/6。
- `build/masonry-images-dprS-qtN/report.json`：S 为 1/1.25/1.5/2，每份 24 项保留 2 项失败。

主库和 Gallery 两套构建通过；未将当前样本解释为该组件完整等价。

## EAppBar

`appbar_parity imports output` 两套各 18 项通过：默认窗口标题跟随、动态窗口标题、显式标题脱离绑定、显式空标题、明暗主题四种默认颜色，以及普通/最大化/全屏下的最大化图标与辅助名称。测试通过 QML JavaScript 赋值模拟公开属性修改，并将两侧语言统一为 en_US；C++ setProperty 没有移除 QML 原有绑定造成的初版失败不属于产品差异。

`appbar_images` 两套四档 DPI 各 46 张整图通过，覆盖标题/长标题/空标题、图标、单/双/隐藏操作项、三种窗口按钮显隐、无按钮、颜色、窄宽度、自定义高度、各按钮悬停/按住、禁用及动态标题/按钮。修复不同高度操作项的顶部对齐、40 高度被强制固定，以及窄标题栏窗口按钮溢出；复用现有 LayoutOverflow 按需补绘和转发输入。显式空 QString 标题不再重新绑定窗口标题，全屏按钮辅助名称使用 Restore。

`appbar_input` 两套各 8 项真实窗口输入通过：最小化、最大化、恢复、双击、禁用最大化后的双击、关闭、窄标题栏溢出区域的最小化按钮及禁用控件。offscreen 下仅检查窗口状态与关闭信号，不宣称实际系统拖动已验证。

`appbar_safety output mode` 两套各 4 个独立进程通过普通关闭、closeRequested 回调中删除标题栏、删除窗口，以及回调重新挂载到另一窗口后关闭新的窗口。修复前 delete-bar 触发进程退出码 -1073740940；发出信号后增加 QPointer 存活检查，保留回调后的当前窗口语义。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/appbar-behavior-accepted-qtN/report.json`：18 项。
- `build/appbar-images-accepted-dprS-qtN/report.json`：46 项。
- `build/appbar-input-accepted-qtN/report.json`：8 项。
- `build/appbar-safety-MODE-qtN/report.json`：MODE 为 close/delete-bar/delete-owner/reparent。
- `build/appbar-images-first-qt6/report.json`：46 项有 6 项失败。
- `build/appbar-behavior-corrected-before-qt6/report.json`：空标题与全屏辅助名称修复前 2 项失败。

两套主库/Gallery 构建通过。Mac 按钮样式、系统级拖动、任意重挂载和操作组件生命周期、可访问性全部路径及其他平台未完整验收；当前样本不等于全组件完成。

## EDivider

`divider_images imports output` 在 Qt 5 和 Qt 6 的 100%、125%、150%、200% 缩放下每档通过 126/126 项，覆盖两种主题下的 63 个变体。文字可用宽度小于等于零时隐藏标签，扩大宽度后恢复。

覆盖实线、虚线、点线、双线、四种阴影线、none/hidden/未知样式，整数及分数线宽，横竖方向，文字三种位置、长文字、省略、多行、行内富文本、粗体、自定义颜色、负间距归零、自定义内容、透明度、动态文本/字体/宽度/方向/内容尺寸及内容移除。原生宿主使用 EContainer，保留项目已有的跨边界绘制能力。截图宿主的物理尺寸保持整数，避免 grabToImage 的非整数画布高度缩放干扰控件本身的取样。

修复了细线抗锯齿、Canvas 纹理在分数 DPR 下未缩放到完整逻辑矩形、Qt 5 分数线宽的中心锚点、内容与文字宽度共同决定的留白、内容半像素定位、内容尺寸变化后的重新布局，以及实线应当覆盖文字边缘的绘制顺序。文字复用 EText；共享 EText 的不换行富文本省略与单行限制复用已有 buttonRichText 处理，保留普通复杂文档路径。内容外层的位移效果保留内容自身已有的 graphicsEffect。

`divider_safety output mode` 每套 10 项通过：external-delete、internal、internal-lines、internal-layer、repeat、reenter、delete-owner、ancestor、resize-delete-owner、accessibility。覆盖内容外部销毁后恢复文字、拒绝内置子对象、重复设置、销毁时重入/删除控件、祖先保护和几何回调删除控件。无障碍角色为 Separator，名称绑定到 text。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- 旧版 `build/divider-images-accepted-dprS-qtN/report.json` 记录了修复前的两项零宽度溢出。
- `build/divider-safety-MODE-qtN/report.json`：10 个独立模式均通过。
- `build/text-fallback-divider-final-qtN/report.json`：8 项复杂富文本兼容检查通过。
- `build/appearance-divider-final-qtN/report.json`：完整 2408 项既有外观回归通过。
- 修改前的细双线差异见 `build/divider-images-before-qt6/light-double-*`；内容外部销毁及内置线层误用的失败记录见 `build/divider-safety-before-qt5/report.json` 和 `build/divider-lines-before-qt6/report.json`。

本组未覆盖任意 QWidget 宿主上的越界绘制、全部自定义内容、旋转或硬件渲染后端。

## EToolBar

模型模式的 `toolbar_images imports output` 在 Qt 5.15.2 与 Qt 6.8.3、100%/125%/150%/200% 下，每档 74 项全部通过。覆盖空模型/空条目、普通及带图标按钮、三档尺寸、左右和居中对齐、不同位置的分隔项、选中/禁用、溢出和极窄宽度、短/高/奇数高度、富文本及动态宽度、字体、尺寸、文字显示。截图同时检查自然尺寸、可见数量及溢出按钮显示状态。Qt 5 的悬停和按住状态在 RenderControl 捕获时重放，并断言状态一致。

分隔项保留原版的禁用按钮外观和内部竖线；只有实际溢出时才移除尾部分隔项。居中保留分数位置，按钮通过共享私有 paintButton 路径补画越过自身边界、仍在工具栏内部的像素。没有为工具栏复制一套按钮绘制算法。原生按钮继续接收真实输入，保留 QToolBar 的 addAction/addSeparator 模式；模型模式以 setModel 进入。

`toolbar_parity imports output` 每套 31 项通过：返回值/命令值、勾选、禁用、分隔项、隐藏与空条目、处理函数及异常、回调替换模型、QAction 触发/动态状态/销毁、非法索引、溢出菜单数据、无障碍名称、语言切换、真实快捷键（包括溢出和禁用），以及 EConfigProvider 的尺寸继承、显式尺寸、动态切换与禁用。测试统一 en_US；直接语言切换后匹配原版的 zh 文本，避免系统语言与 ELocale 默认语言不同产生伪差异。快捷键检查要求启用时准确触发一次，禁用时零次。

`toolbar_focus imports output` 每套 14 项通过：正反向移动、循环、跳过禁用/分隔项、溢出按钮、空模型、禁用、真实方向键和点击。

`toolbar_safety output mode` 每套 10 项通过：command-delete、handler-delete、action-delete、action-replace、model-delete、model-reenter、refresh-delete、refresh-reenter、legacy-actions、action-destroy-reload。模型替换先转移旧控件/快捷键列表，再解除父子关系并销毁；回调更新模型后旧一轮操作退出。刷新期间检测销毁或模型修订，并在必要时处理新模型。Qt 5 在销毁回调中删除工具栏的重复销毁问题有独立回归。QAction 销毁后公开模型中的 action 指针归零。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/toolbar-images-accepted-dprS-qtN/report.json`：74 项。
- `build/toolbar-behavior-accepted-qtN/report.json`：31 项。
- `build/toolbar-focus-accepted-qtN/report.json`：14 项。
- `build/toolbar-safety-MODE-qtN/report.json`：10 个独立模式。
- `build/toolbar-images-before-dpr1-qt6/report.json`：首轮 58 项中的 12 项差异；修改后的扩展矩阵不缩减原有断言。
- `build/toolbar-safety-before-model-delete-qt6`、`build/toolbar-safety-before-model-reenter-qt6`、`build/toolbar-refresh-delete-before-qt6` 对应进程分别非法访问/栈溢出；Qt 5 额外重复销毁堆栈见 `build/toolbar-model-delete-debug-qt5.log`。
- 字体继承缺陷的失败报告为 `build/toolbar-images-font-dpr1-qt6/report.json`；配置尺寸失败为 `build/toolbar-provider-before-qt6/report.json`。

更复杂模型值转换、QAction 的更多宿主集成、快捷键冲突、窗口变换及硬件后端仍待验收。ESize 显式设置按项目惯例阻止 provider 覆盖；原生 disabled 扩展和 moveFocus 的零方向校验保留。

EToolBar 共享绘制改动后的完整既有外观矩阵亦在两套 Qt 全部通过：`build/appearance-toolbar-final-qtN/report.json` 各 2408 项。该矩阵保护其他 43 类已有场景；不替代上列工具栏专项交互验收。
