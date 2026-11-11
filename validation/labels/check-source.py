import json
import re
from pathlib import Path


def normalized(text):
    return re.sub(r"\s+", " ", text.strip())


def ordered(lines, name):
    values = [normalized(line) for line in lines]
    assert values == sorted(values, key=lambda line: (len(line), name(line))), values


root = Path(__file__).resolve().parents[2]
header = (root / "source/controls/form/EFormControls.h").read_text(encoding="utf-8")
catalog = (root / "example/src/ExampleCatalog.cpp").read_text(encoding="utf-8")
method_name = lambda line: re.findall(r"(~?\w+)\s*\(", line)[-1]
for class_name in ("ELabel", "EFloatLabel", "EIftaLabel"):
    block = header[header.index("class " + class_name + " :") :].split("\n};", 1)[0] + "\n};"
    properties = re.findall(r"^    Q_PROPERTY\(.*", block, re.M)
    ordered(properties, lambda line: line.split(" READ", 1)[0].split()[-1])
    sections = re.split(r"\n(public|signals|protected|private):\n", block)
    for index in range(1, len(sections), 2):
        section = sections[index]
        lines = sections[index + 1].splitlines()
        methods = [line for line in lines if line.strip().endswith(";") and "(" in line]
        constructors = [line for line in methods if method_name(line) in (class_name, "~" + class_name)]
        ordered(constructors, method_name)
        ordered([line for line in methods if line not in constructors], method_name)
        if section == "private":
            fields = [line for line in lines if re.search(r"\bm_\w+", line)]
            ordered(fields, lambda line: re.search(r"\bm_\w+", line).group())
    public = re.split(r"\n(?:protected|private):", block, maxsplit=1)[0].rstrip() + "\n};"
    if class_name == "EIftaLabel":
        public = block
    match = re.search(r'QString::fromUtf8\(\s*("class ' + class_name + r'\b(?:[^"\\]|\\.)*"(?:\s*"(?:[^"\\]|\\.)*")*)\s*\)', catalog)
    assert match, class_name
    rendered = "".join(json.loads(token) for token in re.findall(r'"(?:[^"\\]|\\.)*"', match.group(1)))
    assert public == rendered, class_name + " Gallery API mismatch"

for source in Path(__file__).parent.glob("*.cpp"):
    lines = source.read_text(encoding="utf-8").splitlines()
    position = 0
    while position < len(lines):
        if not lines[position].startswith("#include "):
            position += 1
            continue
        end = position
        while end < len(lines) and lines[end].startswith("#include "):
            end += 1
        block = lines[position:end]
        ordered(block, lambda line: line.split(maxsplit=1)[1])
        position = end

print("Labels declarations, fields, includes, and 3 Gallery APIs passed")
