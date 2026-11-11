# 菜单弹层验证

`menu_parity original-import-directory output-directory [case-filter]` 成对创建原版 EDropdown 与 Widgets 下拉菜单。原版 QQuickView 使用透明且不接收焦点的窗口，Widgets 使用隐藏窗口，软件渲染、DPR 1。

矩阵为明暗主题、普通/反色、上下两个方向、正常/首项悬停/分隔/勾选项悬停/图标/长文本六种输入，共 48 个场景。比较面板尺寸、内容、圆角和相对所属窗口的位置；原版整窗截图裁出面板，Widgets 面板与所属窗口背景合成，保留圆角下方按钮的真实底色。每通道允许 1 个色值的透明合成取整差，报告同时保留原始像素差数和最大差值。

`EUI_MENU_EDGE=1` 将锚点移至所属窗口上下右边缘，另有 48 个场景；`EUI_MENU_MAX_HEIGHT=90` 限制菜单高度以检查内容裁切。是否通过以对应 report.json 为准，不能由普通矩阵推导边缘、限制高度、子菜单、箭头或任意尺寸已经通过。

Qt 5 / Qt 6 普通扩展矩阵及窗口边缘矩阵均各 48/48 通过，报告位于 `build/menu-expanded-final-qt5` / `qt6` 与 `build/menu-edge-final-qt5` / `qt6`。原有菜单、下拉和菜单栏交互检查均通过，见 `build/menu-legacy-final-qt5.log` / `qt6.log`。


限高矩阵设置 `EUI_MENU_MAX_HEIGHT=90` 与 `EUI_MENU_INTERACTION=1`，两套 Qt 均为 56/56 通过，包含禁用项跳过、选中项滚入可见区及点击命令；结果在 `build/menu-scroll-direct-final-qt5` / `qt6`。

`inline_menu_parity original-import-directory output-directory [case-filter]` 检查 EMenu 的纵向、横向、折叠三种布局与正常、选中、悬停、分支展开四种状态，覆盖明暗主题。每场景另检查点击选中和禁用项不响应，共 72 项。`EUI_INLINE_HEIGHT=45` 检查奇数行高；`EUI_INLINE_GROUP=1` 增加分组标题和分组子项；`EUI_INLINE_WIDTH=260` 检查横向省略按钮。分组和窄宽度矩阵在两套 Qt 均为 72/72 通过，画面逐像素一致，报告为 `build/inline-menu-group-fixed-qt5` / `qt6`、`build/inline-menu-width-fixed-qt5` / `qt6`。默认及奇数行高的较早矩阵在 `build/inline-menu-anchor-qt5` / `qt6` 和 `build/inline-menu-odd-anchor-qt5` / `qt6`；最终新增省略按钮复用后还需合并复跑。

菜单箭头、滚轮、嵌套弹层、完整展开/折叠动画与任意自定义内容仍待扩展，以上结果不等于全部菜单完整还原。


## 合并复跑与菜单栏、MegaMenu

`build/navigation-accepted-qt5.json` / `qt6.json` 记录本批最终合并结果，两套 Qt 各 576/576 项通过。分项报告使用 `build/navigation-accepted-名称-qt5` / `qt6`：`popup`、`edge`、`scroll` 分别 48、48、56 项，`inline`、`odd`、`group`、`width` 各 72 项，`bar` 为 52 项，`mega`、`mega-narrow`、`mega-odd` 各 28 项。默认、奇数行高、分组与窄宽度内嵌菜单均已在最终代码上重跑。

`menu_bar_parity` 检查菜单栏默认、首项激活、悬停、含子菜单项激活与按下五种状态，覆盖明暗主题；`EUI_BAR_POPUP=1` 另比较弹层尺寸、位置及内容。检查还覆盖跳过禁用项、方向键切换、命令点击与禁用项不响应。共 52 项，顶层画面逐像素一致；弹层允许圆角透明合成的每通道 1 色值差，报告保留原始差异。弹层与所属窗口真实背景合成，包含与菜单栏相交的顶部 4px。

`mega_menu_parity` 覆盖明暗主题、横纵两个方向与同样五种按钮状态；`EUI_MEGA_POPUP=1` 增加双列弹层与命令点击；`EUI_MEGA_COLUMN=90` / `181` 检查窄列和奇数列宽。每组 28 项，默认、窄列、奇数列宽均已通过。弹层比较包含标题留白、正文、禁用项、边框尺寸和四像素弹出间距。

原有菜单/下拉/菜单栏交互回归在两套 Qt 通过，最新日志为 `build/menu-legacy-after-bar-qt5.log` / `qt6.log`。以上范围未包含任意标题组件、所有嵌套层级、窗口关闭/重建的组合，继续按未验范围记录。


## Sidebar

`sidebar_parity` 比较明暗主题、普通/折叠/浮动/内嵌面板，包含选中、触发按钮悬停和分支展开，32 个画面及 64 个点击/禁用项检查。`EUI_SIDEBAR_SLOTS=1` 使用 45px 页头和 37px 页脚；配合 `EUI_SIDEBAR_ZERO_HEADER=1` 检查零高度页头；`EUI_SIDEBAR_LONG_TITLE=1` 检查标题省略。每组均为 96 项。

`EUI_SIDEBAR_OVERLAY=1` 覆盖左右侧与面板变体；`EUI_SIDEBAR_RESPONSIVE=1` 通过 600px 所属窗口进入覆盖模式；覆盖模式可与插槽开关组合。各 40 项，包含画面、命令点击、退出途中重开与最终关闭。覆盖模式复用 EDrawer，包含标题、关闭按钮、遮罩、留白与过渡；页头页脚使用原版整宽布局。软件渲染透明合成允许每通道 1 色值差，原始差异及超出容差的像素数均保留。

最终合并报告 `build/navigation-accepted-qt5.json` / `qt6.json` 现扩展至 **各 1080/1080 项通过**。Sidebar 分项为 `build/navigation-accepted-sidebar-qt5` / `qt6`、`sidebar-slots`、`sidebar-long`、`sidebar-zero`、`sidebar-overlay`、`sidebar-responsive`、`sidebar-overlay-slots`，后六项采用同样前后缀。原有插槽替换、响应式往返、关闭、父窗口销毁与 MegaMenu 回归在两套 Qt 通过；日志为 `build/sidebar-mega-legacy-layout-final-qt5.log` 和 `build/sidebar-mega-legacy-final-qt6.log`。Qt 5 父窗口销毁时，不再把带焦点的面板重新挂载到正在销毁的窗口，消除该路径崩溃。

生命周期采样并未覆盖所有过渡帧和插槽任意尺寸，Sidebar 不标记为任意输入下完整等价。


## Tabs

`tabs_parity original-import-directory output-directory [case-filter]` 比较明暗主题、line/card/border-card、上下左右四方向和普通/选择末项/悬停/焦点/整体禁用五种状态，共 120 个场景。内容为相同的 80px 自然高度色块，实际填充当前页区域；比较整图及自然宽高。`EUI_TABS_NATURAL=1` 启用自然尺寸断言。

`EUI_TABS_OPTION` 分别为 1（可关闭）、2（可编辑）、3（拉伸）、4（仅首项可关闭）、5（自定义标签内容）；`EUI_TABS_SIZE=0/2` 检查小/大尺寸。`EUI_TABS_NARROW=1` 将宽度缩至 220px，`EUI_TABS_EMPTY=1` 使用空模型，`EUI_TABS_LONG=1` 使用超长标签。默认与以上十组在 Qt 5 / Qt 6 均为 **1320/1320 场景逐像素一致，且自然尺寸一致**。汇总为 `build/tabs-accepted-qt5.json` / `qt6.json`，分项为 `build/tabs-accepted-名称-qt5` / `qt6`，名称包含 default、closable、editable、stretch、mixed、small、large、narrow、empty、label、long。

`EUI_TABS_INTERACTION=1` 使用独立的 `tabs_interaction` 入口，检查点击切换、禁用项不响应、方向键跳过禁用项、tabClicked、添加和关闭；两套 Qt 各 12/12 通过，报告为 `build/tabs-edit-interaction-qt5` / `qt6`。原有同步/异步切换守卫、过期回调、延迟加载、重排、移除与旧 addTab 接口回归仍保留独立日志，不由静态矩阵替代。

修正内容包括：完整导航宽度与 12px 内容间距；选中粗体的自然宽度；卡片、焦点、悬停和禁用颜色；关闭/添加按钮；自定义标签内容槽；窄宽滚动；长标签设计度量和完整字素截断。尚未覆盖任意拖动速度、任意字体/DPR、全部标签组件交互及所有连续中断组合，不标记为任意输入下完整等价。


## Anchor

`anchor_parity original-import-directory output-directory [case-filter]` 比较两套主题、竖排/下划线/横排与普通/滚动选中/悬停状态，共 24 场景；每个场景同时检查自然尺寸。`EUI_ANCHOR_LONG=1` 使用含组合字符和中文的长标签，`CUSTOM=1` 使用 70×48 的内容槽，`CUSTOM_RESIZE=1` 配合 CUSTOM 将内容自然高度改为 80；`EMPTY=1`、`NARROW=1`、`TALL=1`、`NO_MARKER=1` 分别检查空模型、60px 宽度、增加 80px 容器高度与隐藏标记。以上简写均带 `EUI_ANCHOR_` 前缀。

默认及七个扩展组在 Qt 5 / Qt 6 均为 **192/192 场景逐像素和自然尺寸一致**，汇总为 `build/anchor-accepted-qt5.json` / `qt6.json`，分项为 `build/anchor-accepted-名称-qt5` / `qt6`，名称包含 default、long、custom、custom-resize、empty、narrow、tall、no-marker。恢复左对齐、15px 水平留白、6px 内容槽上下留白、横排自然宽度和顶部对齐；长文本按设计度量和完整字素省略。

`EUI_ANCHOR_INTERACTION=1` 检查实际点击、信号、禁用项、非法索引、href、整体禁用、offset、双向动画及中途反向，滚动位置允许 1px 的原生整数位置取整差。保留动画的小数进度，仅写入滚动条时取整，避免反向累积截断误差。两套 Qt 均为 **150/156 通过**，报告为 `build/anchor-interaction-fraction-qt5` / `qt6`；使用准确 QQuickItem* 空指针重新验证的 build/anchor-interaction-typed-null-qt5 / qt6 仍为各 150/156。剩余六项为已确认的原版行为冲突：清空 target 后，原版保留旧 currentIndex，Qt 5 还会因只读 scrollable 的绑定更新顺序访问空对象；Widgets 会清除选中项。该差异等待处理原则选择，原版与 Widgets 的对应行为尚未修改，不记为全交互一致。

原有 Anchor、Affix、PageHeader、Dock、Steps、Breadcrumb、Backtop 回归在两套 Qt 通过，日志为 `build/anchor-legacy-fraction-qt5.log` / `qt6.log`。当前矩阵尚不覆盖全部字体、DPR、嵌套模型和任意滚动中断组合。

## Affix

`affix_parity original-import-directory output-directory [case-filter]` 对照明暗主题、顶部/底部、普通/teleported 挂载，以及三个横向位置和五个纵向位置，共 120 场景；比较完整窗口、内容位置、fixed 状态、自然尺寸和 scrolled 信号计数。目标为 300×200 的可裁剪滚动区，内容为 600×900，offset 为 12。

`EUI_AFFIX_EXPANDED=1` 将容器扩大至 150×60，同时保留 100×40 的固定内容。修正内容在较高容器中被垂直居中的问题后，两组在两套 Qt 均为 **240/240 逐像素与状态检查通过**。报告为 `build/affix-accepted-qt5` / `qt6`、`build/affix-expanded-qt5` / `qt6`。任意子控件、挂载对象销毁、动态层叠与隐藏组合仍待扩展。


## Dock

`dock_parity original-import-directory output-directory [case-filter]` 检查两套主题、四个方向与普通、图标悬停、文字悬停、键盘焦点、按下、整体禁用六种状态，共 48 场景。`EUI_DOCK_ODD=1` 使用 241px 奇数横向宽度，`EUI_DOCK_ITEM=32` 使用 32px 按钮与 16px 图标，`EUI_DOCK_MAGNIFY=1` 使用 2 倍放大。默认和三个扩展组在两套 Qt 均为 **192/192 逐像素一致**，自然尺寸按原版小数尺寸向上取整；报告为 `build/dock-accepted-qt5.json` / `qt6.json` 及 `build/dock-accepted-名称-qt5` / `qt6`。

恢复整个按钮的 120ms 线性缩放、8px 悬停/键盘焦点背景和不随按下加深的背景；文本、图标与背景共享缩放矩阵。保留 Qt 场景图每个节点的浮点矩阵精度，再组合布局平移，避免半像素边界附近的字形偏移。提示气泡复用 EToolTip，按未缩放的布局矩形定位；补画正文超出文字槽的字形边缘。共享 Tooltip 的 144 场景在两套 Qt 回归通过，见 `build/tooltip-after-dock-qt5` / `qt6`。

`EUI_DOCK_FRAMES=1` 配合 `dock_frames` 检查图标/文字的进入、退出，在 0/30/60/90/120ms 定帧；两套 Qt 各 **160/160 逐像素一致**，报告为 `build/dock-frames-before-qt5` / `qt6`。`EUI_DOCK_INTERACTION=1` 检查实际点击、command、禁用项、非法索引、默认命令和整体禁用，两套 Qt 各 **64/64 通过**，见 `build/dock-interaction-qt5` / `qt6`。原有导航滚动组回归通过，见 `build/dock-legacy-final-qt5.log` / `qt6.log`。

当前证据未覆盖任意字体、DPR、全部图标、快速连续进出、任意模型重建或所有悬停边界，不标记为任意输入下完整等价。


## PageHeader

page_header_parity original-import-directory output-directory [case-filter] 比较两套主题、普通/隐藏返回/面包屑与正文/自定义图标标题/自定义内容与右侧操作五种布局，以及普通、悬停、整体禁用、点击返回和直接点击标题五种状态。默认 500px、长正文、240px 窄宽和窄宽长正文四组在两套 Qt 各 **200/200 逐像素、自然尺寸与 back 信号检查通过**。汇总为 build/page-header-accepted-qt5.json / qt6.json，分项为 build/page-header-accepted-名称-qt5 / qt6。

恢复自然宽度 400px、顶部布局、正文右侧留白和省略、右侧内容独立靠右及窄宽时覆盖自定义内容的布局。标题点击过滤器在发出 back 前清除按钮按下状态，保留原有自定义标题的直接点击行为；原有插槽替换和导航滚动回归通过，日志为 build/header-legacy-release-qt5.log / qt6.log。固定正文和面包屑插槽分别为 70px、20px，标题图标与内容槽的具体尺寸见测试源码。

共享 EText 的省略绘制继续使用 QTextLayout 的设计度量，修正 Qt 5 在省略后改用 QPainter::drawText 造成的字形位置差异。两套 Qt 的全量共享外观回归各 **2408/2408 通过**，见 build/appearance-header-elide-qt5/report.json / qt6。当前范围尚不覆盖任意交互内容、字体、DPR 与动态插槽高度组合。


## Steps

steps_parity original-import-directory output-directory [case-filter] 检查明暗主题、普通/垂直/简洁布局、左右/居中标签与普通/选择末项/焦点/整体禁用四状态，每组 48 场景。默认、全部插槽、单独图标/标题/描述、动态高度、481px 奇数宽度及实际点击八组，在 Qt 5 / Qt 6 各 384/384 场景逐像素、自然尺寸和点击/changed/stepClicked 信号一致。汇总为 build/steps-accepted-qt5.json / qt6.json，分项为 build/steps-accepted-名称-qt5 / qt6，名称为 default、slots、icon、title、description、resize、odd、interaction。

新增 setIconWidget、setTitleWidget、setDescriptionWidget 三个按索引设置的 QWidget 内容槽，匹配原版 iconComponent、titleComponent、descriptionComponent。标题/描述随可用宽度布局，简洁模式隐藏描述；插槽替换和移除由组件释放，重复设置、非法索引、模型缩短后恢复、外部销毁均有原生检查。通过保留各节点平移的小数精度和向上取整连接线自然宽度，修正奇数宽度下的标记和连线差异。

原有 Steps 外观矩阵两套 Qt 各 112/112 通过，见 build/appearance-steps-slots-qt5/report.json / qt6；包含原有状态、间距、文字换行等输入。新矩阵使用 40/30px 标题/描述插槽，动态改为 61/45px。当前尚未覆盖零高度、任意交互子控件、字体/DPR 与完整模型变更组合，继续记录未验范围。


## Breadcrumb

breadcrumb_parity original-import-directory output-directory [case-filter] 对比明暗主题、普通/首项/中项/末项/全部自定义内容五种模型与普通/悬停/整体禁用/按下/点击五状态，每组 50 场景。20px / 48px 插槽、17px 动态字体、120px 窄宽、图标分隔符和末项可点击六组，在 Qt 5 / Qt 6 均为 300/300 场景逐像素、自然尺寸与 clicked 信号一致。汇总为 build/breadcrumb-accepted-qt5.json / qt6.json，分项为 build/breadcrumb-accepted-名称-qt5 / qt6，名称包含 short、tall、font、narrow、icon、last。

按钮与分隔文字继承 Breadcrumb 字体；每项与自己的分隔符单独布局，相邻项目顶部对齐；窄宽保持内容自然宽度。原有 Breadcrumb 外观矩阵两套 Qt 各 56/56 通过，见 build/appearance-breadcrumb-groups-qt5/report.json / qt6。插槽替换、重复设置、模型清空/恢复、移除和外部销毁另做原生生命周期检查。任意嵌套交互内容、字体/DPR 和全部动态模型组合尚未完整验收。

## Backtop

backtop_parity original-import-directory output-directory 对比两套主题与 originY 为 0、25、-40 的滚动目标：负/零/整数/小数显隐阈值，阈值两侧，负/零/80/250ms 滚动，动画途中重启，真实按钮点击、整体禁用、origin 变化、清空与动画中销毁目标，共 330 项。两套 Qt 均为 330/330 通过，见 build/backtop-zero-fixed-qt5/report.json / qt6。画面逐像素一致，原生整数滚动条与原版小数 contentY 允许 1px 的位置取整差。

重启动画保留小数进度，零时长直接写入终点，滚动范围变化重新判断显隐。该矩阵尚不包含任意目标替换、全部输入时序、DPR 与曲线动态改变组合；不把样本通过解释为所有输入均完整等价。


## CommandPalette

command_palette_parity original-import-directory output-directory [case-filter] 比较明暗主题、普通/关键词筛选/无结果/禁用项筛选/选择末项/限制一行六种状态；默认、300×260 窄窗口、长中英文标题描述、窄宽长文本、15 项列表五组，在两套 Qt 各 60/60 场景逐像素、尺寸与选中索引一致。多项列表组包含方向切换到末项后的滚动位置与滚动条。汇总为 build/command-palette-accepted-qt5.json / qt6.json，分项名称为 default、narrow、long、long-narrow、many。

EUI_COMMAND_INTERACTION=1 检查键盘上下跳过禁用项、非法索引、回车与点击命令、保留打开、关键词交集、空结果、父窗口缩放、重开清空查询/选择、执行后关闭、遮罩隐藏与外部点击关闭；两套 Qt 各 34/34 通过，报告为 build/command-palette-interaction-final-qt5 / qt6。父窗口销毁的原生检查也通过。原有 QAction 动态禁用/销毁、处理器异常及回调中销毁组件检查均通过，见 build/command-palette-legacy-qt5.log / qt6.log。

恢复模态遮罩、筛选后自然高度与位置、整行选中背景、15px 内容留白、20px 图标、描述间距与禁用描述颜色；滚动复用 EScrollbar。Qt 6 Basic 的 Shadow 颜色按 Qt 对应版本源码，见 [Qt 6.8.3 Basic theme](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quickcontrols/basic/qquickbasictheme.cpp)。窗口小数居中对空占位文字的影响保留到原生输入框留白，焦点/尺寸更新后恢复。

交互检查在每次筛选后处理一帧。Qt 5 原版在同一调用栈连续筛选后立即缩放会保留旧高度；该失败保留在 build/command-palette-resize-query-qt5/report.json，不记为完全一致。任意键盘焦点、快捷键平台路由、Action 类型、字体/DPR 和连续同步模型组合仍未完整验收。


## 原版缺陷修复后的复验

用户已确认同步修复原 EUI 与 Python 版，Widgets 保持正确行为。ESteps.normalizeActive 不再同值赋值覆盖 active 绑定，Wizard 两套 Qt 的 build/wizard-relinked-fixed-qt5 / qt6 各 24/24 逐像素通过。Anchor.updateCurrent 直接检查当前 target/contentItem/contentY，空目标路径已在两版 QML 修复；build/anchor-original-fixed-qt5 / qt6 各 156/156。CommandPalette 高度直接依赖 filteredItems.length，避免 ListView.count 延迟；EUI_COMMAND_INTERACTION=1 EUI_COMMAND_BATCH=1 的 build/command-batch-fixed-qt5 / qt6 各 34/34。上述新结果取代前文的待澄清状态，旧失败报告仍保留；不代表全部输入完整等价。
