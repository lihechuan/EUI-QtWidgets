# ECopyableText 成对验收

基准是 `D:/code/EUI/source/qt5/imports/eui/controls/basic/ECopyableText.qml` 的真实 `TextEdit`：`readOnly`、`selectByMouse`、`WrapAnywhere`、主题文本色和蓝白选区。原版没有自定义动画。本目录在独立 `offscreen` 进程中同时构造原版与 Widgets 控件，使用真实字体和原生文档字形；不使用网站截图。

## 本次修复

- 绘制逐段复用原生 `QTextDocument` 的布局，通过与 `EInput` 共用的 `EControlStyle::drawTextSelection` 保留同字体字形节点的合并、排序和选区顺序，并由 `drawGlyphRuns` 匹配 Qt Quick 的字形裁剪。没有重新创建替代文本布局。
- 选择背景、选中文本和相邻字体节点按原版顺序绘制；覆盖跨段落、自动换行、双向文字、组合字符和 emoji。控件溢出部分也使用同一绘制入口。
- 短高度下保持文档起点，不让隐藏滚动条自动滚动。自定义颜色保留 alpha；完全透明颜色遵循原版的主题色回退。`sizeHint` 使用已有的 design metrics 文本宽度计算。
- 下划线、上划线和删除线使用实际 raw font 度量及原版的行 leading、坐标取整方式。公共接口保持不变；头文件仅将私有 `drawUnderlines` 改名为 `drawDocument`，没有新增字段。

生产修改限于 `source/controls/basic/EBasic.cpp` 的 `ECopyableText` 方法和对应头文件声明。共享字形绘制入口与 italic 左 bearing 修复由主任务统一合入 `EControlStyle`；本目录的实验目标没有替代最终正式主库验收。

## 正式主库结果

最终 `copyable_text_parity` **仅链接正式 `EUIWidgets.lib`**。使用 Qt 5.15.2、Qt 6.8.3，DPR 1、1.25、1.5、2，明暗主题分别验收。

| Qt | DPR | 成对图像 | 行为及时间帧 |
| --- | --- | --- | --- |
| 5.15.2 | 1 / 1.25 / 1.5 / 2 | 每档 106/106 | 每档 26/26 |
| 6.8.3 | 1 / 1.25 / 1.5 / 2 | 每档 106/106 | 每档 26/26 |

合计 **848/848 成对图像、208/208 行为检查通过**。所有图像的不同像素总数与最大 RGBA 色差均为 **0**；固定检查容差仍为 1，没有调整阈值。共享选区 helper 提取后的最终正式报告为 [shared-helper-formal 矩阵](../../build/copyable-text-shared-helper-formal-matrix.json)；[提取前 formal 矩阵](../../build/copyable-text-formal-matrix.json) 同样完整保留。

53 个图像场景各覆盖两个主题，包含空文本、空格、多段落、中文、emoji、组合字符、双向文字、自动换行、极窄和零宽/零高、短高度、8px/26px、粗体、italic 正负 bearing 与混合 fallback、三种装饰线、普通/半透明/完全透明自定义色、禁用、选区及其跨段落/换行/Unicode/反向/装饰线/半透明组合，以及替换、主题切换和调整尺寸。除图像外，每例比较文本、自然宽度和给定宽度下的自然高度。

行为检查覆盖 API 与键盘复制、空选区、单行/跨段落/Unicode 选区、键盘选择的原版实际响应、只读删除/输入/粘贴/剪切、鼠标拖选、双击单词、替换清除选区，以及 0/250/500/750ms 四个已选中稳定帧。剪贴板检查只允许独立 `offscreen` 进程运行，并保存及还原全部 MIME 数据。时间帧额外断言双方物理尺寸和 DPR 相同，持续比较完整画面。

修复前快照使用相同当前验收入口重新运行，原始结果为 **144/848 图像、188/208 行为检查通过**，见 [verified-baseline 矩阵](../../build/copyable-text-verified-baseline-matrix.json)。快照位于 `build/copyable-text-before`；为与当前头文件编译，只适配了自身头文件引用及私有方法改名，保留旧绘制算法。所有失败记录和 PNG 均保留。

## 扩展字体的原始差异

字体扩展单独记录，不能并入上面的 848 图通过摘要。它对照真正正式主库 `copyable_text_parity` 与仅还原共享修复前字形边界算法的 `copyable_text_raw_bounds`：Microsoft YaHei UI、Arial、Segoe UI、Times New Roman，8/14/26px，8 个 italic 图像场景及两个主题，执行两套 Qt 与四档 DPR。共 **192 个进程、每个目标 1536 对图像**。

正式主库为 **1348/1536**，修复前共享字形边界为 **1312/1536**；逐场景比较不同像素数，没有回归。36 个边缘差异场景被修复。仍有 **188 个装饰线场景失败**，全部属于 `italic-underline`、`italic-overline`、`italic-strikeout`，在共享修复前后均存在；它们的非零退出码、不同像素数和实际字体指标均保留在 [formal-fonts 矩阵](../../build/copyable-text-formal-fonts-matrix.json)，没有改阈值或将其标记为通过。

完整字体矩阵在共享选区 helper 提取前执行。提取后另外复核覆盖两个 Qt、四档 DPR、四种字体及 8/14/26px 的 8 个代表配置，共 128 对图像；reference 和 Widgets PNG 均与相同配置的提取前文件逐字节一致，所有不同像素数和最大色差指标也未改变。原始成对结果为 **100/128**，原有 28 个装饰线失败及非零退出码继续保留，见 [共享提取后的字体代表矩阵](../../build/copyable-text-shared-helper-fonts-representative-matrix.json)。没有重新执行全部 192 个字体进程。

共享修复只在 italic raw font 的 path 非空时使用轮廓的整数左 bearing，其他边界继续使用 raw font 度量。直接使用整个未 hint 的 path 矩形会引入 descender 下边界回归，因此没有采用；`alphaMapForGlyph` 预热也没有修复问题。字体扩展暴露的装饰线差异仍是已知限制，不能宣称所有任意字体组合均完全一致。

## Qt5 高 DPR 采集回归

Qt5 的 `QQuickRenderControl` 从场景创建时即固定使用，整个交互序列不换父对象，也不显式创建或显示原生窗口。Qt 官方说明这种使用方式不需要原生窗口，见 [QQuickRenderControl 源码与类说明](https://github.com/qt/qtdeclarative/blob/v5.15.2/src/quick/items/qquickrendercontrol.cpp)。

`selection-update.cpp` 保留最小回归：初始画面、程序选择、等待 250ms、`update()` 和来回调整宽度。正常模式四档 DPR 均通过。额外传入 `native-window` 可重现本环境的错误采集：DPR 1.25/1.5/2 时，原生窗口创建/显示将逻辑宽 420 改为 336/280/210，抓图只有 420px，而所需物理宽应是 525/630/840；蓝色选区仍然存在。这属于采集尺寸问题，不能归因为焦点丢失或选区动画。错误模式在这三档保留非零退出码，见 [独立采集回归矩阵](../../build/copyable-text-selection-regression-matrix.json)。

## 复现

在已加载 MSVC 环境的 PowerShell 7 中，从仓库根目录执行。主库由主任务统一构建，本目录不写入共享 `build/qt5`、`build/qt6`。

```powershell
& ./validation/copyable-text/prepare-raw-bounds.ps1
& D:/application/cmake/bin/cmake.exe -S validation/copyable-text -B build/copyable-text-qt5 -G Ninja -DCMAKE_MAKE_PROGRAM=D:/application/ninja/ninja.exe -DCMAKE_PREFIX_PATH=D:/application/qt/5.15.2/msvc2019_64 -DEUI_WIDGETS_LIBRARY=D:/code/EUI-QtWidgets/build/qt5/source/EUIWidgets.lib -DCMAKE_BUILD_TYPE=Release
& D:/application/cmake/bin/cmake.exe -S validation/copyable-text -B build/copyable-text-qt6 -G Ninja -DCMAKE_MAKE_PROGRAM=D:/application/ninja/ninja.exe -DCMAKE_PREFIX_PATH=D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64 -DEUI_WIDGETS_LIBRARY=D:/code/EUI-QtWidgets/build/qt6/source/EUIWidgets.lib -DCMAKE_BUILD_TYPE=Release
& D:/application/cmake/bin/cmake.exe --build build/copyable-text-qt5 --target copyable_text_parity copyable_text_raw_bounds copyable_selection_update
& D:/application/cmake/bin/cmake.exe --build build/copyable-text-qt6 --target copyable_text_parity copyable_text_raw_bounds
& ./validation/copyable-text/run.ps1 -Phase shared-helper-formal -Target copyable_text_parity
& ./validation/copyable-text/font-matrix.ps1 -Phase formal-fonts
```

`prepare-raw-bounds.ps1` 读取保留的 `build/EControlStyle.cpp.before-italic-bearing` 原始快照，只把其中原封不动的 `drawGlyphRuns` 方法放入当前共享 Style 副本，并适配构建目录中的相对 include；新共享选区 helper 等其他方法保持当前实现。原快照、原方法、当前源文件和实际诊断对象的 SHA256，以及两项改动说明，记录在 `build/copyable-text-raw-bounds/metadata.json`。该对象仅用于前后对照。

`copyable_text_candidate` 额外编译当前 `EBasic.cpp` 和 `EControlStyle.cpp`，不用于正式主库结论。早期独立 Style 实验的源文件与报告保留在 `build/copyable-text-style` 及相应阶段目录中，已移除其临时构建目标。

脚本为每个进程分别设置匹配的 Qt DLL/plugin 路径、`QT_QPA_PLATFORM=offscreen`、`QT_QUICK_BACKEND=software`、`QT_QUICK_CONTROLS_STYLE=Basic`、`QT_QPA_FONTDIR=C:/Windows/Fonts`、`QT_FONT_DPI=96` 和四档 `QT_SCALE_FACTOR`。报告记录实际字体、字号、raw font 指标及 DPR；普通文本字形为空时直接终止。正式主矩阵退出 0，字体扩展由于已记录的装饰线差异退出 1。
