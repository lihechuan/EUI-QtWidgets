# ELink 成对验证

命令：`link_parity original-import-directory output-directory [safety-case]`；`link_appearance original-import-directory output-directory [case-filter]`。Qt 5.15.2 / Qt 6.8.3、Windows x64、软件渲染后台执行，整图每通道容差 1。

两套 Qt 各 12 项成对操作通过：鼠标点击、空/相对协议地址、禁用与加载、Space/Return/Enter、加载或禁用时按 Space、移出后松开、连续点击。比较真实点击次数及目标地址；正常点击/Space 各触发一次，Return/Enter 和禁用/加载不触发。全部地址使用 `eui-check` 协议并安装 QDesktopServices 捕获器，不启动浏览器。

四种独立安全用例 `safety-delete`、`safety-url`、`safety-empty`、`safety-argument` 两套各 4 项通过。修复前 Qt 6 在 activated 回调销毁后继续读取成员，进程异常退出 -1073740940。修复后发出稳定的地址参数，回调后检查存活；修改/清空目标仍遵循既有行为，下一位监听器收到原始激活地址。

Qt 5 和 Qt 6 在 100%、125%、150%、200% 缩放下每档均通过 456/456 项外观检查。覆盖明暗主题、三种尺寸、普通及极窄宽度、空文本、中文、换行、富文本、下划线、自定义颜色及五种语义样式。每种组合都检查普通、悬停、按下和禁用状态。

恢复普通文字省略，按实际字形字体计算下划线厚度和位置；富文本按可用宽度和高度裁剪为相应文本行并省略。提取 EText 已有的简单行内富文本绘制为 EControlStyle::drawTextDocument，链接复用同一路径，复杂文档保留原生 QTextDocument 绘制。共享实现变更后，原 2,408 项基础外观、118 项图标与共享文字、24 项颜色和 8 项复杂富文本兼容检查，在两套 Qt 均通过。

## 文字可用宽度

控件宽度小于或等于两侧留白之和时，三个版本都隐藏文字和下划线。链接保留原有交互，恢复宽度后再次显示文字。除 10 px 极窄场景外，新增 48 项检查覆盖宽度恰好等于 22、30、38 px 留白的普通文本和富文本。未覆盖全部富文本格式、RTL、可访问性及配置组合。

## 抓图方式

Qt 5 的 grabToImage 离屏目标以 DPR 1 生成圆角缓存，即使输出图像要求 2 倍像素，仍会放大低分辨率圆角。直接 grabWindow 在本机 offscreen 后端返回空图。正式 Qt 5 外观检查使用公开 QQuickRenderControl::grab，按实际 DPR 生成 QImage；迁移根对象后重放鼠标移动/按下，并核对 hovered/pressed 状态完全一致。Qt 6 保留 grabToImage，画布均为 220×128。

24 项空内容背景交叉验证在四档缩放均通过，未为截图差异修改产品背景绘制。旧离屏抓图报告完整保留，不将它用于扩大产品像素容差。此发现需要在其他 Qt 5 高 DPI 检查中逐项复核，不能直接推导其既有失败全部已经消除。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/link-behavior-accepted-qtN/report.json`：12 项操作。
- `build/link-safety-accepted-qtN/report.json`：4 项安全汇总；单项在 `build/link-accepted-safety-CASE-qtN`。
- 旧版 `build/link-images-accepted-dprS-qtN/report.json` 保留 408 项中的 12 项极窄失败和成对截图。
- `build/appearance-link-shared-document-qtN/report.json`：共享函数提取后完整 2,408 项，全部通过。
- `build/icon-after-shared-document-qtN`、`build/text-color-after-link-qtN`、`build/text-fallback-after-link-qtN`：118/24/8 项共享回归。
- `build/link-images-before-qt6/report.json`：初始 240 项有 60 项不同；`build/link-expanded-qt6` 扩展到 408 项时有 60 项不同。
- `build/link-before-safety-delete-qt6.log`：修复前的回调销毁异常。
- `build/link-images-dprS-qt5`：旧离屏抓图；`build/link-control-replay-dprS-qt5`：24 项实际 DPR 背景交叉验证。
