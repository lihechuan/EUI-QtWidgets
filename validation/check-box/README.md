# ECheckBox 成对验证

基准为 `D:/code/EUI` 已部署的 Qt5/Qt6 QML，原版只读。范围为 ECheckBox，以及直接复用其状态和选项路径的 ECheckBoxButton、ECheckBoxGroup；不修改 ERadio、EButton 或共享样式。

## 当前公开面

| 组件 | 原版自身接口 | Widgets 对应入口 |
| --- | --- | --- |
| ECheckBox | `value`、`trueValue`、`falseValue`、`borderVisible`、`validateEvent`、`styleType`、`size`、`color`、`optSize`、`optRadius`；继承 `checked/checkState/tristate/text/font` 及真实输入 | 对应元属性、typed getter/setter、`setIndicatorSize/setIndicatorRadius`、`setNextCheckState`；业务值独立保存，半选不等同 checked，动态 true/falseValue 保持原业务值 |
| ECheckBoxButton | 继承 ECheckBox 的状态、值和事件接口，额外 `radius/borderWidth` | 保持 EButton 继承兼容，补齐同一 typed 状态、半选、tristate、回调和元属性接口 |
| ECheckBoxGroup | `value/options/props/min/max/buttonStyle/validateEvent/optionDelegate/size`，`effectiveOptions`，`toggle(key,selected)`，`changed(var)` | `selectedValues/model/props/minimum/maximum/buttonStyle/optionButtons/toggle/setOptionFactory`；保留重复值和类型，setter 仅发 valueChanged，toggle 发 typed changed；工厂替换、回调销毁与重入有保护 |

## 驱动与判据

所有进程固定 `QT_QPA_FONTDIR=C:/Windows/Fonts`、96 DPI、`QV4_FORCE_INTERPRETER=1`、Quick Controls Basic、软件场景图和 offscreen 平台，不弹窗、不抢占焦点。实际输入通过 QWindow 投递；原版和 Widgets 分进程执行，避免焦点相互干扰。主库由主任务统一构建，本目录只编译验证程序；`check_box_parity` 只链接正式库，`check_box_candidate` 单独编译两份相关 cpp 用于迭代。

Qt5 复用 QQuickRenderControl 所用的同窗口原始软件节点到正确 DPR 的 QImage 的采集路径，Qt6 使用 grabWindow。没有重画或修改参考控件。RGB/Alpha 任一通道差值超过 1 即计为不同像素，正常尺寸同时比较自然尺寸。测试暂停 QQmlAnimationTimer 中真实 Behavior animation job，并按原时长定位，再同样定位 Widgets 的 QVariantAnimation；没有替换动画。只有验证目标链接 QuickPrivate，生产库没有新增 Qt 私有依赖。原版 200ms InOutQuad 动画实测 0/50/100/150/200ms 对应 opacity 为 0/.125/.5/.875/1。

完整运行：

```text
cmake -S validation/check-box -B build/check-box-qt6 -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_MAKE_PROGRAM=D:/application/ninja/ninja.exe -DCMAKE_PREFIX_PATH=D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64 -DEUI_WIDGETS_LIBRARY=D:/code/EUI-QtWidgets/build/qt6/source/EUIWidgets.lib
cmake --build build/check-box-qt6 --target check_box_parity check_box_safety -j 2
python validation/check-box/run.py --executable D:/code/EUI-QtWidgets/build/check-box-qt6/check_box_parity.exe --safety-executable D:/code/EUI-QtWidgets/build/check-box-qt6/check_box_safety.exe --qt-bin D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64/bin --imports D:/code/EUI/build/doc-refresh/qt6/bin --output D:/code/EUI-QtWidgets/build/check-box-production-final-qt6
```

MSVC Ninja 依赖规范化复用 `validation/spinbox/compile.py`。本目录 `compare.py` 在比较分进程输入时额外保存两端原始退出码，避免 Windows Python 转发大退出码时丢失信息。过滤单项可设置 `CHECK_BOX_CASES=ECheckBox/value-number`，完整 run.py 会清除此过滤。

## 原始红色基线

`build/check-box-before-final-qt{5,6}/summary.json` 是修改生产实现前完成的有效基线。每 Qt 1156 项，包含 89 项行为、152 项明暗图样、48 项真实动画帧，四档 DPR 1/1.25/1.5/2。Qt5 失败 520 项，Qt6 失败 536 项；每档分别为 62 项行为、30/34 项静态图样、38 项动画帧失败。初次驱动中错误使用 `pressed.connect`、高 DPI 窗口尺寸初始化及未真正定位 Behavior job 的报告另保存在 `check-box-baseline-*`、`check-box-red-*` 等目录，未当作有效组件基线，也没有覆盖。

旧头快照只调整两条 include 路径后，用原正式库构建独立生命周期程序，结果位于 `build/check-box-safety-before-qt6/results/summary.json`。确认 factory 删除 owner、factory 失败信号删除 owner、valueChanged 删除 group、旧选项析构删除 owner、外部删除选项后重建均发生访问冲突；析构重入模型时发生堆损坏；替换 factory/model 及 typed value 重入出现逻辑失败。factory 删除后抛异常、返回祖先两项超过 120/60 秒未退出，人工终止继续后续隔离测试，目录内 `timeout.txt` 明确记录，未将终止退出码当成自然崩溃。

为保留原版类型，`ECheckBoxGroup::changed` 的参数由 `QStringList` 修正为 `QVariantList`；检索到的直接生产连接仅为 EFormItem 的无参槽，源码保持可连接。`values()` 和 `setValues(QStringList)` 兼容入口仍保留，API 展示同步记录新的必要签名。

`build/check-box-next-before-qt{5,6}` 保留新增 nextCheckState 异常和非法枚举的红色入口：两组件从 checked 状态抛异常时未落到原版的 Unchecked，负枚举被错误当作有标记状态。修复仅使用原版条件 `checkState > 0`，并在回调异常时落到 Unchecked；没有调整像素阈值。

## 最终正式库结果

2026-11-10，Qt 5.15.2 与 Qt 6.8.3 各 **1636/1636** 通过，位于 `build/check-box-production-final-qt{5,6}/summary.json`。每档 DPR 包含 129 项行为、164 项明暗图样、72 项真实动画帧和 44 项独立安全入口，四档共 188 个套件全部退出 0；行为程序的原版/Widgets 原始退出码也保存在报告内。额外逐像素复核每 Qt 的全部 944 对 PNG，RGBA 最大通道差值均为 0，记录于 `build/check-box-formal-final-audit.json`。此前 1476 项扩展绿矩阵和最终候选 1636 项绿矩阵分别保留在 `build/check-box-expanded-qt{5,6}`、`build/check-box-candidate-final-qt{5,6}`。

覆盖属性反射读写、业务值类型和信号先后、半选/tristate、真实鼠标与键盘输入、取消按压、Group 类型/重复值/min/max/动态模型/按钮样式、三组件 change/blur/submit/已排队取消/恢复校验、尺寸/字体/富文本/多行/RTL/极窄极短/越界、动画进入/退出/中断/负枚举，以及回调删除/异常/替换/重入、选项析构/外部删除、真实 QWindow 点击删除。

首次 show 前设置状态对应 QML 初始绑定，直接落终态；显示后的状态变化保留原版 200ms InOutQuad 动画。普通文字使用原生设备绘制，只有内容越界才启用 CheckBox 专用越界效果，不修改共享样式。Qt5 枚举反射由实现内注册修复，继承 notifier 通过自有无参通知转发，主库/moc/Gallery 两套实际构建通过。

Qt6 首次正式链接与主任务归档同时发生的临时锁失败另存 `build/check-box-production-build-qt6-locked.log`；之后等归档完成再成功重链，没有运行旧可执行文件。完整文件空白/冲突标记、include、三类声明排序、Gallery 公开面一致性、Python 语法检查位于 `build/check-box-static-check.json`。测试私有 Behavior timer 头因定义依赖先于 Quick 私有头，代码中已说明这一排序例外。

原 QML 对 Map/List 对象身份的严格比较不由 C++ QVariant 接口直接表示；本轮保留既有集合内容比较，没有把正常 typed 矩阵外推为对象身份语义已经匹配。原生触摸、笔输入及其他图形后端未纳入本轮。工作目录没有 `.git`，未初始化 Git；`git diff --check` 无法执行，以上静态检查代替其空白/冲突检查部分。
