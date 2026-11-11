# 分数缩放的表面填充修复

2026-11-09 按用户确认修复原版也会出现的一像素空线，并更新截图。相邻背景/边框按设备像素分别对齐两端，避免单独计算起点和宽高时留下漏涂。圆角纹理及旋转、不可逆变换沿用现有绘制路径。

`surface_parity original-import-directory output-directory` 检查两种主题、8 个高度、2 个纵向位置和不透明/半透明背景，共 64 项。除整图比较外，独立检查圆角以外的背景区域是否完整填色，半透明场景同时检查 alpha，防止通过重复覆盖掩盖空线。

- 修改前：Qt 6、125% 的 64 项中 8 项漏涂，见 `build/surface-before-coverage-dpr1.25-qt6/report.json`。该测试链接修复前的共享绘制实现，使用相同测试源码。
- 修改后：Qt 6 在 100/125/150/200% 各 64/64 通过。125% 有 8 项、150% 有 4 项与原版有意不同；仅接受原版透明像素被正确背景色填满，所有原始差异仍记录在 `differentPixels` / `approvedGapRepair`。
- Qt 5：四档缩放各 64 项均无漏涂。100% 整图 64/64；其他三档各 64 项仍有既有离屏圆角采样差异，未改判通过。
- 两套 Qt 的标准缩放完整外观矩阵各 2408/2408 通过，见 `build/appearance-surface-repair-qtN/report.json`。Qt 6 Calendar 四档缩放各 76/76；Qt 5 标准缩放 76/76，高 DPI 仍保留既有圆角差异。

表面报告与成对新截图位于 `build/surface-fixed-dprS-qtN`。ESelect 的 125% 换行场景有 3 个原版空线被修复：每项恰好 60 个像素，报告分别列出原始差异和 `approvedGapPixels`。仅将紧邻内边框的一像素直线中，原版父级底色变为正确表面色的像素视为已确认修复，文字、圆角及其他差异保持失败。报告为 `build/select-layout-surface-repair-dpr1.25-qt6/report.json`。

弹层新截图位于 `build/select-popup-surface-repair-dpr1.25-qt6`；分组场景原有的底边空线消失。搜索文字的高 DPI 差异仍在，48 项整图结果仍保持失败，不将本次表面修复等同于 ESelect 完整验收。

中英文首页截图使用当前 Qt 6 Gallery 在后台 Windows 桌面重新生成，入口仍为 `docs/screenshots/gallery-en.png` / `gallery-zh.png`；后台捕获确认未改变用户前台窗口。下面是当前 125% 分组弹层的实际截图：

![修复空线后的分组弹层](../../docs/screenshots/select-popup-125.png)


## 2026-11-10：顶部裁剪的滑块圆形边缘

`slider_clip imports output` 对照实际 ESlider：普通 QWidget 和 EContainer 父项、两主题、7 个纵向位置（-16/-15/-14/-7/0/1/15），每套四档 DPR 各 28 项。捕获完整物理画布，逐通道容差维持 1，包含 alpha，不裁图。两套所有报告的最大通道差实际为 0。

修复前 Qt 6、150% 有 8 项失败：-15 的浅/深色各 41/42 像素，-7 各 68/69 像素，普通与嵌套结果一致。共享 drawSurface 对完整圆改为一次整张贴图，符合软件场景图节点的绘制路径；其他圆角继续分四角绘制，消除负坐标裁剪时分块采样的相位差。主库直接链接的两套四档均 28/28 逐像素一致，物理尺寸逐档核对为 560×360、700×450、840×540、1120×720。

- 修复前：`build/slider-clip-before-basic-dpr1.5-qt6/report.json`。
- 独立候选：`build/slider-clip-circle-candidate-dpr1.5-qt6/report.json`。
- 最终主库：`build/slider-clip-final-dprS-qtN/report.json`。

这组证据只覆盖滑块圆形裁剪；ESlider / ERangeSlider 的全部属性、键盘/滚轮和组合输入仍待继续验收。
