# 标签组件配对验证

覆盖 `ELabel`、`EFloatLabel`、`EIftaLabel`。参考端直接加载原仓库 QML，Widgets 端链接当前正式主库；候选目标另行链接本地对象，用于修改前后回归，不能代替正式主库结果。

测试使用 Qt 5.15.2 / Qt 6.8.3、software backend、Basic style、96 DPI、系统真实字体，以及 DPR 1 / 1.25 / 1.5 / 2。全部窗口在后台或 offscreen 运行，包含可绘制字形断言，避免空字体产生假通过。

| 目标 | 每轴检查数 | 内容 |
| --- | ---: | --- |
| `labels_parity` | 360 | 三类组件、三种 size、明暗主题，20 种默认/填充/聚焦/禁用/只读/密码/占位/Unicode/长标签/窄尺寸/零尺寸/fixed/空内容/空目标/filled 覆盖/主题切换状态 |
| `labels_target_types` | 48 | Float / Ifta 配合 Select、TextArea，空值及填充值、三种 size、明暗主题 |
| `labels_inherited` | 18 | ELabel 在窄宽度下右对齐、居中及 italic 的继承文字样式与溢出 |
| `labels_timeline` | 37 | 六种操作各取 0 / 30 / 60 / 90 / 120 / 180 ms 实际动画帧，并验证图像实际变化；分别保留两次捕获的真实时刻 |
| `labels_behavior` | 29 | 无障碍名称、目标可用性、激活/切换、filled 的 JavaScript 转换语义、公开属性、目标析构及旧目标断开通知 |
| `labels_lifecycle` | 12 | 外部 target 不重设父对象，Ifta 的高度/padding 生效及撤销，目标切换及销毁时恢复原值 |
| `labels_padding` | 24 | TextArea 三种 size：清空、fixed=false、retarget、target=null、外部/自有目标析构时恢复高度、边距、约束和 viewport |
| `labels_input` | 30 | 三类组件在宽、窄、零宽、零高下实际鼠标点击；另外验证重叠/raise、无按下的松开、隐藏取消 grab、恢复显示后的命中 |
| `labels_safety` | 17 / Qt | 信号中同步删除或重入、目标析构/切换、padding 回调重入、溢出点击中删除及重设父对象 |

主图、目标类型和动画当前源码均按四个 RGBA 通道严格 `delta != 0` 比较。PNG 独立复核也直接检查每个通道，不依赖仅观察 alpha 的图像 bounding box。

## main4 正式结果

两套正式 main4 主库/moc/Gallery 构建完成后，9 个正式目标分别重新编译、链接到相同 SHA 的主库冻结副本；Qt5 / Qt6 的有效 include 依赖数分别为 512 / 562。`build/labels-main4/provenance.json` 记录两套主库原路径及副本 SHA、18 个可执行文件 SHA、验证源码及部署参考 QML 的来源。Qt6 部署的 ELabel/EIftaLabel 多一条重复 QtQml import，组件正文与原源码相同。

全部 98 个原生测试进程真实退出码均为 0，共 **4498/4498** 个检查通过：

| 验证 | 两套 Qt、四种 DPR 合计 |
| --- | ---: |
| 主图及状态 | 2880 |
| Select / TextArea 目标类型 | 384 |
| 继承对齐及 italic 溢出 | 144 |
| 真实动画 | 296（288 个图像帧及 8 个实际变化断言） |
| 行为及公开属性 | 232 |
| 外部 target 生命周期 | 96 |
| TextArea padding 恢复 | 192 |
| 实际鼠标点击及堆叠命中 | 240 |
| 删除及重入安全 | 34 |

`python validation/labels/audit.py` 已完成独立复核并退出 0：**3696 对 PNG 的全部 RGBA 字节完全一致**，所有状态及最大通道差为 0；原 main2 的 13 个 Unicode 差 1 结果已全部消失。审计还核对了物理尺寸/DPR、真实动画时间及图像变化、样本数、原生退出码和冻结二进制 SHA，结果位于 `build/labels-main4-independent-audit.json`。

原始报告使用 `labels-final-main4[-types|-inherited|-timeline|-behavior|-lifecycle|-padding|-input]-qtN-dprS/report.json`；安全报告和真实退出码位于 `labels-safety-final-main4-qtN-matrix.json`。脚本每个 Qt 单独写 matrix，避免并行运行覆盖总表。

首阶段成功时旧 PowerShell 包装脚本未显式 `exit 0`，两个父脚本因此记录空退出值并最终返回 1；这两个编排退出码及空值原样保留在 `build/labels-main4/orchestration-raw.json` 和 `labels-final-main4-qtN-outcomes.json`。当前运行器已明确返回 0/1；独立审计逐份验证了 98 个原生进程的真实 0 退出码，未把空包装退出值改写为通过。审计报告明确列出 `missingPhaseWrapperExitCodes=2`。

`python validation/labels/check-source.py` 的声明、成员字段、include 排序及三个 Gallery API 字符串校验通过；Python 与 PowerShell 语法检查通过。上述结果覆盖本节指定的软件绘制和交互矩阵。

## 已保存证据

- 修正为整像素场景后的旧主库基线：`build/labels-integral-baseline-qtN-dprS/report.json`。每轴 Qt5 196/360、Qt6 200/360，均有 52 个状态差异；失败报告和旧库、旧头文件、旧可执行文件保留在 `build/labels-before`。
- 正式 main2 主库主图：Qt5 使用 `labels-formal-main2-qt5-dprS`；Qt6 DPR1 同名，其他 DPR 使用 `labels-formal-main2-remaining-qt6-dprS`。2880/2880 在旧夹具单通道容差 1 下通过；其中 Qt5 Unicode 在 DPR1.25 的 7 例、DPR1.5 的 6 例仍有最大通道差 1，不能称为严格一致。
- main2 目标类型 384/384、动画 296/296（其中 288 张实际帧）、点击 192/192、外部目标生命周期 96/96、TextArea padding 192/192 通过；目标类型和动画所有 PNG 的最大 RGBA 差为 0。
- `build/labels-main2-independent-audit.json` 独立逐通道复核 3552 对 PNG：3539 对完全一致、13 对仅差 1。记录各份报告路径和审计时主库 SHA。
- `labels-behavior-main2-qtN-dprS` 的新增目标析构通知回归为 26/27：QML 发送一次 `targetChanged`，旧 Widgets 未发送。加入精确的 destroyed 连接/断开后，候选 `labels-notify-candidate-qtN-dprS` 为 29/29，包含切换及显式清空后的旧目标销毁不再误通知；正式主库合入后需再验证。
- main3 新共享文字绘制主库下，`labels-main3-unicode-strict-qt5-dpr1.25` / `dpr1.5` 的 36 例全部严格一致；逐字节 RGBA PNG 复核确认原 13 个差 1 结果已归零。
- `labels-inherited-before-qtN-dpr1` 为 6/18，12 例右/居中对齐左溢文字被局部 effect bounds 裁剪；只修复 bounds 的横向原点后，`labels-inherited-bounds-candidate-qtN-dprS` 的 144/144 全部严格一致。
- main3 的两层 wrapper 重叠点击基线 `labels-main3-stacked-before-qtN-dpr1` 为 26/30；旧 helper 在父传播时重复转发，并保留已隐藏 wrapper 的 grab。局部修复后 `labels-final-router-candidate-qtN-dprS` 为 240/240；同期 32 个既有安全用例及两个新增析构重入 retarget 用例均通过。

以上 main2 / main3 及候选结果仅作为修改前后诊断记录保留；最终结论采用上节 main4 正式严格矩阵。main2 的 13 个差 1 原始结果继续保留。

## 夹具边界和纠正

- Qt6 场景高 250 在 DPR1.25 对应 312.5 个物理像素，`grabToImage()` 的取整重采样会制造全图偏差。场景改为高 252、动画场景改为 352×192 后均为整像素；公开 `grabWindow()` 交叉确认了采样问题。`grabWindow()` 返回的是物理尺寸图像，夹具补齐其 DPR 元数据，不修改像素。
- 静态外观等待 QML 的 font.pixelSize 和 y 达到绑定的最终值。降低标签时字号变化会重启独立的 120 ms y 动画；不能用未稳定的 180 ms 截图与构造时跳至终态的 Widgets 比较。真实动画仍单独按实时时钟验证。
- main2 的 standalone ELabel narrow/zero-width 用例曾只改变输入框宽度。当前源码已对标签自身也设置显式宽度，narrow 使用长文字；候选两 Qt 的 36 个边界图严格一致。main2 原报告不能证明这两个自身宽度边界。
- 重叠点击的 wrapper 从创建时在两端显式 `filled=true`，保持同一字体和位置。早期 Qt5 尾端点击的参考标签尚为 11px 而 Widgets 为 14px，不能把不同几何下的命中结果归为产品缺陷；当前报告保留点击前文字宽度、字号及焦点元数据。
- Password 夹具使用 `setEchoMode(Password)`，避免 `setPassword(true)` 额外开启眼睛按钮。target=null 仅清空目标，不删除内容；Select 明确设置与 Widgets options 对应的 textRole/valueRole。
- 最初溢出 focus-delete 用例过早安装删除回调，激活窗口会先自动聚焦，导致夹具点击前删除对象后继续读取。未链接 EUI 的纯 Qt 最小探针在每个 Qt 的 10 个进程中均确认 `activate-window` 阶段删除，见 `build/labels-focus-native-matrix.json`。正式用例在激活及 clearFocus 后才安装回调，确实测试点击过程中的同步删除。
- `labels_source_lifecycle` 只输出原 QML 绑定/销毁行为的元数据，没有通过数量，不能当作回归通过报告。

## 运行

先使用相同 Qt Kit 编译主库，并以 `EUI_WIDGETS_LIBRARY` 指向该主库配置本目录。Qt5 的软件捕获需要对应的 `QuickPrivate` 头文件；生产库不依赖 Qt Quick private API。

```powershell
cmake -S validation/labels -B build/labels-verified-qt5 -G Ninja `
    -DCMAKE_BUILD_TYPE=Release `
    -DCMAKE_PREFIX_PATH=D:/application/qt/5.15.2/msvc2019_64 `
    -DEUI_WIDGETS_LIBRARY=D:/code/EUI-QtWidgets/build/qt5/source/EUIWidgets.lib
cmake --build build/labels-verified-qt5 --target labels_parity labels_behavior labels_timeline labels_safety labels_lifecycle labels_target_types labels_padding labels_input labels_inherited
& ./validation/labels/run.ps1 -Phase formal -BuildPrefix labels-verified
& ./validation/labels/run.ps1 -Phase types -Target labels_target_types -BuildPrefix labels-verified
& ./validation/labels/run.ps1 -Phase inherited -Target labels_inherited -BuildPrefix labels-verified
& ./validation/labels/run.ps1 -Phase timeline -Target labels_timeline -BuildPrefix labels-verified
& ./validation/labels/run.ps1 -Phase behavior -Target labels_behavior -BuildPrefix labels-verified
& ./validation/labels/run.ps1 -Phase lifecycle -Target labels_lifecycle -BuildPrefix labels-verified
& ./validation/labels/run.ps1 -Phase padding -Target labels_padding -BuildPrefix labels-verified
& ./validation/labels/run.ps1 -Phase input -Target labels_input -BuildPrefix labels-verified
& ./validation/labels/run-safety.ps1 -Phase formal -BuildPrefix labels-verified
```

Qt6 对应配置到 `build/labels-verified-qt6`。运行器逐个保留真实退出码、报告是否存在及期望/实际 DPR；缺失报告、进程异常、状态差异或图像差异都不能作为通过。
