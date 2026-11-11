# Calendar 对照记录

基准为原 EUI 的 `ECalendar.qml` 与继承的 `EDatePickerPanel.qml`。正式组件保留原生 `QCalendarWidget` 模型、命中测试与键盘入口，单元格日期和绘制按 Calendar 的月份及范围规则计算，不依赖原版 QML。

## 当前结果

Windows、软件渲染、明暗主题下，最终静态主库结果如下：

- Qt 6.8.3：100/125/150/200% 每档 76/76，共 304/304 项画面、尺寸、状态、通知与返回值检查通过。
- Qt 5.15.2：100% 的 76/76 项通过。其余三档状态全部一致，离屏画面仍有圆角纹理采样差异，保留失败。
- 两套 Qt 各 14/14 项工厂、格式化、禁用日期、通知销毁、重入、内部控件拒绝与孤立对象清理检查通过。
- 两套 Qt 各 16/16 项基类兼容检查通过，涵盖 13 种选择类型及 Home/End，包括偏移为零的 Home。
- 主库和示例构建通过，Gallery API 文本同步了 `selectDate` 的 virtual/override 声明。

证据为 `build/calendar-accepted-dprS-qtN/report.json`、`build/calendar-accepted-safety-*-qtN/report.json` 和 `build/calendar-base-accepted-qtN/report.json`；`S` 为 `1`、`1.25`、`1.5`、`2`，`N` 为 `5` 或 `6`。

## 修复与覆盖

恢复单月与双月、标题和按钮、年份/月份选择、星期行、日期网格、分数坐标、默认及自定义字体、禁用/选择颜色、窄与奇数尺寸、自定义标题和日期内容。范围锁定显示月份，即使标题切换月份也保留范围内的网格；跨年范围、实际点击、键盘选择、控制按钮、继承的 type/fixedView 和未知 controllerType 均有场景。

自定义日期控件缓存于绘制过程之外，获得 `date`、`day`、`isSelected`、`type` 上下文。格式化和工厂更新使用对象与版本守卫；拒绝将祖先、视口及内部控件作为插槽，清理过期工厂返回的孤立对象。禁用日期结果在刷新时求值，绘制不再反复调用业务回调。

原版和 PySide6 同步修复日期范围最后一天受时间分量影响而被拒绝的问题，并显式声明 MonthGrid 点击参数。两套原版 Qt 及 PySide6 的 Calendar 回归各 7/7 通过，包含真实点击；原版证据为 `D:/code/EUI/build/doc-refresh/calendar-final-qtN.log`，PySide6 为 `D:/code/EUI-PySide6/test-results/calendar-final.log`。

共享绘制修复了 Qt 6 物理像素边框取整、逻辑坐标下的文字裁剪与分数内边缘填充顺序。逻辑依据见 Qt 的 [Rectangle 更新](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/items/qquickrectangle.cpp) 和 [软件矩形绘制](https://github.com/qt/qtdeclarative/blob/v6.8.3/src/quick/scenegraph/adaptations/software/qsgsoftwareinternalrectanglenode.cpp)。祖先样式刷新后，显式/语义文字颜色保持，未显式指定颜色的文字继续遵循原生 palette；两套 Qt 的 24 项检查通过。

共享回归包括两套 Qt 各 2408/2408 外观、CodeView 110/110 与 5/5 生命周期、ListItem 72/72、Watermark 90/90、复杂富文本 8/8。MeterGroup 的 100/200% 各 56/56 通过；新增 125/150% 场景仍有文字/采样差异，未计为通过。

## 尚未验收

Qt 5 离屏 `grabToImage` 在非 100% 缩放下的圆角纹理与原生窗口捕获不同。补充的隔离桌面检查使用真实 Windows 平台和 `grabWindow`，125% 默认场景圆角一致，仍有每主题 68 个 ClearType 字形边缘像素不同；报告为 `build/calendar-native125-qt5/report.json`，日志确认用户前台焦点未改变。不以更改容差或修改生产圆角来隐藏该差异。

更多原生键鼠组合、月份极值、动态自定义内容、父级变换和其他渲染后端尚未完整验收，组件仍为 `in-progress`。

## 复验

```powershell
cmd /c build\avatar-main-qt5.cmd
cmd /c build\avatar-main-qt6.cmd
cmd /c build\calendar-final-build-qt5.cmd
cmd /c build\calendar-final-build-qt6.cmd
& build/calendar-final-dpr.ps1 -Kit 5
& build/calendar-final-dpr.ps1 -Kit 6
python build/agent-native.py build/calendar-native125-qt5.cmd build/calendar-native125-qt5.log
```

测试目标来自 `validation/data`，链接正式静态主库。Qt 5 开启高 DPI，并按对应物理尺寸抓图；显示后的窗口尺寸变化会先恢复。Qt 5 三档离屏差异和原生 68 像素差异均保留非零退出码。
