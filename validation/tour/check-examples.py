import json
import re
from pathlib import Path

repository = Path(__file__).resolve().parents[2]
source = (repository / "example/src/ExampleDataViews.cpp").read_text(encoding="utf-8-sig")
start = source.index('    if (name == "ETour")\n')
end = source.index("        return cases;\n    }", start)
branches = source[start:end].split("        {\n            auto *preview")[1:]
assert len(branches) == 8
snippets = []
for index, branch in enumerate(branches):
    raw = re.search(r'QString::fromUtf8\(R"CPP\((.*?)\)CPP"\)', branch, re.S)
    if raw:
        snippet = raw.group(1)
    else:
        match = re.search(r"QString::fromUtf8\(\s*(?P<body>.*?)\)\s*\.replace", branch, re.S)
        assert match
        snippet = "".join(json.loads(token) for token in re.findall(r'"(?:[^"\\]|\\.)*"', match["body"]))
    live = "            auto *preview" + branch.split("            cases.append(", 1)[0]
    expected = "\n".join(line[12:] for line in live.rstrip().splitlines())
    assert snippet[snippet.index("auto *preview"):].rstrip() == expected, index
    for chinese in (False, True):
        variant = snippet.replace("const bool chinese = true", f"const bool chinese = {str(chinese).lower()}")
        body = "\n".join("    " + line for line in variant.splitlines() if not line.startswith("#include"))
        snippets.append(f"void tourExample{index}_{int(chinese)}(QWidget *parent)\n{{\n{body}\n}}\n")
catalog = (repository / "example/src/ExampleCatalog.cpp").read_text(encoding="utf-8-sig")
start = catalog.index('{QString::fromUtf8("ETour"),')
end = catalog.index('{QString::fromUtf8("EPagination"),', start)
section = catalog[start:end]
match = re.search(r'QString::fromUtf8\(\s*(?P<body>"#include .*?)\),\s*QString::fromUtf8\(\s*"class ETour', section, re.S)
assert match
snippet = "".join(json.loads(token) for token in re.findall(r'"(?:[^"\\]|\\.)*"', match["body"]))
body = "\n".join("    " + line for line in snippet.splitlines() if not line.startswith("#include"))
snippets.append(f"void tourCatalogExample(QWidget *parent)\n{{\n{body}\n}}\n")
output = repository / "build/tour-examples.cpp"
output.parent.mkdir(exist_ok=True)
output.write_text('#include <QLocale>\n\n#include "EUI.h"\n\n' + "\n".join(snippets), encoding="utf-8")
print(f"PASS: {len(branches)} live examples match snippets; generated {2 * len(branches)} locale variants and catalog example.")
