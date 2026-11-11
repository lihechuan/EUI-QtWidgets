# ERotatingIcon 成对验证

`rotating_icon_parity imports output` 对照原版实际 ERotatingIcon 与 Widgets 的原始 duration、running、旋转中心和动画启停。测试使用 Qt Quick 私有头文件 `qquickanimation_p.h` 读取、暂停和定位原版 RotationAnimation 的真实时钟；Widgets 定位实际 QVariantAnimation，不根据角度公式替代原版。QuickPrivate 仅属于可选验证程序，正式库和 Gallery 没有新增该依赖。

每套 72 项覆盖默认值、重复启停、停止保持角度、重新启动归零、循环边界、运行中修改 duration 及下一次启动生效、0/负/极大时长、默认/自定义旋转中心与缩放，以及真实时钟推进。设置原版 origin 使用 QQmlProperty::write，解除原有绑定，避免 QObject::setProperty 保留绑定造成错误的预期。两套全部通过。初始 Qt 6 记录 16 项失败，其中包含旧 QTimer 无法定位定帧的重复表现，不解释为 16 个独立功能缺陷；原始值被钳制与真实时间后重新启动不归零均已实际复现。

`rotating_icon_images imports output [variant]` 使用相同属性对照完整物理图像，并检查实际时钟。32 类内容、两主题、10 个时刻（0/125/250/375/500/625/750/875/1000/1125ms）共 640 帧，覆盖字形/双色图标/SVG、空值/零/负/极小/大图标、奇数/极小/零尺寸、自然尺寸、边距/对齐/字体/颜色/透明、默认/负/小数/外部旋转中心、运行中缩放、隐藏/禁用、真实不透明 QWidget 子项、裁剪开关及调用方 QGraphicsOpacityEffect。Qt 5 使用 QQuickRenderControl，Qt 6 使用 grabToImage；逐通道容差 1，不裁掉外部绘制，不归一化尺寸。两套 Qt 四档 DPR（1/1.25/1.5/2）每档 640/640。

旋转改用真实 QVariantAnimation，保留 duration 原始值、下一次启动才应用有效时长，重复赋值保持状态。绘制使用私有 RotatingIconEffect 还原旋转后外部内容，整个子树随图标变换。复用从 EAnimation 提取的 EWidgetPaintDevice 直接转发子控件绘制，避免 QWidget 的原始系统裁剪与重叠透明度问题。对不透明原生子项安装禁用的私有效果，使 Qt 在原始位置继续绘制祖先背景；它不改变子项属性或覆盖调用方图形效果，子项移到组件外后释放。组件原有 graphicsEffect 保留，使用原有绘制兼容分支。

`rotating_icon_safety output mode` 每套 15 个独立子进程：delete-running、parent-delete、effect-delete、effect-owner-delete、child-effect-delete、child-effect-owner-delete、child-reparent、foreign-effect、foreign-remove、child-foreign-effect、hide-resize，以及 input-owner-delete、input-parent-delete、input-effect-delete、input-child-delete。后四项通过实际 QWindow 鼠标事件触发回调，覆盖输入转发时删除组件、父窗口、绘制效果和子控件。两套全部通过；销毁前解除内部效果的 QObject 父级，避免 destroyed 回调删除宿主时再次删除同一效果。

`rotating_icon_input imports output [variant [time]]` 从原版实际子项的 `mapToScene()` 取得点击位置，再向两边实际 QWindow 发送事件。五个时刻、14 类核心场景及 11 个边界采样点，每档 125 项：默认/显式中心、兄弟项遮挡、禁用、两种父矩形创建顺序、按下后隐藏/禁用、移出后释放、矩形越界、普通父级裁剪、输入穿透/遮罩排除点及双层旋转；边界采样覆盖四边内外的小数点。Qt5 与 Qt6 在右/下边界的包含规则按实际原版分别处理，避免将逆变换坐标先取整造成错误命中。穿透和遮罩用原版不参与命中的 MouseArea 对照 Widgets 相应原生属性，不声称 QML 提供 QWidget 遮罩 API。两套四档全部匹配。

输入修复沿祖先链逐层逆变换坐标，保留层叠、普通父级裁剪与弱引用鼠标抓取；隐藏/禁用时取消抓取。转发事件只解释一次，避免矩形与旋转的多个路由重复改写坐标。最初 20 项有 10 项越界点击失败；按下后隐藏新增五项失败，双层旋转新增五项失败，均有修复前记录。曾出现父窗口提前显示后新增子控件未显示的测试设置问题，已显式显示子项，旧误判报告不作为缺陷证据。边界输入使用 offscreen 平台的真实透明 Tool 窗口，核对 QWidget 与 QWindow 客户区原点，排除 DontShowOnScreen 装置造成的坐标偏差。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/rotating-icon-state-routing-final-qtN/report.json`：72 项。
- `build/rotating-icon-images-current-dprS-qtN/report.json`：640 帧。
- `build/rotating-icon-safety-routing-final-MODE-qtN/report.json`：15 个独立模式。
- `build/rotating-icon-input-final-dprS-qtN/report.json`：125 项实际输入。
- `build/rotating-icon-images-routing-final-qtN/report.json`：输入修复后的 100% DPR 640 帧回归。
- `build/rotating-icon-input-before-qt6/report.json`、`build/rotating-icon-input-grab-before-qt6/report.json`、`build/rotating-icon-input-parent-before-qt6/report.json`：三组实际输入缺陷的修复前证据。
- `build/rotating-icon-input-edge-window-qt6/report.json`：边界定点 55 项中 1 项取整误判。
- `build/rotating-icon-input-edge-version-before-qt5/report.json`：同一最终入口去掉 Qt5 边界兼容分支的独立基线，55 项中 16 项失败，原退出码 1。
- `build/rotating-icon-state-before-qt6/report.json`：原始状态差异。
- `build/rotating-icon-images-before-qt6/report.json`：640 帧中 210 项失败，包含边界裁剪和子项未旋转。
- `build/rotating-icon-images-overflow-fixed-qt6/report.json`：根旋转修复后剩余 16 帧原始不透明子项背景问题。

原版与 Widgets 均后台运行，测试不显示桌面窗口或抢焦点。输入共享修改后，矩形两套四档各 46 项实际输入回归通过。当前证据尚未覆盖旋转后的悬停/滚轮/触摸、更多嵌套内容/父级变换、调用方复杂图形效果、跨屏和其他渲染后端，组件继续标记为 in-progress。
