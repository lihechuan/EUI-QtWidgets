# EInputOtp 成对检查

`input_otp original-import-directory output-directory [safety-case]` 验证验证码输入框，链接正式静态主库。

两套 Qt 各 29/29 项与原 QML 行为一致，覆盖默认值、数字过滤、字母/Unicode、长度为 4/0/负数、截断与扩展、切换数字限制、单格输入、粘贴与覆盖、跳空位、删除、无效字符/索引、禁用、完成及重复完成通知、清空、密码和退格跳转。另使用实际按键验证输入、粘贴、替换、非法字符和字母输入。每项同时核对全部单格的文字、maximumLength、密码模式、输入法提示、单格数量及自然尺寸。

修复前长度 0/-3 两项属性与原版不同：原版保留原始 length，用至少一个格子显示与输入；Widgets 原先把 length 本身改为 1。现在只在计算有效格数时取至少 1。

八个独立生命周期场景两套 Qt 各 8/8：

```text
safety-length safety-numeric safety-value safety-input safety-completed
safety-cell safety-reentry safety-retired
```

修复前 length/numeric/cell/reentry 场景已复现访问异常。刷新使用 QPointer 跟踪单格及控件生命周期，嵌套刷新使旧一轮失效。长度和数字过滤改变后不再访问已销毁控件；子输入框被销毁时可重建。正在发送通知的多余单格使用 deleteLater 回收，同时保留父级所有权，保证验证码控件同步销毁时一并释放。退役对象先隐藏并清除名称，验收前处理 DeferredDelete；不依赖脱离父级的隐藏窗口回收。

标准缩放的完整外观专项两套 Qt 各 56/56，覆盖明暗主题、状态、尺寸、空值、密码、字母与四位长度。外观脚本在枚举当前单格前处理 DeferredDelete，避免把已退役的单格当作当前格子。

证据：

- `build/input-otp-accepted-qtN/report.json`：29 项行为。
- `build/input-otp-safety-accepted-qtN/report.json`：8 项生命周期汇总，单项在 `build/input-otp-accepted-safety-CASE-qtN`。
- `build/appearance-otp-accepted-qtN/report.json`：56 项外观。
- `build/input-otp-before-qt6/report.json` 与 `build/input-otp-before-safety-CASE-qt6.log`：修改前差异与崩溃。

不证明所有外部 Qt 原生回调栈均支持同步删除，也未完整验收高 DPI 文字、输入法、全部键盘/鼠标和动画组合。EInputOtp 保持 in-progress；共享输入框的已知差异见 [EInput 记录](input-README.md)。
