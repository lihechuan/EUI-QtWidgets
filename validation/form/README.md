# 表单成对验证

独立开发检查，正式库和 Gallery 不依赖原版 QML。构建依赖匹配版本的原 EUI 插件、Widgets 库和 Qt Quick/Test；参考窗口透明且不接收焦点，Widgets 使用 WA_DontShowOnScreen。

switch_parity original-import-directory output-directory 对比 ESwitch 的明暗主题、三个尺寸、300ms 切换、中途反向、运行时自定义颜色、禁用/恢复、主题切换、负/零/80ms 时长，以及同步拒绝/允许、异步允许/拒绝、抛出异常和禁用后取消回调。

两套 Qt 的 build/switch-colors-accepted-qt5/report.json 和 qt6 均为 432/432 通过：312 个实时位置/轨道颜色检查、66 张稳态整图、54 个实际点击/异步守卫状态检查。实时位置容差 0.02，轨道颜色每通道容差 2；稳态整图每通道容差 1。Qt 6 的短动画需要留出调度时间，80ms 场景在 200ms 后检查终态。

修复前 build/switch-colors-before-qt5/report.json 的 192 项有 36 项失败，运行时自定义颜色和禁用颜色没有动画。现在轨道和图标颜色各自从当前颜色过渡到目标色，不再依赖滑块位置。现有外观矩阵 ESwitch 各 32/32、EThemeSwitch 各 8/8 通过，见 build/appearance-switch-colors-accepted-qt5 / qt6、build/appearance-theme-switch-colors-accepted-qt5 / qt6。静态参考截图等待 350ms，确保主题切换的 300ms 颜色动画结束。

EUI_SWITCH_FRAMES=1 追加实时中间帧整图。build/switch-frames-before-qt5/report.json 保留 54 个失败样本；两个渲染路径的抓图时刻并不同步，未将其作为通过证据。当前时序采样和稳态整图不证明图标全部中间帧逐像素等价，也未覆盖任意字体、DPR、拖动和连续输入组合。

原有三尺寸 loading/点击拦截及 EThemeSwitch 检查两套 Qt 均通过，日志为 build/switch-loading-legacy-qt5.log / qt6.log。


ESelect 的独立长标签/窄框/占位文字/筛选/多选/换行矩阵见 [布局对照记录](select-layout-README.md)。Qt6四档缩放各36项、Qt5标准缩放36项通过；完整交互尚未验收。

ESelect 模型、远程、导航、回调生命周期及弹层截图见 [行为与弹层记录](select-behavior-README.md)。两套 Qt 各 46 项行为、26 项生命周期和 100% 缩放的 48 张弹层截图通过；高 DPI 搜索文字等差异保留失败状态，普通模式弹层和完整原生交互仍待验收。


分数缩放表面的空线修复、已确认的原版差异和更新后的截图见 [表面修复记录](surface-README.md)。


EInput 的 78 项成对场景、已知绘制差异及两套 Qt 各 19 项回调安全检查见 [输入框记录](input-README.md)。


验证码输入框的 29 项成对行为、8 项生命周期和 56 项外观检查见 [EInputOtp 记录](input-otp-README.md)。


标签输入框的 36 项成对行为、20 项安全、72 项布局及 64 项外观检查见 [EInputTag 记录](input-tag-README.md)。标准缩放两套 Qt 均通过，125% 的共享文字/离屏差异继续保留。


旋钮的小数、回调、扩展整图及原生边界见 [EKnob 记录](knob-README.md)。两套 Qt 四档缩放各 48 项扩展画面、9 项安全通过；行为为 27/29，范围收缩的两项差异等待澄清。


文件/目录选择器、真实清除输入与对话框生命周期的两套各519项正式验证见 [文件选择器记录](file-picker-README.md)。共享输入样式的析构顺序及125%附加槽纹理也在该记录中单独列出。
