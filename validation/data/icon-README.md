# EIcon 成对验证

命令：`icon_parity original-import-directory output-directory [case-filter]`。Qt 5.15.2 / Qt 6.8.3、Windows x64、软件渲染后台执行；每通道差值不超过 1，保存全部成对整图。

两套 Qt 的 100%、125%、150%、200% 各 118 项通过，其中 102 项为 EIcon，16 项为直接 EText 的共享边界回归。覆盖字体/SVG、三类圆点图标、空来源、零/负/极小/较大/奇数字号、自然尺寸、内边距、对齐、粗体和字体、颜色与禁用、自定义普通/富文本/省略和换行、溢出、来源/尺寸连续切换及清空文字后尺寸恢复。图标没有自身动画；旋转子类另行验证。

恢复继承的文字布局与字体设置，使用原资源映射及对应文本占位；正文字号、图标尺寸和自然尺寸不再混用。SVG 按 DPR 读取，图片绘制使用 Qt Quick 相同的平滑变换及非抗锯齿矩形。EContainer 复用既有溢出路径，仍尊重 EClip，普通 QWidget 父级保留平台裁剪。清空或自定义文字不再因尺寸恢复被旧来源覆盖。`setText()` 新声明沿用原继承接口；通过基类直接赋相同内容再变化字号的绑定语义未完整覆盖。

共享 EText 修复 lineClamp 在显式低/零高度中的行数限制、末行跨词省略边界和自定义行高的垂直对齐。原 160 项文字矩阵复验通过。EResult 在填入默认图标后再固定自然尺寸，避免把空图标的零宽固定下来。

`icon_safety output case` 独立进程覆盖 `font-delete`、`font-source`、`font-size`、`font-text`。两套各 4 项通过。修复前 Qt 6 前两类重入失败，字号回调同步删除退出码为 -1073741819；修复后检查回调后存活与最新状态。此结论不扩展到任意原生事件栈。

`python validation/data/icon-assets.py D:/code/EUI D:/code/EUI-QtWidgets output` 比较全部 371 项资源的 SHA-256 及 1,044 个枚举映射；当前两项检查通过。枚举和资源相同不代替每项资源的实际渲染测试。

证据（N 为 5/6）：

- `build/icon-accepted-dprS-qtN/report.json`：S 为 1/1.25/1.5/2，每档 118 项。
- `build/icon-safety-accepted-qtN/report.json`：4 项安全汇总；单项在 `build/icon-safety-accepted-CASE-qtN`。
- `build/icon-assets-accepted/report.json`：资源和枚举映射。
- `build/appearance-icon-final-qtN/report.json`：共享实现和 EResult 调用方变更后的完整 2,408 项外观，全部通过。后续文字状态保留和回调保护不改变这些默认绘制样本；118 项和 4 项已使用最终主库重新链接复验。
- `build/icon-before-qt6/report.json`：初始 56 项中 32 项不同。
- `build/text-height-before-qt6/report.json`：共享低/零高度、行高、末行边界修复前 10 项不同。
- `build/icon-cleared-before-qt6/report.json`：清空文字后恢复尺寸，2 项不同。
- `build/icon-safety-before-CASE-qt6`：回调重入和同步销毁的原始证据。

画布使用 220×128，使四档缩放均为整数物理像素。最初 220×130 的 125% 截图产生高度取整后的纵向比例差，原始报告仍保存在 `build/icon-dpr1.25-qtN`，不将此截图误差用于修改控件字形。当前仍未逐枚举渲染全部图标，更多继承属性、字体组合、原生图片扩展和硬件后端未宣称完整验收。
