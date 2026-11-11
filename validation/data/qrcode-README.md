# QRCode 成对验证

`qrcode_parity original-import-directory output-directory [case-filter]` 比较原 EUI 的 `EQRCode` 与独立 Widgets 控件。正式控件不依赖 QML 插件。可通过 `validation/data` 的 CMake 目标 `qrcode_parity` 编译；链接的 Widgets 库、原插件和运行时必须使用同一 Qt SDK。

测试在离屏软件渲染下运行，参考窗口使用透明度 0 与 `WindowDoesNotAcceptFocus`，Widgets 宿主设置 `WA_DontShowOnScreen`。Windows 设置 `QT_QPA_FONTDIR=C:/Windows/Fonts`；Qt 5.15.2 设置 `QV4_FORCE_INTERPRETER=1`。`QT_SCALE_FACTOR` 可指定缩放。

## 修复与范围

- 默认前景色从 `Qt::black` 改为原版 `BasePalette.black` 对应的 `#141414`。修改前 64 项矩阵有 50 项失败。
- `setText()` 的 `changed` 回调若同步销毁控件，返回 `false`，避免在对象销毁后读取 `valid()`；修改前专用回归确证失败。
- 按原 `QQuickPaintedItem` 的物理纹理尺寸舍入、纹理内绘制比例和最终缩放恢复分数 DPR 的模块边界；Qt 6 同时保留软件场景图的分数像素覆盖，避免最右/底边一行完全不透明。Qt 5 使用未平滑的最终纹理缩放，Qt 6 使用平滑缩放。

每套 Qt 每种缩放有 76 项成对检查：明暗主题、空值、ASCII/中文/emoji/嵌入空字符、长值、2953/2954 字节及低/高纠错容量边界、四种纠错级别与上下限、quietZone 上下限、前景/背景/透明颜色、禁用、窄/宽/奇数/极小/单边零尺寸、清空/恢复/替换/连续重复值、主题与尺寸变化，同步重入更改，以及整数控件坐标对应分数物理原点的位置。每项同时比较画面、全部二维码模块与外围越界读取、属性、自然尺寸及 `changed` 通知次数；`setText` 返回值与调用当时原版有效状态比较。

`guards` 另有 5 项：`setText` 与纠错通知销毁、同步重入、图像导出及导出尺寸上下限。

允许透明图像合成每颜色通道最多 1 的差异，其余通过场景要求无超过该容差的像素。此验证覆盖 Windows x64 的 Qt 5.15.2 / Qt 6.8.3 软件后端，不能外推到其他系统、硬件后端、旋转或投影父级变换，以及未测试的缩放与位置组合。组件没有内建鼠标交互和动画。

## 结果

链接已经包含二维码修复的 `EUIWidgets.lib`，Qt 5.15.2 与 Qt 6.8.3 的 100%、125%、150%、200% 缩放各有 76/76 项通过，即每套 Qt 共 304 项成对检查；另各 5/5 项生命周期与图像导出回归通过。

报告位于 `build/qrcode-accepted-dpr{1,1.25,1.5,2}-qt{5,6}/report.json`，补充回归位于 `build/qrcode-accepted-guards-qt{5,6}/report.json`。透明场景最大通道差异为 1；不透明场景实际没有像素差异。每份报告目录包含参考和 Widgets 成对截图。修复前 `build/qrcode-baseline-qt6/report.json` 及 `build/qrcode-guards-before-qt6/report.json` 保留了默认颜色及销毁回调的失败证据。


主库最后一次统一重建后，重新链接并复验 150% 位置 phase 两项与五项补充回归；两套 Qt 均通过。对应报告为 `build/qrcode-final-static-phase-qt{5,6}/report.json` 与 `build/qrcode-final-static-guards-qt{5,6}/report.json`。


2026-11-10：将既有分数纹理覆盖绘制提取到 EControlStyle，供 EShadow 复用。两套最终主库重新链接后，四档各 76 项及每套 5 项补充回归全部通过，报告为 `build/qrcode-shadow-helper-dprS-qtN/report.json` 和 `build/qrcode-shadow-helper-guards-qtN/report.json`。二维码的模块生成、颜色与导出逻辑未改动。
