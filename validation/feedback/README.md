# 弹层成对验证

独立开发检查，不加入组件库或 Gallery 的默认构建。需要匹配 Qt 主版本的原 EUI 插件与已构建的 Widgets 库。

```powershell
$qtKit = 'D:/application/qt/5.15.2/msvc2019_64'
cmake -S validation/feedback -B build/feedback-qt5 -G Ninja `
    -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$qtKit" `
    "-DEUI_WIDGETS_LIBRARY=$PWD/build/qt5/source/EUIWidgets.lib"
cmake --build build/feedback-qt5 --parallel
$env:PATH = "$qtKit/bin;" + $env:PATH
$env:QT_QPA_PLATFORM = 'offscreen'
$env:QT_QPA_FONTDIR = "$env:WINDIR/Fonts"
$env:QT_FORCE_STDERR_LOGGING = '1'
& ./build/feedback-qt5/feedback_parity.exe D:/code/EUI/bin/Qt5-Quick3D build/feedback-qt5-report
& ./build/feedback-qt5/dialog_parity.exe D:/code/EUI/bin/Qt5-Quick3D build/dialog-qt5-report
```

Qt 6 替换对应 Kit、库、插件和输出目录。参考窗口透明、不接收焦点，Widgets 窗口使用 `WA_DontShowOnScreen`。

`feedback_parity` 检查抽屉四个方向的进入、退出、进入中关闭及退出中重开，共 80 个位置和 opened 信号采样；另有四张稳态整图以及 32 个生命周期断言，总计 116 项。生命周期覆盖关闭拦截、延迟关闭、内容销毁/重建、百分比尺寸及父窗口调整。位置允许 QWidget 整数坐标引入的 0.005 归一化误差，整图不允许像素差。

`EUI_FEEDBACK_HEADER=1` 打开标题/关闭按钮，`EUI_FEEDBACK_DARK=1` 使用暗主题。两套 Qt 的标题布局和暗主题均已验证。每个方向使用独立 QQuickView，以避免测试结束时仍可见的参考遮罩进入下一组场景。

`dialog_parity` 检查明暗主题下的默认 220ms 进入、180ms 退出、透明度、缩放、可见性和 opened 信号；加上静态、进入五帧和退出四帧的整图合成，共 44 项。进入为 OutCubic 淡入和 0.94→1 的 OutBack 缩放，退出为 InCubic 淡出和 1→0.96 的缩放。静态逐像素相同；过渡合成允许每通道 1 个色值的取整差。定帧检查在已打开的参考对象上设置原版曲线采样值，验证绘制与合成；实时采样独立检查原版实际动画属性，不能将两者当作全部动画帧验证。

Qt 5.15.2 / Qt 6.8.3 的对话框 44/44、抽屉 116/116 通过。仍需扩展自定义内容、异步交互、拖动、更多连续中断、任意尺寸/DPR 和其他弹层组件。Windows 原生字体渲染与软件场景图存在差异；当前静态零像素结论仅适用于上述软件后端。

`EUI_DIALOG_CONTENT=1` 为对话框加入标题、正文和页脚按钮。该模式的明暗主题静态整图已修正为零像素差；缩放帧中少量字形边缘仍与软件场景图存在差异，当前不能通过全部 44 项，失败证据保留在 `build/dialog-content-layout-qt5/report.json`。空内容 44/44 的结论不适用于带文字的全部缩放帧。

## Popover、Tooltip 与 Popconfirm

`popover_parity` 参数相同。默认使用 EPopover；`EUI_POPOVER_KIND=EToolTip` 或 `EPopconfirm` 切换共享实现，`EUI_POPOVER_EFFECT=light/dark` 指定效果，`EUI_POPOVER_LONG=1` 使用中英文长文本。

每次运行 144 个静态场景：两套主题、箭头开关、八种 placement、窗口中央和两端边缘、侧向 start/center/end 对齐。参考和 Widgets 使用相同英文按钮文字。逐像素比较包含箭头越出面板的区域与方向回退。Qt 5 / Qt 6 的 Popover、默认 Tooltip、浅色 Tooltip、Popconfirm 均已各通过 144/144。Qt 5 Popover 的长文本矩阵也通过。已有悬停、键盘、延迟关闭、内容工厂、禁用/隐藏和引用销毁检查通过；尚未覆盖全部自定义内容和任意 DPR。

## 消息与通知

`toast_queue` 无需参数，直接运行 `& ./build/feedback-qt5/toast_queue.exe`。它检查 `EMessage` 和 `ENotification` 在内容工厂内再次打开消息时的键值、各方向的数量上限和资源释放。测试还会在创建期间切换挂载窗口，检查无效的父子关系不会破坏已有队列，并验证窗口变更或管理器销毁后其余卡片会重新排列。

`toast_parity` 依次接收 QML 模块导入目录、输出目录和可选的场景名过滤词。默认 144 个静态场景覆盖消息和通知、明暗主题、Primary/Success/Danger、三个方向、图标和关闭按钮开关。`EUI_TOAST_LONG=1` 使用中英文长文本，`EUI_TOAST_PLAIN=1` 使用 plain 背景。`EUI_TOAST_DYNAMIC=1` 检查 6 条方向序列的 60 个进入和退出采样，`EUI_TOAST_STACK=1` 检查关闭首条后其余卡片重排，共 36 个采样。动态坐标允许 1px 整数取整差，opacity 容差为 0.001。

Qt 5 / Qt 6 静态各 144/144、动态各 60/60、堆叠各 36/36 通过。消息正文沿用原版 13px TextEdit 的尺寸与换行路径。消息进入使用 OutCubic，退出使用 InCubic。通知进入和退出使用 InOutCubic，上方通知重排的纵向时长增加 100ms。自定义内容的外观、多次中断和更多输入组合仍需扩展。

将 `EUI_TOAST_REPEAT` 设为 `3` 或 `12` 并用 `message-` 过滤场景，可分别比较一位和两位分组徽标。将 `EUI_TOAST_PROGRESS` 设为 `1`、`2`、`3` 或 `4`，分别检查无文字、外侧文字、条纹和内侧文字，每组 72 个通知场景。静态进度接近 100%。

`EUI_TOAST_COUNTDOWN=1` 检查两套主题、三个方向的进入、倒计时、悬停暂停和离开重启。共 42 个实时采样，剩余比例容差为 0.025。该模式的进入动画为 100ms，保持时间为 1000ms。QML 端设置管理器的 `animationDuration`，Widgets 端设置单条通知的同名参数。

## MessageBox 与 Loading

`messagebox_parity` 使用同样的两个路径参数，可追加场景名过滤。矩阵为两套主题、四种样式、普通正文及三种输入类型、错误提示开关，共 56 项，逐像素比较整张窗口。Qt 5 / Qt 6 各 56/56 通过。参考窗口带有与 Widgets 相同的底色，避免多行输入渲染时透明根节点的黑底影响比较。

`loading_parity` 覆盖两套主题、内嵌/遮罩、Material、顺逆时针、背景圆环开关及四个定帧，共 128 项。`EUI_LOADING_ODD=1` 改用奇数尺寸窗口。对照在暂停后将原版角度/Material 相位设置为与 Widgets 相同的采样值，仅验证绘制与合成；不代替实时动画时序检查。每通道允许 1 个色值的取整差。Qt 5 首批 128/128 通过。

## Alert

alert_parity original-import-directory output-directory [case-filter] 比较明暗主题、success/info/warning/danger 四种状态色、light/dark 效果及标题、描述、文字关闭、自定义内容四种布局，每组 64 画面。默认、禁用、居中、隐藏图标、220px 窄宽各另做 64 个实际关闭与 closed 信号检查；关闭按钮隐藏、悬停、按下各 64 画面。两套 Qt 均为 832/832 项通过，所有画面逐像素一致，汇总为 build/alert-accepted-qt5.json / qt6.json。分项 build/alert-accepted-名称-qt5 / qt6 的名称为 default、disabled、center、no-icon、narrow、locked、hover、pressed。

禁用描述文字复用现有禁用配色；关闭按钮保留原版 4px 背景圆角，按下时保持悬停背景。奇数高度的背景和字形分别按原版节点取整。测试确认原版 hovered/pressed 真正进入目标状态；较早误选内部 MouseArea 的悬停报告不作为有效证据。自定义图标为 20px，标题/描述自然高度为 39/21px。任意内容、动态尺寸、字体/DPR 和全部输入组合仍未完整验收。


## DynamicDialog 与 DialogService

dynamic_dialog_parity original-import-directory output-directory [case-filter] 成对检查两套主题、直接创建/服务创建、80/140px 自然高度内容，包含参数与 dialogRef、整窗画面、参数替换与旧内容销毁、增高/收缩、resolve 结果、服务移除、重开清空结果、reject 与 finish 只触发一次。默认两套 Qt 各 72/72 项通过，报告为 build/dynamic-dialog-accepted-qt5 / qt6；EUI_DYNAMIC_FIXED=1 使用直接创建的 300px 固定高度窗口，各 40/40 项通过，报告为 build/dynamic-dialog-fixed-accepted-qt5 / qt6。画面逐像素一致。

DialogService 默认高度由内容计算；动态内容在窗口仍采用自然高度时随参数缩放，显式增高的窗口继续保留高度；较高窗口内的内容顶部对齐。原有 dialog/drawer/alert/loading/dynamic/service/messagebox 回归两套 Qt 均通过，见 build/alert-dynamic-legacy-final-qt5.log / qt6.log。

EUI_DYNAMIC_ZERO_EXIT=1 将直接创建路径的 exitDuration 改为 0。Qt 6 原版及 Widgets 为 20/20 通过；Qt 5 为 18/20，原版在 resolve('Done') 后报告 accepted=false，Widgets 为 true。失败和值保留在 build/dynamic-dialog-zero-conflict-qt5/report.json，Qt 6 对照为同样前缀 qt6。该原版顺序冲突等待统一处理原则，相关行为未修改。工厂失败、任意组件、回调顺序、字体/DPR 和所有连续中断仍需扩展。


## DynamicDialog 原版与 Python 版修复

用户已确认修复原版缺陷。每次打开独立保存完成记录，accepted/rejected 按当前可见周期或已关闭周期处理；普通 closed 的拒绝完成延至当前调用栈后，兼容 Qt 5 先关闭后 accepted、Qt 6 先 accepted 后关闭。结果和回调在关闭时保存，避免快速重开串轮；延迟回调检查对象存活。两版 QML 共用的控制回归在 Qt5.15.2、Qt6.8.3、PySide6/Qt6.12.0 各 19/19，覆盖 0/30ms、resolve/accept/done/reject/close 和快速关闭重开。两套 Qt 的 EUI_DYNAMIC_ZERO_EXIT=1 成对矩阵 build/dynamic-original-fixed-qt5 / qt6 各 72/72，通过后取代前文未决冲突；工厂失败、所有回调重入与任意输入仍未完整验收。


EUI_LOADING_SVG=1 使用本地双色 SVG 检查两主题、内嵌/遮罩、顺逆时针和四个旋转采样，每套 Qt 128/128 通过，报告 build/loading-svg-accepted-qt5 / qt6。旋转图片使用 pixmap 缓存并关闭额外矩形边缘抗锯齿；修复前两套 Qt 各 64/128 失败，报告 image-async-svg-loading-qt5 / qt6。默认圆环各 128/128 回归通过，见 loading-svg-regression-ring-qt5 / qt6。
