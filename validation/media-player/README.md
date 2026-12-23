# EMediaPlayer 成对验收

以原版 [EMediaPlayer.qml](https://github.com/lihechuan/EUI/blob/ab762438edab8967c7ff322c8ed82b78b30f64e7/source/qt5/imports/eui/controls/data/EMediaPlayer.qml)、Qt5 原始模块和 Qt6 构建生成模块为基准；验证直接构造原版和 Widgets 控件，不依赖网站截图或示例计数。所有进程使用 `offscreen`、不激活窗口；媒体完全在本地生成。

文中 `build/` 下的报告、截图和历史快照均为本地验证产物，未随仓库分发。

## 当前版本复测

将同一 Qt Kit 构建的新版 EUI 作为对照，在 Qt 5.15.2 和 Qt 6.8.3 上分别运行 DPR 1、1.25、1.5、2。每档 47 项行为和 24 组成对静态图像全部通过，合计 376 项行为、192 组图像。文件缺失时验证失败信号的非空消息和 `errorString` 一致，清空媒体时同时验证时长、绑定文本和通知次数。下方 368/376 是旧版对照的历史结果。

视频显示另行验证。在 Windows 隔离桌面上，Qt 5 使用 Quick 窗口和隐藏的 Widgets 控件抓图，Qt 6 通过 `PrintWindow` 捕获两个测试窗口。四档缩放下两端的八色条中心采样均符合预期。Qt 6 解码帧逐像素相同，Qt 5 默认 DirectShow 后端未提供有效的 `QVideoProbe` 帧。仓库的 `offscreen` 视频探针仍无法验证完整画面。

## 原始对照与修复

- 控制栏改为底部覆盖，视频保留完整内容区域；使用原版 44px 按钮、48px 控制栏、8px 内边距、12px 间距和原版进度条宽度公式。保留原版音量条向右溢出，以及零宽进度条不占 Row 间距的行为。
- 空画面使用原版 `#141414`，控制栏随主题使用 component surface。控制层跟随隐藏、显示、禁用、移动和换父容器，并在播放器销毁时移除。
- `autoPlay` 只在后续设置 source 时播放；给已有 source 开启该属性保持停止。Qt5 拒绝越界音量，Qt6 保持夹取行为。
- 进度条鼠标按 1000ms 步长吸附，左右键相对当前位置增减；音量鼠标连续调整，左右键步长 0.1。原版水平滑块忽略的上下键、Home/End、PageUp/PageDown 和滚轮同样忽略；恢复 tooltip。
- getter 保持读取原生时长；当 source 变化导致原生 getter 改变但没有通知时，补一次必要的 `durationChanged` 并同步控件。原生已经发出的信号保持转发。

生产修改限于 `source/controls/data/EMedia.cpp` 的媒体播放器及其局部辅助类型，以及 `EMedia.h` 的 EMediaPlayer 声明段。EECharts 未改动。零高度、1.5 DPR 暴露的共享圆形绘制问题在 `EControlStyle.cpp` 中修复；本目录没有修改通用 ESlider。

## 历史验证结果

最终目标 `media_player_parity` **仅链接正式主库**；`media_player_candidate` 供修复过程中额外编译 EMedia.cpp，最终结论不依赖候选目标。

| Qt | DPR | 成对图像 | 原始行为检查 |
| --- | --- | --- | --- |
| 5.15.2 | 1 / 1.25 / 1.5 / 2 | 每档 24/24 | 每档 46/47 |
| 6.8.3 | 1 / 1.25 / 1.5 / 2 | 每档 24/24 | 每档 46/47 |

合计 **192/192 成对图像通过，全部不同像素数和最大色差均为 0**；47 项行为每档执行，原始结果为 **368/376**。图像检查的固定容差仍为 1，没有为通过而调整；最终结果也没有使用这个容差额度。

图像覆盖明暗主题下的默认、控制栏隐藏、静音、四分之一音量、200px 宽、120px 宽、481×301、主题切换、禁用、零宽、零高和 16px 高。行为覆盖属性边界、实际按钮点击、左右键及被忽略的导航键/滚轮、播放推进、暂停、API 和滑块跳转、停止、自动播放、错误恢复、快速替换 source、通知幂等、QLabel 订阅归零、显示隐藏、移动、换父容器和销毁清理；两套原版/Widgets 还各执行 12 次加载/播放中销毁。

原始的 8 个失败保持非零，分别是：

1. **Qt5 每档 `missing-local-file-error`**：双方发出一次失败信号，DirectShow 返回 `0x80040216`；原版错误文本为空。Widgets 保留 `Media playback failed (1)` 诊断文字，因此“双方均有非空文本”检查失败。
2. **Qt6 每档 `clear-source`**：原版外层 readonly duration 和绑定 Text 仍为 8000，内部原生 property/getter 已为 0，且原生没有发出 `durationChanged`。Widgets 保持原生 0 并补发通知，原版问题单独记录。Widgets 的真实 QLabel 归零且仅通知一次，独立检查全部通过；Qt5 正常原生通知未重复。

基线保留在 `build/media-player-before-qt{5,6}-dpr1`；修复前两版默认图像均有 122153 个差异像素。已补齐字体路径后重新执行全部 8 轴，最终结论以 `build/media-player-font-verified-matrix.json` 为准；旧 `final` 阶段保留供审计。每轴报告包含实际 `Segoe UI` 13px、`C:/Windows/Fonts` 和非空字形验证。`duration.cpp` 另外分层记录外层属性、内部 QObject property、直接 getter、绑定 Text、Widgets QLabel、独立原生播放器和各层通知次数。

## 历史版本的实际媒体与显示限制

- 主矩阵运行时生成 8 秒、8000Hz、单声道、16-bit PCM 静音 WAV，真实验证加载、8000ms 时长、播放推进、暂停、停止和跳转。
- `make-video.py` 仅使用 Python 标准库生成 160×90、10fps、2 秒、无压缩 RGB AVI 色条。文件 SHA256 为 `d0cd2887eedca55aabf939e1f99f08b9f7af4cdeb2d8ddd6f95034fe60591e68`。
- `media_player_video` 也仅链接正式主库，在两套 Qt 的四档 DPR 分别运行。**Qt6 每档双方各收到 3 个真实视频帧，160×90 解码图像逐像素一致**；但 software/offscreen 的两边视频表面均为 `#141414`，未显示色条。
- **Qt5 每档 Widgets 视频表面实际显示黄色色条 `#ffff00`，原版 software VideoOutput 为 `#141414`**；双方 QVideoProbe 连接成功但都没有输出帧，不能据此宣称解码帧对照通过。

视频探针所有运行仍返回非零，黑图相同没有算作视频显示通过。原离屏环境未能完成实际视频表面成对视觉验收；不能用空画面图像的 192/192 代替这项结果。原始图像、帧计数、颜色采样、时长/状态和退出码见 `build/media-player-font-verified-probes-matrix.json`。

## 复现

在 Windows 的 MSVC 开发者 PowerShell 7 中，从仓库根目录运行。先按[使用指南](../../docs/guide.zh-CN.md)用默认模块构建 Release 版静态库。对照程序还需要 Qt Quick、Qt Test 和同一 Qt Kit 构建的原版 EUI 插件。将 `QTDIR` 环境变量设为该 Kit 根目录，`EUI_QML_IMPORT_PATH` 设为包含 `EUI/qmldir` 的导入目录。

以下命令运行一组 100% 缩放的离屏对照，结果保存在 `build/media-player-report/report.json`。切换 Qt 版本时请使用独立构建目录。

```powershell
$qtKit = (Resolve-Path $env:QTDIR).Path
$imports = (Resolve-Path $env:EUI_QML_IMPORT_PATH).Path
$library = (Resolve-Path build/local/source/EUIWidgets.lib).Path
$env:PATH = "$qtKit/bin;" + $env:PATH
$env:QT_PLUGIN_PATH = "$qtKit/plugins"
$env:QT_QPA_PLATFORM = 'offscreen'
$env:QT_QUICK_BACKEND = 'software'
$env:QT_QUICK_CONTROLS_STYLE = 'Basic'
$env:QT_FONT_DPI = '96'
$env:QT_SCALE_FACTOR = '1'
cmake -S validation/media-player -B build/media-player-check -G Ninja -DCMAKE_BUILD_TYPE=Release `
    "-DCMAKE_PREFIX_PATH=$qtKit" "-DEUI_WIDGETS_LIBRARY=$library"
cmake --build build/media-player-check --target media_player_parity media_player_duration media_player_video
& ./build/media-player-check/media_player_parity.exe $imports build/media-player-report
```

`run.ps1` 和 `run-probes.ps1` 用于双 Qt、四档缩放的批量对照。运行前请按本机环境调整脚本中的 Qt Kit、原版 QML 导入目录和验证程序路径。视频探针还需 Python 生成 AVI 文件，时长探针使用主矩阵生成的 `silence.wav`。

脚本分别设置 Qt DLL/plugin 路径、`QT_QPA_PLATFORM=offscreen`、`QT_QUICK_BACKEND=software`、`QT_QUICK_CONTROLS_STYLE=Basic`、`QT_QPA_FONTDIR=$env:WINDIR/Fonts`、`QT_FONT_DPI=96` 和四档 `QT_SCALE_FACTOR`。所有实际探针均断言普通字体包含可用字形，并记录实际字体；使用当前 EUI 对照时，主矩阵应返回 0。`run-probes.ps1` 包含离屏视频探针，在上述 Windows 环境仍会返回 1，请分别核对时长、解码帧和显示采样。

Qt5 高 DPR 截图使用仓库已有的 `QQuickRenderControl::grab()` 方式；`QQuickItem::grabToImage` 指定物理尺寸会二次缩放，早期错误捕获的记录没有用于最终结论。`clip.cpp` 是共享裁剪问题的最小诊断：普通 ESlider 的 direct/nested 两种层级均曾复现相同的 41/42 像素差异，最终主库矩阵已验证该问题消失。
