import re
import json
from pathlib import Path


repository = Path(__file__).resolve().parents[2]
source = (repository / "example/src/ExampleDataViews.cpp").read_text(encoding="utf-8-sig")
start = source.index('    if (name == "EChart")\n')
end = source.index('    if (name == "EQRCode")\n', start)
branches = source[start:end].split("        {\n            auto *preview")[1:]
assert len(branches) == 5
snippets = []
includes = set()
for index, branch in enumerate(branches):
    raw = re.search(r'QString::fromUtf8\(R"CPP\((.*?)\)CPP"\)', branch, re.S)
    if raw:
        snippet = raw.group(1)
    else:
        match = re.search(r"QString::fromUtf8\(\n(?P<body>.*?)\)\n                     \.replace", branch, re.S)
        assert match
        snippet = "".join(json.loads(token) for token in re.findall(r'"(?:[^"\\]|\\.)*"', match["body"]))
    live = "            auto *preview" + branch.split("            cases.append(", 1)[0]
    assert snippet[snippet.index("auto *preview"):].rstrip() == "\n".join(line[12:] for line in live.rstrip().splitlines())
    body = []
    for line in snippet.splitlines():
        if line.startswith("#include"):
            includes.add(line)
        else:
            body.append("    " + line)
    snippets.append(f"void chartExample{index}(QWidget *parent)\n{{\n" + "\n".join(body) + "\n}\n")
output = repository / "build/chart-examples.cpp"
output.parent.mkdir(exist_ok=True)
output.write_text("\n".join(sorted(includes, key=lambda line: (len(line), line))) + "\n\n" + "\n".join(snippets), encoding="utf-8")
print(f"PASS: {len(branches)} live examples match their source snippets; wrote {output}")
