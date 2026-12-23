"""Check the independent Widgets source inventory and documentation links."""

import json
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1]
catalog = json.loads((root / "example/data/catalog.json").read_text(encoding="utf-8"))
assert len(catalog) == 204
assert len({entry["name"] for entry in catalog}) == 204
for entry in catalog:
    header = root / "source" / entry["header"]
    assert header.is_file(), header
    assert (root / "source" / (entry["name"] + ".h")).is_file(), entry["name"]
    assert re.search(r"class " + entry["name"] + r"\s*:", header.read_text(encoding="utf-8")), entry["name"]

sources = [file for directory in ("source", "example", "cmake") for file in (root / directory).rglob("*") if file.suffix in {".h", ".cpp", ".py", ".md", ".txt", ".in"} and "thirdparty" not in file.parts]
for file in sources:
    text = file.read_text(encoding="utf-8")
    for index, line in enumerate(text.splitlines(), 1):
        assert line.rstrip() == line, f"Trailing whitespace: {file}:{index}"
    if file.suffix in {".cpp", ".h"}:
        assert not re.search(r"#include\s*[<\"](?:QQuick|QQml)", text), f"QML dependency: {file}"

for file in [root / "README.md", root / "CONTRIBUTING.md", *(root / "docs").rglob("*.md"),
             *(root / "validation").rglob("*.md")]:
    for target in re.findall(r"\]\(([^)]+)\)", file.read_text(encoding="utf-8")):
        if any(character.isspace() for character in target):
            continue
        if re.match(r"\w+://|mailto:|#", target):
            continue
        assert (file.parent / target.split("#")[0]).exists(), f"Broken link in {file}: {target}"
print(f"PASS: {len(catalog)} catalog entries, {len(sources)} independent source files, and documentation links")
