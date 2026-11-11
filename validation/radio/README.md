# Radio 家族成对验证

基准为 `D:/code/EUI` 已部署的 Qt5/Qt6 QML，原版只读。本目录覆盖 ERadio、ERadioButton 和 ERadioGroup。正式 main2 主库已完成两套 Qt 的行为、图像、动画和安全验证；main3 共享文字绘制变更后，静态图样、动画与可访问边界也已用正式库独立复查。

## 采集与判据

正式采集复用 CheckBox 验证中已校准的同窗口采集与真实 Behavior 动画定位方式。固定 Windows 字体目录、96 DPI、软件场景图、Basic 样式和 Qt5 interpreter，在 Qt 5.15.2、Qt 6.8.3 下分别运行 DPR 1/1.25/1.5/2。所有窗口使用 offscreen，真实鼠标和键盘输入投递到 QWindow；输入两端分进程运行，保存原始退出码。

Qt5 将现有 QSG 软件节点绘制到匹配 DPR 的 QImage；Qt6 使用 grabWindow。参考控件未重画。图像同时比较自然尺寸、RGBA，保存全部原图及每项最大通道差值；差值超过 1 的像素计入差异数。动画暂停原 QQmlAnimationTimer 中的 job 后按原时长定位，并同样定位 Widgets 的 QAbstractAnimation，没有替换参考动画。Qt 私有依赖仅用于验证。

原版源码和基线二进制 SHA256 保存在 `build/radio-before/provenance.json`，基线 exe 已另存该目录。Qt5 部署 QML 与源码逐字一致；Qt6 部署版只有已有的 import 适配，以及 Group 的 `Array.isArray` 到 `EDataUtils.isArray` 兼容替换。

## 原始红色基线

`build/radio-before-final-qt{5,6}/summary.json` 是修改生产实现前的完整有效基线。每 Qt 1716 项，即四档 DPR 各 128 项行为、142 项静态图样、132 项动画帧和 27 项独立安全入口，共 120 个进程套件。Qt5 共 718 项失败；Qt6 共 730 项失败。

| 分类 | Qt5 失败数 | Qt6 失败数 |
| --- | ---: | ---: |
| 行为与公开面 | 268 | 268 |
| 静态图样 | 64 | 80 |
| 动画帧 | 344 | 344 |
| 安全入口 | 42 | 38 |

四档输入程序的原版、Widgets 均退出 0，各档有相同的 67/128 项行为差异。静态差异集中在 Radio 的富文本、多行、长文本、自定义字体、RTL、过短区域，以及 Group 的换行和尺寸。动画包含 Radio 的进入、退出、中断，RadioButton 的即时状态，以及 Group 的普通和按钮选项。

安全入口逐项独立运行，15 秒未结束标记 `timedOut`，不会把人工终止当成自然崩溃。Qt5 实际有 31 次非零异常退出、4 次逻辑失败、7 次超时；Qt6 分别为 26、7、5。未产生报告的入口仍按一次尝试计数，`reportedTotal` 保留实际报告状态。详细原始退出码、DPR 和超时清单位于 `build/radio-before-final-audit.json`。正常退出不代表已经排除未显现的生命周期错误。

初次夹具将局部 JS 变量 `c` 当成跨表达式变量，导致行为程序 ReferenceError；这些报告保留在 `build/radio-before-first-qt{5,6}`，未当作有效行为基线。已修正为 scene 的 `secondary` 属性并重新构建和执行。正式红基线还核对了全部样本数及物理图像尺寸。

## 正式 main2 结果

`build/radio-main2-formal-qt{5,6}/summary.json` 每 Qt 均为 **2008/2008**，包括四档 DPR 各 177 项行为、146 项静态图样、132 项动画帧和 47 个独立安全入口。每 Qt 200 个套件全部退出 0，行为两端的原始退出码也全部为 0。

独立审计 `build/radio-main2-final-audit.json` 逐项复查样本数、状态、字体、自然尺寸及全部 PNG。每 Qt 1112 对图像的四个 RGBA 通道完全一致，最大差值为 0；没有只依据计数阈值判断图像一致。

生产实现补齐 raw value、effectiveValue、modelValue 的不同职责与通知，保留已选择 Radio 再次点击时的互斥行为，并修复标签浮点位置、200 ms 标记动画的开始/结束/中断、Group 换行与选项生命周期。Group 的 `options()` 返回保留 null/undefined 项的原始列表，既有 C++ `model()` 继续返回过滤后的有效列表。CheckBox 三类声明和 97 个实现块当前与 Radio 修改前的原始字节一致，独立记录见 `build/radio-checkbox-preservation-audit.json`，常规检查见 `build/radio-static-check.json`。main2 构建时 Form 文件曾临时归一化行尾，随后仅恢复原 CRLF，源码文本保持一致；历史行尾审计另存 `build/radio-checkbox-preservation-main2-eol-audit.json`。

`build/radio-main2-provenance/manifest.json` 固定本批源码、验证程序、两套正式 `.lib` 和实际执行 exe 的 SHA256。运行脚本把 exe 复制到报告目录 `bin` 后执行，避免后续重链覆盖历史输入。main2 的共享 Style 来源是 `build/text-font-order-before-source/EControlStyle.cpp`；后续尚未入库的 glyph-run 修改不会混入本批结论。

## checkable 的连续操作

新增 15 条序列 × 两类 Radio，覆盖先 checked 再关闭 checkable、重复写入、再次赋相同 checked、清除后重新选中、toggle、鼠标、Space、modelValue，以及 typed/meta 写入。修改前两 Qt 都有 30/30 项差异，原版和 Widgets 后端均正常退出；旧头文件、源码、exe 和红报告保存在 `build/radio-checkable-before`。main2 的 `build/radio-checkable-fixed-main2-qt{5,6}` 均为 30/30，通过后已纳入四档 177 项行为。

Quick 关闭 checkable 时保留 checked 和业务值。两 Radio 因此维护自己的逻辑 checkable，并保持 typed 方法和 Qt 元属性一致；交互读取这个逻辑状态。Qt 5.15.2 在 false→true 的 checked 变化时恢复 checkable，Qt 6.8.3 保留 false；重复赋相同 checked 不改变 checkable。此版本差异由[Qt5 AbstractButton 实现](https://github.com/qt/qtquickcontrols2/blob/v5.15.2/src/quicktemplates2/qquickabstractbutton.cpp)和[Qt6 AbstractButton 实现](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quicktemplates/qquickabstractbutton.cpp)确认。

`QAbstractButton::setCheckable()` 和 `isCheckable()` 是不可覆写的基类方法。显式转成 `QAbstractButton*` 再调用时仍使用 Qt Widgets 原生语义；兼容公开面通过 `ERadio` / `ERadioButton` 的 typed 方法或元属性调用。Group 创建和回收 Radio 都经过其元属性 setter，原生 `QButtonGroup` 的互斥与非互斥入口另有回归覆盖。

## 可访问接口

`radio_accessibility` 链接正式主库。`build/radio-accessible-main2-fixture2-qt{5,6}/summary.json` 每 Qt **198/198**，包含 128 个直接接口与动作组合、16 个 Group 动作、2 个用户外加子控件保留检查、32 个平台激活/停用状态组合，以及 20 个独立的动作、activation observer 和 StateChanged 删除/重入入口。21 个套件均退出 0，独立审计还核对了回调次数。

初始 64 项 inactive-query 红基线与候选绿结果保存在 `build/radio-accessible-before-production`，包括源码、exe、报告和 SHA256。后续扩展并覆盖真实平台 active 状态，不能把仅调用 `QAccessible::setActive()` 的 inactive-query 当作平台已激活：该函数只通知 observer，平台状态由验证专用的 QtGuiPrivate 入口切换。生产仅使用公开 `QAccessibleWidget`、`ActivationObserver` 和标准状态事件，未引入 Qt 私有依赖。

两个 Qt 都保持 RadioButton role、原始文本名称及内部标签隐藏，用户外加的可访问子控件仍可遍历。Qt 5.15.2 的 Press 直接反转 checked，不发 clicked；Qt 6.8.3 的 Press 仅触发 clicked，Group 的 clicked 处理器再进行选择。Qt5 的 disabled 可访问位保持原版 false；Qt6 则正确反映 disabled 并关闭 focusable。这些差异来自上述 AbstractButton 及[Quick 可访问接口](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/accessible/qaccessiblequickitem.cpp)。

Quick 在 active 时发布 checkable/pressed，停用后保留最后发布值。适配通过公共 observer 保留这个行为，并验证已激活时的 checkable 状态通知能承受调用者同步删除和重入。平台激活驱动验证不等同于独立屏幕阅读器或 Windows UIA 客户端的端到端互操作验证。

早期 `build/radio-accessible-main2-qt{5,6}` 是无效夹具记录：通过 QObject 子树查找 Loader.item 失败触发 qFatal，且新增 observer 安全分支尚未进入。这些原始记录保留，但不计为生产崩溃或有效覆盖；正式结果使用修正后的 `fixture2` 目录。

## 执行

主库由主任务统一构建。本目录使用 `radio_parity`、`radio_safety` 链接正式库；候选目标只用于迭代。

```text
cmake -S validation/radio -B build/radio-qt6 -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_MAKE_PROGRAM=D:/application/ninja/ninja.exe -DCMAKE_PREFIX_PATH=D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64 -DEUI_WIDGETS_LIBRARY=D:/code/EUI-QtWidgets/build/qt6/source/EUIWidgets.lib
cmake --build build/radio-qt6 --target radio_parity radio_safety radio_accessibility -j 2
python validation/radio/run.py --executable D:/code/EUI-QtWidgets/build/radio-qt6/radio_parity.exe --safety-executable D:/code/EUI-QtWidgets/build/radio-qt6/radio_safety.exe --qt-bin D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64/bin --imports D:/code/EUI/build/doc-refresh/qt6/bin --output D:/code/EUI-QtWidgets/build/radio-production-final-qt6
python validation/radio/run-accessibility.py --executable D:/code/EUI-QtWidgets/build/radio-qt6/radio_accessibility.exe --qt-bin D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64/bin --imports D:/code/EUI/build/doc-refresh/qt6/bin --output D:/code/EUI-QtWidgets/build/radio-accessible-final-qt6
```

MSVC Ninja 依赖规范化复用 `validation/spinbox/compile.py`。单项过滤可设置 `RADIO_CASES=ERadio/model-text`；完整 run.py 会清除过滤。

Map/List 业务对象的严格身份比较仍等待统一决定，本轮未改变既有集合内容比较政策。原生触摸、笔输入及其他图形后端不在当前基线内。

## 静态检查范围

`build/radio-static-check.py` 核对整个相关文件的空白、冲突标记、include 顺序、三类 Radio 头声明分类及长度排序、Gallery 公开面逐字映射，以及 CheckBox 既有声明与实现保留情况。检查会读取整个共享文件；修正仍仅针对 Radio 自有区域。

`RadioAccessible::child()` 对负索引直接返回 nullptr，单独覆盖 -1、INT_MIN、childCount() 和 INT_MAX；这项边界保护随 main3 进入正式主库。main2 的完整证据保留，main3 回归另外保存。

## main3 共享文字绘制回归

main3 正式库包含共享 glyph-run 顺序修正及上述 child() 边界保护。`build/radio-main3-regression-qt{5,6}/summary.json` 每 Qt **1290/1290**：四档 DPR 的 584 张静态图样、528 帧动画，以及 DPR1 的 178 项可访问接口与动作。9 个套件全部退出 0；两个外加子控件入口明确断言负值和上下界均返回 nullptr。

`build/radio-main3-final-audit.json` 独立逐 PNG 复核，每 Qt 1112 对图像 RGBA 完全一致，最大通道差值 0。`build/radio-main3-provenance/manifest.json` 保存 root main3 源码清单、真实源码副本、两套库、冻结运行 exe 的 SHA256。该批仅针对本次共享绘制与 child() 变化复查，不重复宣称重新运行了 main2 的 2008 项全部行为与安全入口。
