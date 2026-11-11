# EChart 成对还原验证

直接运行原版 `EChart.qml` / `EChartRenderer` 与 Widgets `EChart`，不使用手绘参考、公式截图或放宽容差。两侧在同一进程中使用相同 Qt、主题、模型、颜色、几何尺寸与 locale。所有运行固定为 `offscreen`，窗口禁止获取焦点；程序和脚本均显式设置 `QT_QPA_FONTDIR=C:/Windows/Fonts`、`QT_FONT_DPI=96`，默认场景额外断言两侧轴文字像素非空。

## 构建与运行

```powershell
cmd /c build/chart-build-qt5.cmd
cmd /c build/chart-build-qt6.cmd
& validation/chart/run-matrix.ps1 -Stage after
```

`chart_parity` 只链接统一构建的 `build/qt5/source/EUIWidgets.lib` 或 `build/qt6/source/EUIWidgets.lib`，用于最终验收。`chart_candidate` 独立编译当前 `EChart.cpp`，用于生产修改迭代。若保留 `build/chart-before/EChart.cpp`，还生成 `chart_baseline`，以相同入口运行修复前快照。

Gallery 的五个 EChart 分支同时保留 live 实现与可复制源码。运行 `python validation/chart/check-examples.py` 可确认两者一致并提取编译单元；随后 `chart_examples` 目标在两套 Qt 下编译这些展示源码。该检查只处理 EChart 分支。

```powershell
& validation/chart/run-matrix.ps1 -Stage before -Target chart_baseline
& validation/chart/run-matrix.ps1 -Stage candidate -Target chart_candidate
& validation/chart/run-matrix.ps1 -Stage focused -QtVersions 6 -Scales 1.25 -Target chart_candidate -Filter light-0-default
```

声明布局修改后，必须先统一重建主库、moc 和全部调用点，再运行验证。专用目录全部位于 `build/chart-*`，不使用其他组件构建目录。MSVC 使用 UTF-8 code page，`ninja -t deps` 必须包含有效头依赖。

## 实际覆盖

- Line / Bar / Area 与两套主题；默认、空、单点、负数、混合正负、全零、重复值、小数、极值、非有限数、无效记录、numeric string、跳过记录、Unicode 和长标签。
- 大数据降采样、峰值和负向峰值；标准、奇数、小尺寸、窄尺寸、零尺寸、resize、替换与清空 model。
- 自定义色、透明色、grid/text 颜色、无效色；主题变化、显式设置后解绑、设为相同默认值后解绑。
- type 变化、越界 type clamp、新增 `type` 属性及保留 `chartType`。
- disabled / hidden / hover / click / right-click / outside-click / disabled-click / keyboard；已存在的 Widgets `pointClicked` 扩展单独断言，不声称原版有该信号。
- 原版 `EChartRenderer` 没有内置动画；更新场景验证立即更新结果以及 `changed()` 信号次数，不凭空增加动画行为。

Qt5 从创建时持有同一个 `QQuickRenderControl`，避免临时更换场景破坏纹理生命周期。Qt6 使用原版 `grabToImage()`。完整画布为 560×336 逻辑像素，四档 DPR 均生成整数物理尺寸；全画布 RGBA 逐像素比较，任何像素差异均为失败，不裁边、不遮挡。

## 证据

每档报告保存在 `build/chart-<stage>/qt<version>-dpr<scale>/report.json`，失败同时保留原版 / Widgets 完整 PNG。矩阵 JSON 保存每个进程的原始退出码，任一进程失败脚本返回 1。可设置 `EUI_SAVE_IMAGES=1` 保留通过帧。

首轮未修改生产代码的八档基线位于 `build/chart-before5` / `build/chart-before6`。中间测试编译失败与真实图像差异均保留日志，没有改为通过。

早期未显式设置字体目录的 `before*` / `candidate*` / `master*` 仅作为装置诊断保留，不能据此声明文字一致。最终结论必须以显式字体且轴文字非空的 `font-*` 运行结果为准。

## 实现依据

原版的 `QQuickPaintedItem` 先向透明 `QPixmap` 绘制，再回绘到界面；直接绘制到 QWidget 会改变部分边缘合成和默认 QPainter 字体。Qt5 以本机对应版本源码核对；Qt6.8.3 的 [QSGSoftwarePainterNode 实现](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/scenegraph/adaptations/software/qsgsoftwarepainternode.cpp) 还会按 linear filtering 开启 `SmoothPixmapTransform`，因此回绘提示在两套 Qt 间分别匹配。

显式颜色配置独立记录，匹配 QML 属性赋值解除主题绑定的行为，包括设为相同默认值、无效颜色和随后切换主题。已有 `chartType` 和 `pointClicked` 保留；新增 `type` 别名对应原版名称，没有增加动画或依赖。

## 最终结果（2026-11-10）

只链接正式主库的 `chart_parity` 在 Qt5.15.2 / Qt6.8.3 × DPR1 / 1.25 / 1.5 / 2 全部通过。每档 330 项，共 2640 项；全画布 RGBA 差异像素、最大通道差、属性状态失败、信号次数失败及输入扩展失败均为 0，八个进程全部返回 0。48 个默认图形的轴文字额外断言两侧真实像素非空。

相同有字体入口运行修复前 `EChart.cpp` 快照，1928 项失败，八个基线进程全部返回 1：

| Qt | DPR | 修复前失败 | 正式主库失败 |
| --- | --- | ---: | ---: |
| 5.15.2 | 1 | 273 | 0 |
| 5.15.2 | 1.25 | 267 | 0 |
| 5.15.2 | 1.5 | 261 | 0 |
| 5.15.2 | 2 | 166 | 0 |
| 6.8.3 | 1 | 273 | 0 |
| 6.8.3 | 1.25 | 262 | 0 |
| 6.8.3 | 1.5 | 260 | 0 |
| 6.8.3 | 2 | 166 | 0 |

证据路径：

- `build/chart-final-summary.json`：八档统计与轴文字实际像素计数。
- `build/chart-font-master5-matrix.json` / `build/chart-font-master6-matrix.json`：正式主库原始退出码。
- `build/chart-font-master5` / `build/chart-font-master6`：完整逐项正式报告。
- `build/chart-font-baseline5` / `build/chart-font-baseline6`：同入口修复前报告与完整失败 PNG。
- `build/chart-evidence` / `build/chart-labels-evidence`：折线、柱状、面积图、中文与长标签的完整通过图。
- `build/chart-provenance.json` / `build/chart-static-check.json`：源码、库与可执行文件哈希及静态检查记录。

五个 Gallery EChart 的 live 实现与源码字符串一致，提取后的展示源码在两套 Qt 下均编译通过；统一 Gallery 构建也通过。Gallery 的其他分支保持不变。
