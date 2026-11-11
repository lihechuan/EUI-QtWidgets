# EText 富文本兼容回归

`text-fallback.cpp` 在 2× 设备像素的 QImage 上，将 EText 与 Qt 原生 QTextDocument 的绘制结果逐像素比较。八项涵盖多段落、表格、前景/背景色、文字装饰、上下标、段落对齐、列表和嵌入图片。它保护现有复杂富文本的绘制路径；不声明这些场景已经与原 QML 的所有行为等价。

在 `validation/data/CMakeLists.txt` 中追加（依赖沿用该目录已有的 Qt 查找）：

```cmake
add_executable(text_fallback text-fallback.cpp)
target_include_directories(text_fallback PRIVATE ../../source)
target_compile_options(text_fallback PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(text_fallback PRIVATE "${EUI_WIDGETS_LIBRARY}" Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::PrintSupport Qt${QT_VERSION_MAJOR}::WebEngineWidgets Qt${QT_VERSION_MAJOR}::WebChannel Qt${QT_VERSION_MAJOR}::MultimediaWidgets Qt${QT_VERSION_MAJOR}::Quick Qt${QT_VERSION_MAJOR}::Test)
```

在匹配的 Qt 运行库 PATH 下运行：

```powershell
$env:QT_QPA_PLATFORM = 'offscreen'
$env:QT_QPA_FONTDIR = 'C:/Windows/Fonts'
$env:QT_FORCE_STDERR_LOGGING = '1'
cmake --build build/data-qt6 --target text_fallback
& build/data-qt6/text_fallback.exe build/text-fallback-qt6
```

Qt 5 替换为对应构建目录和 SDK；退出码 0 表示八张图与 QTextDocument 全部完全一致。输出包含成对 PNG 和 `report.json`。测试不显示窗口。

## 本次验证证据

独立验证目标直接编译最终 `EBasic.cpp`、`EControlStyle.cpp`，链接已有 Widgets 静态库，不改变主构建目录。Qt 5.15.2 与 Qt 6.8.3 各八项通过，报告为 `build/agent-text-fallback-final-qt5/report.json` 和 `build/agent-text-fallback-final-qt6/report.json`。另行对比修改前/后的八类画面，全部像素、自然尺寸与 heightForWidth 保持一致。

共享修复同时让 MeterGroup 的 DPR2 中日韩多行与简单行内富文本差异归零：布局结束后按同字体 glyph run 的整体边界绘制；单段落的普通行内格式重用 QTextDocument 的实际行位置。嵌入对象、段落格式、颜色与装饰继续交由 QTextDocument 绘制。既有 EText 160、ETypography 56 和 MeterGroup DPR1/DPR2 各 56 项在两套 Qt 下全部通过。最终报告位于 `build/agent-text-final-qtN`、`build/agent-typography-final-qtN`、`build/agent-meter-final-dpr1-qtN`、`build/agent-meter-final-dpr2-qtN`。
