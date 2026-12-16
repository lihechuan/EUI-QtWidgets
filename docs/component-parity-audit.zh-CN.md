# Qt Widgets 与原 EUI 全量核对

2026-10-28 对照原版 [EUI](https://github.com/lihechuan/EUI) 核对了 EUI-QtWidgets 的组件和示例。

**结论：本轮核对中记录的功能与示例缺项已补入，152 页均有分组示例。双 Qt 构建、864 段示例编译、整体交互检查及记录的静态矩阵通过；全部平台、属性组合和动画帧的完整等价仍未验收。**

| 范围 | 本轮结果 |
| --- | --- |
| 公开条目 | 152 个，逐项记录原始源码、当前头文件和示例数 |
| 示例 | 原版 804 组；Widgets 864 组 |
| 分组示例 | 152 个组件页已有对应分组；0 个组件页仍只有一个基础示例 |
| 专用静态对照 | 最新完整矩阵覆盖 43 类，两套 Qt 各 2,408 / 2,408；新增业务属性、弹层与动画仍以专项交互和截图检查为准 |
| 页面生成 | 最新两套 Qt 各完成明暗主题 152 页，共 608 张，四次进程正常退出；弹层、动态状态和全部分组另有专项截图 |
| 交互回归 | 两套 Qt 的现有临时后台检查均输出 `inspection passed`；覆盖图标搜索/复制、布局、配置继承、开关拦截、浮动按钮组、主题过渡、页面切换等 |
| 完整等价验收 | 0 个；所有条目保留 `completeEquivalenceVerified: false` |

示例数按当前原版路由、`ExampleCase` / `ExampleCard` 及 Prime / AntDesign / Desktop 动态定义统计。旧迁移文档中的 452 份已不是当前原版数量。数量相同只表示数量覆盖，不能代替示例内容和交互逐项验收。

## 本轮增补

- 当前共 864 组示例，152 页已有分组；文件/目录选择和 Mention 新增 16 组，上传新增 7 组，颜色选择新增 10 组，日期时间新增 29 组，树/级联新增 10 组，列表/穿梭新增 12 组。数量是实际可运行示例，不是完整等价结论。
- 选择组、数值/范围输入及日期时间、树与级联、列表与穿梭、颜色、文件选择、Mention 和上传已补入下表列出的能力；两套 Qt 的临时后台检查通过。上传使用本地 HTTP 服务验证 multipart、PUT、额外字段、Header 和 Cookie，未向外部服务发送文件。
- 864 段分组示例已由现有临时检查工具导出，并分别在 Qt 5 / Qt 6 编译通过。示例数量与结构不代替布局、动画和实际平台人工验收。
- 已补表格、树、列表/虚拟列表、分页、组织图、日程和列表项的分组示例与模型/交互；后台 Windows 截图已检查表格、组织图、日程及列表项。
- 已补原生图表、二维码、代码展示、任务看板、图像/查看器、比较/轮播、完整 ECharts 桥接及引导遮罩；ECharts 原版动态选择器的 36 种图表分别提供可运行示例。
- 已补 EForm/EFormItem 异步规则和嵌套模型、ESelect 多选/远程、EInput/Autocomplete 的输入和弹层能力，以及标签浮动/内嵌状态。
- 已补配置继承和 EApp 持久服务、反馈与特效的双 Qt 专项/原生渲染及全部分组示例；Gallery 更新器已补检查、下载、哈希、暂存与失败回滚，两套 Qt 的临时目录安装/拒绝/回滚 fixture 通过。

## 一致性复核修复（2026-10-28）

- [复核与修复报告](parity-review.zh-CN.md)记录的 11 类问题已修正，保留修复前失败证据；两套 Qt 各 11/11 个原始探针匹配，并通过表格键盘、图表色序及共享清空回调等额外边界检查。6 个探针实际运行 QML/Widgets 成对对象，5 个对照原版源码契约；不代表 152 项完整等价。
- 两套 Qt 的最终静态矩阵各 2408/2408；最终专项与后台原生截图检查通过。整体检查之后仅追加列表自定义行绘制修正，最终代码的专项、原生截图与静态矩阵均重新通过。

## 前轮修复记录

- `EBacktop` 从 `EFloatButton` 改回与原版对应的 `EButton`，显式设置圆形与主色，移除浮动按钮阴影和最小尺寸逻辑的影响。修改前两套 Qt 各有 8 个像素用例失败；修改后各 8 / 8 通过，完整矩阵各 2,408 / 2,408 通过。
- 批量截图时处理旧页面的 `DeferredDelete`，在 QApplication 退出前释放旧 WebEngine 页面。修改前 152 张图均生成但进程以访问异常退出，日志提示 WebEnginePage 未释放；修改后两套 Qt 的明暗主题批量渲染均正常退出。

## 后续验收范围

1. 示例覆盖：152 页均有分组示例，0 页仅基础预览；数量不能代替全部组合的人工验收。
2. 控件结构替代：EOrgChart 和 EScheduler 已补原生组织图与月周日视图；EAcrylic 的捕获/模糊和其余特效已补原版分组示例与主要参数。
3. 表单与数据：日期、树/级联和上传的主要模型已补；数值输入的空值/精度和双值模型已补；表格高级数据处理和虚拟模型已补并检查，所有组合仍需继续验收。
4. 反馈与导航：已补弹层、箭头、遮罩、触发、服务配置和生命周期保护；屏幕边缘、多屏/多 DPR、全动画帧及全部组合仍待验收。
5. 动画和媒体：原生图像、轮播、图表和本地 PCM 播放已补专项检查；全帧动效、其他音视频/编解码器、多平台行为未完成验收。

## 判读边界

- 专用静态对照比较相同属性的像素和自然尺寸；只覆盖表中列出的样本，不代表其余属性、动画和交互。
- 前轮默认状态探针（保留为历史定位资料，未作为本轮通过结论）每套 Qt 有 304 条记录，其中 187 条标出像素或默认尺寸差异，97 条默认匹配，18 条需要弹层宿主，2 条为不可实例化的 EAnimation。空文本、模型缺省、非可视类型和原生弹层可能需要专用 fixture，不能直接把默认匹配当作完整通过，也不能把全部探针差异直接计为产品缺陷。
- API 列表是源码直接声明的线索，包含派生/内部计算项，且不含完整 Qt 继承接口；没有按属性同名与否自动判定功能缺失。下表按当前 C++ 实现记录能力与待验范围。
- 本轮环境为 Windows x64、软件渲染、DPR 1；Qt5 字体 Microsoft YaHei UI，Qt6 offscreen 回退 Segoe UI。跨平台、屏幕缩放、实际媒体、完整动画帧尚未验收。

## 全部 152 项

“部分验证”表示已有针对性验证但完整等价待验；本轮全部页面已有分组示例。

| 组件 | 原版 / Widgets 示例 | Qt5 / Qt6 静态样本 | 状态与差异 |
| --- | ---: | --- | --- |
| [EIcon](../source/controls/basic/EBasic.h#L289) | 5 / 5 | 40/40；40/40 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EText](../source/controls/basic/EBasic.h#L238) | 5 / 5 | 160/160；160/160 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ELink](../source/controls/basic/EBasic.h#L319) | 5 / 5 | 88/88；88/88 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ERow](../source/controls/layout/ELayout.h#L345) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ESpace](../source/controls/layout/ELayout.h#L44) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EButton](../source/controls/basic/EBasic.h#L42) | 10 / 10 | 160/160；160/160 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EFlex](../source/controls/layout/ELayout.h#L80) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EAppBar](../source/controls/layout/ELayout.h#L439) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ESplitter](../source/controls/layout/ELayout.h#L235) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EScrollbar](../source/controls/layout/ELayout.h#L281) | 5 / 5 | 无专用状态对照 | 部分验证；已补滚动位置、遮罩与 always；复核后增加 scrolled/endReached、distance 阈值和边界跃迁去重，双 Qt 专项与静态矩阵通过。 |
| [EContainer](../source/controls/layout/ELayout.h#L24) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ETypography](../source/controls/basic/EBasic.h#L436) | 5 / 5 | 56/56；56/56 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EFloatButton](../source/controls/basic/EBasic.h#L485) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ESplitterPanel](../source/controls/layout/ELayout.h#L192) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EToolBar](../source/controls/layout/ELayout.h#L401) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EStaggeredLayout](../source/controls/layout/ELayout.h#L374) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EFieldset](../source/controls/layout/ELayout.h#L315) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EFocusTrap](../source/controls/layout/ELayout.h#L506) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EApp](../source/controls/effects/EEffects.h#L398) | 6 / 6 | 无专用状态对照 | 部分验证；已补可复用 message/notification/modal/dialog/useApp、messageConfig/dialogConfig、禁用和宿主迁移；6 组原版示例及共享服务附加示例，双 Qt 状态/队列/销毁与后台原生渲染通过。 |
| [EConfigProvider](../source/controls/effects/EEffects.h#L347) | 5 / 8 | 无专用状态对照 | 部分验证；已补尺寸/禁用、原版中英文目录/覆盖、button/card/link/table/dialog/message 默认值、emptyValues/valueOnClear/zIndex；8 组示例，双 Qt 嵌套/动态/显式覆盖/重挂载、表格浮层及销毁检查通过。全部配置组合仍待验收。 |
| [EForm](../source/controls/form/EFormControls.h#L2935) | 6 / 6 | 无专用状态对照 | 部分验证；已补规则/异步校验、触发器、异常与重复/过期回调保护、嵌套模型、字段级校验/重置/初始值、成功/警告状态、布局/尺寸及自定义标签/消息；6 组示例已补齐。全部生命周期/布局组合及完整等价仍待验收。 |
| [EInput](../source/controls/form/EFormControls.h#L44) | 8 / 8 | 40/40；40/40 | 部分验证；已补解析/格式化与失败保留、字数统计、密码强度/规则、前后缀及前后附加插槽、校验状态和清空事件；8 组示例已补齐。已联动 EForm 的 change/blur 校验；全部控件组合仍待验收。 |
| [ERadio](../source/controls/form/EFormControls.h#L316) | 5 / 7 | 40/40；40/40 | 部分验证；已补 value/label/text 回退、modelValue 绑定、checked 双向同步、类型区分、自定义颜色/指示器和表单联动；7 组示例已补齐，双 Qt 检查通过。 |
| [ESlider](../source/controls/form/EFormControls.h#L649) | 5 / 8 | 48/48；48/48 | 部分验证；已补小数/反向范围、数值/刻度吸附步长、marks、停靠点、格式化提示、关联输入框、精度/按钮、尺寸/颜色和横竖/RTL 键盘交互；保留整数 API。8 组示例及双 Qt 检查通过。 |
| [ESwitch](../source/controls/form/EFormControls.h#L538) | 5 / 5 | 32/32；32/32 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ERate](../source/controls/form/EFormControls.h#L1771) | 5 / 5 | 64/64；64/64 | 部分验证；已补业务值、只读/半星/清空、禁用图标与颜色、阈值映射及排除端点、文本/分数和自定义图标；5 组示例和双 Qt 后台交互通过。 |
| [ECheckBox](../source/controls/form/EFormControls.h#L230) | 6 / 8 | 40/40；40/40 | 部分验证；已补业务真/假值严格匹配、自定义颜色/指示器尺寸/圆角及表单属性；8 组示例覆盖三态、尺寸、语义样式、禁用和绑定。双 Qt 交互检查通过。 |
| [ESelect](../source/controls/form/EFormControls.h#L931) | 6 / 6 | 40/40；40/40 | 部分验证；已补业务值/对象键、多选上限、分组/禁用、筛选/创建、远程 debounce/异常/重复/过期回调保护、折叠标签、委托、头尾插槽、键盘与表单联动；6 组示例已补齐。完整布局/弹层和全部交互等价仍待验收。 |
| [EUpload](../source/controls/form/EFormControls.h#L3027) | 7 / 7 | 无专用状态对照 | 部分验证；已补文件状态队列、目录、类型/大小/数量限制、手动/自动/重试/中止、上传/删除同步异步拦截、数据提供器、自定义请求和回调保护、POST/PUT multipart、字段/JSON/Header/Cookie、拖放、图片/卡片/插槽；7 组示例已补齐。双 Qt 本地 HTTP 与队列检查通过，真实远端服务及全部布局仍待验收。 |
| [EMention](../source/controls/form/EFormControls.h#L2345) | 6 / 6 | 无专用状态对照 | 部分验证；已补多前缀/token、业务值/角色、筛选/加载、searched 驱动外部异步数据、整段删除/分隔符、单行/多行、键盘、原生委托与头尾/加载插槽；6 组示例已补齐，双 Qt 后台检查通过。真实 IME 和全部弹层边界仍待验收。 |
| [ECaptcha](../source/controls/form/EFormControls.h#L2096) | 5 / 5 | 无专用状态对照 | 部分验证；已按原版补 3..8 位长度、主题/自定义前景与背景、逐字符旋转和干扰线、刷新/校验；保留原 validate API。5 组示例及双 Qt 检查通过。 |
| [ETransfer](../source/controls/form/EFormControls.h#L2133) | 7 / 7 | 无专用状态对照 | 部分验证；已补类型化业务键、角色、禁用/筛选/全选、目标顺序、拖放/排序、移动事件、页脚和委托；7 组示例已补齐。双 Qt 后台检查通过，原生勾选框已使用统一主题绘制，全部布局组合仍待验收。 |
| [ECascader](../source/controls/form/EFormControls.h#L2286) | 5 / 5 | 无专用状态对照 | 部分验证；已补原生级联列、完整路径/叶值、筛选、多选/半选/严格选择、悬停展开、异步逐路径懒加载与回调保护；5 组示例已补齐。双 Qt 后台检查通过，完整视觉组合仍待验收。 |
| [EInputTag](../source/controls/form/EFormControls.h#L1961) | 5 / 5 | 64/64；64/64 | 部分验证；已补业务值、最大数量、校验状态、委托异常与重入保护；添加/删除/排序/分隔符/折叠及插槽包含 5 组示例，双 Qt 后台交互通过。 |
| [EKnob](../source/controls/form/EFormControls.h#L876) | 5 / 5 | 40/40；40/40 | 部分验证；已补小数业务范围/值/步长、键盘/滚轮、只读、颜色/尺寸/后缀，保留 QDial 整数接口；5 组示例及双 Qt 检查通过。 |
| [EDatePicker](../source/controls/form/EFormControls.h#L1418) | 6 / 6 | 无专用状态对照 | 部分验证；已补单日/周/月/年/季度、多选/范围、快捷项、禁用回调、双面板、草稿确认、空值和 Moment/Qt 格式解析；6 组示例已补齐，双 Qt 后台交互检查通过。完整视觉/平台组合仍待验收。 |
| [EInputOtp](../source/controls/form/EFormControls.h#L2050) | 5 / 5 | 56/56；56/56 | 部分验证；已补业务值、可配置位数/掩码/数字限制、输入替换/删除/完成及销毁回调保护；5 组示例和双 Qt 后台交互通过。 |
| [ETimePicker](../source/controls/form/EFormControls.h#L1318) | 6 / 6 | 无专用状态对照 | 部分验证；已补范围、禁用时分秒回调、草稿确认、格式、默认时间、清空和边界检查；6 组示例已补齐，双 Qt 后台检查通过。全部失焦/布局组合仍待验收。 |
| [ELabel](../source/controls/form/EFormControls.h#L2538) | 5 / 5 | 无专用状态对照 | 部分验证；已补 activate/activated、点击和快捷键聚焦、禁用保护；5 组示例已补齐。全部平台快捷键仍待验收。 |
| [ETimeSelect](../source/controls/form/EFormControls.h#L1554) | 5 / 5 | 无专用状态对照 | 部分验证；已补业务值、起止/步长/包含末项、上下界、格式和手工输入；5 组示例已补齐，双 Qt 后台检查通过。全部格式组合仍待验收。 |
| [ETreeSelect](../source/controls/form/EFormControls.h#L2212) | 5 / 5 | 无专用状态对照 | 部分验证；已补业务键/角色、多选与半选传播、严格选择、缓存、筛选祖先、展开及异步懒加载，包含异常/重复/过期/销毁回调保护；5 组示例已补齐。双 Qt 后台检查通过，完整视觉组合仍待验收。 |
| [EAutocomplete](../source/controls/form/EFormControls.h#L1085) | 6 / 6 | 无专用状态对照 | 部分验证；已补异步取数/debounce/过期回调保护、业务对象/角色、加载/失败、键盘循环与未匹配提交、弹层位置/尺寸/箭头、头尾/加载插槽及 Qt 委托；6 组示例已补齐。全部弹层边界及逐像素等价仍待专项验收。 |
| [EColorPicker](../source/controls/form/EFormControls.h#L1712) | 5 / 5 | 无专用状态对照 | 部分验证；已补内置弹层/预设、HSV/alpha、格式转换、清空、实时/确认提交和取消恢复原值；5 组示例已补齐，双 Qt 格式/状态/交互与页面生命周期检查通过。完整视觉组合仍待验收。 |
| [ERangeSlider](../source/controls/form/EFormControls.h#L1922) | 5 / 7 | 无专用状态对照 | 部分验证；已复用滑块的范围、刻度/停靠点、格式化提示、尺寸/颜色与横竖/RTL 逻辑，补小数双值、边界不交叉、焦点/键盘和表单联动；保留整数 API。7 组示例及双 Qt 检查通过。 |
| [EListbox](../source/controls/form/EFormControls.h#L1162) | 5 / 5 | 无专用状态对照 | 部分验证；已补业务模型/角色、多选/筛选、键盘、激活、排序/拖放和原生 Qt 委托，保留字符串 API；5 组示例已补齐。双 Qt 后台检查通过，完整布局组合仍待验收。 |
| [EDatePickerPanel](../source/controls/form/EFormControls.h#L1239) | 6 / 6 | 无专用状态对照 | 部分验证；已补年/月/周/季度模式、范围与多选、悬停预览、禁用日期、单元格绘制及键盘；6 组示例已补齐，双 Qt 后台检查通过。完整状态矩阵仍待验收。 |
| [EShortcutPicker](../source/controls/form/EFormControls.h#L1582) | 5 / 5 | 无专用状态对照 | 部分验证；已改为原生输入框，补 sequence/capturing、点击/键盘开始、修饰键过滤、快捷键捕获、取消/失焦/禁用/清空和绑定；保留 QKeySequence 接口。5 组示例及双 Qt 检查通过。 |
| [EDateTimePicker](../source/controls/form/EFormControls.h#L1547) | 6 / 6 | 无专用状态对照 | 部分验证；已补日期时间范围、双日期面板、独立日期编辑/时间控制、格式、快捷项和禁用回调；6 组示例已补齐，双 Qt 后台检查通过。完整组合仍待验收。 |
| [EIftaLabel](../source/controls/form/EFormControls.h#L2643) | 5 / 5 | 无专用状态对照 | 部分验证；已补固定内嵌标签与 EInput 顶部留白，5 组示例已补齐；其他目标类型的全部布局组合仍待验收。 |
| [EFilePicker](../source/controls/form/EFormControls.h#L2438) | 5 / 5 | 无专用状态对照 | 部分验证；已补打开/保存/目录、多选、URL 模型、路径校验、名称筛选、初始目录、选择拒绝和异步原生对话框状态；5 组示例已补齐。双 Qt 路径边界检查通过，真实平台文件对话框组合仍待人工验收。 |
| [EFloatLabel](../source/controls/form/EFormControls.h#L2571) | 5 / 5 | 无专用状态对照 | 部分验证；已补 filled/raised 状态、位置与字号 120ms 过渡、焦点色和目标绑定；5 组示例已补齐。全部目标控件与逐帧像素仍待验收。 |
| [EInputGroup](../source/controls/form/EFormControls.h#L2531) | 6 / 6 | 无专用状态对照 | 部分验证；按原版 RowLayout 补齐 8 像素默认间距与单行组合；6 组示例覆盖搜索按钮、协议、前缀、并排、后缀和间距调整，双 Qt 检查通过。 |
| [ETextEditor](../source/controls/form/EFormControls.h#L2650) | 5 / 5 | 无专用状态对照 | 部分验证；已补当前格式、字重/斜体/下划线/删除线/颜色/字号/字体/链接、段落对齐和列表、清除格式、撤销/重做及工具栏/只读状态；5 组示例及双 Qt 检查通过。 |
| [EColorPickerPanel](../source/controls/form/EFormControls.h#L1620) | 5 / 5 | 无专用状态对照 | 部分验证；已补 HSV 色板、色相/透明度滑块、预设、十种格式、输入校验、键盘、草稿确认/取消/清空；5 组示例已补齐，双 Qt 后台检查通过。完整视觉组合仍待验收。 |
| [EFolderPicker](../source/controls/form/EFormControls.h#L2524) | 5 / 5 | 无专用状态对照 | 部分验证；继承完整文件选择模型与状态/拒绝事件并默认目录模式；5 组示例已补齐。双 Qt 路径检查通过，真实平台目录对话框仍待人工验收。 |
| [ETag](../source/controls/data/EData.h#L41) | 7 / 7 | 80/80；80/80 | 部分验证；已补图标、异步头像、hit 加粗边框并保留语义效果/圆角/关闭和选择；7 组示例及双 Qt 检查通过。 |
| [ECard](../source/controls/data/EData.h#L166) | 5 / 5 | 32/32；32/32 | 部分验证；已补任意头尾 QWidget 插槽、替换/恢复文本、分割线与阴影；5 组示例及双 Qt 检查通过。 |
| [EBadge](../source/controls/data/EData.h#L106) | 5 / 5 | 64/64；64/64 | 部分验证；已补自定义标记内容与 value/displayValue 上下文，保留数值/点/上限/偏移及内容定位；5 组示例及双 Qt 检查通过。 |
| [ETable](../source/controls/data/EData.h#L331) | 13 / 13 | 无专用状态对照 | 部分验证；已补完整分组与模型交互；复核后修正只读菜单权限、右键目标行、keyboardNavigation 默认 false 及选区清空/clear 历史。双 Qt 只读/编辑/清空/undo/redo/导航检查通过；全部组合仍待验收。 |
| [ETree](../source/controls/data/EData.h#L692) | 6 / 6 | 无专用状态对照 | 部分验证；已补类型化键/角色、级联半选/严格勾选、展开/手风琴、过滤祖先、懒加载与回调保护、拖放规则、节点增删改和事件；6 组示例及双 Qt 检查通过。完整平台交互仍待验收。 |
| [EEmpty](../source/controls/data/EData.h#L1033) | 5 / 5 | 48/48；48/48 | 部分验证；图片、描述与自定义内容及动作均已覆盖；5 组示例、双 Qt 检查与后台 Windows 截图通过。 |
| [EAvatar](../source/controls/data/EData.h#L198) | 5 / 5 | 40/40；40/40 | 部分验证；已补 HTTP(S) 异步图像、data URL、本地/qrc、srcset 密度选择、三种填充模式、加载状态/错误、alt 与自定义回退；5 组示例及双 Qt 本地 HTTP 检查通过，覆盖旧请求与信号回调中切换/销毁。 |
| [EList](../source/controls/data/EData.h#L843) | 5 / 5 | 无专用状态对照 | 部分验证；已补业务数据/角色/键、分页、响应式网格、分割/边框、头尾/加载空态、分组/工厂/委托及激活事件；5 组示例及双 Qt 检查通过。 |
| [ESkeleton](../source/controls/data/EData.h#L1326) | 5 / 5 | 40/40；40/40 | 部分验证；已补齐 5 组示例，覆盖多组/行数、延迟切换、实际内容、动画和模板；双 Qt 检查与后台 Windows 截图通过。 |
| [EChart](../source/controls/data/EData.h#L2472) | 5 / 5 | 无专用状态对照 | 部分验证；已按原生 renderer 补齐线/面积/柱状图、极大值归一化、无效点过滤、峰值保留降采样、标签与主题颜色及业务点点击索引；5 组示例及双 Qt 检查通过。 |
| [EImage](../source/controls/data/EData.h#L2023) | 7 / 7 | 无专用状态对照 | 部分验证；已补图像状态、异步加载与插槽；复核后 Error 状态不再使用加载占位。双 Qt 专项检查及后台原生明暗截图通过；全部远端与格式组合仍待验收。 |
| [ETour](../source/controls/data/EData.h#L2906) | 5 / 5 | 无专用状态对照 | 部分验证；已补窗口内遮罩镂空、目标高亮/跟随、12 种 placement、间距/圆角、目标点击、Escape 策略、按钮配置、自定义内容和嵌套滚动定位；5 组示例及双 Qt 专项检查和后台 Windows 截图通过。 |
| [EPagination](../source/controls/data/EData.h#L1444) | 5 / 5 | 无专用状态对照 | 部分验证；已补数字页码/省略、总数、页容量选择、跳转、layout/自定义插槽、单页隐藏、背景与尺寸及事件；5 组示例及双 Qt 边界检查通过。 |
| [EResult](../source/controls/data/EData.h#L1064) | 5 / 5 | 64/64；64/64 | 部分验证；语义图标、标题/描述、自定义图标/文本与动作均已覆盖；5 组示例及双 Qt 检查和后台 Windows 截图通过。 |
| [EProgress](../source/controls/data/EData.h#L1161) | 5 / 5 | 48/48；48/48 | 部分验证；已补归一化值/百分比、条纹/流动、不定进度、状态/颜色阈值与回调、格式化/内容插槽、线帽与宽度动画；保留 QProgressBar 整数接口。5 组示例及双 Qt 检查通过。 |
| [EQRCode](../source/controls/data/EData.h#L2532) | 5 / 5 | 无专用状态对照 | 部分验证；已补二进制 UTF-8 编码、颜色/背景、纠错等级、4 至 32 留白、模块查询与非法长度边界；5 组示例及双 Qt 检查通过。 |
| [EAvatarGroup](../source/controls/data/EData.h#L278) | 5 / 5 | 无专用状态对照 | 部分验证；已补重叠/尺寸/形状、最大显示数量、折叠计数、悬浮/点击展开与离开/外部/Escape 关闭；5 组示例及双 Qt 检查通过。容器内零高度已修复并建立回归检查。 |
| [EListy](../source/controls/data/EData.h#L959) | 5 / 5 | 无专用状态对照 | 部分验证；复核后修正自定义行及分组标题按视口/overscan 创建和释放、title 回退与文本叠画；10,000 行初次创建 11 个 QWidget，两套 Qt 的滚动/分页/分组/网格/工厂异常检查通过。完整复用及性能组合仍待验收。 |
| [ECalendar](../source/controls/data/EData.h#L1525) | 5 / 5 | 无专用状态对照 | 部分验证；已补跨月范围与合法周边界、按钮/下拉/隐藏控制器、年月格式化、自定义页眉和日期内容、禁用日期与选择事件；5 组示例已补齐。双 Qt 交互检查及后台 Windows 布局检查通过。 |
| [ECarousel](../source/controls/data/EData.h#L2362) | 5 / 5 | 无专用状态对照 | 部分验证；已补卡片模式、横竖方向、指示器/箭头/触发、自动播放/悬停暂停、循环/滑动、工厂和切换/模糊动效；5 组示例及双 Qt 生命周期/交互检查通过，所有动画帧仍待验收。 |
| [ESkeletonItem](../source/controls/data/EData.h#L1304) | 5 / 5 | 56/56；56/56 | 部分验证；已补齐 5 组示例，覆盖文字字号、圆形/按钮/图片变体与动画；双 Qt 检查和后台 Windows 截图通过。全部动画帧仍待逐项对照。 |
| [ETimeline](../source/controls/data/EData.h#L1783) | 5 / 5 | 112/112；112/112 | 部分验证；已补模型、倒序、交替排布、时间戳、图标和自定义节点/内容的 5 组示例；双 Qt 检查通过，所有动态高度组合仍待验收。 |
| [ECollapse](../source/controls/data/EData.h#L1725) | 5 / 5 | 64/64；64/64 | 部分验证；已补手风琴、多展开、同步/异步切换拦截及自定义内容的 5 组示例；双 Qt 检查通过，完整过渡帧仍待验收。 |
| [EMediaPlayer](../source/controls/data/EMedia.h#L67) | 5 / 5 | 无专用状态对照 | 部分验证；已补音量/静音/自动播放、控制栏显隐、进度/状态/时长/错误和跳转；5 组示例及双 Qt 本地 PCM 播放/暂停/停止/跳转检查通过，其他编解码器与平台仍待验收。 |
| [EStatistic](../source/controls/data/EData.h#L1372) | 5 / 5 | 64/64；64/64 | 部分验证；格式化、分隔符、货币、附加内容及倒计时相关展示已覆盖；5 组示例和双 Qt 后台检查通过。 |
| [ECountdown](../source/controls/data/EData.h#L1432) | 5 / 5 | 40/40；40/40 | 部分验证；已补独立、分钟、按天、结束事件和重启期限的 5 组示例；双 Qt 后台检查通过。 |
| [EChip](../source/controls/data/EData.h#L156) | 5 / 5 | 56/56；56/56 | 部分验证；继承完整 ETag 能力并默认圆角；5 组示例覆盖图标、头像、关闭和选中，双 Qt 检查通过。 |
| [ESegmented](../source/controls/data/EData.h#L1669) | 5 / 5 | 80/80；80/80 | 部分验证；已补类型化业务值、禁用跳过、方向、等宽、尺寸、键盘和工厂的 5 组示例；双 Qt 检查通过，完整过渡帧仍待验收。 |
| [EStatusView](../source/controls/data/EData.h#L1095) | 5 / 5 | 无专用状态对照 | 部分验证；已补 normal/loading/empty/error、activeView、完整空态/错误视图、自定义文案和重试；5 组示例及双 Qt 后台检查通过。 |
| [ECompare](../source/controls/data/EData.h#L2301) | 5 / 5 | 无专用状态对照 | 部分验证；已补横竖分割、拖动/悬停/键盘、图像裁剪与前后内容/手柄插槽；5 组示例及双 Qt 检查和后台 Windows 截图通过。 |
| [EImageViewer](../source/controls/data/EData.h#L2176) | 7 / 7 | 无专用状态对照 | 部分验证；已补列表切换、缩放/旋转/翻转/拖动、缩略图、工具栏/自定义内容、下载和关闭策略；7 组示例及双 Qt 检查和后台 Windows 截图通过。 |
| [EDescriptions](../source/controls/data/EData.h#L1597) | 5 / 5 | 无专用状态对照 | 部分验证；已补业务模型、列数、跨行跨列/占位、横竖标签、固定与权重宽度、标签宽度/对齐、边框/尺寸、标题/extra 和标签/值工厂；5 组示例及双 Qt 检查通过，后台截图与容器缩窄检查通过。 |
| [EInplace](../source/controls/data/EData.h#L2705) | 5 / 5 | 无专用状态对照 | 部分验证；已补 open/close/active/closable、按需创建与卸载编辑器、自定义展示内容、Escape 和 opened/closed，保留默认文本编辑与 accepted；5 组示例及双 Qt 检查通过。 |
| [ETerminal](../source/controls/data/EData.h#L1873) | 5 / 5 | 无专用状态对照 | 部分验证；已补 prompt/welcome、受限历史/方向导航、结构化条目、内置/同步/异步命令、错误及重复/清空/销毁后回调保护；5 组示例及双 Qt 检查通过，未执行系统命令。 |
| [ECodeView](../source/controls/data/EData.h#L1940) | 5 / 5 | 无专用状态对照 | 部分验证；已补 language/highlight/showCopy/showLineNumbers、语法颜色、行高、选区/复制和滚动重置；5 组示例及双 Qt 检查通过。 |
| [EECharts](../source/controls/data/EMedia.h#L15) | 2 / 37 | 无专用状态对照 | 部分验证；已补本地 WebChannel 桥接、canvas/SVG、主题/语言、setOption 配置、clear/resize/appendData/dispatchAction 和点击/缩放/图例/完成事件；交互页及原版 36 种动态图表共 37 组示例，双 Qt 功能检查和 Windows 36 类型加载/截图通过。 |
| [EOrgChart](../source/controls/data/EData.h#L2580) | 5 / 5 | 无专用状态对照 | 部分验证；已补原生节点二维排布、连接线、分支折叠、单选/多选/分支勾选、自定义节点、重复键/深度校验及键盘与滚动；5 组示例及双 Qt 检查通过。 |
| [EDeferred](../source/controls/data/EData.h#L2758) | 5 / 5 | 无专用状态对照 | 部分验证；已补祖先与指定视口可见区域、margin、once、延迟创建/status/placeholder、reset/activated 和进入/离开/加载事件；5 组示例及双 Qt 检查通过。QWidget 创建保持在 GUI 线程。 |
| [EScheduler](../source/controls/data/EData.h#L3126) | 5 / 5 | 无专用状态对照 | 部分验证；已补月/周/日网格、周首日/日期导航、严格跨日边界、事件排序、点击/拖动保持时长、只读/禁用和自定义事件；5 组示例及双 Qt 检查通过。 |
| [EInfiniteScroll](../source/controls/data/EData.h#L2838) | 5 / 5 | 无专用状态对照 | 部分验证；已补 nearEnd/distance、delay 节流、immediate/手动交互、finishLoad、模型/工厂/加载页脚及追加保持滚动位置；5 组示例及双 Qt 检查通过。 |
| [EOrderList](../source/controls/data/EData.h#L1829) | 5 / 5 | 无专用状态对照 | 部分验证；已复用 EListbox 的业务模型、类型化选择、角色/筛选/原生委托和拖放，增加上下/置顶/置底、多选及禁用边界；5 组示例及双 Qt 检查通过。 |
| [ETaskBoard](../source/controls/data/EData.h#L3055) | 5 / 5 | 无专用状态对照 | 部分验证；已补类型化键/角色、过滤、只读、列宽、容量/移动拦截、任务点击和自定义卡片，覆盖工厂/拖放中的模型变更与销毁；5 组示例及双 Qt 检查通过。 |
| [EMeterGroup](../source/controls/data/EData.h#L2648) | 8 / 8 | 无专用状态对照 | 部分验证；已补按 maximum 顺序裁切的分段比例、圆形/竖向、标签位置、尺寸与总量；8 组示例及双 Qt 检查通过，覆盖零/负上限和无效数据。 |
| [EMenu](../source/controls/navigation/ENavigation.h#L25) | 5 / 5 | 无专用状态对照 | 部分验证；已补层级模型、内嵌/原生弹出、禁用/分组、横向溢出、键盘与过渡；复核后修正子菜单关闭策略继承及动态更新。双 Qt 专项与后台原生检查通过，系统级外部点击和全部弹层组合仍待验收。 |
| [ETabs](../source/controls/navigation/ENavigation.h#L237) | 5 / 6 | 无专用状态对照 | 部分验证；已补业务名称类型区分、同步/异步切换拦截与过期保护、懒加载、卡片/线条、四侧位置、增删重排、禁用和标签插槽；6 组示例及双 Qt 后台交互和原生截图检查通过。 |
| [ESteps](../source/controls/navigation/ENavigation.h#L325) | 5 / 6 | 112/112；112/112 | 部分验证；已补 6 组示例覆盖可点击、横竖布局、简洁、间距、图标/状态和禁用，并保护点击回调销毁；双 Qt 交互和像素矩阵通过。 |
| [EMenuBar](../source/controls/navigation/ENavigation.h#L202) | 5 / 5 | 无专用状态对照 | 部分验证；已补 model、活动/当前项、禁用项跳过、键盘切换、嵌套原生菜单、快捷键和 command；5 组示例、双 Qt 交互与原生截图检查通过。 |
| [EAffix](../source/controls/navigation/ENavigation.h#L724) | 5 / 5 | 无专用状态对照 | 部分验证；已补顶部/底部固定、占位保持、target/appendTo/teleported、偏移和状态事件；5 组示例及双 Qt 后台交互和原生截图检查通过。 |
| [EDropdown](../source/controls/navigation/ENavigation.h#L136) | 7 / 7 | 无专用状态对照 | 部分验证；已补业务命令、分裂按钮、外部 reference、click/hover/contextmenu、键盘/延时、定位/箭头/主题、宽高限制、持久/非持久和点击后保持；7 组示例及双 Qt 交互通过。全部屏幕/定位组合仍待验收。 |
| [EAnchor](../source/controls/navigation/ENavigation.h#L634) | 5 / 6 | 无专用状态对照 | 部分验证；已补扁平/嵌套模型、当前跟随、marker/下划线、方向、offset/bound、禁用、href/索引定位及缓动；6 组示例及双 Qt 后台交互和原生截图检查通过。 |
| [EBreadcrumb](../source/controls/navigation/ENavigation.h#L387) | 5 / 6 | 56/56；56/56 | 部分验证；已补 6 组示例覆盖分隔符、图标、末项点击、禁用与自定义内容；双 Qt 后台交互、像素矩阵及原生截图检查通过。 |
| [EDock](../source/controls/navigation/ENavigation.h#L545) | 5 / 5 | 无专用状态对照 | 部分验证；已补图标/命令模型、横竖方向、item/icon 大小、悬停放大和 120ms 动画；5 组示例及双 Qt 后台交互和原生截图检查通过。 |
| [EBacktop](../source/controls/navigation/ENavigation.h#L700) | 5 / 7 | 8/8；8/8 | 部分验证；已补 7 组示例覆盖阈值、始终显示、动画、外观、禁用和目标切换；双 Qt 后台检查和像素矩阵通过。 |
| [EWizard](../source/controls/navigation/ENavigation.h#L769) | 5 / 6 | 无专用状态对照 | 部分验证；已补同步/异步 beforeLeave、跳步、懒加载、禁用步骤、忙碌/完成状态、取消/重置与销毁/过期/重复回调保护；6 组示例及双 Qt 后台交互和原生截图检查通过。 |
| [EPageHeader](../source/controls/navigation/ENavigation.h#L422) | 5 / 6 | 无专用状态对照 | 部分验证；已补面包屑、额外操作、正文、图标/标题/内容插槽与 showBack；6 组示例及双 Qt 后台交互和原生截图检查通过。 |
| [ESidebar](../source/controls/navigation/ENavigation.h#L472) | 5 / 5 | 无专用状态对照 | 部分验证；已补共用层级菜单、响应式断点、图标折叠、悬停展开、左右覆盖层、遮罩/Escape/选中关闭和标题/页眉/页脚/额外内容；5 组示例、双 Qt 交互、销毁及原生截图检查通过。 |
| [EMegaMenu](../source/controls/navigation/ENavigation.h#L590) | 5 / 5 | 无专用状态对照 | 部分验证；已补顶层模型、分组列弹层、纵向/横向、列宽、活动项、禁用、键盘、业务命令及异常/销毁保护；5 组示例、双 Qt 交互与原生截图检查通过。 |
| [ECommandPalette](../source/controls/navigation/ENavigation.h#L844) | 5 / 5 | 无专用状态对照 | 部分验证；已补快捷键、visibleRows、完整模型与 QAction、全词查询、禁用跳过、键盘选择、持续显示、命令异常和子 QAction 销毁清理；5 组示例、双 Qt 交互与原生截图检查通过。 |
| [EAlert](../source/controls/feedback/EFeedback.h#L19) | 5 / 5 | 无专用状态对照 | 部分验证；已补标题/描述、图标、深浅效果、颜色、居中/关闭与自定义内容；5 组示例，双 Qt 交互与后台原生渲染检查通过。 |
| [EDrawer](../source/controls/feedback/EFeedback.h#L207) | 5 / 5 | 无专用状态对照 | 部分验证；已补四边/百分比尺寸、最小尺寸、调整手柄、关闭拦截与生命周期；5 组示例，双 Qt 交互及后台原生截图检查通过。 |
| [EDialog](../source/controls/feedback/EFeedback.h#L72) | 6 / 6 | 无专用状态对照 | 部分验证；已补头尾/内容插槽、同步/异步关闭拦截、异常/重复/过期/销毁回调保护、延迟、遮罩/焦点、拖动/全屏和工厂；6 组示例，双 Qt 专项/整体回归与后台原生截图检查通过。 |
| [ELoading](../source/controls/feedback/EFeedback.h#L413) | 5 / 5 | 无专用状态对照 | 部分验证；已补目标/全屏遮罩、锁定、material/自定义内容、远程 SVG、关闭拦截及目标销毁保护；5 组示例，双 Qt 本地 HTTP/状态/交互及后台原生截图检查通过。 |
| [EPopover](../source/controls/feedback/EFeedback.h#L252) | 5 / 5 | 无专用状态对照 | 部分验证；已补箭头/回退定位、触发/按键、延迟/保持/自动关闭、引用及工厂生命周期保护、插槽和主题；5 组示例，双 Qt 后台交互与原生截图检查通过。 |
| [EMessage](../source/controls/feedback/EFeedback.h#L478) | 5 / 5 | 无专用状态对照 | 部分验证；已补消息队列、分组/数量上限、更新/关闭、颜色/图标/自定义内容、悬停暂停及正文点击/一次性回调；5 组示例，双 Qt 回调销毁边界与整体回归通过。 |
| [EToolTip](../source/controls/feedback/EFeedback.h#L384) | 5 / 5 | 无专用状态对照 | 部分验证；共用浮层定位/箭头/回退/触发键与延迟逻辑，已补暗色及交互内容；5 组示例，双 Qt 后台交互与原生截图检查通过。 |
| [EPopconfirm](../source/controls/feedback/EFeedback.h#L340) | 5 / 5 | 无专用状态对照 | 部分验证；已补确认/取消、图标/内容、按钮样式/禁用/文案和取消事件；5 组示例，双 Qt 后台交互与原生截图检查通过。 |
| [ENotification](../source/controls/feedback/EFeedback.h#L562) | 5 / 5 | 无专用状态对照 | 部分验证；已补通知队列、布局/分组、进度/悬停与插槽；复核后 duration 在进入动画完成后启动。双 Qt 进入期不提前淡出、正常关闭及 duration=0 检查通过；全帧计时组合仍待验收。 |
| [EMessageBox](../source/controls/feedback/EFeedback.h#L657) | 5 / 5 | 无专用状态对照 | 部分验证；已补 alert/confirm/prompt、正则/自定义校验、输入类型、按钮 loading、同步/异步带原因拦截、一次性回调与原因区分；5 组示例，双 Qt 专项/整体回归与后台原生渲染通过。 |
| [EDialogService](../source/controls/feedback/EFeedback.h#L763) | 5 / 5 | 无专用状态对照 | 部分验证；已补工厂/参数/设置、活动实例列表、结果回调、批量拒绝/清理与禁用及 opened/closed；5 组示例，双 Qt 专项/整体回归与后台原生渲染通过。 |
| [EDynamicDialog](../source/controls/feedback/EFeedback.h#L728) | 5 / 5 | 无专用状态对照 | 部分验证；已补参数化工厂、dialogRef、resultData/resolve、一次性回调、失败/销毁保护；5 组示例，双 Qt 专项/整体回归与后台原生渲染通过。 |
| [EDivider](../source/controls/effects/EEffects.h#L250) | 5 / 5 | 64/64；64/64 | 部分验证；已补 5 组示例，覆盖文本位置、线条样式、纵向及自定义内容插槽；既有双 Qt 静态对照通过，新增插槽交互与后台原生渲染检查通过。 |
| [EWatermark](../source/controls/effects/EEffects.h#L298) | 5 / 5 | 无专用状态对照 | 部分验证；已补文本/多行/远程图像、旋转/间距/偏移/字体/对齐/基线/透明度及可交互内容；5 组示例，双 Qt 行为与原生文字/图像渲染检查通过。 |
| [EShadow](../source/controls/effects/EEffects.h#L33) | 5 / 5 | 无专用状态对照 | 部分验证；已补目标绑定、圆角、0..32 层高和颜色，复用原版圆角阴影层绘制并保留静态 apply；5 组示例及双 Qt 状态/销毁和原生渲染检查通过。 |
| [EAnimation](../source/controls/effects/EEffects.h#L22) | 5 / 5 | 无专用状态对照 | 部分验证；已补全部效果的原版变换公式、距离/缓动/时长与严格输入校验、退出透明状态/停止恢复和销毁保护；5 组示例，双 Qt 全效果调用与生命周期检查通过。QWidget 原有 graphicsEffect 存在时保留它并拒绝播放。 |
| [EAcrylic](../source/controls/effects/EEffects.h#L59) | 5 / 5 | 无专用状态对照 | 部分验证；已补源捕获/局部映射、三遍盒式模糊、染色/噪声/圆角、实时/手工刷新和源生命周期保护；5 组示例及双 Qt 行为/原生渲染检查通过。原生捕获限定 512 像素并同步处理，持续动态性能仍待专项评估。 |
| [EClip](../source/controls/effects/EEffects.h#L100) | 5 / 5 | 无专用状态对照 | 部分验证；已补 5 组方形/圆角/圆形/图像及交互调节示例；原生 mask 随圆角/尺寸变化，双 Qt 状态与原生渲染检查通过。不同 DPR 下的边缘仍待验收。 |
| [EBorderBeam](../source/controls/effects/EEffects.h#L119) | 5 / 5 | 无专用状态对照 | 部分验证；已补圆角路径光束、数量/长度/渐变/速度/外扩、暂停/减少动态效果及隐藏/禁用状态；5 组示例，双 Qt 参数/时钟/生命周期与原生渲染通过。 |
| [ERipple](../source/controls/effects/EEffects.h#L159) | 5 / 5 | 无专用状态对照 | 部分验证；已补主动触发/目标绑定、颜色/时长/禁用、子控件点击及拖动过滤、重复触发/销毁保护；5 组示例，双 Qt 交互与后台原生渲染检查通过。 |
| [EParallaxView](../source/controls/effects/EEffects.h#L187) | 5 / 5 | 无专用状态对照 | 部分验证；已补背景内容、滚动速度/扩展高度、分层跟随和极端坐标保护；5 组示例，双 Qt 几何状态与后台原生滚动渲染检查通过。 |
| [EAnimateOnScroll](../source/controls/effects/EEffects.h#L210) | 5 / 5 | 无专用状态对照 | 部分验证；已复用视口/祖先检测，补进入/退出、once、距离/时长/效果和回调销毁保护；5 组示例，双 Qt 多次进出视口及后台原生滚动渲染检查通过。 |
| [ESpinBox](../source/controls/form/EFormControls.h#L744) | 6 / 7 | 无专用状态对照 | 部分验证；复核后对齐负数半值舍入、editable 默认 false、反向业务范围，并补 valueOnClear 回调；相关输入调用方显式启用 editable。三个实际 QML 成对场景及双 Qt 扩展边界检查通过。 |
| [EFormItem](../source/controls/form/EFormControls.h#L2827) | 6 / 6 | 无专用状态对照 | 部分验证；已补 6 组表单项示例；与 EForm 共用规则、异步/按触发器校验、嵌套模型、继承配置、帮助/成功态和插槽。双 Qt 检查通过，全部控件组合仍待验收。 |
| [ERectangle](../source/controls/basic/EBasic.h#L369) | 5 / 5 | 24/24；24/24 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ETextArea](../source/controls/form/EFormControls.h#L133) | 6 / 6 | 64/64；64/64 | 部分验证；已补业务文本、校验/语义样式/颜色、自动高度开关和手动拖动尺寸保持；6 组示例及双 Qt 后台检查通过，拖动同时覆盖外框和 viewport 路径并检查恢复自适应。 |
| [EListItem](../source/controls/data/EData.h#L966) | 5 / 5 | 无专用状态对照 | 部分验证；已补标题/描述、头像、extra、split、业务数据/索引与动作插槽/工厂；5 组示例及双 Qt 检查通过。 |
| [ETextButton](../source/controls/basic/EBasic.h#L218) | 5 / 5 | 24/24；24/24 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EFlexItem](../source/controls/layout/ELayout.h#L112) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ERadioButton](../source/controls/form/EFormControls.h#L488) | 5 / 6 | 40/40；40/40 | 部分验证；已补 value/label/text 回退和 modelValue 绑定，保留互斥与按钮外观；6 组示例已补齐，双 Qt 检查通过。 |
| [EThemeSwitch](../source/controls/form/EFormControls.h#L610) | 5 / 5 | 8/8；8/8 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ERotatingIcon](../source/controls/basic/EBasic.h#L452) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ECopyableText](../source/controls/basic/EBasic.h#L336) | 5 / 5 | 8/8；8/8 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [ECheckBoxButton](../source/controls/form/EFormControls.h#L403) | 5 / 6 | 40/40；40/40 | 部分验证；已补业务真/假值与 value 属性，保留圆角/边框/尺寸/样式；6 组示例已补齐，双 Qt 检查通过。 |
| [ERadioGroup](../source/controls/form/EFormControls.h#L2763) | 5 / 6 | 无专用状态对照 | 部分验证；已补对象模型/业务值/字段映射、禁用、受控选择、按钮模式、选项工厂及异常回退、表单联动和配置尺寸；保留字符串 API。6 组示例及双 Qt 检查通过。 |
| [ECircleProgress](../source/controls/data/EData.h#L1239) | 5 / 5 | 80/80；80/80 | 部分验证；已补动态颜色阈值/回调、文本格式化与自定义内容，保留仪表盘、方向、起始角、线帽和不定进度；5 组示例及双 Qt 检查通过。 |
| [ECheckBoxGroup](../source/controls/form/EFormControls.h#L2700) | 5 / 6 | 无专用状态对照 | 部分验证；已补对象模型/业务值/字段映射、禁用、最少/最多选择、按钮模式、选项工厂及异常回退、表单联动和配置尺寸；保留字符串 API。6 组示例及双 Qt 检查通过。 |
| [EAdvancedRectangle](../source/controls/basic/EBasic.h#L415) | 5 / 5 | 24/24；24/24 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |
| [EFloatButtonGroup](../source/controls/layout/ELayout.h#L145) | 5 / 5 | 无专用状态对照 | 部分验证；已有对应分组示例；全部继承属性、复杂内容和动画帧仍需独立验收。 |

## 可复核资料

`build/` 下的日志、报告和截图由本地验证生成，未随仓库分发。可参考[外观对照说明](../validation/appearance/README.md)生成新的对照报告。

- [本次差异修复](parity-review.zh-CN.md)：11 类修复、前后探针、额外边界验证及平台限制。
- [完整机器清单](../validation/full-audit.json)：152 项的原版源码、直接声明、当前头文件、原版示例标题、静态覆盖、默认探针结果和未验收状态。
- 完整像素结果见 `build/parity-fix-pixels-qt5/report.json`、`build/parity-fix-pixels-qt6/report.json`。
- 整体交互检查见 `build/parity-fix-full-qt5.log`、`build/parity-fix-full-qt6.log`。
- 最新全页截图目录为 `build/fill-final-pages-qt5-light`、`qt5-dark`、`qt6-light`、`qt6-dark`（后 3 项同一 `fill-final-pages-` 前缀），每批 152 张。
- 示例编译见 `build/fill-family-snippets-qt5.log`、`build/fill-family-snippets-qt6.log`。更新安装和回滚见 `build/fill-updater-install-qt5.log`、`build/fill-updater-install-qt6.log`。
- 本轮临时构建、截图和检查材料位于 `build/fill-*`；前轮全量核对材料位于 `build/full-audit`，未增加正式测试程序；表格打印使用 Qt 自带 PrintSupport 模块。
