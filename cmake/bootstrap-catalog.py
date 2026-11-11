"""Import the original catalog once when maintaining the Widgets port."""

import json
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
original = Path(sys.argv[1]).resolve()
text = (original / "example/src/ExampleCatalog.cpp").read_text(encoding="utf-8")
groups = {}
for block, body in re.findall(r"constexpr Entry (\w+)\[\] = \{(.*?)\n\};", text, re.S):
    groups[block] = re.findall(r'\{"(E\w+)", "[^"]+", "([^"]+)", "([^"]+)"', body)
entries = []
for block, key in re.findall(r'\{sizeof\((\w+)\) / sizeof\(Entry\), "(\w+)"', text):
    entries.extend(dict(name=name, group=key, chinese=zh, english=en) for name, zh, en in groups[block])

headers = {}
for file in (root / "source").rglob("*.h"):
    source = file.read_text(encoding="utf-8")
    for match in re.finditer(r"class (E\w+) :[^\{]+\{(.*?)\n\};", source, re.S):
        headers[match[1]] = (file, match[0])
missing = {entry["name"] for entry in entries} - headers.keys()
if missing:
    raise SystemExit(f"Missing implementations: {sorted(missing)}")

example_source = (root / "example/src/ExampleData.cpp").read_text(encoding="utf-8")
example_lines = example_source.splitlines()
def statement_end(text, start):
    depth = 0
    quote = None
    escaped = False
    block = text[start:].lstrip().startswith(('{', 'if ', 'for '))
    for index in range(start, len(text)):
        char = text[index]
        if quote:
            if escaped:
                escaped = False
            elif char == '\\':
                escaped = True
            elif char == quote:
                quote = None
            continue
        if char in ('"', "'"):
            quote = char
        elif char in '({[':
            depth += 1
        elif char in ')}]':
            depth -= 1
            if block and char == '}' and depth == 0:
                return index + 1
        elif char == ';' and depth == 0:
            return index + 1
    raise ValueError('Unterminated example statement')

configuration = []
for match in re.finditer(r'^    if \(auto \*\w+ = qobject_cast<(\w+) \*>\(widget\)\)', example_source, re.M):
    end = statement_end(example_source, match.end())
    configuration.append((match[1], example_source[match.start():end].strip()))
declarations = []
for match in re.finditer(r'^    const (?:QString|QStringList|QVariantList) (?:save|options|nodes|menuItems)\s*=', example_source, re.M):
    end = statement_end(example_source, match.end())
    if not example_source[match.start():end].rstrip().endswith(';'):
        end = example_source.find(';', end) + 1
    declarations.append(example_source[match.start():end].strip())

dialogs = {"EDialog", "EDrawer", "EPopover", "EPopconfirm", "ENotification", "EMessageBox", "EDynamicDialog", "EImageViewer", "ETour", "ECommandPalette", "EMenu"}
services = {"EAnimation", "EShadow", "EToolTip", "EMessage", "EDialogService", "ERipple", "EAnimateOnScroll"}
registry = ['#include "ExampleCatalog.h"', '#include "../../source/EUI.h"', '', 'using namespace EUI;', '', 'const QList<ExampleEntry> &exampleCatalog()', '{', '    static const QList<ExampleEntry> entries = {']
for entry in entries:
    name = entry["name"]
    file, declaration = headers[name]
    relative = file.relative_to(root / "source").as_posix()
    wrapper = root / "source" / (name + ".h")
    wrapper.write_text(f'#pragma once\n\n#include "{relative}"\n', encoding="utf-8")
    snippet = f'#include <{name}.h>\n\nauto *control = new EUI::{name}(parent);'
    if name in dialogs:
        factory = f'auto *button = new EButton("Open {name}", parent); auto *dialog = new {name}(button); '
        if name in {"EDialog", "EDrawer", "EDynamicDialog", "ENotification", "EMessageBox"}:
            factory += 'dialog->setText("EUI Qt Widgets dialog"); '
        if name == "EPopconfirm":
            factory += 'dialog->setText("Continue this action?"); '
        if name == "EPopover":
            factory += 'dialog->setContent(new EText("Popover content", dialog)); '
        if name == "ETour":
            factory += 'dialog->addStep(button, "Welcome", "This is the tour target."); '
        if name == "ECommandPalette":
            factory += 'dialog->setCommands({QVariantMap{{"key", "save"}, {"label", "Save project"}}, QVariantMap{{"key", "open"}, {"label", "Open project"}}}); '
        if name == "EMenu":
            factory += 'dialog->setItems({QVariantMap{{"key", "save"}, {"label", "Save"}}}); '
        action = 'dialog->openAt(button)' if name in {"EPopover", "EPopconfirm"} else 'dialog->start()' if name == "ETour" else 'dialog->popup(button->mapToGlobal(QPoint(0, button->height())))' if name == "EMenu" else 'dialog->open()'
        factory += f'QObject::connect(button, &QPushButton::clicked, dialog, [button, dialog] {{ {action}; }}); return button;'
    elif name in services:
        factory = f'auto *button = new EButton("{name}", parent); '
        if name == "EDialogService":
            factory += 'auto *service = new EDialogService(button); QObject::connect(button, &QPushButton::clicked, service, [service, button] { service->open(button->window(), "Dynamic dialog", new EInput); }); '
        elif name == "EAnimateOnScroll":
            factory = ('auto *panel = new EContainer(parent); auto *scroll = new EScrollbar(panel); '
                       'auto *content = new EText("Scroll to reveal this content", panel); '
                       'content->setMinimumHeight(420); scroll->setWidget(content); panel->addWidget(scroll); '
                       'auto *service = new EAnimateOnScroll(panel); service->attach(content, scroll, "fadeIn"); ')
        elif name == "EAnimation":
            factory += 'QObject::connect(button, &QPushButton::clicked, button, [button] { EAnimation::play(button, "shake"); }); '
        elif name == "EShadow":
            factory += 'EShadow::apply(button); '
        elif name == "EToolTip":
            factory += 'EToolTip::attach(button, "EUI tooltip"); '
        elif name == "EMessage":
            factory += 'QObject::connect(button, &QPushButton::clicked, button, [button] { EMessage::show(button->window(), "Saved"); }); '
        elif name == "ERipple":
            factory += 'auto *ripple = new ERipple(button); ripple->attach(button); '
        factory += 'return panel;' if name == "EAnimateOnScroll" else 'return button;'
    elif name == "EStaggeredLayout":
        factory = 'auto *panel = new QWidget(parent); auto *layout = new EStaggeredLayout(panel); for (int i = 0; i < 6; ++i) { auto *card = new ECard(panel); card->setTitle(QString("Card %1").arg(i + 1)); card->setMinimumHeight(60 + (i % 3) * 30); layout->addWidget(card); } return panel;'
        snippet = '#include <EStaggeredLayout.h>\n\nauto *control = new EUI::EStaggeredLayout(parent);\ncontrol->addWidget(new EUI::EButton("Save"));'
    else:
        factory = f'return new {name}(parent);'
        chain = {name}
        current = name
        while current in headers:
            parent = re.search(r'class \w+ : public (\w+)', headers[current][1])
            if not parent:
                break
            current = parent[1]
            chain.add(current)
        setup = [line for base, line in configuration if base in chain and base != 'EContainer']
        if setup:
            snippet = '#include <EUI.h>\n\nusing namespace EUI;\nconst bool chinese = true;\n'
            needed = set(re.findall(r'\b(options|nodes|menuItems|save)\b', '\n'.join(setup)))
            if 'menuItems' in needed:
                needed.add('save')
            snippet += '\n'.join(line for line in declarations if any(re.search(r'\b' + key + r'\s*=', line) for key in needed)) + '\n\nauto *widget = new ' + name + '(parent);\n'
            snippet += '\n'.join(setup)
    if name in {"ESwitch", "EButton", "EText", "EInput", "EProgress", "ECircleProgress", "ESlider"} and 'auto *control' in snippet:
        calls = {"ESwitch": 'setChecked(true)', "EButton": 'setStyleType(EUI::EStyle::Primary)', "EText": 'setText("Hello EUI")', "EInput": 'setPlaceholderText("Enter text")', "EProgress": 'setValue(65)', "ECircleProgress": 'setValue(65)', "ESlider": 'setValue(40)'}
        snippet += f'\ncontrol->{calls[name]};'
    if name in dialogs or name in services:
        snippet = '#include <EUI.h>\n\nusing namespace EUI;\n\n' + factory.replace('return button;', '').replace('; ', ';\n')
    api = re.split(r'\n(?:protected|private):', declaration)[0].rstrip()
    if not api.endswith('};'):
        api += '\n};'
    entry["header"] = relative
    entry["source"] = snippet
    entry["api"] = api
    fields = [entry[k] for k in ("name", "group", "chinese", "english")] + [snippet, api]
    serialized = ', '.join('QString::fromUtf8(' + json.dumps(value, ensure_ascii=False) + ')' for value in fields)
    registry.append(f'        {{{serialized}, [](QWidget *parent) -> QWidget * {{ {factory} }}}},')
registry.extend(['    };', '    return entries;', '}', ''])
(root / "example/src/ExampleCatalog.cpp").write_text('\n'.join(registry), encoding="utf-8")
(root / "build").mkdir(exist_ok=True)
snippet_source = [
    '#include <EUI.h>',
    '#include <QJsonArray>',
    '',
    'using namespace EUI;',
    '',
]
for index, entry in enumerate(entries):
    body = entry["source"]
    body = body.replace('#include <EUI.h>\n\nusing namespace EUI;\n', '')
    body = body.replace('const bool chinese = true;\n', '')
    snippet_source.extend([f'void example_{index}(QWidget *parent)', '{', 'const bool chinese = true;', body, '}'])
    snippet_source.append('')
(root / "build/gallery-snippets.cpp").write_text('\n'.join(snippet_source), encoding="utf-8")
(root / "example/data").mkdir(exist_ok=True)
(root / "example/data/catalog.json").write_text(json.dumps(entries, ensure_ascii=False, indent=2) + '\n', encoding="utf-8")
resources = '<RCC><qresource prefix="/example"><file alias="catalog.json">data/catalog.json</file></qresource></RCC>\n'
(root / "example/example.qrc").write_text(resources, encoding="utf-8")
for name, (file, _) in headers.items():
    relative = file.relative_to(root / "source").as_posix()
    (root / "source" / (name + ".h")).write_text(f'#pragma once\n\n#include "{relative}"\n', encoding='utf-8')
print(f"Generated {len(entries)} Gallery entries and public headers")
