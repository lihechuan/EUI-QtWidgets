# EKnob 成对检查

独立目标链接正式主库：

```text
knob_parity original-import-directory output-directory
knob_appearance original-import-directory output-directory
knob_safety output-directory case
```

当前两套 Qt 的 29 项行为检查各 27 项通过。覆盖小数值/步长、升降序与负数范围、上下界、方向键/Home/End、步长取整、禁用/只读、滚轮、鼠标位置/拖动及重复通知。继承的 QDial 整数接口继续保留；小数 numberValue 自动进入浮点模式，转换前的原生 singleStep 也会保留。修复前直接设置 .25 得到 0；设置原生步长 3 后转小数模式再按 Right 得到 1，原版为 3。相应成对用例已转绿。

两项范围行为仍未通过，并已向用户澄清：当前值 40 后将范围改为 [-10,10] 或 [7,7]，原版保留原始 value=40、只限制 effectiveValue；随后按 End 会写回上界并发 moved。Widgets 当前立即限制业务值，随后 End 不发 moved。该部分继续保持现有 Qt 行为，没有隐藏失败或修改预期。

两套 Qt 各 9 项生命周期/正常场景通过，覆盖业务通知销毁、原生 valueChanged 销毁、按键和 moved 通知销毁、数值/范围重入、范围通知使用 deleteLater 及正常浮点输入。修复后的同步标记嵌套恢复，重入更新不再被旧业务值覆盖，也不再发出过期值；通知后检查生命周期。

原生 rangeChanged 中直接 delete 仍会访问异常，包含设置范围和首次小数步长触发范围转换的两条路径；未计入上述 9 项。Qt 5.15.2 本地源码及 [Qt 6.8.3 官方源码](https://raw.githubusercontent.com/qt/qtbase/v6.8.3/src/widgets/widgets/qabstractslider.cpp) 的 QAbstractSlider::setRange 在发出 rangeChanged 后仍使用内部对象并调用 setValue。调用方改用 deleteLater 的场景通过；库内 guards 不等于保证任意 Qt 原生通知栈支持同步销毁，未通过的原生场景保留记录。

新增 48 项扩展整图在两套 Qt 的 100%、125%、150%、200% 均通过，每通道容差 1。覆盖明暗主题、正方/长方尺寸、小数、六位舍入边界、极小正负数与负零、大整数、科学计数、零/超大笔画。修复前初始 28 项有 16 项不同；格式修正后剩余 12 项集中在文字溢出和极小弧线。数字按原版 Number(toFixed(6)) 的显示规则处理，弧线端角按 Canvas 的 float 精度计算；长文字复用 EContainer 的溢出绘制路径。EContainer 中的图片已与原版整图核对；普通 QWidget 父级仍遵循其自身边界裁剪规则。

共享容器变更后，两套 Qt 完整 2,408 项基础外观矩阵均通过。主库和 Gallery 均构建成功。最后补充的原生步长保留仅涉及输入状态，不改变绘制；29 项行为与 9 项安全已在该版本重新链接复验。

证据（N 为 5/6）：

- `build/knob-behavior-final-qtN/report.json`：29 项，保留两项失败。
- `build/knob-safety-accepted-qtN/report.json`：9 项安全汇总，单项在 `build/knob-accepted-CASE-qtN`。
- `build/knob-images-accepted-qtN/report.json`：48 项标准整图；`build/knob-images-dprS-qtN/report.json` 为 S=1.25/1.5/2。
- `build/appearance-knob-shared-qtN/report.json`：完整 2,408 项。
- `build/knob-behavior-before-qt6`、`build/knob-legacy-step-before-qt6`、`build/knob-before-native-reentry-qt6`、`build/knob-images-before-qt6` 与 `build/knob-images-container-before-qt6`：修复前差异。
- `build/knob-before-range-delete-qt6.log`、`build/knob-before-step-delete-qt6.log`、`build/knob-native-limit-range-delete-qt5.log` 与 `build/knob-native-limit-step-delete-qt5.log`：原生同步销毁异常。

EKnob 保持 in-progress；范围行为澄清、完整可访问性、更多原生状态/键鼠组合及配置提供器仍待验收。
