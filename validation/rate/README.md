# ERate 对照验证

基准为只读 `D:/code/EUI/source/qt5/imports/eui/controls/form/ERate.qml`。固定 Windows 字体目录、96 DPI、offscreen、软件渲染；Qt 5.15.2 与 Qt 6.8.3 分别运行，DPR 为 1、1.25、1.5、2。Qt5 使用实际 DPR 的软件场景图抓取；PNG 比较包括全部 RGBA 通道，要求差值为 0。

## 运行

先以匹配的 Qt SDK 构建主库、moc 和 Gallery，再配置本目录 CMake 工程，向 `EUI_WIDGETS_LIBRARY` 传入匹配的库路径。MSVC 工程复用 `validation/spinbox/compile.py` 规范化中文 showIncludes，构建后用 `ninja -t deps` 确认真实头文件依赖。

```powershell
python validation/rate/run.py `
  --bin build/rate-final-formal/bin/qt6 `
  --imports D:/code/EUI/build/doc-refresh/qt6/bin `
  --qt-bin D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64/bin `
  --output build/rate-recheck-qt6
```

`run.py` 保存每个进程的原始退出码、日志和报告，缺失报告、超时或非零退出码均判失败。真实输入通过 `run-input.py` 分开运行 reference / widgets 两端，并保留各自退出码，避免焦点与悬停互相干扰。所有程序在后台运行。

## 正式结果

2026-11-10 的 main4 最终正式库，两套各 33 套件、2336 项全部通过：

| 入口 | 每档或每套数量 | 内容 |
| --- | ---: | --- |
| `rate_behavior` | 每档 92，共 368 | 65 组状态、返回值与通知顺序，27 项元属性；包括非有限值、极小评分、负最大值、INT_MIN、颜色/图标阈值与小数间距 |
| `rate_images` | 每档 270，共 1080 | 45 变体 × 3 尺寸 × 2 主题；半星、禁用/只读、颜色与图标、Unicode/RTL、多行/评分文本、字体、负间距和窄小/零尺寸溢出 |
| `rate_input` | 每档 198，共 792 | 实际 QWindow 鼠标/键盘，首次悬停与区内移动、按压者保持、取消提交、半星及零宽/零高/负间距区域 |
| `rate_accessibility` | 每套 64 | 中英文、启用、只读、辅助功能激活/停用，以及实际动作和状态 |
| `rate_enum_properties` | 每套 4 | ESize/EStyle 正常读写、非法字符串拒绝与恢复 |
| `rate_overflow` | 每套 10 | 同父级双 Rate 的层叠/raise、隐藏、禁用、只读和父级 mouseTracking 开关 |
| `rate_safety` | 每套 18 | 普通回调删除、重入、同地址复用、辅助功能动作和溢出鼠标路径删除 owner/父项 |

正式入口位于 `build/rate-final-formal/qtN/summary.json`，全部 66 个套件原始退出码为 0。独立审计 `build/rate-final-independent-audit.json` 重新读取报告、逐字节比较 2160 对 PNG 的全部 RGBA，并核对冻结的 46 个源文件、库和可执行文件清单条目，最大差值为 0。实际使用的库、测试源码和可执行文件保存在 `build/rate-final-formal/provenance` 与 `bin/qtN`；当前 Button 公共头的后续变化不属于该冻结 ABI。

Qt5 原版首次进入 MouseArea 只通知 entered，Qt6 还通知 positionChanged；分别按真实轨迹保留。Qt6 辅助功能为 Slider / ValueInterface，Qt5 原版泛型 Control 实际为 Client，不把两个版本的差异合并成同一结果。原版没有内置动画，未另增动画状态。

## 修复与红色证据

恢复公开 max/size、阈值、颜色与图标配置、评分文字和 validateEvent；保留 Widgets maximum 别名及 int 间距重载。修复值归一化通知、回调销毁后的继续写入、半星逻辑坐标取整、文本默认方向和 glyph 字体节点排序，以及 clip:false 内容的绘制与输入。极小尺寸和重叠负间距不再丢失左侧星形或外部点击，转发不修改父项原有 mouseTracking。

- 旧 API 基线每套 76 项中 25 项失败，见 `build/rate-behavior-api-before-qtN/report.json`；旧源码和可执行文件保存在 `build/rate-before`。
- 旧图像基线每档 258 项、两套四档共 2064 项，见 `build/rate-images-before-qtN-matrix.json`；旧真实输入每档 96 项，Qt5 有 8 项、Qt6 有 7 项失败。
- `build/rate-safety-controlled-before-matrix.json` 使用专用静态存储，明确 `reusedAddress=true`，证明旧 setter 回写已销毁对象；普通堆地址未复用的失败仅作夹具诊断。
- 扩展零/窄尺寸的有效红基线每套 176 项中有 11 项真实点击失败，见 `build/rate-input-overflow-red-dpr1-qtN/report.json`。后续补首次悬停等用例扩展到最终 198 项。
- main3 正式库曾完成每套 1832 项和 1056 对严格零差 PNG，见 `build/rate-main3-final-audit.json`；它不包含 main4 的后续输入/负间距修复，不能替代最终结果。

早期参考窗口没有真实焦点、release-only 未对称投递 mouseMove，以及缺少 DPI/预乘透明环境的报告均保留为夹具诊断，不作为生产缺陷证据。主库/Gallery 两套最终构建通过。触摸/笔、更多系统焦点与外部图形效果组合及其他渲染后端尚未验收；本矩阵不推导为全库 152 个组件已经完成。
