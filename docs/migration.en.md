# Qt Widgets migration status

English | [简体中文](migration.zh-CN.md)

This is an independent C++17 / Qt Widgets implementation. Production components and the Gallery do not load QML or link the original EUI plugin. All 152 public Gallery entries have pages with 864 runnable grouped examples, copyable C++ source, and public declarations. The current reference contains 804 examples when routes and dynamic definitions are counted.

The feature and example gaps recorded by the full audit have been implemented, including complex forms, data models, navigation overlays, feedback services, effects, and configuration inheritance. Native C++ methods, Qt signals, QWidget slots, and factories express the original QML properties, delegates, and composition. See the [full audit](component-parity-audit.zh-CN.md) and [152-entry inventory](component-alignment.en.md) for individual records.

## Implemented and checked

- Forms: nested models, synchronous/asynchronous validation, triggers, field validation/reset, exception and stale/duplicate callback guards; parsing/formatting, remote/multiple selection, business values, empty/clear policies, date/time ranges, cascaders, and lazy trees.
- Files and uploads: open/save/directory models, queues, limits, drag/drop, retries/cancellation, synchronous/asynchronous hooks, custom requests, multipart POST/PUT, fields, headers, and cookies.
- Data: typed/grouped/fixed table columns, filtering/sorting/pagination, tree/detail rows, validated editing, summaries/spans, range operations, import/export/printing, persistence, and virtual data; organization chart layout, month/week/day scheduling, task move rules, virtual lists, and transfers.
- Images and media: asynchronous local/HTTP images, viewer, carousel, comparison, native charts, QR codes, ECharts WebChannel and 36 reference chart types; media state, volume, progress, and playback controls.
- Navigation: business menus/menu bars, split/hover/context dropdowns, sidebar, mega menu, command palette, guarded tabs, anchors, affix/infinite scrolling, wizard, and target-cutout tour.
- Feedback: configurable dialogs/drawers, close guards, delays/focus/masks, positioned arrows and triggers for popovers/tooltips/popconfirm, message/notification queues and grouping, MessageBox, DialogService, and DynamicDialog.
- Effects: 83 animation presets, border beams, ripple, rounded clipping, shadow, captured/blurred acrylic, image/text watermarks, parallax, and scroll triggers.
- Configuration: nested size, disabled state, locale/texts, button/card/link/table/dialog/message defaults, empty/clear policies, overlay ordering, and persistent EApp message/notification/modal/dialog services.
- Gallery: grouped examples on all 152 pages, Chinese/English, light/dark themes, source expansion/copying, and API browsing; updater with version checks, download, SHA-256, staging, restart acknowledgement, and rollback.

## Verification and limits

Local verification uses Windows x64 with Qt 5.15.2 and Qt 6.8.3. Both libraries and Galleries build. Existing temporary background checks report `inspection passed` and export 864 actual examples on each kit. All 864 example snippets compile separately on both kits. Checks and captures run in the background; no formal test program was added.

The [appearance matrix](../validation/appearance/README.md) compares pixels and natural dimensions in 2,408 static cases across 43 component types on each kit. Both pass 2,408 / 2,408. Cases include themes, interaction states, fonts, Chinese text, wrapping, elision, line height, and rich text. Latest full-page captures produce 608 images across both kits and light/dark themes, with all four processes exiting normally. Complex pages, overlays, and effects also have focused Windows captures and interaction checks.

Updater fixtures use local HTTP and temporary paths containing Chinese characters, spaces, and an apostrophe. Both kits pass replacement/restart acknowledgement, failed-start rollback, hash rejection, path traversal rejection, and duplicate-path rejection. Only matching Widgets Gallery packages for the current OS, architecture, and Qt major are accepted; development directories are protected. No real online release or user installation was modified.

These results cover the recorded cases, rather than every property combination of all 152 entries. Machine records retain `completeEquivalenceVerified: false`. Remaining validation includes:

| Scope | Not yet verified |
| --- | --- |
| Visuals and interaction | Every complex content/property combination, animation frame, screen-edge/multi-monitor placement, and real IME interaction |
| Rendering and performance | Other DPRs, system fonts, and backends; sustained dynamic blur and advanced large-model combinations |
| Media | Local PCM is checked; other codecs, real media, and external services need validation |
| Platforms | macOS, Linux, other architectures, and complete manual platform file-dialog interaction |
| Distribution | Formal installer/portable builds and GitHub publication; macOS/Linux updater scripts have not run |

See the [usage guide](guide.en.md) for building, integration, and configuration, and the [full audit](component-parity-audit.zh-CN.md) for per-component APIs and checks.
