# ESpinBox 成对验证

基准为 `D:/code/EUI` 的 ESpinBox 实际 QML；分别加载 `build/doc-refresh/qt5/bin/EUI`、`build/doc-refresh/qt6/bin/EUI`，没有修改参考源码。主库和 Gallery 由主任务统一构建，本目录只构建验证程序。

## 构建与运行

先在已执行 `vcvars64.bat` 的终端配置。Qt6 示例：

```text
cmake -S validation/spinbox -B build/spinbox-qt6 -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_MAKE_PROGRAM=D:/application/ninja/ninja.exe -DCMAKE_PREFIX_PATH=D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64 -DEUI_WIDGETS_LIBRARY=D:/code/EUI-QtWidgets/build/qt6/source/EUIWidgets.lib
cmake --build build/spinbox-qt6 --target spinbox_parity spinbox_candidate spinbox_extensions spinbox_extensions_candidate -j 2
python validation/spinbox/run.py --executable D:/code/EUI-QtWidgets/build/spinbox-qt6/spinbox_candidate.exe --extension-executable D:/code/EUI-QtWidgets/build/spinbox-qt6/spinbox_extensions_candidate.exe --qt-bin D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64/bin --imports D:/code/EUI/build/doc-refresh/qt6/bin --output D:/code/EUI-QtWidgets/build/spinbox-extension-final-qt6
```

Qt5 对应使用 `D:/application/qt/5.15.2/msvc2019_64`、`build/qt5/source/EUIWidgets.lib`、`build/doc-refresh/qt5/bin` 和独立的 `build/spinbox-qt5`。

- `spinbox_parity`、`spinbox_extensions` 只链接已构建的主库；两个 `_candidate` 目标单独编译当前 `ESpinBox.cpp`，再链接其余主库对象。改变 ESpinBox 成员布局后，必须先统一重建主库/moc。
- `run.py` 固定遍历 DPR 1、1.25、1.5、2，运行完整输入、像素和常规生命周期矩阵；原生 Qt 限制另写入 `nativeLimitations`，没有并入通过数。
- `--extension-executable` 加入公开 API、鼠标选区、表单校验开关及槽的排版图样；省略此参数会跳过扩展行为和图样检查。正式库复核分别传入 `spinbox_parity.exe` 和 `spinbox_extensions.exe`。
- `compare.py` 分别启动原版和 Widgets 的真实 QWindow 输入流程后严格比较值、显示、草稿、拒绝输入和信号顺序，避免两个窗口互相触发失焦提交。
- 单独运行程序可用 `SPINBOX_CASES=case1,case2` 缩小复现；完整 `run.py` 会清除此过滤条件。

## 采集与构建可靠性

程序在启动前固定 `QT_QPA_PLATFORM=offscreen`、软件场景图和 Windows 字体目录，不创建桌面可见窗口或抢占焦点。

Qt6 使用 `QQuickWindow::grabWindow()`。Qt5 的 offscreen 平台没有实现 backing store 的 `toImage()`，而 `grabToImage(physicalSize)` 会在 DPR 1 的图像设备上放大圆角缓存。因此 Qt5 按本机 `QQuickRenderControl::grab()` 的实现，将同一窗口的原场景图节点绘到正确 DPR 的 QImage；只在验证程序链接 `Qt5::QuickPrivate`，生产库没有新增私有 Qt 依赖。没有重画参考控件、修改参考节点或放宽像素判据；RGB/Alpha 任一通道差值超过 1 即记录为不同像素。

`compile.py` 仅将 MSVC `/showIncludes` 的 GBK/UTF-8 中文前缀规范化成 ASCII，供 Ninja 记录真实头依赖。本机只有中文编译器资源，设置 `VSLANG=1033` 不生效。`build/spinbox-deps-qt5.log`、`build/spinbox-deps-qt6.log` 保存了恢复后的有效依赖。

## 覆盖

- 默认值、三档尺寸、明暗主题、控件两侧/右侧/隐藏、禁用/只读、对齐、前后缀、占位和长文本、自定义指示器、样式、校验边框、悬停和焦点。
- 范围和反向范围、Math.round 的负半值、精度及缩小精度后的业务值/底层刻度/文本分离、严格步进、零/负/微小步进、整数刻度上限、清空及 valueOnClear 的常量/工厂。
- parser/formatter、异常、科学计数法、实时 DoubleValidator、真实 QWindow 键入/Enter/失焦/箭头/鼠标点击/长按/滚轮、包装与空值步进、业务信号先后顺序。
- 校验 tooltip 在 0/200/400ms 的显示状态，包含错误、成功、禁用和延迟期间失焦。
- parser/formatter/valueOnClear 删除自身、抛异常、自替换、重入；信号删除；真实 QWindow 提交删除；prefix/suffix Hide 删除与替换重入。
- `incIcon`/`decIcon` 的默认值、替换、切换控制器位置及零值，`selectByMouse` 的拖动/双击/Shift 点击/键盘全选/只读及不可编辑状态，`validateEvent` 对 change、blur、已排队校验、重新启用及显式提交的影响。
- prefix/suffix 的单侧、双侧、控制器右侧/隐藏、三档尺寸、禁用、动态文本、清空及普通/超高 QWidget 槽；选区的明暗主题、焦点、只读、不可编辑和光标闪烁两个时点。

## 已保存的红色基线

- `build/spinbox-baseline-qt6/report.json`：步进、整数刻度上限、非法字符串等原始差异。
- Qt6 原实现：parser-delete 为 `-1073741819`，formatter-delete 为 `-1073740940`，formatter-delete-throw 为 `-1073741819`；对应日志为 `build/spinbox-safety-before-*-qt6.log`。
- `build/spinbox-live-validation-before-qt{5,6}/report.json`：默认编辑器允许非法字母、超精度草稿，分别为 2/4 失败。
- `build/spinbox-tooltip-before-qt6/report.json`：错误提示没有按原版在 300ms 后显示。
- `build/spinbox-ordered-before-qt6/report.json`：步进发出 business/number 信号的顺序与原版相反。
- 使用旧 `setSlot` 生成的独立基线位于 `build/spinbox-slot-before.cpp`。Qt6 的 Hide 删除 owner/self、Hide 重入清空、suffix Hide 删除 owner 均复现 `-1073741819`；日志为 `build/spinbox-slots-before-*-qt6.log`。

## 当前版本复测

每档 DPR 新增 11 项常规生命周期检查，覆盖同一控件在前后缀间移动、清理布局属性时删除旧控件或数值框，以及前后缀的 `ParentChange` 和 `Show` 回调中使用 `deleteLater()`。重入清空和替换时也会确认旧控件已脱离父容器。Qt 5.15.2、Qt 6.8.3 各通过 796/796 项，包含每套 320 组图样。省略扩展验证程序时每套为 544 项。

即使程序已经写出成功报告，若退出码非零，检查仍计为失败。13 个同步销毁诊断仍单列在 `nativeLimitations` 中。在 `ParentChange`、`Show` 或 `Hide` 事件内直接删除正在处理事件的控件或其父对象，原生 QWidget 对照也可能发生访问冲突。请调用 `deleteLater()`，不要依赖某次同步删除恰好成功。

## 历史结果与边界

第一轮最终候选结果位于 `build/spinbox-final-qt5/summary.json` 和 `build/spinbox-final-qt6/summary.json`。每套为 63 项行为、36 项图样和 26 项常规生命周期检查，四档 DPR 共 500 项。正式主库只链接复核结果另保存在 `build/spinbox-production-qt{5,6}`。

ESpinBox 和 EIcon 本身没有数值插值或颜色渐变动画；本轮通过真实长按的 300ms 延迟/100ms 重复、tooltip 的 300ms 延迟及提前失焦取消，验证组件实际存在的时间行为。原版 Basic ToolTip 没有 enter/exit 过渡。

`nativeLimitations` 保留 ParentChange/Show 事件中同步删除 owner/self 的四项失败，并附四项完全不调用 ESpinBox 的 QWidget 对照。两套 Qt 的对应原生对照同样在 Qt 内部返回访问冲突 `0xC0000005`。

正式主库首次 Qt5 矩阵的原始报告 `build/spinbox-production-qt5/summary.json` 保留 499 项完成、1 次 `slot-hide-delete-self` 崩溃，未覆盖。随后循环确认，Hide 事件中同步删除 QWidget 自身同样属于 Qt 原生限制：组件主库 25 次中 1 次崩溃，候选 75 次中 4 次崩溃，完全不调用 ESpinBox 的 QWidget 对照 100 次中 5 次崩溃；证据分别位于 `build/spinbox-hide-self-repeat-qt5`、`build/spinbox-hide-self-native-qt5`、`build/spinbox-hide-self-native2-qt5`。Qt5 `QWidgetPrivate::hide_helper()` 在发出 Hide 事件后继续访问隐藏控件，未做销毁保护。

最终矩阵将 Hide 同步删除自身及原生对照一并保留为第 5 类限制，并以 Hide 回调中的 `deleteLater()` 路径替换普通生命周期回归；总检查数仍为每 Qt 500 项。此处不吞掉用户生命周期事件来隐藏崩溃。最后的正式主库复核保存到 `build/spinbox-production-final-qt{5,6}`。

2026-11-10 最终正式主库复核：Qt 5.15.2 和 Qt 6.8.3 各 500/500 通过，四档 DPR 的 36 项图样全部没有超出每通道 1 的不同像素。Qt 原生限制按上述方式单列，不包含在这 500 项正常路径中。

本目录没有 `.git`，普通 `git diff --check` 无法执行。完成检查使用完整文件的空白/冲突标记检查及 ESpinBox 声明、include 排序检查，不重排大型头文件中的其他控件。

第二轮已补齐 `incIcon`/`decIcon`、`selectByMouse`、`validateEvent` 公开 API，并加入上述槽排版和选区覆盖。扩展矩阵新增每档 DPR 19 项行为及 44 项明暗图样，连同第一轮原有检查，每 Qt 合计 752 项；这不是覆盖原报告后重新计算的通过数。

扩展候选原始汇总保存在 `build/spinbox-extension-matrix-qt{5,6}`：Qt5 为 752/752；Qt6 为 744/752，8 项差异全部为原长文本图样的分隔线叠放回归。该红色报告保持原样。修复后两 Qt、四档 DPR 的原 36 项与扩展 44 项图样均为 320/320，保存于 `build/spinbox-extension-layered-qt{5,6}`。选区绘制按 Qt Quick 的同字体 glyphRun 合并及裁剪行为处理，没有增大像素容差。

第二轮首次正式主库汇总保存在 `build/spinbox-extension-production-qt{5,6}`：Qt6 为 752/752；Qt5 完成 751 项，另在 DPR 2 的 `slot-suffix-hide-delete-owner` 中发生访问冲突 `0xC0000005`。该原始报告也保持不变。后续 DPR 2 循环中，ESpinBox 的同一入口 100 次发生 8 次崩溃，同验证程序的原生 QWidget 入口发生 7 次；完整退出码和日志位于 `build/spinbox-hide-owner-repeat-qt5`。

为隔离 EUI 影响，另构建了只链接 QtWidgets、完全不创建 EUI 对象的原生复现 `build/spinbox-hide-owner-native/main.cpp`：100 次中 99 次崩溃，异常栈为 `QObject::parent → QWidget::topLevelWidget → QWidgetPrivate::maybeRepaintManager → QWidgetPrivate::hide_helper → QWidgetPrivate::setVisible`，完整日志和汇总保存在同目录。Hide 回调同步删除 owner 时，其 child 也随之销毁，而 Qt5 的 `hide_helper()` 仍继续访问 child。这与前述 Hide 同步删除自身属于同一第 5 类 Qt 原生生命周期限制。

因此最终普通生命周期集合将 prefix/suffix Hide 中删除 owner 的两个入口改为 `deleteLater()`，与 Hide 删除自身的既有正常入口一致；原同步删除 owner 的两个入口及其原生对照加入 `nativeLimitations`，不吞掉生产生命周期事件。正常路径仍为每 Qt 752 项，原生限制独立列出；这次入口调整及之前的 751 项完成、1 次崩溃不会被后续通过结果替代。

Qt5 DPR 2 的 prefix/suffix 两个 `deleteLater()` owner 路径分别额外循环 100 次，均为 100/100 通过，报告保存在 `build/spinbox-hide-owner-deferred-qt5/summary.json`。

2026-11-10 第二轮最终正式主库复核保存在 `build/spinbox-extension-production-final-qt5/summary.json` 和 `build/spinbox-extension-production-final-qt6/summary.json`：Qt 5.15.2、Qt 6.8.3 各 752/752 正常路径通过。每 Qt 的四档 DPR 共 320 项明暗图样均没有超出每通道 1 的不同像素，13 条原生限制入口独立列出，未并入通过数。完整文件空白、冲突标记、include 分组排序、ESpinBox 声明排序和 Gallery 公开 API 一致性检查结果为 `build/spinbox-extension-static-check.json`，`issues` 为空。
