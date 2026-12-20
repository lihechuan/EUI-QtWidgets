# 数据组件成对验证

独立开发检查，库和 Gallery 不依赖原版 QML。参考窗口透明且不接收焦点，Widgets 使用 WA_DontShowOnScreen。

## Card

card_parity original-import-directory output-directory 检查明暗主题、320/200/101px 宽度、短/中英文长标题与页脚、自定义内容、零高度插槽、340px 固定高度，以及插槽 0→48→15px、替换内容和正文销毁。替换检查还确认旧内容销毁、重复赋值安全，以及拒绝自身/祖先对象作为插槽。

EUI_CARD_SHADOW=never/always/hover、EUI_CARD_HOVER=0/1 控制阴影和实际参考悬停。默认、常显、悬停关闭及悬停开启四组在两套 Qt 各 240/240 通过，整图包含四周 8px 阴影区，逐像素一致，并检查实际高度与自然尺寸。汇总 build/card-accepted-qt5.json / qt6.json，每组 60 项。原有四变体、四状态外观矩阵两套 Qt 各 32/32 通过，见 build/appearance-card-accepted-qt5 / qt6。

修正标题/页脚换行后的实际高度、零高度内容的分隔间距、动态尺寸和溢出字形补画；固定较高容器保持顶部排列。

EUI_CARD_REMOVAL=1 追加移除 headerDelegate/footerDelegate。原版与 Python 版已修复 inactive Loader 保留旧尺寸的问题，并消除重新启用时的绑定循环；Widgets 保持自然布局。两套 Qt 的 build/card-original-fixed-qt5/report.json / qt6 均为 72/72，旧 66/72 失败记录保留。其他字体、DPR、任意内容和全部动态组合仍未完整验收。


## Empty 与 Result

empty_result_parity original-import-directory output-directory 默认检查 90 项：明暗主题、360/240/121px 宽度、长文本、固定 420px 高度、自定义/零高度内容、不同高度操作项，以及默认文字属性变化时保留自定义标签、改变图片属性时保留自定义图标。逐像素比较并检查实际/自然尺寸、Empty 描述属性。

EUI_STATUS_LIFECYCLE=1 再检查两条销毁回调内的重入替换路径，并在每个类型/主题/尺寸的自定义内容场景里先销毁全部自定义内容，再调用属性接口、重新填充并截图。两套 Qt 的 build/empty-result-lifecycle-final-qt5/report.json / qt6 均为 92/92。场景还检查重复设置以及自身、祖先和其他插槽占用对象的拒绝。修复前外部销毁后设置图片尺寸会触发访问冲突，见 build/empty-result-destroy-before-qt5.log 和对应 exit.json。

布局修正包括零高度内容的间距、窄宽居中取整、操作项顶部对齐、固定高容器顶部排列及越界文字补画；Empty 的 description 属性独立保存，自定义标签不会被默认属性覆盖。内容引用改为 QPointer，替换操作处理销毁回调中的再次替换。

既有外观矩阵两套 Qt 的 Empty 各 48/48、Result 各 64/64 通过，见 build/appearance-empty-final-qt5 / qt6、build/appearance-result-final-qt5 / qt6。数据状态居中、重试、自定义图标保留和骨架节流回归均通过，日志为 build/data-status-legacy-final-qt5.log / qt6.log。任意内容、全部图片来源与异步错误、字体/DPR 和完整动态组合仍待验收。


## Empty 图片来源

empty_image_parity original-import-directory output-directory 在明暗主题、40/61/88px 下比较透明 PNG、SVG、qrc、file URL、两种 data URL、HTTP、重定向、缺失文件与 404、延迟请求中途替换、已加载→清空→失败→恢复及加载中销毁。HTTP 服务仅在进程内回环地址运行。

两套 Qt 的 build/empty-images-accepted-qt5/report.json / qt6 均为 102/102，包含 96 个画面/状态检查和 6 个原生加载中销毁检查。画面允许每通道 1 色值取整差；同时验证参考与本地加载状态，不能用两个失败占位图冒充加载成功。修复前首批 54 场景中有 48 项失败，见 build/empty-images-before-qt5/report.json。

Empty 复用现有 EImage 处理来源、取消和错误，保留自己的透明背景与 Folder 占位；等比图片采用整数居中偏移和 pixmap 采样，缓存转换结果。没有为该组件另加网络实现。修改后的布局/生命周期 92 项以及 Empty 既有外观 48 项在两套 Qt 均通过，报告为 build/empty-image-regression-qt5 / qt6 和 build/appearance-empty-images-qt5 / qt6。更多格式、任意尺寸/DPR、复杂插槽和异步输入组合仍待验收。


## Avatar

avatar_parity original-import-directory output-directory [case-filter] 默认检查 360 项：明暗主题、circle/square、24/40/65px、三种 fillMode、启用/禁用、文字/图标/透明图片/失败/自定义替代内容。两套 Qt 的 build/avatar-complete-static-qt5/report.json / qt6 均 360/360。

三个 Python 标准库脚本的参数均为 executable original-import-directory output-directory：avatar-text.py 的换行、中文、长文本、富文本、富文本颜色、空文字与空白行各套 Qt 84/84；avatar-image.py 的 7×3 小图、纵向图、SVG、base64/percent data URL 和 qrc 各 432/432；avatar-network.py 的回环 HTTP、重定向、160ms 延迟、404 和中途替换各 360/360。对应报告为 build/avatar-text-accepted-qt5 / qt6、build/avatar-image-formats-qt5 / qt6、build/avatar-network-accepted-qt5 / qt6。检查同时要求加载状态符合预期、错误信号一致，并等待参考 Canvas 缓存完成；先前只等 Image.loaded 的延迟请求截图会误采到背景，该失败样本保留在 build/avatar-network-qt5 / qt6。

EUI_AVATAR_DESTROY=1、EUI_AVATAR_LIFECYCLE=1 配合 case-filter=fallback 检查替代控件外部销毁后的恢复、重复与非法对象、自定义内容替换/旧内容销毁、加载/清空、销毁回调内再次替换、嵌套内容保留，以及销毁回调内删除 Avatar。各套 Qt 的 build/avatar-lifecycle-fixed-qt5/report.json / qt6 均 81/81（72 成对截图、9 原生生命周期）。此前第九条触发访问冲突，复现日志 build/avatar-native-before-qt5.log；旧容器释放前脱离 Avatar 父子树后通过。

恢复图片缩放的整数取样、奇数尺寸文字与多行/富文本，去除替代内容的额外圆形遮罩，并对禁用替代内容统一应用透明度；复用已有 EText，保留自定义控件自身的 graphicsEffect。本批各套 Qt 共 1317 项通过，像素允许每通道 1 色值；原有外观各 40/40 通过，报告 build/appearance-avatar-accepted-qt5 / qt6。srcset 的全部密度与异常描述符、其他 DPR/字体、更多图片格式及任意异步信号重入组合仍未完整验收。


## AvatarGroup

avatar_group_parity original-import-directory output-directory 的默认排列矩阵在两套 Qt 各 120/120：明暗主题、两种形状、24/40/65px、空/单个/多个头像、三种折叠上限、不同重叠量和禁用状态。报告 build/avatar-group-static-accepted-qt5/report.json / qt6。

avatar-group-popup.py executable original-import-directory output-directory [scenario ...] 检查 18 组弹层输入，每组 24 项；两套 Qt 各 432/432。包括 600/320px 父窗口、10 个头像、边缘定位，打开后更改文字/背景、图片来源、fillMode、图标、模型删除、窗口缩放、大小、形状、主题，以及移出后的 200ms 关闭（期间更新内容）、Escape、外部点击、移动后更新内容。默认读取全部分组；附加场景名可定向复现。报告 build/avatar-group-popup-accepted-qt5/report.json / qt6。

EUI_AVATAR_GROUP_GUARDS=1 只检查内容管理，两套 Qt 各 8/8：内置 +N 不计入列表，拒绝自身/祖先、重复添加、直接子头像发现、外部销毁/移出、setNames 和打开守卫。报告 build/avatar-group-guards-accepted-qt5/report.json / qt6。修复前重新添加内置头像会增加 count，见 build/avatar-group-guards-before-qt5。

弹层恢复原版宽度、8px 间距、父窗口边界、换行和圆角绘制；复用已有头像副本，监听 EAvatar.contentChanged 同步显示，窗口变化时调整弹层，普通内容更新保留既有锚点。原版弹层复制 source 而非 srcset 的有效来源，成对测试覆盖二者不同的情况。Escape 存在明确版本差异：Qt 5.15.2 未获焦点仍关闭；Qt 6.8.3 的 focus:false 弹层保持打开，Widgets 已匹配。依据见 Qt 6.8 Popup 的 Back/Escape Event Handling 及 v6.8.3 qquickpopup.cpp，Qt 5.15.2 使用旧快捷键机制。

本批各套 Qt 共 560/560，汇总 build/avatar-group-accepted-qt5.json / qt6.json；像素允许每通道 1 色值。新增通知后 Avatar 的原有 360 项、扩展文字 84 项与内容生命周期 81 项各套 Qt 全部通过，见 build/avatar-group-regression-avatar-qt5 / qt6、avatar-group-regression-text-qt5 / qt6、avatar-group-regression-lifecycle-qt5 / qt6。未完整覆盖所有悬停输入、任意模型/焦点/关闭中断组合、非 Avatar 内容和其他 DPR/字体；原版锚点对组件移动不自动重算的行为只覆盖本批两条序列，仍归入已提出的原版异常处理原则。


## Image 主控件

image_parity original-import-directory output-directory [case-filter] 的默认矩阵在两套 Qt 各 156/156：明暗主题、200×160/121×91/61×51、启用/禁用、七种 fillMode，以及 Null、Error、自定义透明占位/错误内容和延迟加载。两端统一 en_US；最早的 zh_CN 原生配置与参考默认英文不匹配，已从有效基线中纠正。有效修复前基线 build/image-baseline-qt5 为 84/132，未包含后来追加的 Loading 场景；Loading 的单独基线 build/image-loading-before-qt5 为 0/2。

image-variants.py executable original-import-directory output-directory [scenario ...] 默认 504 项，全部在两套 Qt 通过；包含上述 156 项，另有纵向/7×3 小图/SVG 各 84 项、125/375/750ms 加载动画各 24 项、多行长错误文字 12 项、18px 粗斜体空图文字 12 项。动画在事件循环首次推进前冻结，以免倒回时间 0 意外触发材质周期偏移；此前 144/156 的 12 个 Loading 差异是冻结顺序问题，最终完整矩阵已修正。报告 build/image-matrix-qt5/report.json / qt6。

多行错误提示按最宽一行的实际宽度居中。Debian 12 虚拟机的 Qt 5.15.8 离屏测试中，这 12 组由全部偏移变为全部匹配。启用异步加载检查后，该环境与 Windows 下的 Qt 5.15.2、Qt 6.8.3 各通过 504 组，沿用原有色差阈值。

EUI_IMAGE_CONTENT_GUARDS=1 单独验证 8 条内容生命周期：占位/错误内容销毁回调内再次替换、嵌套新内容保留、拒绝插槽别名/自身/祖先、外部销毁后恢复、清空销毁，以及旧内容销毁回调删除 Image。两套 Qt 的 build/image-content-fixed-qt5/report.json / qt6 均为 8/8；修复前首条重入即发生访问冲突，日志 build/image-content-before-qt5.log 和运行退出码已保留。

恢复文本自然尺寸居中与溢出补画，自定义透明内容下隐藏默认文字，加载态复用 24px material ELoading，图片绘制缓存 QPixmap 修正透明缩放的取样差异；不放宽每通道 1 色值的容差。ELoading 自身依赖 EImage 作为 SVG 加载器，因此 Image 中的 spinner 按需创建，避免构造递归。内容替换先更新槽位、脱离旧父子树，再释放旧对象，使用 QPointer 保护重入和拥有者销毁。

本批各套 Qt 512/512；下游 ELoading 128/128 与 Empty 图片 102/102 回归通过，见 build/image-regression-loading-qt5 / qt6、build/image-regression-empty-qt5 / qt6。图片预览层、全部懒加载/网络输入、更多格式和 DPR 尚未完整验收。

用户已确认完全跟随原版异步时序。首次本地/file/qrc/data 解码改为 QThreadPool 后台任务，完成经 queued signal 回到拥有者的界面线程；版本号丢弃过期结果，拥有者销毁自动断开接收。网络响应的图片解码也进入线程池。缓存命中用 QPixmapCache 保留原版立即 Ready 的行为；尚未复刻 Qt Quick 私有缓存的容量/到期策略。setSource 对未命中的有效请求表示已接收，错误由后续状态与 loadError 通知，紧接的 image()/status()/openPreview 不再保证已完成。旧时序失败 build/image-timing-before-qt5/report.json 保留。


## ImageViewer 与 Image 预览层

预览工具栏和页码按文本的实际宽度定位，保留小数偏移。多行错误提示以最长一行居中。打开预览后，动态增减图片会立即更新缩略图和滚动范围。缩略图完全不透明时，主图跳过被遮挡的区域，半透明时仍保留底图。Debian 12 虚拟机的 Qt 5.15.8 离屏测试中，原有 180 组修复前仅 22 组通过。补充 8 组动态切换用例后，Windows Qt 5.15.2、Qt 6.8.3 和 Debian Qt 5.15.8 各通过 188 组，最大通道差均为 0，沿用原有阈值 1。

image_viewer_parity original-import-directory output-directory [case-filter] 在两套 Qt 各 180/180 通过，报告 build/image-viewer-complete-qt5/report.json / qt6。明暗主题、640×480/421×321，单图/多图、缩略图、隐藏下载/进度、初始索引、切换、缩放/旋转/双向翻转、自定义预览/工具栏、错误文字，以及真实点击、图片留白、遮罩关闭开关、键盘、短/长拖、滚轮、按钮、缩略图点击、重开和关闭后接口守卫。多图列表覆盖八张图片、初始末项与切换后的滚动位置。画面允许每通道 1 色值的合成取整差，同时检查关闭按钮坐标、索引、变换属性和切换信号。

EUI_VIEWER_AUTOFIT=1 不预设原生预览窗口尺寸，验证自动跟随父窗口；正式报告启用该项。底层背景改变和父窗口扩大再恢复也纳入检查。EUI_VIEWER_WAIT 可延长采样等待，额外 600ms 检查确认原版列表更改 currentIndex 后不会主动滚动，初次布局则定位初始项；未增加自动追随行为。缩略图参考项在事件循环生成后再点击，避免点击尚未生成的内容。

case-filter=guards 单独检查内容替换重入、嵌套内容、别名/自身/祖先拒绝、外部销毁与恢复、清空、替换时销毁拥有者、逻辑父 Image 销毁、Tab 焦点约束及关闭后焦点恢复，两套 Qt 各 11/11，报告 build/image-viewer-lifecycle-qt5/report.json / qt6。修复前首条重入造成栈溢出，build/image-viewer-guards-before-qt6.log；点击图片误关的失败样本见 image-viewer-input-before-qt6，拖动门槛失败见 image-viewer-drag-before-qt6，重开额外信号及隐藏状态操作失败见 image-viewer-open-before-qt6 / image-viewer-hidden-before-qt6。多图滚动和多余滚动条的基线为 image-viewer-many-before-qt6，均保留。

预览使用所属窗口内的实时透明叠加，复用 EFocusTrap；独立或隐藏的父窗口保留原生独立窗口接口。恢复 48px 边距、工具栏/缩略图间距、图片变换顺序、取样与错误文字；图片及留白接受点击，拖动使用平台起拖门槛。自定义内容采用先接管新对象再销毁旧对象的方式，保护回调重入。新增 EImage.errorTextChanged 已同步 Gallery API。

image_native_regression 从原有接口检查中提取并保留本地/网络加载、懒加载、取消、变换边界、键盘、下载成功/失败、非法目标和回调重入，两个版本均通过，日志 build/image-viewer-native-final-qt5.log / qt6.log。自定义内容按保留的对象引用检查属性，不依赖私有直接子对象层级。Image 主控件的 504 项和内容生命周期 8 项、ELoading 128 项、Empty 图片 102 项在两套 Qt 回归通过，报告 image-viewer-regression-root/content/loading/empty-qt5 / qt6。

本批每套 Qt 为 191 项成对/原生生命周期检查，另有上述回归；仍未完整覆盖缩略图触摸惯性拖动、任意字体/DPR、全部异步图片来源、嵌套窗口/模态对话框及任意连续操作组合。本地时序已按用户确认改为首次异步、缓存命中同步，后续报告分别记录；未将这些样本记为全组件完整验收。


## Tag 与 Chip

tag_parity original-import-directory output-directory [case-filter] 检查两主题、三尺寸、22 种布局/交互，EUI_TAG_EFFECT=light/dark/plain 各 132 项，EUI_TAG_CHIP=1 切换 EChip。两套 Qt 的 build/tag-container-light/dark/plain-qt5 / qt6 各 132/132；build/chip-matched-inputs-qt5 / qt6 各 132/132；filter=guards 在 build/tag-guards-accepted-qt5 / qt6 各 2/2，覆盖 clicked/closed 删除拥有者。窄宽、空文案、高容器、图标/头像/清空头像、多行/富文本、父字体变化、选择和关闭按钮悬停/按下均包含。普通背景截图由 EContainer 接管字形越界，与原版不裁剪字形的行为一致。Qt 5 原先四个零可用宽度失败报告保留 build/tag-zero-width-fixed-qt5；Chip 初版的矩阵误覆写参考 round=false，已修正两端同输入。

复用 EText 测量与绘制、ETextButton 关闭反馈；原版关闭按钮继承 hoverEnabled=false，使用局部绘制保持该行为。既有外观 Tag80/Chip56/Select40/InputTag64 两套 Qt 全过，见 build/appearance-tag-badge-ETag/EChip/ESelect/EInputTag-qt5 / qt6。任意字体/DPR、全部效果的 Chip 组合与下游完整输入仍待验收。

## Badge

badge_parity original-import-directory output-directory [case-filter] 当前 120 项检查明暗/启用禁用、数字/零/上限/布尔/字符串/空值、小数偏移、颜色、自定义宽高/圆点槽、动态正文/徽标尺寸、跨 EContainer 溢出和局部语言覆盖。build/badge-locale-fixed-qt5/report.json / qt6 各 120/120。关闭旧内容之前先接管新内容，支持销毁回调内再次替换，拒绝自身/祖先/别名并保护外部销毁。filter=guards 扩展为 9 项（7 项内容管理及属性/布局回调删除拥有者）；两套 Qt 的 build/badge-guards-final-qt5 / qt6 各 9/9，build/badge-final-qt5 / qt6 各 120/120。旧首条重入栈溢出 build/badge-guards-before-qt6.log 保留。ParentChange 中同步删除父对象的崩溃已在无 EUI 的裸 Qt 最小程序复现，未计为本组件已修复用例。

徽标尺寸由 displayValue 文本决定，自定义内容自然居中，圆点保留槽，禁用内容的 .5 透明度由包装层处理。动态尺寸由已有 LayoutRequest 更新；BadgeOverflow 使用 EConfigProvider 语言覆盖。既有外观各 64/64 通过，见 build/appearance-tag-badge-EBadge-qt5 / qt6。更多 QVariant 类型、任意字体/DPR 和所有连续操作未完整验收。

## Image 异步与缓存

EUI_IMAGE_REQUIRE_ASYNC=1 在首次加载前使用每场景独立 URL，避免 Qt Quick 的全局热缓存掩盖 Loading 状态。两套 Qt 的 build/image-async-complete-qt5 / qt6 各 504/504、内容 8/8；预览 180/180、生命周期/焦点 11/11；Loading128/128 和 Empty102/102，报告前缀 image-async-*。原生回归新增占满线程池后排队、连续替换、清空、销毁以及界面线程心跳/完成回调检查。缓存扩展 EUI_IMAGE_CACHE=1 清空再恢复同一 URL，确认原版缓存会立即 Ready；失败 build/image-cache-before-qt6 为 0/1，修复后 image-cache-fixed-qt6 为 1/1。缓存/异步合并报告 build/image-cache-async-complete-qt5 / qt6 各 504/504，热缓存恢复 build/image-cache-accepted-qt5 / qt6 各 84/84，预览各 180/180、Empty 各 102/102 通过。任意缓存淘汰、超大图片、平台解码器和所有来源未完整验收。


## Statistic 与 Countdown

statistic_parity original-import-directory output-directory [case-filter] 的默认矩阵在两套 Qt 各 152/152，通过 38 种输入的明暗、启用/禁用组合：数值与异常值、精度、分隔符与局部语言、格式化、多行/富文本标题和值、前后缀、三类自定义槽、零尺寸、固定最小尺寸、动态尺寸与移除、窄宽和配置尺寸，以及三种倒计时格式。报告 build/statistic-accepted-qt5/report.json / qt6。

case-filter=guards 各 10/10：重入替换、嵌套新内容、重复/别名/自身/祖先拒绝、外部销毁、changed/finished/formatter 回调销毁拥有者，以及 changed 内重设截止时间时取消旧 finished；case-filter=timing 各 8/8：真实 ECountdown 的延后通知、计时更新、禁用停止、到期单次完成和新截止时间重新启动。报告 statistic-accepted-guards/timing-qt5 / qt6。旧基线及首条重入栈溢出记录分别保存在 statistic-before-qt6、statistic-extended-before-qt6 和 statistic-guards-before-qt6.log。

标题和值复用 EText，恢复富文本、多行和越界字形；内容替换在释放旧对象前接管新对象，保护销毁回调重入。倒计时用版本号避免回调更改截止时间后发出旧完成通知。原版与 Python 版同步修复 inactive Loader 残留尺寸和重新启用时的绑定循环。原有外观 EStatistic 各 64/64、ECountdown 各 40/40 通过，报告 appearance-statistic-EStatistic/ECountdown-qt5 / qt6。本批各套 Qt 共 170 项；任意字体/DPR、全部格式与连续输入组合仍待验收。

图片后台任务补充线程归属移交：创建后暂时脱离线程，run() 在工作线程接管，再由线程池自动释放；Qt 5.15.2 和 Qt 6.8.3 的 QObject::moveToThread 均支持无归属对象由当前线程接管。排队、切换、清空、拥有者销毁、界面心跳及完成回调线程的原生回归两套 Qt 均通过，日志 build/image-worker-affinity-native-qt5.log / qt6.log。


## Skeleton 与 SkeletonItem

skeleton_parity original-import-directory output-directory [case-filter] 在两套 Qt 各 108/108：明暗、启用/禁用下的 text/circle/image/button/caption/h1/h3/未知变体、奇数尺寸图标与宽圆形，默认/零/负 rows、零/多个 count、窄宽、已加载的固定宽内容、自定义模板、零高模板、增减/移除和固定父高度下模板动态尺寸，以及运行中/停止后的动画画面。报告 build/skeleton-accepted-qt5/report.json / qt6。画面每通道允许 1 色值取整差；动画画面冻结参考透明度后对齐原生采样时间，真实时序另测。

case-filter=guards 各 12/12：内容重入替换、嵌套新内容、非法自身/祖先、外部内容销毁、旧内容/工厂/通知回调删除拥有者、工厂内改变 count、模板外部销毁、空/非法工厂以及销毁模板时重设工厂。case-filter=timing 各 8/8：初始值、leading/trailing 延迟、同值 loading 不重启、运行时 throttle 保留状态、快速切换取消。case-filter=animation 各 10/10：Skeleton 和 SkeletonItem 的真实初次推进、停止保留、从当前透明度重开、重开推进及后续循环；实时时钟允许 .035 透明度采样差。报告 skeleton-accepted-guards/timing/animation-qt5 / qt6。本批每套 Qt 共 138 项。

修复前重入内容替换栈溢出见 skeleton-guards-before-qt6.log；节流同值/动态初始值、动画重开及模板动态尺寸的失败见 skeleton-timing-before-qt5、skeleton-runtime-throttle-before-qt6、skeleton-animation-before-qt6 和 skeleton-template-resize-before-qt6。加载内容的首版测试只设置 Widgets sizeHint，却给参考显式 width；已对齐为两端固定 80px，未改现有自动填宽接口。

图标按原版自然尺寸与整数锚点居中；动画停止保留当前值，重新开启从当前值继续，后续循环恢复 1→.4→1。节流初始值仅首次配置生效；模板列表使用 QPointer，回调改变模型用版本号中断旧处理，动态 LayoutRequest 重新布局。没有引入新依赖。任意字体/DPR、复杂模板和完整连续输入尚未覆盖。

既有 Skeleton 40/40 与 SkeletonItem 56/56 外观两套 Qt 均通过，报告 build/appearance-skeleton-ESkeleton/ESkeletonItem-qt5 / qt6。Statistic 共享文字路径修改后的 Tag 回归两套 Qt 各 132/132，报告 build/statistic-regression-tag-qt5 / qt6。


## Descriptions

descriptions_parity original-import-directory output-directory [case-filter] 两套 Qt 各 156/156，覆盖明暗/启用禁用下 39 组输入：横向/纵向、有无边框、三尺寸、1/2/3 列、241/421/600px 宽、跨列/跨行、固定列宽与权重、对齐、长值/标签、富文本/多行、标题/附加信息与自定义内容、空模型/较高根容器、18px 字体、插槽移除/动态尺寸、模型替换与 columns/direction/border 切换、无效条目和局部 labelWidth，以及自定义槽下隐藏默认文字的尺寸。报告 build/descriptions-accepted-qt5/report.json / qt6，画面每通道允许 1 色值取整差。初版 build/descriptions-before-qt6 为 0/108；默认字体和列宽分别修正后为 64/108、78/108，后续扩展失败见 descriptions-extended-before-qt6。

case-filter=guards 各 11/11：标题槽重入替换、嵌套新内容、别名/自身/祖先拒绝、外部标题销毁、销毁回调删除拥有者、工厂删除拥有者、销毁单元格时重设模型、工厂内重设模型、非法和空工厂。旧工厂回调删除拥有者导致访问冲突，日志 build/descriptions-guards-before-qt6.log；修复后报告 descriptions-accepted-guards-qt5 / qt6。

默认文本复用 EText，按 control.font 测量，恢复长词换行、分数列宽的文字测量、整数列起点、整行高度和顶部排列；自定义内容保留自然高度，隐藏默认文字继续参与隐式高度。标题和附加槽独立定位，内容管理用 QPointer 与版本号保护回调重入。EContainer 补画参考非裁剪列在父边界之外的背景和文字，保持窄列与无边框布局的绘制顺序。

case-filter=theme 独立于参考 QQmlEngine 检查 Widgets 默认字体：原版 EDefaultConfig.cpp 明确为 13px，Widgets 原先设置 14px；插件 initializeEngine 会修改进程字体，普通成对测试可能掩盖此差异。最小失败 build/theme-default-font-before-qt6 记录 14px，修复后 descriptions-accepted-theme-qt5 / qt6 各 1/1、13px。本批 Descriptions 每套 Qt 167 项，加独立字体检查 1 项。任意模型/字体/DPR、复杂工厂内容和全部连续操作仍未覆盖。


Descriptions 工厂在重设模型后返回无父对象控件时，取消路径补充销毁返回值；before 报告 descriptions-cancelled-factory-before-qt6 为 10/11，修复后生命周期两套 Qt 各 11/11。本批更新为每套 Qt 167 项 Descriptions，加独立默认字体 1 项。

默认字体的完整外观矩阵每套 Qt 2408 项，首轮 2280/2408 通过，剩余为 Timeline 104、Divider 24。修正 Timeline 正文按 control.font 测量/绘制，以及 Divider 标签显式使用原版 EText 的 14px 默认值；两套 Qt 的定向回归 Timeline 各 112/112、Divider 各 64/64。合并完整首轮与这两个组件定向复验，build/appearance-font-accepted-qt5 / qt6 各 2408 项全部通过；sources.json 记录原始报告，未将合并结果表述为再次完整运行。该矩阵覆盖 43 个类型的既有输入，不能代替其余组件的完整验收。


## Segmented

`segmented_parity original-import-directory output-directory [case-filter]` 在 Qt 5 和 Qt 6 的 100%、125%、150%、200% 缩放下每档各通过 164/164 项，覆盖 41 种模型、尺寸和操作在明暗主题与启用、禁用状态下的组合。检查横竖方向、等宽与自然宽度、空值和类型匹配、长文字、富文本、多行、自定义项、模型替换、点击和键盘循环。每通道允许 1 个色值的取整差，同时核对尺寸、索引、返回值与 `selected` 次数。旧版 160 项结果保留在 `build/segmented-accepted-qt5/report.json` 和 Qt 6 对应目录中。

case-filter=guards 两套 Qt 各 8/8：changed/selected/工厂回调删除拥有者、工厂内替换模型、外部选项内容销毁、非法祖先内容、取消工厂返回值销毁，以及外部选项按钮销毁。报告 segmented-accepted-guards-qt5 / qt6。修复前首条 changed 回调删除拥有者导致进程异常，见 segmented-guards-before-qt6.log；同输入基线为 segmented-inputs-before-qt6 的 94/128（更早 86/128 含测试错误地覆写空模型/禁用初始索引的 8 个样本，已纠正）。新增字符串/数字严格比较失败保留 segmented-value-before-qt6。

标签使用 EText 绘制，可用宽度小于等于零时隐藏文字，仍可切换选中项。自然宽度向上取整以容纳背景末尾不足一像素的部分，普通文本和富文本均按原始宽度居中。截图按实际物理尺寸逐像素比较，先确认参考图和 Widgets 图尺寸相同。自定义内容保留上下各 6 px 留白。字符串、数字、布尔值按原类型匹配，工厂回调替换模型时中止旧模型的构建。

Segmented 原有三尺寸、方向、填充、禁用与 props 外观矩阵两套 Qt 各 80/80 通过，报告 build/appearance-segmented-qt5 / qt6。


## Collapse

collapse_parity original-import-directory output-directory [case-filter] 两套 Qt 各 92/92：明暗主题下 46 组输入。覆盖空模型、单/多项展开、手风琴、重复/失效名称、缺失/null 名称与空条目、空/零/布尔标题和内容、左右图标、121px 窄宽度、长词/中文/富文本/多行、自定义标题/图标/内容及零高度和禁用、固定根高度、插槽切换/移除/主题更新、模型替换、同步允许/拒绝/抛出、异步允许/拒绝/等待/替换模型、真实点击/键盘/按下。比较画面（每通道允许 1 色值取整差）、自然高度、活动/等待名称、返回值和 changed 次数；悬停采样按参考实际收到的 hovered 状态同步，报告保留 hoverStates，不宣称覆盖所有平台原生悬停事件。报告 build/collapse-accepted-qt5/report.json / qt6。

case-filter=guards 两套 Qt 各 10/10：展开/收起保持自定义内容、修改工厂时保留其他插槽、工厂替换模型并销毁取消返回值、同步/异步拦截器与工厂/changed/expanded 属性回调删除拥有者、非法祖先面板和插槽别名拒绝。修复前 content-retained、factories-retain-other-slots 失败，guard-deletes-owner 和 expanded-property-deletes-owner 导致进程异常；见 collapse-persistence-before-qt6、collapse-slots-before-qt6、collapse-delete-before-qt6、collapse-expanded-before-qt6。画面初版 52/58，富文本、多行和继承样式表导致的 48px 图标高度失败见 collapse-before-qt6。

标题复用 EText，按原版处理首行省略号和 JavaScript 空值语义；移除向子图标传播的 min-height 样式。活动状态、主题和图标位置更新保留插槽实例；工厂产品按面板缓存，QPointer 和版本号保护重入/销毁。没有新依赖。本批每套 Qt 102 项，原有外观矩阵各 64/64 通过（appearance-collapse-qt5 / qt6）。任意字体/DPR、全部模型类型与连续输入仍未完整验收。

原版及 Python 同步修复卸载 contentDelegate 后 Loader 旧高度继续占位：仅让 active Loader 参与展开布局。原版最小回归修改前 126px/期望96px，修改后 Qt5/Qt6 和 Python 共享回归各 21/21；测试 test_collapseContentRemoved 同时检查移除与恢复。原版/Widgets对照 slot-reset 从 229px 对199px修正为一致。Python 已重生成 source/resources.rcc。


## Timeline

timeline_parity original-import-directory output-directory [case-filter] 两套 Qt 各 84/84：明暗主题下 42 组输入，覆盖 start/end/alternate/alternate-reverse、逆序、大圆点/空心/居中/图标、时间置顶/隐藏、富文本/多行/长词/中文、61/241/360px、空/null/布尔内容、18px 字体/禁用、自定义圆点与正文及零高度、动态模式/逆序/主题/宽度/内容高度、插槽移除和模型替换。比较全画面（每通道允许 1 色值取整差）及自然高度，报告 build/timeline-accepted-qt5/report.json / qt6。没有展开动画等新增效果，原版布局/圆点没有此类动画。

case-filter=guards 两套 Qt 各 7/7：工厂删除拥有者、修改内容工厂保留圆点、工厂内重设模型并销毁取消返回值、外部销毁插槽、圆点 sizeHint 回调删除拥有者、内容别名及祖先拒绝。报告 timeline-accepted-guards-qt5 / qt6。基线 54/70（timeline-before-qt6）因富文本、多行、空值、圆点越界、零高度与插槽移除失败；旧工厂和圆点测量回调销毁拥有者导致进程异常，见 timeline-guards-before-qt6 和 timeline-measure-before-qt6。

使用现有 Qt 文本布局和字形绘制处理正文/时间，动态测量时间高度；零高度内容不参与 8px 间距。QPointer 与版本号保护工厂、独立刷新圆点/正文以保留另一插槽实例。非裁剪圆点由所属 EContainer 补画外侧部分，避免在 Timeline 内重复绘制；alternate 扩展曾暴露此重复绘制，记录 timeline-extended-qt6 的 82/84。没有新依赖。本批每套 Qt 91 项；原有外观矩阵各 112/112 通过（appearance-timeline-qt5 / qt6）。任意字体/DPR、所有连续操作及复杂工厂内容仍未完整验收。

同步修复原版与 Python 的 contentDelegate 移除后 Loader 残留高度：inactive Loader 不参与事件列。test_timelineContentRemoved 修改前失败，修改后 Qt5/Qt6/Python 共享回归各 22/22，并检查移除和恢复。Python 组件资源已重新生成。


## StatusView

status_view_parity original-import-directory output-directory [case-filter] 两套 Qt 各 128/128：明暗主题下 normal/loading/empty/error/unknown 五种状态；121/241/360px、自然高度/80px 短容器/420px 高容器、长文本/富文本/禁用、普通内容与连续状态切换、实际重试、动态局部语言及显式文字覆盖、125/375/750ms 加载帧。比较全画面（每通道允许 1 色值取整差）、自然高度、activeView 非空、状态名和重试次数。报告 build/status-view-accepted-qt5/report.json / qt6。

case-filter=guards 两套 Qt 各 7/7：内容替换重入、旧内容销毁回调删除拥有者、提取旧内容内的嵌套内容、非法祖先/内部视图拒绝、外部内容销毁恢复，以及 retry 回调删除拥有者。报告 status-view-accepted-guards-qt5 / qt6。初版 38/82（status-view-before-qt6）暴露普通 activeView 为空、加载/奇数高度居中和短容器越界裁切；原内容替换重入导致进程异常。动态语言初版 8/16，见 status-view-locale-before-qt6。

复用 EEmpty/EResult/ELoading，普通内容有稳定视图宿主；自然高度按当前实际宽度测量，居中分开取整父子半尺寸，EContainer 补画非裁剪状态视图的外侧部分。加载列手动定位但使用整个 StatusView 的背板，保留旋转圆环超出自然列的像素；375ms 扩展曾因背板裁切顶端 1px 而有 6/8 个像素差，修复后全部通过。局部 LocaleChange 更新默认文案，显式设置的文案保留；未知状态名原样保留并显示普通内容。QPointer 保护内容替换与销毁回调，没有新依赖。本批每套 Qt 135 项；任意字体/DPR、全部动态输入与重入组合仍未完整验收。


## Compare

compare_parity original-import-directory output-directory [case-filter] 两套 Qt 各 144/144：明暗、横竖方向下 36 组输入，覆盖默认/241x161/61x51/1px/零宽/零高、0/100/33.33% 及越界/重复/无限值、普通/透明/失败图片、前后/手柄插槽及边缘/移除、禁用、显式焦点、方向键/Home/End、点击/拖动/区域内 hover。比较画面（每通道允许 1 色值取整差）、最终值、返回值和 moved 次数，报告 compare-accepted-qt5 / qt6。测试对显式焦点使用 QApplication 的隐藏窗口激活；鼠标事件给出完整 local/window/global 坐标，hover 从区域边缘进入后移动，避免 Qt5/Qt6 隐藏窗口全局鼠标投递差异。该检查不代表验证了所有平台原生鼠标采样。

case-filter=guards 两套 Qt 各 8/8：旧内容销毁回调删除拥有者、替换重入、提取嵌套内容、跨插槽/祖先拒绝、外部内容删除、moved 及手柄命名通知删除拥有者。报告 compare-accepted-guards-qt5 / qt6。基线 compare-before-qt6 为 0/100，圆框和图标均不符；旧替换删除回调导致进程异常（compare-guards-before-qt6）。1px 负半像素位置失败保留 compare-tiny-before-qt6，修复后 4/4。

圆框复用 EControlStyle 的内侧边框，矩形与字形分别取整，并根据 EIcons 的奇数字体高度处理旋转/基线；Qt5 初验的 78 项差异主要是字体位置和测试事件坐标，修正后 144 项全通过。图片解码继续复用 EImage，独立图像层缓存 QPixmap 并仅绘制图片，保留透明背景，失败/加载时不显示 EImage 的默认占位文字。所属 EContainer 补画边缘手柄；值、焦点和主题变化更新扩展区域，移动/缩放清理旧区域。QPointer 保护重入和回调销毁，没有新依赖。本批每套 Qt 152 项；任意字体/DPR、远程图片来源及全部连续输入仍待完整验收。


## Inplace 与按钮富文本

inplace_parity original-import-directory output-directory [case-filter] 两套 Qt 各 58/58：明暗主题下 29 组输入，覆盖空/长/富文本显示文字、自定义显示/编辑器、固定宽高与高/零高度编辑器、closable 变化、重复打开/关闭/关闭按钮/点击自定义显示、编辑器工厂切换与清空、无编辑器及无关闭按钮、禁用 open() 与直接 active=true、Escape 冒泡与编辑器先消费、右键拒绝和显示插槽移除。检查画面（每通道允许 1 色值取整差）、自然尺寸、active、返回值、opened/closed 次数，报告 inplace-accepted-qt5 / qt6。

case-filter=guards 各 7/7：工厂删除拥有者并清理返回值、opened/closed 删除拥有者、显示内容替换重入、工厂替换自身并清理旧返回值、祖先编辑器拒绝、外部显示内容销毁。报告 inplace-accepted-guards-qt5 / qt6。原版基线 inplace-before-qt6 为16/44，差异是编辑器全高拉伸、关闭按钮居中、自然高度和工厂切换多发通知；Escape 消费/右键失败保留 inplace-escape-before-qt6 与 inplace-expanded-before-qt6。直接 active=true 在禁用时失败见 inplace-disabled-active-before-qt6。

按用户确认，默认未提供编辑器工厂时不显示内部文本框；item() 为空，打开后仅按 closable 显示关闭按钮。原有 accepted 信号声明保留，但组件不再自动创建/提交内部文本编辑器；需要文本编辑的示例显式 setEditorFactory 创建 EInput，默认目录源码和 API 已同步。布局按原版保留编辑器自然高度、关闭按钮顶部定位，隐式高度至少32；切换工厂不改变 active、不多发 opened/closed。QPointer/版本号保护工厂与内容重入，焦点在 opened 后排队设置，Escape 先由编辑器处理再向父对象冒泡。

Inplace 富文本显示暴露共享 EButton 原先将 HTML 作为纯文本测量/绘制；复用 QTextDocument 实现富文本，普通文本分支保持原行为。case-filter=buttons 两套 Qt 各108/108：EButton/ETextButton/ELink 的明暗、启用禁用、三尺寸与粗体/斜体/显式颜色，报告 button-rich-accepted-qt5 / qt6。既有普通外观 EButton160、ETextButton24、ELink88 两套 Qt 全通过（appearance-rich-regression-类型-qt5 / qt6）。本批 Inplace每套65项，另有富文本108和普通按钮272；任意字体/DPR、长/多行富文本全部变体和编辑器焦点连续操作仍待完整验收。


## Deferred

deferred_parity original-import-directory output-directory [case-filter] 两套 Qt 各58/58：明暗下29组输入，覆盖视口内/外/边界/部分越界、正/负 margin 与准确边界、隐藏/禁用/零尺寸、同步/异步创建、once保持与重复进入退出、reset和显式重复updateActivation、普通非裁剪父容器/EClip裁剪/显式viewport及替换、工厂变化、无内容、零/150px占位与父容器缩放。比较全画面（每通道允许1色值）、自然尺寸、activated/inViewport/status、entered/exited/loaded次数，报告 deferred-accepted-qt5 / qt6。

case-filter=guards 两套Qt各9/9：工厂删除拥有者并清理返回值、Loading/loaded通知删除拥有者、销毁内容时删除拥有者或重新激活、工厂取消自身、祖先内容拒绝、测量回调删除拥有者、异步任务在工厂执行前取消。报告 deferred-accepted-guards-qt5 / qt6。初版22/44失败（deferred-before-qt6）主要是内容被拉伸、非裁剪祖先参与视口判断、reset/手动检查少发通知；factory-change测试最初用固定高度却给参考自然宽100px，后已两端对齐自然100x55。once在离开后改为false的时序扩展失败保留 deferred-expanded-qt6。

内容按自然高度/heightForWidth在顶部布局，EContainer补画非裁剪父容器外侧内容；普通EContainer不作为裁剪边界，窗口、EClip、显式viewport、mask及其他原生容器按其边界检查。自动检查只在inViewport变化时通知，显式updateActivation每次通知；once动态改变不立即触发卸载，等待后续视口变化。内容移除先清引用，版本号/QPointer保护销毁重入与工厂返回值，状态和几何变化更新父容器以清理越界画面。没有新依赖，本批每套Qt67项；任意复杂裁剪、滚动输入时序和全部工厂仍待完整验收。


## 明确裁剪边界回归

Compare、Inplace、StatusView 置于 EClip 祖先后，越界补画必须止于裁剪边界。修复前 Qt 6 分别 0/4、0/2、6/10；修复后三组在 Qt 5 / Qt 6 均为 4/4、2/2、10/10。报告 build/compare-clip-fixed-qt5 / qt6、inplace-clip-fixed-qt5 / qt6、status-view-clip-fixed-qt5 / qt6。既有全量矩阵与本轮定向回归分开记录，未重复全部矩阵。


## InfiniteScroll

infinite_scroll_parity original-import-directory output-directory [case-filter] 在明暗主题下覆盖空/少/多行、富文本/混合值/对象label、宽度变化、Loading/Finished、加载距离边界/负值配置、throttle、immediate=false、隐藏/禁用/零高度、滚动中追加或替换模型、相同模型重赋值、自定义行工厂及替换、动态主题/语言、无移动点击/滚轮、正反拖动/边界/禁用与惯性释放。68项成对画面/状态检查；另2项停止检查分别验证两端再次按下后保持各自位置，因QtQuick和Widgets动画驱动帧时钟不同，不比较停止瞬间的像素或位置。实际惯性中间帧、触摸、多次加速等仍待验收。

Widgets补齐空footer保留自然高度、默认行14px与textRegular、自然自定义行高度、模型变化时位置规则及主题/语言刷新。拖动遵循原版获取grab后确定原点的时序，使用现有QPropertyAnimation实现惯性；Qt6取事件点速度，Qt5从三次位置/时间采样计算。工厂返回和旧内容销毁由QPointer/版本号保护。原版/Python补充nearEnd变化后的延迟检查，修复刚到边界漏加载。3个早期生命周期回归分别暴露返回值泄漏、模型重入装入过期内容和销毁旧行删除拥有者崩溃；补充祖先拒绝、loadMore删除拥有者后共5项。验证报告 infinite-scroll-accepted-qt5 / qt6 和 infinite-scroll-accepted-guards-qt5 / qt6。


## Terminal

terminal_parity original-import-directory output-directory [case-filter] 明暗下42组，共84项成对画面/状态：默认/欢迎/富文本欢迎/逐字换行、纯文本输出/错误/多行/空行/溢出自动滚动、自定义prompt、窄/短/奇数尺寸和缩放、动态主题、help/echo/未知命令/抛错、同步/异步/resolve/reject/null结果/清空后过期完成、历史导航/动态及负数上限/写入不改历史、clear及clear命令保留输入、submitted里替换handler/清空、handler读取原输入时序、按Enter执行/上下键和输入框缩放。报告 terminal-accepted-qt5 / qt6。初版0/52；状态时序修复后画面差异逐步缩小至输入文字与短面板分隔线层叠，Qt5额外修复StyledText换行leading。

case-filter=guards 9项：submitted/completed/handler/输入清空/禁用输入/重新启用输入回调删除拥有者、过期完成、完成单次、销毁旧输出时写入新输出的渲染重入。扩展前启用状态回调触发崩溃，渲染重入8/9；修复后均通过，报告 terminal-accepted-guards-qt5 / qt6。采用现有EScrollbar/EInput/EText、QTextLayout/QTextDocument，不新增运行库依赖，保留input()的QLineEdit接口。输出使用Consolas/Menlo存在性检测和系统等宽字体回退、逐字换行、条目间8px/行间2px；分隔线在文字之上，输入区保持32px及16px边距。历史限制仅影响后续写入/执行，与原版一致。

原版与Python的thenable重复回调会覆盖首次结果并发送两次completed；共享回归修复前24通过/1失败，增加完成标记后两套Qt和Python各25/25通过。更复杂HTML/字体字号、DPR、原生输入法/焦点切换、全部异步重入组合及跨线程完成仍待验收。


## Listbox / OrderList

listbox_parity original-import-directory output-directory [case-filter] 两类型、明暗各45组共180项：默认/空/选中/多选/禁用行/全禁用、富文本/长文本/自定义行及替换、窄/短/奇数尺寸/动态缩放和EClip、筛选/无匹配/筛选后点击、自定义label/value字段、严格数值/布尔/字符串匹配、重复选中值、null/空文本、字符串disabled、直接select/navigate/越界输入、实际点击/复选框/重复点击/行间空隙、键盘Space、OrderList移动单项/所选/实际拖动，语言/主题动态变化。逐像素每通道容差1，比较model/values/currentIndex/函数返回值/changed与itemClicked次数。初版0/84画面通过（当时状态一致），扩展暴露上键起点、数值类型、重复值移除、空白行过滤和回调销毁问题。

case-filter=guards 9项：选择/重排通知删除控件、选择回调替换模型、行工厂删除控件/替换模型/返回祖先、旧行销毁删除控件、布局回调删除OrderList、selected属性回调删除控件。原版QML本批未修改。Widgets新增setItemFactory(raw,selected,parent)映射itemDelegate，自定义行可读取optionData/selected属性。EListbox专用delegate复用EText文字布局与现有QPainter表面；按40px行高+4px间隔恢复选中、焦点、checkbox16和Grip图标。OrderList按钮36px/icon18/间隔6px，极短面板外溢补画尊重EClip。

滚动条安装复用原有OverlayScrollHandle，增加QAbstractScrollArea调用入口，原EScrollbar仍以自身为父对象；Listbox以viewport为父对象，保持覆盖式滚动条。两套Qt额外回归Terminal各84/84、InfiniteScroll各70/70通过（停止用例为状态检查）。复杂自定义行交互/动画、滚动过程、拖动自动滚动、对象身份和值转换全部组合、DPR与全部焦点情况仍待验收。


## MeterGroup

meter_parity original-import-directory output-directory [case-filter]：两套Qt分别比较横/纵/环形、上下图例、空/超量/无效数据、数字字符串/null/bool、零/负最大值与轨道尺寸、富文本/中文多行、窄/奇数尺寸、主题和数据切换、EClip裁剪。DPR1各56/56通过。环形抗锯齿容差为每通道2，其余为1。初始DPR2前54项各52/54通过，富文本/中文组合剩2项；这些14至44个边缘像素差异已由共享EText修复，最终两套Qt在DPR1/DPR2均为56/56通过。Qt5高DPI窗口展示会重置初始尺寸，测试在show后恢复逻辑尺寸，并验证两图物理尺寸相同。

恢复14px文字、EText绘制和自然尺寸、Flow换行、空文字不占Row间距、圆点居中、环形数字居中及离屏Canvas采样、轨道圆角单次混色、色块像素取整、过滤无效条目但保留原始values、items/barSize/diameter/labelsOnTop接口，以及越界内容补画尊重EClip。原版BackdropRenderer在DPR2使用错误采样区域的缺陷已经修复；Qt6及Python的完整/偏移/超采样上限源图在100/125/150/200%均通过，Qt5QtTest离屏截图受限明确跳过。


## ListItem

listitem_parity original-import-directory output-directory [case-filter]：两套Qt各72项成对画面/状态检查，覆盖标题/描述/额外文字/头像、原始数据和显式覆盖、富文本/长文本/换行、窄/短/奇数/零宽尺寸、主题/数据切换、操作工厂/静态操作并存、移除/动态尺寸/上下文更新及EClip边界。case-filter=guards 的6项生命周期验证工厂销毁/替换、上下文回调删除、头像回调删除、显示/隐藏中deleteLater。直接在Qt QWidget自身Show/Hide事件栈中同步delete是Qt内部不支持的重入，测试采用deleteLater；普通业务回调同步销毁仍受保护。

恢复描述颜色、Row和Column布局、自然高度、头像/额外文字/操作区居中、分隔线层叠、零尺寸文字溢出和显式赋值保留，操作工厂在itemData/itemIndex变化时保留对象并更新动态属性。共享drawTextOverflow修复穿透EClip的补画。最终报告listitem-accepted和listitem-accepted-guards（Qt5/Qt6）均通过，例程构建通过。更多头像来源、多操作几何、DPR和任意连续组合未完整验收。


## 2026-11-09：共享文字与二维码

共享EText按完整layout的glyphRuns合并同字体行边界，简单行内富文本采用原document布局行位置，段落、表格、装饰、颜色/背景和内嵌对象保留document绘制。两套主库最终链接后，EText各160、ETypography各56、EAvatar各40通过，MeterGroup在DPR1/DPR2各56通过，原14至44个富文本/中文像素差异已消除。复杂富文本兼容另见[text-fallback记录](text-fallback-README.md)。

二维码修复默认颜色、changed回调销毁后访问，以及分数DPR纹理、边界覆盖和原点phase；两套Qt各304项成对检查及5项补充检查通过，详见[qrcode记录](qrcode-README.md)。不外推到未测平台或父级变换。


## Watermark

水印默认颜色、图案/图片采样、内容承载与点击、原始/有效属性值和生命周期恢复完成本轮矩阵。两套主库在100/125/150/200%每套各360项成对检查和4项生命周期检查通过，命令、覆盖范围与剩余项见[watermark记录](watermark-README.md)。


## CodeView

恢复代码着色、原始换行与 Tab、正文/行号布局、复制按钮、像素滚动与滚轮、选区与焦点、透明背景、分数行高和 point-size 字体；保护通知、剪贴板与滚动回调销毁。最终主库 Qt 5 / Qt 6 各 110 项成对检查和 5 项生命周期检查通过，范围、命令与限制见 [CodeView 记录](code-view-README.md)。

共享覆盖式滚动条的视口位置修复及镜像更新保护后，两套最终主库各通过 Listbox/OrderList 180、Terminal 84、InfiniteScroll 70 项，以及列表 5 项生命周期和 1 项滚动条位置守护。完整 List/Listy 矩阵尚有分组滚动条差异，不计入已通过组件。


## List / Listy

两套最终主库各通过 174/176 项成对检查（EList 86/86，EListy 88/90）、14 项生命周期/工厂上下文/异常恢复检查和 6 项分页尺寸检查；原生分页键盘与焦点回归失败数为 0。剩余两项仅为原版虚拟列表估算高度引起的滚动条差异，保留失败并继续标记未完成。范围、证据及复验方式见 [List / Listy 记录](list-README.md)。


## Calendar / 共享文本

Calendar 的 Qt6 四档缩放各76项、Qt5标准缩放76项及两套各14项生命周期、16项基类兼容通过。Qt5高DPI离屏圆角采样与原生ClearType差异仍保留；原版/PySide6的日期范围及点击回归各7项通过。共享显式/语义文字颜色跨样式刷新修复，两套各24项及完整2408项外观回归通过。详情见[Calendar记录](calendar-README.md)。

ESelect修复右侧预留宽度与大尺寸多选垂直居中；Qt6四档各36项、Qt5标准缩放36项通过，完整模型/远程/插槽仍待验收，见[选择框布局记录](../form/select-layout-README.md)。


图标与共享文字高度边界见 [EIcon 记录](icon-README.md)。两套 Qt 四档缩放各 118 项、各 4 项安全及完整 2,408 项外观通过；全部资源和枚举映射一致，未宣称逐枚举渲染完成。


[ELink 记录](link-README.md) 列出链接操作、回调安全与极窄宽度的检查方法。两版 Qt 在四档缩放下的外观对照每档均为 456/456。
