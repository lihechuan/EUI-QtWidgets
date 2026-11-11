# 文件与目录选择器对照

基准为只读原版 EFilePicker / EFolderPicker，以及同版本构建目录中的 Qt5 Dialogs 1.3 / Qt6 Dialogs 实现。Qt 5.15.2 和 Qt 6.8.3 分开运行，Windows 字体目录、96 DPI、offscreen、软件渲染固定，DPR 为 1、1.25、1.5、2。全部测试在后台运行。

## 正式结果

2026-11-10 main6 最终库，两套各 27 套件、519 项全部通过，合计 1038 项：

| 入口 | 每套 Qt 数量 | 验证内容 |
| --- | ---: | --- |
| `file_picker` | 138 | 128 组属性/值/返回值/通知次数与顺序，以及 10 项元属性检查；普通、列表、空值、数字/布尔/对象显示、重复赋值、文件/目录/保存路径和非法输入、语言/空标题 |
| 隔离 popup | 12 | 两个组件的打开、关闭、重置、模式/多选切换、禁用和重开；reference / widgets 独立进程逐项比较状态、通知与返回值 |
| `file_picker_images` | 288 | 每档 72 个明暗主题、三个尺寸、文件/目录类型、空值/已选/窄框/禁用/标题/中文场景；全画面、自然尺寸和文字状态 |
| `input_clear` | 64 | 每档 16 项 EInput / FilePicker 可编辑和只读清除、按下/释放、移出取消、按压后禁用及右键，向真实 QWindow 投递事件 |
| `file_picker_safety` | 17 | 值/路径/选择/错误及全部新增通知中的删除，三个保证同地址复用的替换入口，以及对话框创建后删除 |

报告位于 `build/file-picker-final-formal/qtN/summary.json`。独立审计 `build/file-picker-final-independent-audit.json` 重读全部报告/原始退出码，逐字节核对 576 对 PNG 的四个 RGBA 通道，最大差值 0；并核对 32 项冻结的源、头、库、exe 和参考 QML。实际库与八个测试 exe 已保存在 `build/file-picker-final-formal/provenance` 与 `bin/qtN`，后续 Button 基类的 ABI 变化不属于这份冻结结果。

## 运行

匹配 SDK 构建主库/moc 和本目录四个测试目标后执行：

```powershell
python validation/form/run-file-picker.py `
  --bin build/file-picker-final-formal/bin/qt6 `
  --imports D:/code/EUI/build/doc-refresh/qt6/bin `
  --qt-bin D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64/bin `
  --output build/file-picker-recheck-qt6
```

运行器要求完整的 27 套件和固定数量，缺报告、超时、非零退出或图像差值均判失败。popup 的两份 `captureOnly` 报告仅收集各端数据，必须通过运行器合并比较才构成成对结果；不能把 capture 退出 0 当作配对通过。输入复用已有 `validation/rate/run-input.py` 保存两端原始退出码。Qt5 的软件场景图抓取仅在验证程序使用 Qt Quick 私有头，正式库没有新私有 Qt 依赖。

## 实现与红色证据

恢复缺少的公开属性/通知和原始 selectedUrls 值列表，保留 C++ `selectedUrls()` 的 QUrl 列表接口，新增 `selectedValues()` 作为元属性读取器。显式空标题保持空，不重新换成默认值；默认标题和浏览按钮辅助名称随语言变化。原版 `var value` 每次赋值均通知，直接 QML 字面量重复写入的独立探针也确认这一规则，不把普通 QVariant 内容相等作为去重条件。

首次有效基线两套各 122 项、33 项失败，见 `build/file-picker-before-matrix.json`。三个保证 `reusedAddress=true` 的入口证明旧 setter 会向新实例补发 path/picked 或清空其错误，见 `build/file-picker-safety-before-matrix.json`；普通删除偶然未崩溃不等于不存在继续访问。

清除按钮旧版每套 16 项有 7 项失败：只读 EInput 不能清除，FilePicker 在按下时就清空，移出/禁用无法取消。现在共享 EInput 在释放时调用受保护的 `clearInput()`，FilePicker 调用自身值清除，恢复原版一次点击的两次值通知。四档全部通过。

附加槽背景复用 AdvancedRectangle 既有的物理纹理缩放和绘制入口，修复 125% 下宽 50 逻辑像素区域的边框/圆角差异。此前 main6 标准/150%/200% 全过，但 125% 的 144 张图全部失败；原始 `build/file-picker-main6-check-matrix.json` 保留。相同最终矩阵现全部零差。

Qt6 对话框析构访问违规由不链接 EUI 的 QLineEdit + input-owned QProxyStyle + 样式表 + 子 QFileDialog 复现；没有样式表、没有单独 style 或提前销毁 dialog 均正常。将无状态输入样式的生命周期交给 QApplication 后，纯 Qt 两套各 10 次运行全部通过，正式打开/销毁回归也通过。证据为 `build/file-picker-parent-style-sheet-native-matrix.json`、`build/file-picker-parent-app-style-native-matrix.json` 和原始堆栈 `build/picker-open-stack-result-qt6/crash.stack.txt`。共享 EInput 构造现复用这一应用级样式，避免在销毁子对话框前丢失 style。

原版主动 close 在 Qt5 不发 rejected、Qt6 发一次；实现分别保留。重复 open 保留可见状态，避免原生 QWidget 重复 Show 多发属性通知。打开流程必须在匹配版本分别运行，不能套用单一结果。

上述结果未验证平台原生文件对话框的逐像素外观、系统文件权限/网络共享/符号链接的全部组合，或任意 array-like 对象和所有继承属性写入。共享样式和 Button 基类后续变化需要按对应版本重新回归；不由本矩阵推导全库 152 组件已完成。
