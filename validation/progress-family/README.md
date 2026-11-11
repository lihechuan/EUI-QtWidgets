# EProgress / ECircleProgress 成对验证

入口直接运行 `D:/code/EUI` 编译出的原版 QML 与本仓库 Widgets，同一场景使用相同主题、背景、参数和几何尺寸。程序和脚本均固定 `offscreen`，Widgets 设置 `WA_DontShowOnScreen`，所有 QML 窗口禁止焦点，不显示桌面窗口。

## 构建

先在主仓库统一构建对应 Qt 的 `EUIWidgets.lib`，使头文件、moc、所有调用点的类布局一致。测试只构建自己的 `build/progress-family-qt5` / `build/progress-family-qt6`。

```powershell
cmd /c build/progress-family-build-qt5.cmd
cmd /c build/progress-family-build-qt6.cmd
```

本机工具位置与其他专用验证一致：Qt5.15.2 `D:/application/qt/5.15.2/msvc2019_64`；Qt6.8.3 `D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64`；MSVC `vcvars64.bat`、CMake 和 Ninja 使用项目已有环境。

Windows 构建使用 `chcp 65001`。中文 MSVC 输出与 CMake 的 `msvc_deps_prefix` 必须一致，且 `ninja -t deps` 应记录非零头文件依赖；本机修正后主入口记录 938 项依赖，组件实现记录 390 项依赖。早期错误的专用配置完整保留在 `build/progress-family-prefix-old-qt5` / `build/progress-family-prefix-old-qt6`，没有修改共享构建配置。

`progress_family_parity` 链接主库，用于最终验收。`progress_family_candidate` 额外编译当前 `EProgress.cpp`，用于不占用共享主库的局部迭代。若本机保留 `build/progress-family-before/EProgress.cpp`，还会生成 `progress_family_baseline`，以同一验证入口运行修复前代码。修改声明布局后，必须先重新统一构建主库才能运行这些入口。

## 运行

```powershell
& validation/progress-family/run-matrix.ps1 -Stage after
& validation/progress-family/run-matrix.ps1 -Stage candidate -Target progress_family_candidate
& validation/progress-family/run-matrix.ps1 -Stage before -Target progress_family_baseline
```

默认覆盖 Qt5 / Qt6 与 DPR `1 / 1.25 / 1.5 / 2`。可使用 `-QtVersions 5`、`-Scales 1.25`、`-Filter ECircleProgress-light-indeterminate` 缩小复现范围。

每个进程写 `build/progress-family-<stage>/qt<version>-dpr<scale>/report.json`。失败保存完整的 `360 × 256` 逻辑画布原版与 Widgets PNG；设置 `EUI_SAVE_IMAGES=1` 可同时保存通过帧。矩阵 JSON 保留每个进程的原始退出码；任意失败使脚本返回 `1`。不会裁剪图片、屏蔽边缘或放宽像素容差，比较包含 RGBA，任何不同像素均判失败。

## 覆盖范围

- 两种主题；默认、空值、满值、越界、非有限值、小数、`percentage` 优先、文本、格式函数、自定义文本、文字内置布局。
- 状态色、自定义色、透明色、颜色阈值数组、无效数组、重复阈值、颜色函数以及清空配置。
- 禁用、隐藏、hover、pressed、键盘输入、resize、主题切换、各端点样式、线宽边界、非标准尺寸。
- 线性条纹、条纹流动、不定进度；圆形 dashboard、逆时针、起始角和背景开关。
- 实际 Qt `QAnimationDriver` 定帧验证线性值动画与重设目标；阶段动画暂停原版实际 animation job，并对齐 Widgets 的阶段输入。测试中读私有状态仅用于定帧和生命周期断言，生产 API 未增加测试入口。
- 隐藏/禁用后的动画重启与计时器生命周期。

Qt5 从创建原版起就持有同一个 `QQuickRenderControl`，通过 `grab()` 捕获，避免分数 DPR 的 `grabToImage()` 缩放问题，同时保留真实 Canvas 纹理生命周期。Qt6 使用原版 `grabToImage()`。切换阶段定帧前，两侧都必须完成初始渲染；只等待固定毫秒数会让 QML 合并 `requestPaint()`，制造纹理历史伪差。画布高度取 `256`，使四档 DPR 的物理画布尺寸均为整数，避免捕获端整幅缩放制造伪差异。

## 修复依据与证据

修复前原始过程、失败图与非零退出码保留于 `build/progress-family-before*`、`build/progress-family-baseline*`。排除捕获与定帧伪差异后的基线位于 `build/progress-family-verified-before5` / `build/progress-family-verified-before6`。

已确认需要匹配的原版行为包括：自定义文本超出线性轨道时仍可绘制；隐藏或禁用后的阶段重新从 0 开始；颜色配置切换不能复用旧颜色；Canvas 的零线宽、完整圆周、float 角度端点、物理纹理尺寸取整与平滑回绘。原版 `ctx.reset()` 本身会清空画布，随后 QML 又调用 `clearRect()`，分数 DPR 下必须保留两次清除的边缘行为。

## 最终结果（2026-11-10）

最终入口只链接统一构建后的正式 `EUIWidgets.lib`。程序和脚本显式设置 `QT_QPA_FONTDIR=C:/Windows/Fonts`、`QT_FONT_DPI=96`；32 个两主题文字样例额外断言两侧实际文字像素非空，并保存了真实 `65%` 文字的代表性图片。每档 286 帧，总计 2288 帧；RGBA 不同像素、最大通道差、状态断言失败、生命周期断言失败均为 0，八个正式进程全部返回 0。

| Qt | DPR | 修复前失败 | 正式主库失败 |
| --- | --- | ---: | ---: |
| 5.15.2 | 1 | 44 | 0 |
| 5.15.2 | 1.25 | 170 | 0 |
| 5.15.2 | 1.5 | 50 | 0 |
| 5.15.2 | 2 | 44 | 0 |
| 6.8.3 | 1 | 44 | 0 |
| 6.8.3 | 1.25 | 168 | 0 |
| 6.8.3 | 1.5 | 50 | 0 |
| 6.8.3 | 2 | 44 | 0 |

相同有字体入口运行修复前源码快照，614 帧失败，八个基线进程全部返回 1。最新有效证据：

- `build/progress-family-font-summary.json`：总览、八档统计与文字像素计数。
- `build/progress-family-font-master5-matrix.json` / `build/progress-family-font-master6-matrix.json`：正式主库原始退出码。
- `build/progress-family-font-master5` / `build/progress-family-font-master6`：完整逐帧断言报告。
- `build/progress-family-font-baseline5` / `build/progress-family-font-baseline6`：同入口修复前报告与完整失败 PNG。
- `build/progress-family-font-text5` / `build/progress-family-font-text6`：代表性通过帧原版 / Widgets PNG，含真实文字。
- `build/progress-family-final-provenance.json` / `build/progress-family-static-check.json`：源码与库的 SHA-256，以及声明、include、空白检查记录。

此前 `final-master*` 未显式设置字体目录，只作为旧环境诊断记录保留；完整文字还原结论以本节 `font-*` 八档重验为准。所有中间失败与捕获设施错误也保留原始日志和退出码，没有覆盖、裁剪或视为通过。
