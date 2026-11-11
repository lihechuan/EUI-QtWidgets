import hashlib
import json
import re
import sys
from pathlib import Path

original, widgets, output = map(Path, sys.argv[1:])
original_font = original / "source/qt5/imports/eui/font"
widgets_font = widgets / "assets/font"


def hashes(root):
    return {p.relative_to(root).as_posix(): hashlib.sha256(p.read_bytes()).hexdigest()
            for p in root.rglob("*") if p.is_file()}


def icons(path):
    return dict(re.findall(r"^\s*(\w+)\s*=\s*(0x[0-9a-fA-F]+)", path.read_text(encoding="utf-8-sig"), re.M))


a, b = hashes(original_font), hashes(widgets_font)
x, y = icons(original / "source/enum/EIcons.h"), icons(widgets / "source/EIcons.h")
checks = {"resources": bool(a) and a == b, "enum": bool(x) and x == y}
result = {"total": len(checks), "failures": sum(not passed for passed in checks.values()),
          "resourceCount": len(a), "enumCount": len(x), "checks": checks}
output.mkdir(parents=True, exist_ok=True)
(output / "report.json").write_text(json.dumps(result, indent=2) + "\n", encoding="utf-8")
print(json.dumps(result))
raise SystemExit(bool(result["failures"]))
