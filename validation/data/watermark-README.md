# Watermark 成对验证

`watermark_parity original-import-directory output-directory [case-filter]` 使用同一组输入渲染原版 QML 和 Widgets 控件，比较完整画布的物理像素、尺寸、公开状态及内容点击。`case-filter=guards` 单独检查生命周期。

```powershell
cmake -S validation/data -B build/data-qt6 -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=<matching-qt-kit> -DEUI_WIDGETS_LIBRARY=<absolute-path-to-EUIWidgets.lib>
cmake --build build/data-qt6 --target watermark_parity
$env:QT_QPA_PLATFORM = 'offscreen'
$env:QT_QPA_FONTDIR = 'C:/Windows/Fonts'
$env:QT_SCALE_FACTOR = '1'
./build/data-qt6/watermark_parity.exe <matching-original-import-directory> build/watermark-check
./build/data-qt6/watermark_parity.exe <matching-original-import-directory> build/watermark-guards guards
```

Qt 5 设置 `QV4_FORCE_INTERPRETER=1`，使用匹配的 Qt 5 库和独立构建目录。测试窗口不显示、不获取焦点。Qt 5 在显示后恢复逻辑窗口尺寸，抓图按当前物理尺寸比较，不缩放或裁掉差异。

覆盖文字、换行、数组/对象/null/布尔/数字内容，自定义字体、颜色、旋转、偏移、间距、图案尺寸、对齐与基线、有效和无效属性值；本地图片、图片切换为文字、图片偏移/密集排列/奇数尺寸；主题与尺寸变化、内容承载、内容点击及移除。图片按原 Qt Canvas 的先快速缩放、再旋转绘制流程处理。文字使用原 WatermarkRenderer 的缓存图案；最终光栅按 Qt Quick 的物理纹理尺寸和过滤方式绘制。

生命周期覆盖图片状态回调删除控件、承载内容换父级后延迟删除拥有者、内容替换和外部销毁。Qt 自身的 ParentChange 事件栈中销毁使用 `deleteLater()`，普通图片状态回调允许同步销毁。

所有像素比较统一采用每通道 1 色阶容差，禁止针对失败场景扩大容差。任意父级变换/分数物理原点、多层 zIndex、更多网络/异步来源、自然内容组合仍需要进一步验收；此矩阵不能证明全部属性组合均等价。


## 最终主库结果

两套主库最终重新链接后，Qt 5.15.2 和 Qt 6.8.3 的 100%、125%、150%、200% 各90/90项通过，即每套360项成对检查；另各4/4项生命周期通过。报告为 `build/watermark-accepted-dpr{1,1.25,1.5,2}-qt{5,6}/report.json` 和 `build/watermark-accepted-guards-qt{5,6}/report.json`，含完整成对截图。Qt5/Qt6例程也构建成功。

初始60项矩阵有56项失败；最终修复了默认颜色、原始与有效属性值的区别、内容转换、图片缩放/取整和纹理物理尺寸。Qt5的Canvas最终纹理使用平滑过滤，文字PaintedItem使用未平滑过滤；Qt6两者均平滑。Canvas按实际DPR绘制，PaintedItem按取整物理尺寸与逻辑尺寸的比例绘制。
