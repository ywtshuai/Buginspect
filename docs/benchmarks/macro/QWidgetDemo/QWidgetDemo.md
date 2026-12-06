# QWidgetDemo 

| 序号 | 规则id | 规则描述 | 所在文件 | 行号 | 归因分析 |
| --- | --- | --- | --- | --- | --- |
| 1 | UNINIT_VAR_S | 使用未初始化变量 | QWidgetDemo/widget/colorwidget/colorwidget.cpp | 145 | red/green/blue 仅在 `image.valid(0,0)` 为真时赋值（L154-156），L166-168 无条件使用。Windows 下 `QT_QPA_PLATFORM=direct2d`（标准发行自带插件）时，grabWindow 成功返回非空 pixmap，但 `toImage` 走 `QWindowsDirect2DBitmap::toImage`，其 CreateBitmap/CopyFromBitmap/Map 任一失败即静默返回空 QImage（仅 qWarning）→ `valid(0,0)==false` → 未初始化使用（CWE-457）。 |
| 2 | UNINIT_VAR_S | 使用未初始化变量 | QWidgetDemo/widget/colorwidget/colorwidget.cpp | 145 | 同序号 1（重复记录）。 |
| 3 | UNINIT_VAR_S | 使用未初始化变量 | QWidgetDemo/widget/colorwidget/colorwidget.cpp | 145 | 同序号 1（重复记录）。 |
| 4 | NPD_NFR_S | 空指针解引用（函数返回值未检查） | QWidgetDemo/third/3rd_qwt/qwt_clipper.cpp | 196 | `reserve` 将 realloc 返回值直写 `m_buffer` 无判空；失败返回 NULL 后 `memcpy`(L150)/`m_buffer[m_size++]`(L183) 解引用崩溃，且原指针丢失致泄漏。QwtPlot 曲线重绘主路径必经。 |
| 5 | NPD | 空指针解引用 | QWidgetDemo/third/3rd_qwt/qwt_plot_axis.cpp | 180 | `axisScaleEngine` 对非法 axisId 返回 NULL，`canvasMap`（qwt_plot.cpp L810）无校验即解引用。`canvasMap(-1)` 一行外部调用即崩；`QwtPlotPicker::setAxis` 不校验 axisId，拖选时经 8 处 `canvasMap` 崩溃。 |
| 6 | NPD_CMP_S | 空指针解引用（先解引用后判空） | QWidgetDemo/third/3rd_qwt/qwt_legend.cpp | 422 | `contentsWidget->layout()`（L399）可为 NULL，L405 直接解引用而同函数 L422 判空——判空不一致。外部 `delete` 该布局后图例收缩（`plotItem->detach()`）触发 `updateLegend` → L405 崩溃。条件性真漏洞。 |
| 7 | NPD_CMP_S | 空指针解引用（先解引用后判空） | QWidgetDemo/third/3rd_qxtglobalshortcut/qxtwindowsystem_x11.cpp | 185 | `XScreenSaverAllocInfo()` 分配失败返回 NULL 后，L184 直接 `info->idle` 解引用，L185 才判空——先用后判。X11 下 Xss 库加载成功 + 分配失败即崩。 |
