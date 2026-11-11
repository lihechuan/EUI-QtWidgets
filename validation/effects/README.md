# 视觉效果成对验证

库与 Gallery 不依赖原版 QML。检查程序只在开发时加载原版插件；参考窗口透明且不接收焦点，Widgets 使用 `WA_DontShowOnScreen`，所有程序在后台运行。

## ERipple

构建本目录时指定 `EUI_WIDGETS_LIBRARY`、Qt 的 `CMAKE_PREFIX_PATH`，并使用与主库一致的工具链。`ripple_parity imports output [variant]` 比较两主题、20 类输入及 0/20/50/80/100% 五个动画帧，共 200 项。覆盖中心/角落/边界外/分数坐标，1px、奇数、横长/纵长尺寸，默认/显式/半透明/透明颜色、时长、禁用、播放中缩放/改色/主题切换/禁用/切换目标和重新触发。整图比较每通道容差 1，同时检查返回值和准确通知次数。

参考端用公开 QML `AnimationController` 驱动组件自身的 `ParallelAnimation`，并断言实际 scale/opacity；不手工代写动画帧。Widgets 暂停自身的 `QVariantAnimation` 后定位时间。Qt 5 使用公开 `QQuickRenderControl` 按实际 DPR 抓图，Qt 6 使用 `grabToImage`；截图物理尺寸必须一致。

`ripple_input imports output` 检查 20 项：真实左/右/中键、禁用组件/目标、释放到外侧、长拖动、越界后返回、斜向短移、短移、子项、重复点击、移出返回、切换目标、阈值正好相等/超过、斜向超过、分数坐标及子项传播、零时长。移动事件包含完整 local/window/global 坐标和按键状态。Qt 5 在正好等于拖动阈值时仍接受，Qt 6 取消；实现保留这一实测版本差异。Qt 6 Widgets 在构造传播事件时会取整 globalPosition，组件从接收项局部浮点位置还原坐标，并只跟踪初始接收项，避免父级传播覆盖按下位置。

`ripple_safety output mode` 的 15 个独立模式：internal、internal-child、repeat、detach、target-destroy、delete、click-delete、delete-target、click-delete-target、reenter、switch-target、finish、finish-zero、surface-destroy、detach-reenter。覆盖非法内部目标、重复挂载、解除/销毁/恢复、通知内删除/再次触发/换目标，以及正常和零时长完成。

修复复用既有 `EControlStyle::drawSurface`，保留原版先画大圆再缩放的纹理采样与独立透明度；目标缩放保留原波纹左上角，改色和主题变化立即刷新，播放中禁用不截断当前淡出。切换目标复用当前波纹，解除目标先清引用再脱离并销毁，内部目标拒绝以避免父子循环。零时长立即完成；负时长继续保留 Widgets 原有的 1ms 安全处理，原版无效负时长的告警/旧动画参数不作为兼容目标。

原版及 Python 同步增加 `wave.visible: scale > 0 && opacity > 0`，修复 Qt 6 奇数尺寸零缩放首帧的孤立实心像素。新增独立 QML 回归分别验证零缩放/透明隐藏与无效 pulse；测试容器显式可见，避免祖先隐藏掩盖该问题。原版 Qt 5 / Qt 6、Python 各 4/4；使用修改前组件内容的独立复现为 3/4，失败位于零缩放隐藏断言。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/ripple-images-accepted-dprS-qtN/report.json`：每档 200 项。
- `build/ripple-input-accepted-qtN/report.json`：20 项。
- `build/ripple-safety-MODE-qtN/report.json`：15 个独立模式。
- `build/ripple-before-qtN/report.json`：200 项初始矩阵，Qt 5 为 83 项、Qt 6 为 97 项差异；初始帧定位直接设定视觉值，后续最终矩阵改为驱动原动画。
- `build/ripple-input-expanded-before-qt6/report.json`：18 项中的 6 项输入差异；Qt 5 的移动事件投递问题另由直接发送完整事件修正，不计为产品缺陷。
- `build/ripple-zero-before-qt6/report.json`：时长 0 被改成 1 的独立失败。
- `build/ripple-internal-before.json`：两种内部目标均使子进程超过 5s，已终止；修复后模式正常退出。
- 原版 `build/doc-refresh/ripple-valid-before-qt6.txt`、`ripple-fixed-qtN.txt`；Python `test-results/ripple-fixed.txt`。

其他平台/硬件渲染后端、原生触摸/笔输入、复杂嵌套裁剪与多重效果组合仍待验收。`attach(nullptr)` 保留 Widgets 解除挂载的接口语义；QObject 组件不提供 QML Item 自身承载内容的默认插槽。


## EShadow

`shadow_parity imports output [variant]` 包含两主题、48 类输入，共 96 项整图与有效属性检查。覆盖 elevation 0/1/4/8/16/32、负值和超上限，radius 0/4/4.75/16/100/负值，显式/半透明/透明阴影和目标，奇数/1px/窄高/宽大/零尺寸、文字内容、隐藏/禁用、移动/缩放/重挂载、动态主题/颜色/半径/高度、普通与 EClip 祖先、多阴影叠加及移除/删除/改色/调整高度/重排、外部替换/禁用效果和目标重挂载。每通道容差 1，不裁掉阴影边缘；属性比较原版 ShadowRenderer 的有效 color/radius/elevation。原版外层无效输入的原始属性值并未由该断言证明与 Widgets 相同。

同一目标现在共用已有的一个 `QGraphicsEffect`，按挂载顺序绘制各个 EShadow；移除某个实例保留其他阴影。引用使用 QPointer，更新和销毁时先切换状态，旧效果销毁回调中的重新挂载优先于旧一轮操作；析构期间拒绝再次挂载。原生 `EShadow::apply()` 的 QGraphicsDropShadowEffect 接口保持原有模糊半径/偏移，不作为 QML 阴影算法。

EContainer 的外溢补画移入 EShadow 私有方法，检查效果仍属于当前实例并止于 EClip，避免越过明确裁剪边界或在外部替换效果后留下旧阴影。普通非裁剪 EContainer 保留补画。

分数缩放使用与 QQuickPaintedItem 一致的纹理尺寸舍入和纹理内缩放；复用从 EQRCode 提取的 `EControlStyle::drawPaintedTexture` 处理 Qt 6 的平滑采样、分数物理原点与边缘覆盖。Qt 5 保留其软件 PainterNode 的未平滑最终缩放。相关实现依据见 [Qt 5 QQuickPaintedItem](https://github.com/qt/qtdeclarative/blob/v5.15.2/src/quick/items/qquickpainteditem.cpp) 与 [Qt 5 软件 PainterNode](https://github.com/qt/qtdeclarative/blob/v5.15.2/src/quick/scenegraph/adaptations/software/qsgsoftwarepainternode.cpp)。

Qt 5 的非采样场景从创建起就置于同一 QQuickRenderControl 窗口，先生成初始场景，再执行动态操作；最终抓图后才脱离。EClip 场景改为实际 EClip 并等待内部采样完成，最终用 QQuickRenderControl 按物理大小抓图。此前将已经渲染的对象树临时移到另一个窗口，会使隐藏第一个阴影后的圆角合成改变 2～3 色值；标准缩放 grabToImage 与新的稳定离屏窗口结果一致，四档定向各 2 项均无像素差异。不修改生产颜色或扩大容差来补偿这种抓图差异。Qt 6 继续用 grabToImage。

`shadow_safety output mode` 共 15 项：repeat、detach、target-destroy、delete、delete-during-detach、reenter-detach、destructor-reenter、replace、restore、replace-delete、replace-reenter、share-remove、share-delete、share-target-destroy、native-apply。两套 Qt 各 15/15。析构回调重挂载的初版有 1 项失败，修复后不再留下失去拥有者的效果。

本批两套 Qt 四档 DPI 每档 **93/96**：仅浅色的 zero-width、zero-height、zero-size 三项保留失败。原版给零尺寸目标仍画一圈阴影，Widgets 不绘制；已向用户确认采用何种行为，未擅自改动该语义。深色默认阴影与背景同色，零尺寸的对应检查通过不能证明轮廓行为等价。新增边界前的 90 项矩阵在两套四档均全部通过。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/shadow-after-clip-dprS-qtN/report.json`：EClip 绘制更新后的最新 96 项；每档仅上述 3 项待确认差异。
- `build/shadow-after-clip-safety-MODE-qtN/report.json`：更新后的 15 项安全回归。
- `build/shadow-images-final-dprS-qtN/report.json`：较早的 96 项及上述 3 项待确认差异。
- `build/shadow-images-accepted-dprS-qtN/report.json`：加入零尺寸前的 90 项通过。
- `build/shadow-safety-MODE-qtN/report.json`：15 项均通过。
- `build/shadow-baseline-dpr1-qt6/report.json`：72 项中裁剪/叠加 2 项失败；首次 text 布局不一致的旧探针不作为产品失败证据。
- `build/shadow-baseline-dpr1.25-qt6/report.json`：72 项中 37 项差异；纹理/边缘修复后普通矩阵通过。
- `build/shadow-safety-initial-destructor-reenter-qt6/report.json`：析构重挂载的失败。
- `build/shadow-early-capture-dprS-qt5/report.json`：稳定离屏窗口下的 2 项定向复核。
- `build/qrcode-shadow-helper-dprS-qtN/report.json`：二维码共享绘制回归，每档 76 项；`build/qrcode-shadow-helper-guards-qtN/report.json` 每套另 5 项，全部通过。

主库和 Gallery 两套构建通过。除零尺寸策略外，其他平台/硬件后端、更多原生变换与圆角/多层裁剪、特殊图形效果混用，以及全部生命周期组合仍待验收。`attach(nullptr)` 保留解除挂载的 Widgets 接口语义。


## EAcrylic

`acrylic_parity imports output [variant]` 在两主题下检查 40 类输入，共 80 项画面、属性及 Ready 状态。包括无源/默认模糊/0/1/64/128 及越界半径、零/全/半透明/显式 tint、无噪点/全噪点、圆角边界、奇数/1px/零宽高、超过 512px 的源图、缩小源图、部分超出源图、透明/渐变源、禁用/隐藏、移动/缩放/改色、显式刷新、实时/冻结源、源本身与祖先移动/尺寸变化及隐藏源。每通道容差 1，整图比较，不忽略圆角边缘；要求参考与 Widgets 都达到预期 Ready，不能用两个空占位图视为加载成功。

参考通过本地 PNG 的同一像素源与实际 BackdropRenderer 采样，Widgets 使用不添加背景的原生源控件。实时更换源后等待两端至少 3 次后续完成，避免把更改前已经在途的一帧误认为新内容；125% Qt 5 的定向连续 8 次复核通过。冻结模式同时验证内容变化后没有再次完成通知。Qt 5 最终截图用实际 DPR 的 QQuickRenderControl，背景源的内部 grabToImage 保持原版路径；Qt 6 使用 grabToImage。

绘制先进入按物理尺寸取整的纹理，再复用 `drawPaintedTexture` 合成，以保留 QQuickPaintedItem 的圆角、透明层和噪点取整。源截图使用实际截图宽高与源逻辑宽高的比例裁剪。Qt 5 软件后端的内部 grabToImage 返回请求的逻辑大小；Qt 6 返回含 DPR 的物理大小，分别匹配两端采样。模糊算法仍复用原有 EffectImages，与原版的三次 boxPass 相同。

模糊任务采用项目既有的 QObject + QRunnable / QThreadPool 方式，完成经 queued signal 回到界面线程；没有新增 Qt 模块或第三方依赖。修订号丢弃过期结果，清空、换源和控件销毁不会应用旧任务；界面线程仍负责原生控件截图。源或面板祖先的几何变化在非 live 模式下也会更新采样区域。允许显式抓取隐藏源，拒绝自身/祖先源，保持对源的非拥有关系。

`acrylic_state imports output` 两套各 26 项：属性改变/重复赋值、非有限 radius、tint 别名、无源 refresh、源设置/重复/清空/拒绝/销毁、自然尺寸 0，以及主题默认/显式/与默认相同的显式颜色和无关主色变化。比较准确 changed/readyChanged 次数及属性。显式赋值通过 QML 表达式完成，以正确解除默认颜色绑定；直接 C++ setProperty 不代表 QML 赋值会解除绑定的路径。

`acrylic_safety output mode` 两套各 13 项：ready-delete、changed-delete、source-ready-delete、destroyed-ready-delete、ready-reenter、self、ancestor、async、worker-delete、worker-clear、worker-replace、capture-delete、capture-reenter。后台检查先占满线程池，要求模糊结果在释放工作线程前保持未就绪、界面心跳仍运行，完成通知在界面线程上；清空/替换时不能多发旧结果的 Ready。另检查源 paint 回调删除面板或换源。通知后销毁使用 QPointer 保护；部分旧程序即使未崩溃也存在销毁后继续发通知的路径，不将这类用例表述为已复现的崩溃。

两套最终主库的四档缩放每档 80/80、状态各 26/26、安全各 13/13，主库与 Gallery 构建通过。Gallery 的 EAcrylic API 增加 sizeHint 声明，其余目录项保持原样。

证据：

- `build/acrylic-images-accepted-dprS-qtN/report.json`：N 为 5/6，S 为 1/1.25/1.5/2，每档 80 项。
- `build/acrylic-state-accepted-qtN/report.json`：26 项。
- `build/acrylic-safety-MODE-qtN/report.json`：13 个独立模式。
- `build/acrylic-before-qt6/report.json`：66 项中 34 项失败，包含直接绘制的边缘取整及改色后未重新采样；最终使用纹理后匹配。
- `build/acrylic-state-before-qt6/report.json`：22 项中 8 项失败，涵盖重复通知、refresh 通知和自然尺寸。
- `build/acrylic-worker-before-qt6/report.json`：修改前的实际 EAcrylic 实现在线程池被占满时仍在界面线程完成模糊，async 断言失败。临时检查仅补入新头文件要求的 sizeHint 接口以完成链接，旧采样/模糊逻辑不变。
- `build/acrylic-source-extra-source-hidden-qt6/report.json`：隐藏源无法 Ready，修复后 `build/acrylic-hidden-fixed-qt6/report.json` 2/2。
- `build/acrylic-parent-before-source-parent-move-qt6/report.json`、`panel-parent-move`：各 2 项未刷新；修复后对应 `parent-fixed` 各 2/2。
- `build/acrylic-source-physical-dprS-qt6/report.json` 与 `build/acrylic-source-qt5-adjusted-dprS/report.json`：超上限源图采样的定向复核；Qt 5 内部抓图的诊断日志 `build/acrylic-source-capture-probe-qt5.log` 明确为请求 512×102、输出 512×102、窗口 DPR 2。

其他平台/硬件后端、任意源变换和跨窗口/跨屏 DPR、完整内容布局与焦点、强制同步销毁发生在 Qt 自身绘制栈中的情况、所有无效颜色类型及复杂异步交错仍待验收。本轮未将 Python 的不同模糊/噪点实现宣称为已对齐，也未修改它或原版 BackdropRenderer 已有的高 DPI 修复。


## EClip

`clip_parity imports output [variant]` 在两主题下覆盖 24 类输入，共 48 项整图检查：方形、默认/显式/分数/负数/超大半径、奇数/1px/零宽高、超过 512px 采样上限的宽内容、透明图片、越界内容、文字、空内容、禁用/隐藏、动态半径/尺寸/内容尺寸/位置、嵌套 EClip，以及有边框的圆角子项。参考图片必须加载成功，正尺寸可见 EClip 的 BackdropRenderer 必须就绪；嵌套场景要求两个采样器都就绪。

软件路径由整数区域遮罩改为内容截图及抗锯齿圆角纹理。采样尺寸保持原版 512px 逻辑上限，Qt 5 内部采样使用逻辑像素，Qt 6 使用物理像素；保留 Qt 6 投影矩形的整数截断及中间图 DPR，避免奇数尺寸映射和嵌套绘制裁掉内容。最终纹理复用已有 `drawPaintedTexture`。实现依据见 [Qt 软件 Layer](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/scenegraph/adaptations/software/qsgsoftwarelayer.cpp) 及 [QWidget 效果绘制](https://github.com/qt/qtbase/blob/v5.15.2/src/widgets/kernel/qwidget.cpp)。

带阴影子项在嵌套效果中改为独立内容纹理，避免共用绘制器重复应用位置偏移；普通阴影仍走原有路径。基础圆角读取实际绘制设备的 DPR，阴影纹理则保持目标窗口 DPR，分别匹配原版矩形原语和 QQuickPaintedItem。更新后两套 Qt 四档阴影各 93/96，仍仅保留此前等待用户选择的 3 项零尺寸轮廓差异；每套 15 项安全回归通过。

输入保持原版矩形范围，透明圆角仍能接收内部按钮点击。`clip_input imports output` 每套 9 项，检查中心、透明角、边缘、外侧、禁用、隐藏、缩放、半径归零和自然尺寸 0。`clip_safety output mode` 每套 8 项：重复设置、非有限/负值、删除控件、删除内部效果、删除内部效果后立即删除控件、外部透明度效果、重挂载、删除子项。外部 QGraphicsEffect 保留，使用既有整数圆角遮罩兼容；该扩展组合不具备常规路径的抗锯齿等价保证。

两套四档每档 48 项：Qt 5 全部逐像素通过；Qt 6 的 100%/150%/200% 全部通过，125% 为 46/48。后两项仅是原版圆角矩形在底边留透明细线，Widgets 保持用户此前授权修复的连续填充。报告保留原始 `matched:false`、240 个差异像素和非零退出码；另行检查内部色值区间，证明 `referenceContinuous:false`、`widgetsContinuous:true`，不扩大容差或把原版细线重新画回去。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/clip-images-accepted-dprS-qtN/report.json`：上述 48 项及两项已说明的原版细线差异。
- `build/clip-input-final-qtN/report.json`：9 项。
- `build/clip-safety-final-MODE-qtN/report.json`：8 个独立模式。
- `build/clip-before-qt6/report.json`：初版整数遮罩的 46 项中 30 项差异。
- `build/shadow-clip-current-qt5/report.json`：实际 EClip 内阴影目标重复平移，修复前两项失败。
- `build/shadow-after-clip-dprS-qtN/report.json`：完整阴影回归。
- `build/compare-clip-rendered-qtN/report.json`、`inplace-clip-rendered-qtN/report.json`、`status_view-clip-rendered-qtN/report.json`：改用实际原版 EClip 后各 4、2、10 项通过。
- `build/appearance-after-clip-qtN/report.json`：共享基础绘制更新后，两套完整外观各 2408/2408。

主库与 Gallery 构建通过，Gallery API 展示增加 sizeHint 声明。其他平台/硬件后端、任意祖先变换、跨屏 DPR、外部效果混用和更复杂内容生命周期仍待验收。未修改本轮无关的 Divider 实现，也未改动原版或 Python 的既有修复。


## EBorderBeam

`border_beam_parity imports output [variant]` 包含 46 类输入、两主题、0/12.5/50/87.5% 四个定帧，共 368 项整图及自然尺寸检查。覆盖线长 0/1/分数/大于周长、数量 0/3/64/超限、零/分数/超大半径、线宽边界、整数/半数/四分之一 outset、奇数/1px/零宽高、显式/半透明/透明颜色、多色/乱序/重复/空/无效渐变、颜色空白和 percent 空串/null、禁用/隐藏/减少动画、内容尺寸、动态尺寸/位置/颜色/主题、兄弟项遮挡及实际 EClip 内容槽裁剪。原版 Canvas 和 Widgets 分别固定 phase，正常时钟另行验证；每通道容差 1，不裁掉光线边缘。

绘制使用与 Canvas 相同的透明图像缓冲，再平滑合成，避免把每段半透明线直接叠到窗口背景造成取整差异。缓冲先取整逻辑尺寸，再按窗口 DPR 分配和绘制，不把路径额外拉伸到舍入后的像素宽度；保留小数 outset 的真实位置。线宽不再因控件大小被额外缩短。兄弟绘制层跟随组件在父级中的位置，不再越过后创建的遮挡项，支持 raise/lower 后同步。空内容自然尺寸为 0，直接子项按几何范围计算，显式 contentLayout() 继续使用 Qt 的布局尺寸。Gallery 的 API 展示同步增加 sizeHint。

原版 Canvas 的部分逻辑尺寸及物理尺寸带小数时，clearRect 未覆盖最后一列/行，导致同一帧重复绘制后颜色加深。按照用户已确认的三端修复原则，原 EUI 与 Python 版都扩展清除范围至完整像素外，重新生成 Python 组件资源。新增 QML 回归要求反复绘制的 PNG 内容完全不变；修改前原版 Qt 5/Qt 6 和 Python 都在该测试失败，修改后三端四档 DPI 全部通过。QtTest 日志的 3/3 包含初始化和清理，实际为 1 个回归测试函数。

`border_beam_state imports output` 每套 44 项，覆盖开始/推进/停止/重新开始、隐藏/显示、禁用/启用、减少动画开关、零宽恢复及有效边界属性。停止后保持当前帧，重新启动从 0 开始；时长以整数毫秒截断，匹配 NumberAnimation。实际推进允许 phase 差 0.025，定帧图片仍使用严格像素检查。数值比较使用原版 beamCount/beamSize/expansion/strokeWidth 的有效值；原版原始越界属性与 Widgets 已有钳制后 getter 的差别不作为原始属性等价证明。

`border_beam_safety output mode` 每套 12 个独立模式：delete、surface-delete、surface-owner-delete、surface-reenter、surface-reparent、destructor-reenter、parent-delete、child-delete、invalid、sibling-order、layout-hint、layout-remove。旧绘制层清引用后再删除，允许销毁回调删除组件或重新设置状态，回调的新绘制层优先；析构期间停止时钟并拒绝重建。修改前三种删除/重入模式的子进程出现栈溢出或堆损坏，修复后全部正常退出。普通析构重入原先未崩溃，不把它描述为已复现的崩溃。

两套 Qt 四档每档 368/368、各 44/44 状态、各 12/12 安全及布局兼容通过，主库和 Gallery 构建通过。有关缓冲与图像节点的实现依据见 [Qt Canvas 图像缓冲](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/items/context2d/qquickcontext2dtexture.cpp) 和 [Canvas 节点配置](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/items/context2d/qquickcanvasitem.cpp)。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/border-beam-images-accepted-dprS-qtN/report.json`：每档 368 项；实际 EClip 通过公开 content 列表追加，并等待 3 次新采样完成。
- `build/border-beam-state-accepted-qtN/report.json`：44 项。
- `build/border-beam-safety-accepted-MODE-qtN/report.json`：12 个独立模式。
- `build/border-beam-before-full-qt6/report.json`：初版 312 项均因空内容 24px 自然尺寸不符而失败，同时保留各项实际像素差异；不能把 312 全算为画面差异。
- `build/border-beam-state-before-qt6/report.json`：44 项中 10 项失败，涉及重新启动与毫秒取整。
- `build/border-beam-safety-before-MODE-qt6.log`：surface-owner-delete、surface-reenter、surface-reparent 的崩溃日志；没有伪造缺失的报告。
- `build/border-beam-layout-before-qt6/report.json`：自然尺寸修正后的显式布局兼容检查先失败，补回 Qt 布局路径后通过。
- 原版 `build/doc-refresh/border-beam-before-qtN.txt`、`border-beam-fixed-dprS-qtN.txt`；Python `test-results/border-beam-before.txt`、`border-beam-fixed-dprS.txt`。

其他平台/硬件后端、极端数值及复杂对象颜色、复杂内容布局/外部变换、跨窗口/跨屏 DPR 及同步销毁发生在 Qt 自身绘制栈中的情形仍待验收。Widgets 的 outset 10000 上限及显式 setPhase 接口继续作为其既有安全/定帧扩展。本轮未修改同文件的 Shadow/Ripple 实现。


## EParallaxView

`parallax_parity imports output [variant]` 比较 20 类场景、两主题和五个滚动位置，共 200 项画面、自然尺寸与滚动状态。覆盖默认、0/1/负速度、无背景/空内容/短内容、奇数/1px/零宽高、禁用/隐藏、播放中改速/缩放/替换/清除背景、渐变、半透明颜色及调用方的 QGraphicsOpacityEffect。滚动位置为 0/1/4/41/超过最大值，按实际最大值截断；画面逐通道容差 1，不裁掉边界。零宽原版 Column 忽略零宽子项，Widgets 测试内容同步为空，避免用不同的内容高度误判滚动范围。

背景通过私有的子层和小数位移效果绘制，保留调用方原有图形效果；普通图元仍直接使用浮点绘制器，避免先转纹理造成条纹边界提前取整。逻辑裁剪矩形先取整再映射，与 [Qt 软件裁剪节点](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/scenegraph/adaptations/software/qsgsoftwarerenderablenodeupdater.cpp) 一致；背景高度保留实际值用于裁剪。显式 painter clip 防止嵌套效果重设系统裁剪后让后续前景越界。

自然尺寸对齐为 400×300。清除背景立即隐藏旧层，再延迟销毁；修复没有内容时空指针与内部对象比较导致无法清除。移动列表使用弱引用快照和修订号，回调删除组件或重新调整图层后停止旧一轮更新。`addLayer` 继续保留 Widgets 扩展接口的整数几何语义。

`parallax_state imports output` 每套 33 项，分别核对默认/滚动/改速/重复赋值/负速度/1/0/缩放后的速度、滚动、小数位置和取整后的背景高度，以及自然尺寸。`parallax_safety output mode` 每套 11 个独立模式：clear-empty、clear、repeat、invalid、background-delete、foreign-effect、layer-delete、move-delete、move-reenter、move-add、move-layer-delete。全部通过；修复前 clear-empty/clear 两项失败。其他回调检查原版未必崩溃，不作为已复现崩溃证据。

两套 Qt 四档每档 200 项：100% 为 200/200、125% 为 198/200、150% 与 200% 为 192/200。失败仅在调用方 QGraphicsOpacityEffect 的纹理化路径，浮点位移后的条纹边界与 QML 子项直接透明度绘制不同；保留原图、`matched:false` 和非零退出码。普通半透明颜色、负速度裁剪和其他场景均匹配，没有扩大容差或修改调用方效果。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/parallax-images-final-dprS-qtN/report.json`：上述 200 项及已说明的 0/2/8/8 项外部效果差异。
- `build/parallax-state-final-qtN/report.json`：33 项。
- `build/parallax-safety-final-MODE-qtN/report.json`：11 个独立模式。
- `build/parallax-before-full-qt6/report.json`：170/170 初始失败均包含自然尺寸差异，不能称为 170 个像素缺陷。
- `build/parallax-before-dpr1.25-qt6/report.json`：初始取整位移的定向差异。
- `build/parallax-safety-before-clear-empty-qt6/report.json`、`clear`：清除路径回归失败。
- `build/parallax-logical-clip-negative-dprS-qt6/report.json`：逻辑裁剪规则修复后四档定向各 10/10。

两套主库与 Gallery 构建通过，Gallery API 展示增加 sizeHint。外部效果的高 DPI 画面差异、任意背景内容的分数高度布局、连续滚轮/拖动与惯性、复杂祖先变换/裁剪和硬件后端仍待验收。本轮未修改原版或 Python 版。


## EAnimation

`animation_parity output [effect|state|painter] [variant]` 直接编译原版 `source/utils/EAnimation.cpp`，运行原版 Controller 与 Widgets 真实动画。测试中仅开放私有访问以暂停并定位实际 QVariantAnimation 时钟，不复制公式或手工代写变换。Qt 5 使用 QQuickRenderControl，Qt 6 使用 grabToImage，比较完整物理截图，逐通道容差 1。EUI_REFERENCE_ROOT 指向原版源码，默认使用相邻的 EUI 目录；依赖仅属于验证程序。

矩阵包含原版实际返回的 83 种效果、两主题和 0/12.5/25/50/75/100% 六帧，每类内容 996 项。九类内容为默认 80×40、奇数 81×41、1×1、宽扁 160×20、半透明底色、真实 QWidget 子项，以及真实 ERectangle 的普通、越界子项、嵌套越界子项。九类均覆盖 100% / 125% / 150% / 200%。两套 Qt 共 72 份报告、71,712 帧，时钟、映射边界和整图像素全部匹配；不裁掉边界或扩大容差。ERectangle 的独立样式和输入验证见 [外观验证](../appearance/README.md)。

绘制改用私有 QPaintDevice/QPaintEngine 直接转发图元，避免 QPicture 把矩形转成路径而改变抗锯齿边缘，同时使透明度在重叠图元合成前生效。绘制设备向内容公开实际变换，移除源 paint engine 状态中已包含的 DPR，避免再次缩放；动画根变换保留原版的 float 矩阵精度，子项继续按软件场景图组合。无边框矩形按 [Qt 软件节点的脏区](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/scenegraph/adaptations/software/qsgsoftwarerenderablenode.cpp) 在逻辑坐标中取整后裁剪，再应用 DPR。文字直接交给目标 paint engine，避免再次绘制装饰线。

边界先在局部计算后平移，奇数宽高中心保留半像素，默认重载时长为 300ms。停止、完成与析构在删除效果前清引用、移除活动记录，删除前解除 QObject 父级，回调后检查弱引用；恢复 ERectangle 时同步重建越界绘制，避免完成帧短暂缺失子项。原有调用方图形效果保留，动画拒绝替换它。

`state` 每套 45 项，比较效果清单、默认选项/重载、零/最大/负/分数/字符串/布尔/null/无限时长、距离/曲线边界、未知选项/效果、空目标、退出保留和 stop 恢复，全部通过。`animation_safety output mode` 每套 9 个独立模式：foreign-effect、target-delete、effect-delete、stop-target-delete、finish-target-delete、stop-controller-delete、destructor-reenter、replace、invalid-preserves，全部通过。

`painter` 使用未播放动画的原生 QWidget 画面作为参考，比较 pulse 的零时刻及 stop 恢复，不把这些场景当作 QML 成对证据。五种内容、两主题共 10 项，覆盖整数/小数图元、椭圆、线、点、多边形、路径、区域/路径裁剪、字体与下划线、图像/纹理、画笔原点、透明度和合成模式。两套四档每档 8/10 匹配，10 项停止后均恢复。剩余两项为 OpaqueMode 图案画笔的明暗主题边缘差异；Qt 5 的修复前 QPicture 路径已复现同样两项差异。失败画面、`matched:false` 和非零退出码保留，未作验收通过处理。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/animation-world-final-VARIANT-dprS-qtN/report.json`：VARIANT 为 default、rectangle、rectangle-overflow、rectangle-nested，各 996 项。
- `build/animation-world-extra-VARIANT-dprS-qtN/report.json`：VARIANT 为 odd、tiny、wide、alpha、child，各 996 项。
- `build/animation-world-state-qtN/report.json`：45 项。
- `build/animation-world-safety-MODE-qtN/report.json`：9 个独立模式。
- `build/animation-world-painter-dprS-qtN/report.json`：10 项原生绘制与停止恢复，保留两项既有差异。
- `build/animation-painter-before-qt5/report.json`：修复前 QPicture 路径在 125% 下的两项 OpaqueMode 差异。
- `build/animation-before-full-qt6/report.json`：最初 996 项中 778 项失败；旧的 `animation-images-final-dprS-qtN` 保存随后仍有重放误差的历史结果。
- `build/animation-world-visual-qt5`：125% 嵌套矩形 spin 的成对截图，已人工检查。

主库和 Gallery 两套构建通过。OpaqueMode、更多父级效果/复杂原生内容、连续中断及硬件后端仍待验收。


## EAnimateOnScroll

animate_scroll_state imports output 每套 115 项，核对进入/离开、内部移动、边界/部分可见、禁用期间进入与重新启用、隐藏/恢复、零尺寸、视口隐藏、once/重复进入、空/无效效果、零/负时长、负/超上限/非有限距离，以及准确通知次数与返回值，两套全部通过。

参数保存原始值并交给 EAnimation 统一拒绝无效选项，避免负时长/距离变成有效参数。entered/exited 回调后读取当前 target，与原版在回调内清除或替换目标一致。观察器引用在删除前清空，析构期间拒绝重新挂载。animate_scroll_safety output mode 每套 9 项：target-clear、observer-delete、observer-owner-delete、observer-reenter、destructor-reenter、entered-delete、entered-clear、entered-switch、target-destroy，全部通过。修复前三个观察器销毁/重入用例堆栈溢出，两个目标回调用例返回值或对象不符。

animation_parity output scroll imports 通过实际 EAnimateOnScroll 调用原版单例与 Widgets 动画，定位两个真实时钟。fadeIn/fadeOut、slideInUp/slideOutDown、scaleIn/scaleOut、pulse，两主题六帧共 84 项。共享绘制修复后，两套四档均为 84/84；视口触发与通知另由状态矩阵核对。

同步修复原版及 Python 的 EDeferred：显式 viewport 初始不相交时，原函数提前返回，未订阅祖先位置，移动祖先后不会重新进入。保留原判断，将显式视口比较放到祖先依赖采集之后。新增 tst_deferred_regressions.qml 覆盖 Deferred/AnimateOnScroll 的初始外侧、移入/移出/再进入。原版 Qt 5/6、Python 修复前各 2 通过/2 失败，修复后各 4/4（含 init/cleanup）；Widgets 既有 Deferred 各 58 项回归通过。

证据：

- build/animate-scroll-state-accepted-qtN/report.json：115 项。
- build/animate-scroll-safety-accepted-MODE-qtN/report.json：9 个独立模式。
- build/animate-scroll-world-frames-dprS-qtN/report.json：84 项全部通过；旧的 animate-scroll-frames-final-dprS-qtN 保留修复前的差异。
- build/animate-scroll-options-before-qt6/report.json：无效参数的 10 项失败。
- build/animate-scroll-safety-before-observer-owner-delete-qt6.log、observer-reenter、destructor-reenter：退出码 3221225725，未生成报告。
- 原版 build/doc-refresh/deferred-before-qtN.txt、deferred-fixed-final-qtN.txt；Python test-results/deferred-before.txt、deferred-fixed.txt。
- build/deferred-after-observer-fix-qtN/report.json：各 58 项。

两套主库与 Gallery 构建通过。更多连续滚动中断、target/observer 布局及复杂原生内容变换仍待验收；QObject 接口继续通过 setTarget 指定目标。
