# 混合字体文字绘制顺序

`text_order imports output` 对照原版 EText 与 Widgets EText，覆盖八组中英文、阿拉伯文、组合重音、emoji 和多行文本，三种字号与两种主题。要求全部 RGBA 通道完全相等，不设颜色容差。

Qt 5 用实际 DPR 的软件 renderer 抓图，Qt 6 抓取整像素尺寸的场景。两端都先在 premultiplied ARGB 上绘制，之后统一转换为 ARGB32。最初未固定 Qt 5 字体 DPI、直接在非 premultiplied 图像绘制的报告只保留作夹具诊断，不作为产品缺陷证据。

有效修复前报告为 `build/text-font-order-calibrated-before-qtN/report.json`，本次分别有 26/48、12/48 不匹配。根因包含：QTextLayout 返回的 glyph run 顺序受哈希顺序影响，组合字母与另一字体的重音重叠时产生舍入差异；同字体的 RTL/LTR run 分别裁剪时遗漏边缘像素。场景图按字体在文字中的首次出现顺序绘制，并合并同字体的两个方向。

修复复用现有文字布局和绘制接口，只调整 run 的顺序及合并条件。候选验证覆盖两 Qt 的四档 DPR；Qt 5 另外使用三种哈希种子，共 768 张成对图完全一致。原始矩阵为 `build/text-order-candidate-qtN-matrix.json`。候选覆盖 EControlStyle.cpp 的对象，正式主库和相关组件仍需重建后复核。
