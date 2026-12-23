"""Build the public component audit from source and actual comparison reports."""

import argparse
import json
import re
from pathlib import Path


def audit(original, reports, qt6_reports):
    root = Path(__file__).resolve().parents[1]
    catalog = json.loads((root / "example/data/catalog.json").read_text(encoding="utf-8"))
    controls = original / "source/qt5/imports/eui/controls"
    qml = {path.stem: path for path in controls.rglob("*.qml") if "private" not in path.parts}
    headers = {path.stem: path for path in (original / "source").rglob("*.h")}
    results = json.loads(reports.read_text(encoding="utf-8")) if reports else []
    qt6_results = json.loads(qt6_reports.read_text(encoding="utf-8")) if qt6_reports else []
    rows = []
    for entry in catalog:
        name = entry["name"]
        source = qml.get(name) or headers.get(name)
        if source is None:
            raise ValueError(f"Original source missing: {name}")
        text = source.read_text(encoding="utf-8-sig")
        if source.suffix == ".qml":
            properties = re.findall(r"^    (?:readonly )?property\s+\w+\s+(\w+)", text, re.M)
            signals = re.findall(r"^    signal\s+(\w+)", text, re.M)
            functions = re.findall(r"^    function\s+(\w+)", text, re.M)
            parent = re.search(r"^([\w.]+)\s*\{", text, re.M)
        else:
            properties = re.findall(r"Q_PROPERTY(?:_AUTO)?\(\s*\w+\s*[, ]\s*(\w+)", text)
            signals = []
            functions = []
            parent = re.search(r"class\s+\w+\s*:\s*public\s+(\w+)", text)
        cases = [case for case in results if case["component"] == name]
        passed = sum(case["pass"] for case in cases)
        qt6_cases = [case for case in qt6_results if case["component"] == name]
        qt6_passed = sum(case["pass"] for case in qt6_cases)
        all_cases = cases + qt6_cases
        status = ("not-covered" if not all_cases else "sampled-pixels-match"
                  if all(case["pass"] for case in all_cases) else "differences")
        rows.append({
            "component": name,
            "group": entry["group"],
            "originalSource": source.relative_to(original).as_posix(),
            "originalBase": parent[1] if parent else None,
            "declaredProperties": properties,
            "declaredSignals": signals,
            "declaredFunctions": functions,
            "widgetsHeader": "source/" + entry["header"],
            "staticCases": len(cases),
            "staticPassed": passed,
            "staticQt6Cases": len(qt6_cases),
            "staticQt6Passed": qt6_passed,
            "staticStatus": status,
            "completeEquivalenceVerified": False,
        })
    destination = root / "validation/component-coverage.json"
    destination.write_text(json.dumps(rows, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    for chinese in (False, True):
        title = "全部公开组件对齐清单" if chinese else "Public component alignment inventory"
        explanation = (
            "点击组件名查看 C++ 声明。在 Gallery 中搜索同名组件即可运行示例。"
            f"此表覆盖 Gallery 的全部 {len(rows)} 个公开条目。属性清单记录本类型直接声明的属性，继承属性仍需沿原版基类核对。"
            "静态用例通过只表示列出的样本画面与尺寸通过，不能代替功能、动画、模型和全部高级属性验收。"
            if chinese else
            "Select a class name to read its C++ declaration. Search for the same name in the Gallery to run its examples. "
            f"This inventory covers all {len(rows)} public Gallery entries. Property lists contain declarations on each type. "
            "Inherited properties must also be checked against the original base. Passing sampled static cases does "
            "not verify complete behavior, animation, model, or advanced property equivalence."
        )
        navigation = ("[English](component-alignment.en.md) · [使用指南](guide.zh-CN.md)" if chinese else
                      "[简体中文](component-alignment.zh-CN.md) · [Usage guide](guide.en.md)")
        lines = ["# " + title, "", navigation, "", explanation, "",
                 "[JSON](../validation/component-coverage.json)", "",
                 ("Windows x64 / 软件渲染：Qt 5.15.2 使用 Microsoft YaHei UI；Qt 6.8.3（Basic）在 offscreen 环境回退到 Segoe UI。" if chinese else
                  "Windows x64 / software rendering: Qt 5.15.2 uses Microsoft YaHei UI; Qt 6.8.3 (Basic) falls back to Segoe UI in the offscreen environment."), "",
                 "| Component | Group | Original declarations | Qt 5 cases | Qt 6 cases | Status |",
                 "| --- | --- | ---: | ---: | ---: | --- |"]
        labels = {"not-covered": "尚无专用对照", "sampled-pixels-match": "样本通过，完整等价待验收", "differences": "样本仍有差异"}
        for row in rows:
            status = labels[row["staticStatus"]] if chinese else row["staticStatus"]
            component = f"[{row['component']}](../{row['widgetsHeader']})"
            lines.append(f"| {component} | {row['group']} | {len(row['declaredProperties'])} | "
                         f"{row['staticPassed']}/{row['staticCases']} | "
                         f"{row['staticQt6Passed']}/{row['staticQt6Cases']} | {status} |")
        path = root / "docs" / ("component-alignment.zh-CN.md" if chinese else "component-alignment.en.md")
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"Audited {len(rows)} components; {sum(row['staticCases'] > 0 for row in rows)} have dedicated static cases")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original", type=Path)
    parser.add_argument("--report", type=Path)
    parser.add_argument("--qt6-report", type=Path)
    arguments = parser.parse_args()
    audit(arguments.original.resolve(), arguments.report, arguments.qt6_report)
