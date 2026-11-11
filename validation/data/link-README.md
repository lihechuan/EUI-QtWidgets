# ELink 成对验证

命令：`link_parity original-import-directory output-directory [safety-case]`；`link_appearance original-import-directory output-directory [case-filter]`。Qt 5.15.2 / Qt 6.8.3、Windows x64、软件渲染后台执行，整图每通道容差 1。

两套 Qt 各 12 项成对操作通过：鼠标点击、空/相对协议地址、禁用与加载、Space/Return/Enter、加载或禁用时按 Space、移出后松开、连续点击。比较真实点击次数及目标地址；正常点击/Space 各触发一次，Return/Enter 和禁用/加载不触发。全部地址使用 `eui-check` 协议并安装 QDesktopServices 捕获器，不启动浏览器。

四种独立安全用例 `safety-delete`、`safety-url`、`safety-empty`、`safety-argument` 两套各 4 项通过。修复前 Qt 6 在 activated 回调销毁后继续读取成员，进程异常退出 -1073740940。修复后发出稳定的地址参数，回调后检查存活；修改/清空目标仍遵循既有行为，下一位监听器收到原始激活地址。

扩展外观矩阵两套 Qt 的 100%、125%、150%、200% 每档均为 396/408 通过，保留 12 项失败，全部属于极窄链接。矩阵覆盖明暗主题、三种尺寸、普通/窄/极窄/空/中文、单行/换行/窄富文本、下划线策略、自定义颜色及五种语义样式，逐项包含普通/悬停/按下/禁用。

恢复普通文字省略，按实际字形字体计算下划线厚度和位置；富文本按可用宽度和高度裁剪为相应文本行并省略。提取 EText 已有的简单行内富文本绘制为 EControlStyle::drawTextDocument，链接复用同一路径，复杂文档保留原生 QTextDocument 绘制。共享实现变更后，原 2,408 项基础外观、118 项图标与共享文字、24 项颜色和 8 项复杂富文本兼容检查，在两套 Qt 均通过。

## 尚待选择与验收

当宽度 10px 小于两侧留白合计 22/30/38px 时，原版悬停/按下会把整段文字画到边界外；Widgets 受父级裁剪。已按 AGENTS.md 询问“修复原 EUI/Python/Widgets，在空间不足时隐藏”或“保留原版溢出”，尚未收到选择，相关修改暂停，12 项失败保留。其他富文本格式、RTL、可访问性与配置提供器等未宣称完整验收。

## 抓图方式

Qt 5 的 grabToImage 离屏目标以 DPR 1 生成圆角缓存，即使输出图像要求 2 倍像素，仍会放大低分辨率圆角。直接 grabWindow 在本机 offscreen 后端返回空图。正式 Qt 5 外观检查使用公开 QQuickRenderControl::grab，按实际 DPR 生成 QImage；迁移根对象后重放鼠标移动/按下，并核对 hovered/pressed 状态完全一致。Qt 6 保留 grabToImage，画布均为 220×128。

24 项空内容背景交叉验证在四档缩放均通过，未为截图差异修改产品背景绘制。旧离屏抓图报告完整保留，不将它用于扩大产品像素容差。此发现需要在其他 Qt 5 高 DPI 检查中逐项复核，不能直接推导其既有失败全部已经消除。

证据（N 为 5/6，S 为 1/1.25/1.5/2）：

- `build/link-behavior-accepted-qtN/report.json`：12 项操作。
- `build/link-safety-accepted-qtN/report.json`：4 项安全汇总；单项在 `build/link-accepted-safety-CASE-qtN`。
- `build/link-images-accepted-dprS-qtN/report.json`：408 项，12 项极窄失败保留，全部成对 PNG。
- `build/appearance-link-shared-document-qtN/report.json`：共享函数提取后完整 2,408 项，全部通过。
- `build/icon-after-shared-document-qtN`、`build/text-color-after-link-qtN`、`build/text-fallback-after-link-qtN`：118/24/8 项共享回归。
- `build/link-images-before-qt6/report.json`：初始 240 项有 60 项不同；`build/link-expanded-qt6` 扩展到 408 项时有 60 项不同。
- `build/link-before-safety-delete-qt6.log`：修复前的回调销毁异常。
- `build/link-images-dprS-qt5`：旧离屏抓图；`build/link-control-replay-dprS-qt5`：24 项实际 DPR 背景交叉验证。
