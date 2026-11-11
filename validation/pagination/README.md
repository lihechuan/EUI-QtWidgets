# 分页交互回归检查

独立检查项目，不加入 Gallery 的默认构建。使用与组件库匹配的 Qt Kit 和 MSVC 开发者终端运行：

```powershell
$qtKit = 'D:/application/qt/5.15.2/msvc2019_64'
cmake --build build/qt5 --target example --parallel
cmake -S validation/pagination -B build/pagination-qt5 -G Ninja `
    -DCMAKE_BUILD_TYPE=Release "-DCMAKE_PREFIX_PATH=$qtKit" `
    "-DEUI_WIDGETS_LIBRARY=$PWD/build/qt5/source/EUIWidgets.lib"
cmake --build build/pagination-qt5 --parallel
$env:PATH = "$qtKit/bin;" + $env:PATH
$env:QT_QPA_PLATFORM = 'windows'
$env:QT_FORCE_STDERR_LOGGING = '1'
& ./build/pagination-qt5/pagination_check.exe build/pagination-qt5
```

Qt 6 使用其对应的 Kit、组件库和独立构建目录，避免混用 Qt 运行库。

检查覆盖连续空格翻页、首页/末页、页码窗口变化后的焦点回退、每次激活的信号次数、禁用状态、外部焦点保护、自定义翻页文字宽度和中英文无障碍名称。程序使用 `WA_DontShowOnScreen` 隐藏原生窗口，返回 0 表示断言全部通过，并输出明暗主题截图。此检查不验证真实桌面焦点切换或屏幕阅读器的实际播报。
