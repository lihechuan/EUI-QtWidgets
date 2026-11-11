import json
import re
from pathlib import Path


repository = Path(__file__).resolve().parents[2]
source = (repository / "example/src/ExampleDataViews.cpp").read_text(encoding="utf-8-sig")
start = source.index('    if (name == "EOrgChart")\n')
end = source.index('    if (name == "EScheduler")\n', start)
branches = source[start:end].split("        {\n            auto *preview")[1:]
assert len(branches) == 5
snippets = []
for index, branch in enumerate(branches):
    match = re.search(r"String::fromUtf8\(\s*(?P<body>.*?)\)\s*\.replace", branch, re.S)
    assert match
    snippet = "".join(json.loads(token) for token in re.findall(r'"(?:[^"\\]|\\.)*"', match["body"]))
    live = "            auto *preview" + branch.split("            cases.append(", 1)[0]
    assert snippet[snippet.index("auto *preview"):].rstrip() == "\n".join(line[12:] for line in live.rstrip().splitlines())
    body = "\n".join("    " + line for line in snippet.splitlines() if not line.startswith("#include"))
    snippets.append(f"void orgChartExample{index}(QWidget *parent)\n{{\n{body}\n}}\n")
catalog = (repository / "example/src/ExampleCatalog.cpp").read_text(encoding="utf-8-sig")
start = catalog.index('{QString::fromUtf8("EOrgChart"),')
end = catalog.index('{QString::fromUtf8("EDeferred"),', start)
match = re.search(r'R"EUI\((.*?)\)EUI"', catalog[start:end], re.S)
assert match
body = "\n".join("    " + line for line in match[1].splitlines() if not line.startswith("#include"))
snippets.append(f"void orgChartCatalogExample(QWidget *parent)\n{{\n{body}\n}}\n")
output = repository / "build/org-chart-examples.cpp"
output.write_text('#include "EUI.h"\n\n' + "\n".join(snippets), encoding="utf-8")
print(f"PASS: {len(branches)} live examples match source snippets; wrote {output}")
