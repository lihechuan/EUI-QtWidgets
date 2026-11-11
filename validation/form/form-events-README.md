# EFormItem 字段自动校验

修复字段 validateEvent=false 后仍自动执行 change/blur 校验，以及先排队再禁用仍执行的问题。调度入口与回调执行前均检查开关；只把布尔 false 作为禁用，缺省、数字0与字符串false不误判。显式validate/submit不受该开关影响，字段值通知不被屏蔽。EForm 的 validateOnRuleChange 批量校验仍遵循原有独立规则。

- 成对红色基线：`build/form-field-event-before-qt6/report.json` 六项中三项失败，使用原版真实 EFormItem/ESpinBox 与 Widgets。
- 成对修复验证：`build/spinbox-extension-second-qt5/behavior/report.json` 与 `qt6` 中六项 validate-* 均匹配，涵盖change、blur、显式submit、排队禁用和重新启用。
- 通用字段回归：`form_field_events output`，正式库链接。十种开关状态 × change/blur/submit，共30项；两套Qt均30/30。`build/form-field-events-final-qtN/report.json`。

通用回归使用实际QLineEdit的textChanged、FocusOut和EFormItem验证回调，检查校验调用次数和业务通知次数；没有用屏蔽字段信号来达到禁用效果。测试后台运行。本组不代表完整表单样式/规则/异步生命周期验收。
