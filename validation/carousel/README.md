# 轮播交互回归检查

独立检查项目，不加入 Gallery 默认构建。在匹配组件库的 Qt Kit 和 MSVC 开发者终端中运行：

```powershell
$qtKit = 'D:/application/qt/5.15.2/msvc2019_64'
cmake --build build/qt5 --target example --parallel
cmake -S validation/carousel -B build/carousel-qt5 -G Ninja `
    -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$qtKit" `
    "-DEUI_WIDGETS_LIBRARY=$PWD/build/qt5/source/EUIWidgets.lib"
cmake --build build/carousel-qt5 --parallel
$env:PATH = "$qtKit/bin;" + $env:PATH
$env:QT_QPA_PLATFORM = 'windows'
$env:QT_FORCE_STDERR_LOGGING = '1'
& ./build/carousel-qt5/carousel_check.exe build/carousel-qt5
```

Qt 6 使用对应 Kit、组件库及独立构建目录。

检查覆盖指示器键盘焦点、连续 30 次切换时的对象复用和数量、点击信号次数、悬停激活、模型增删与清空、焦点回退、标签与圆点模式切换、新增指示器的可见性及布局边界、箭头名称的语言切换和主题切换时的对象复用。使用 `WA_DontShowOnScreen` 隐藏原生窗口，返回 0 表示断言通过，输出明暗主题截图。

本检查不衡量帧率或内存占用，也不验证真实桌面焦点、屏幕阅读器播报和全部动画帧。

## 原版成对对照

同一构建还生成 `carousel_parity`，加载匹配 Qt 主版本的原 EUI 插件。参考导入目录需要包含 `EUI/qmldir` 和相应插件。以本机 Qt 5 环境为例：

```powershell
$env:QT_QPA_PLATFORM = 'offscreen'
$env:QT_QPA_FONTDIR = "$env:WINDIR/Fonts"
& ./build/carousel-qt5/carousel_parity.exe `
    D:/code/EUI/bin/Qt5-Quick3D build/carousel-parity-qt5
```

程序比较 480×260、软件渲染、DPR 1 下的 144 组静态场景：明暗主题、标签/圆点、inside/outside/none 指示器、水平/垂直、普通/卡片、首/中/末页。滑页内容使用三种纯色，以隔离组件布局和合成行为。报告包含每组差异像素数及成对截图；像素不同即失败，不使用相似度容差。

另对普通水平轮播的 0→1 切换在 0、20、60、140、260、320ms 采样。位置比较允许 QWidget 整数坐标造成的 1px 取整差，并检查 Widgets 动画时长为 250ms；从静止起步时的运动曲线由成对位置采样验证。采样通过不能代替完整动画帧验收。可追加场景名过滤参数，例如 `light-dots-inside-horizontal-default-0`；无匹配场景返回失败。

## 连续切换与中断

```powershell
& ./build/carousel-qt5/carousel_dynamic.exe `
    D:/code/EUI/bin/Qt5-Quick3D build/carousel-dynamic-qt5
```

检查先执行 0→1 切换，在 60ms 时进入/离开、隐藏箭头、再次前进、反向或连续前进至循环回到首页；覆盖普通/卡片、水平/垂直，共 24 组序列。每组在操作后的 0、40、100、200、320ms 读取实际可见邻页的位置和当前索引，与原版 SwipeView 的实时偏移比较，共 120 个采样点。位置允许 1px 整数取整误差，索引和所需邻页的可见性必须完全符合；检查不比较这些时刻的全帧像素。

连续切换需要保留位置和速度；短距离折返可能在 250ms 内结束，不能用固定时长重启 InOutQuad 替代。组件使用 Core 的动画调度和内部运动计算，不引入 Qt Quick 运行依赖。

## 拖动

`carousel_drag` 使用相同鼠标事件时间，与原版比较内容偏移、拖动中的索引和松手后的索引。覆盖水平/垂直、首/中/末页、双向和 interactive 开关。默认每条序列分八次拖动至 300px，共 216 个采样点；通过 `EUI_DRAG_DISTANCE` 改为短距离或跨多页拖动，`EUI_DRAG_CARD=1` 检查卡片模式，`EUI_DRAG_SINGLE_MOVE=1` 检查只有一次移动事件的情况。移动事件相隔 50ms，松手前停顿 100ms；Qt Test 的等待必须包含在鼠标事件的 delay 中，否则事件时间戳不会同步推进。

已验证 Qt 5 / Qt 6 的 700px 拖动各 216 点，以及一次移动 60px 后松手各 48 点；Qt 5 卡片模式 300px 拖动 216 点通过。首尾限制按实际 SwipeView 行为处理，拖动跨过半页时更新当前索引；未开始实际拖动时不凭松手位移翻页。

## 方向性模糊

`carousel_blur` 需要原生图形后端。以 Qt 5 为例，设置 `QT_QPA_PLATFORM=windows`、`QT_OPENGL=software`、`QSG_RENDER_LOOP=basic` 后运行，参数与其他成对检查相同。参考窗口透明且不接收焦点，不显示测试界面；Widgets 使用 `WA_DontShowOnScreen`。不能用 `offscreen` 软件场景图验证 Shader，其不支持原版效果。

以条纹内容覆盖普通/卡片、水平/垂直、amount 为 0 / 0.25 / 0.5 / 1 的 16 个场景。Qt 5 / Qt 6 均通过，非零模糊允许每通道 1 个色值的合成取整差；amount=0 的实测差值为 0。实现使用原版的五点最近邻取样和 clamp-to-edge，权重为 0.4 / 0.2 / 0.2 / 0.1 / 0.1，偏移为内容区轴向尺寸的 0.016 倍。作用于整个内容区，脉冲在 60ms 到达峰值，再用 240ms 回落，连续触发从当前值重新开始。

尚未覆盖任意尺寸/DPR/字体、所有自定义内容、拖动松手的全部速度与中断组合、其他时刻和多轮中断及全部自动播放组合；这些检查不能作为全组件完整等价证明。
