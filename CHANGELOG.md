# 更新记录 / Changelog

## 2026-12-11

1. 支持通过 CMake 安装可迁移的 SDK。同一 Qt Kit 的 Debug 和 Release 库可以共存，缺少目标配置时可回退到 Release。通过 `add_subdirectory` 接入时默认只构建组件库。
2. 修复图表在配置报错或等待渲染时清空后仍显示旧内容的问题。日历使用自定义表头时隐藏日期面板原有分隔线。
3. 表格拒绝不支持的导出格式并保留原文件。图片预览支持保存经过百分号编码或 Base64 编码的图片数据。

English: Added relocatable CMake SDK installs with separate Debug and Release archives and a Release fallback. Subdirectory builds now omit the Gallery by default. Fixed chart clearing after rendering errors and during pending updates, and removed stale calendar dividers. Unsupported table exports preserve existing files. Image preview downloads support percent-encoded and Base64 data.

## 2026-12-10

1. 调整按钮加载动画和浮动按钮阴影，修复下拉菜单销毁后仍收到事件的问题。
2. 修正级联选择、日期时间选择和提及输入框的默认尺寸。树筛选后没有可见行时显示空状态。
3. 修正空容器、工具栏和向导的初始布局。再次点击日程的当前视图会保留选中状态。

English: Updated button loading animations and floating button shadows. Fixed event handling during dropdown destruction. Corrected sizing for cascaders, date and time pickers, mentions, empty containers, toolbars and wizards. Trees show an empty state when filters hide every row. Clicking the active scheduler view keeps it selected.
