# ESelect 布局对照

`select_layout original-import-directory output-directory [filter]` 对照明暗主题、三个尺寸、长标签、96 像素窄框、长占位文字、可筛选模式、多选和换行，共 36 项。

本轮把正文、编辑器和多选标签使用的右侧预留宽度统一为原版的 `horizontalPadding + 28`，并恢复大尺寸多选标签的垂直居中。修改前 Calendar 格式化标题及新增长标签场景失败，大尺寸多选在每主题有约 1856 个像素差异；修复后：

- Qt 6.8.3 在 100/150/200% 各 36/36 与原版匹配；125% 的 36/36 按已确认修复验收，其中 3 个暗色换行场景各有 60 个原版空线像素被正确填满。原始差异与已确认修复像素分别记录。
- Qt 5.15.2 在 100% 的 36/36 项通过。其他缩放下仍有与 Calendar 相同的离屏圆角采样差异，保留失败报告。
- 两套 Qt 的既有完整 2408 项外观矩阵通过，其中包含 ESelect 的常态、悬停、按下、禁用及尺寸变体。

结果见 `build/select-layout-accepted-dprS-qtN/report.json` 和 `build/appearance-calendar-shared-final-qtN/report.json`。目标位于 `validation/form/CMakeLists.txt`，链接正式静态主库。

该检查不证明完整模型转换、分组、远程查询、自定义插槽、编辑与原生键盘交互等价，ESelect 仍为 `in-progress`。Calendar、共享文本颜色和分数缩放的详细范围见 [Calendar 记录](../data/calendar-README.md)。


2026-11-09 按用户确认更新表面绘制及截图，详见 [空线修复](surface-README.md)。125% 更新结果为 `build/select-layout-surface-repair-dpr1.25-qt6/report.json`，没有扩大像素容差或忽略文字/圆角区域。
