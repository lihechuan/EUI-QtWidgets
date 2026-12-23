# EOrgChart 成对验证

直接加载 `D:/code/EUI` 编译出的原版 QML，与本仓库 Widgets 比较。测试固定 Windows 字体目录、96 DPI、`offscreen`、Qt Quick software 和 Basic Controls；Qt 5 使用真实 DPR 的 `QQuickRenderControl`。所有测试窗口均在后台，完整 RGBA 帧任意一个像素不同即失败，不裁剪、不放宽色差容差。

## 构建与运行

统一构建主库，使 `EData.h`、moc 与所有调用点布局一致，再运行：

```powershell
python validation/org-chart/check-examples.py
cmd /c build/org-chart-final-build-qt5.cmd
cmd /c build/org-chart-final-build-qt6.cmd
& validation/org-chart/run-matrix.ps1 -Stage final
& validation/org-chart/run-safety.ps1 -Stage final
```

`org_chart_parity` 链接正式主库；`org_chart_candidate` 仅覆盖编译当前 `EOrgChart.cpp`，用于局部迭代；`org_chart_layout_candidate` 同时覆盖 `ELayout.cpp`，用于共享滚动条修复的独立验证。只有正式主库入口作为最终交付证据。修复前快照存在时，CMake 额外提供 `org_chart_baseline`。

默认分别覆盖 Qt 5.15.2 / Qt 6.8.3 和 DPR `1 / 1.25 / 1.5 / 2`，每档完整矩阵要求 458 条结果。`-QtVersions`、`-Scales`、`-Filter`、`-Target` 可缩小复现范围。每个进程输出完整报告、失败帧及原始退出码；运行器同时验证样本数量、布尔 `matched`、零差像素和进程退出码，并记录验证入口的 SHA256；无匹配案例直接报错。

## 已建立的检查

- 模型：数组、单对象、空值、标量、森林、隐式键、数字/字符串/布尔键、整数与浮点同值键、重复键、无效节点、深层模型及折叠后勾选无效或超过 128 层的子树。
- API：尺寸、间距、零/负值、小数、完整模型读回；`single` / `multiple` / `checkbox` / `none` / 非法选择模式；选择、重新选择、未知键、折叠与恢复；返回值、状态与三类信号的完整参数。
- 绘制：两主题、中英文、长文字省略、falsy 标签回退、自定义节点、禁用节点及其折叠按钮、hover、pressed、键盘激活、resize、显示隐藏和主题切换。默认帧另外断言真实字形非空。
- 标题边界：`long-label`、`node-width` 和 `zero-node` 分别覆盖长标题、窄节点和零尺寸节点。`zero-label-width` 额外检查宽度为 30 像素的节点，左右内边距各占 15 像素，单字符标题也应隐藏。四个场景都比较浅色和深色的完整画面。
- 滚动：水平、垂直及末端滚动；真实滚动条拖动端点与轨道 35% / 65% 中点、空白视口按住拖动、禁用拖动、带 phase 的触控板像素滚动；通过真实 `QAnimationDriver` 比对滚轮单次、连续、反向、点击中止、末端越界、短视口最小滚动条、快速拖动释放和暂停后回弹的 13 个时刻。滚轮事件使用明确时间戳；快速拖动通过真实 Flickable 事件处理器，并补齐 Qt 6 `globalPressPosition`、`velocity` 和其已开始拖动后的 grab 元数据。另有实际 QWindow 投递的按住拖动和滚动条交互，避免只验证手动设置状态。
- Gallery：五个原版案例在 700 × 270、中英文和两主题下的完整组件截图；复制代码与实际创建代码逐字比较，并在 Qt 5 / Qt 6 中编译五个案例和目录示例共六段代码。
- 生命周期：19 个独立进程入口，覆盖节点工厂抛出、重入、销毁，信号中重入或销毁，滚动开始和帧内销毁、外部滚动中止，滚动条透明度动画回调中销毁 owner 或另一条滚动条，滚动条自身或 owner 在原始位置更新回调中同步销毁。`handle-repeat` 另验证外部整数滚动清空小数位置后，实际拖动到同一坐标能够恢复原始小数位置。删除 receiver 的测试事件过滤器必须返回 `true`，遵守 Qt 事件分发契约。

`scroll-overlap.cpp` 是共享滚动条单独复现：普通 `QAbstractScrollArea` 与 `EScrollbar`，分别在完整透明或实色 root 中保留实际祖先 opacity，比对单层和双层。EOrgChart 的两条滚动条需要按原版实际子对象次序排列；不能修改 alpha 来隐藏交叠处的 1 级色差。

`surface-offset.cpp` 是 Qt 6 的独立绘制复现：普通 Qt Quick `Rectangle` 位于 Flickable 的负原点，与同位置的 `ERectangle` 比较；该入口不创建 EOrgChart 或滚动条，用来定位共享矩形填充的边缘差异。

该独立入口在 DPR 1.25 的修复前报告 `build/org-chart-surface-offset6-dpr1.25/report.json` 为 4 项中 2 项失败；正式库报告 `build/org-chart-surface-final-integrated6-dpr1.25/report.json` 为 4 项全部通过。

## 节点标题验证结果

Qt 5.15.2 和 Qt 6.8.3 在 100%、125%、150%、200% 缩放下均复现相同的 6 项差异，每组原有 456 项中通过 450 项。节点和折叠按钮使用自定义绘制，避免通用按钮的溢出绘制覆盖省略结果。节点按实际尺寸扣除左右内边距，可用宽度为零时保留完整标题并跳过绘字。

修复后逐组复测，原有 456 项全部通过。加入浅色、深色两项 `zero-label-width` 后，每组 **458 / 458** 通过，共 **3,664 帧，差异像素为 0**。使用原 Qt Quick 参考实现和修复尺寸切换后的参考实现分别验证，结果一致。两版生命周期测试合计 38 项全部通过。

## 历史验证记录

加入 `zero-label-width` 前，正式入口 `org_chart_parity` 的冻结快照已完成全部 8 档矩阵，总计 **3648 帧、零差像素、零失败**。表内数值为“帧数 / 失败数”。

| SDK | DPR 1 | DPR 1.25 | DPR 1.5 | DPR 2 |
| --- | --- | --- | --- | --- |
| Qt 5.15.2 | 456 / 0 | 456 / 0 | 456 / 0 | 456 / 0 |
| Qt 6.8.3 | 456 / 0 | 456 / 0 | 456 / 0 | 456 / 0 |

原报告和矩阵位于 `build/org-chart-final-integrated5` / `build/org-chart-final-integrated6` 及对应 `-matrix.json`。`build/org-chart-final-integrated-summary.json` 汇总逐项复查结果；`build/org-chart-final-integrated-source-manifest.json` 记录 20 个源文件、正式库和验证二进制的 SHA256，运行结束时全部与冻结值一致。两 Qt 的正式生命周期验证 `build/org-chart-safety-final-integrated-matrix.json` 共 **38 项全部通过**；六段示例在两 Qt 中共 **12 次编译通过**。

修复前 `build/org-chart-before5` / `build/org-chart-before6` 的每档 106 帧均为 104 失败，原报告与图片完整保留。第一轮正式矩阵 `build/org-chart-formal-master5` / `build/org-chart-formal-master6` 当时各档为 448 帧：Qt 5 四档全部通过，Qt 6 的 DPR 1 / 2 通过，DPR 1.25 / 1.5 分别为 96 / 92 失败。早期缺少 `mouseRelease` 的输入夹具、重复 wheel 缺少时间戳的 Qt 6 结果，以及删除 receiver 后返回 `false` 的事件过滤器崩溃，均不是有效生产缺陷证据。

动画实现参考对应版本 Qt 的 `qquickflickable.cpp`、`qquicktimeline.cpp` 与 `qquickanchors.cpp`；滚动条拖动位置和越界尺寸参考 [`QQuickScrollBar`](https://raw.githubusercontent.com/qt/qtdeclarative/v6.8.3/src/quicktemplates/qquickscrollbar.cpp)。视觉位置的 float 变换参考 [`QQuickWindowPrivate::updateDirtyNode`](https://raw.githubusercontent.com/qt/qtdeclarative/v6.8.3/src/quick/items/qquickwindow.cpp)，内部保存和报告的小数滚动位置仍保持 qreal。

Windows 下正式验证入口 `main.cpp` 的 Ninja 头文件依赖数为 Qt 5 **631**、Qt 6 **798**；主库 `EOrgChart.cpp` 为 **321** / **405**，全部为 `VALID`，避免 MSVC 输出代码页不一致导致后续修改漏编译。

静态收尾仍有一处：`EData.h` 的 EOrgChart 公开方法中，`toggle` 声明需移至同长度的 `setHorizontalGap`、`setNodeHeight` 之后，满足按名称排序。该调整留待下一次统一主库编译，只移动普通方法声明，不改变字段、属性或信号布局；本轮正式画面基于调整前的冻结快照。

本轮验证范围为上述 Windows Qt SDK、software 渲染和给定输入组合。触摸多指、连续多次触摸甩动加速、其他平台的原生 flick 参数、修改 Qt 的 wheel 环境参数以及所有自定义 widget 的任意外溢绘制没有被这组检查穷尽，不以矩阵通过推断这些组合已完全一致。

内部滚动位置以 **`1e-5` 逻辑像素** 比较，并在报告保留双方原始 double 值和该门槛；这是 Qt Quick 的 float 坐标变换与 QWidget 的 double 位置在小数 DPR 下产生约 `1e-6` 差值的数值误差。图像的 RGBA 仍逐像素严格为零差，模型、布局、键值、信号参数和公开属性仍精确比较。首轮 `formal-master6` 的 DPR 1.25 原始 96 项失败包含过严 `1e-9`、残留 scrollbar hover 和共享矩形填充边缘问题。夹具使用组件外的真实鼠标移动和 `Leave` 事件清理 hover，在手动释放后清除 grab；计时用例避免在输入前通过 `Leave` 预注册额外透明度动画。夹具修正与生产修复分开验证，最终正式矩阵使用新目录，不覆盖原报告。
