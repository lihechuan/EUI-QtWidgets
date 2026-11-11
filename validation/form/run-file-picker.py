import argparse
import json
import os
import subprocess
import sys
from pathlib import Path


parser = argparse.ArgumentParser(description="Run FilePicker/FolderPicker paired regressions")
parser.add_argument("--bin", required=True, type=Path)
parser.add_argument("--imports", required=True, type=Path)
parser.add_argument("--qt-bin", required=True, type=Path)
parser.add_argument("--output", required=True, type=Path)
args = parser.parse_args()
args.output.mkdir(parents=True, exist_ok=True)
environment = os.environ.copy()
environment.update(PATH=str(args.qt_bin.resolve()) + os.pathsep + environment.get("PATH", ""),
                   QT_QPA_PLATFORM="offscreen", QT_QPA_FONTDIR="C:/Windows/Fonts", QT_FONT_DPI="96",
                   QT_QUICK_BACKEND="software", QT_QUICK_CONTROLS_STYLE="Basic", QV4_FORCE_INTERPRETER="1",
                   QT_FORCE_STDERR_LOGGING="1")
creation_flags = subprocess.CREATE_NO_WINDOW if os.name == "nt" else 0
executable_suffix = ".exe" if os.name == "nt" else ""
rows = []


def save():
    (args.output / "summary.json").write_text(json.dumps({"matched": all(row["matched"] for row in rows),
                                                          "suites": rows}, indent=2) + "\n", encoding="utf-8")


def execute(target, name, arguments, expected, dpr="1", isolated_input=False, capture=False):
    folder = args.output / name
    folder.mkdir(parents=True, exist_ok=True)
    report_path = folder / "report.json"
    report_path.unlink(missing_ok=True)
    command = [str((args.bin / (target + executable_suffix)).resolve()), *map(str, arguments(folder))]
    if isolated_input:
        command = [sys.executable, str(Path(__file__).parents[1] / "rate/run-input.py"), *command]
    try:
        with (args.output / (name + ".log")).open("w", encoding="utf-8") as log:
            result = subprocess.run(command, env=environment | {"QT_SCALE_FACTOR": dpr}, stdout=log,
                                    stderr=subprocess.STDOUT, timeout=180, creationflags=creation_flags)
        exit_code = result.returncode
    except subprocess.TimeoutExpired:
        exit_code = None
    report = json.loads(report_path.read_text(encoding="utf-8")) if report_path.exists() else {}
    matched = exit_code == 0 and report.get("total") == expected and report.get("failures") == 0
    if capture:
        matched = matched and report.get("captureOnly") is True and len(report.get("samples", [])) == expected
    elif target == "file_picker_safety":
        matched = matched and report.get("matched") is True and report.get("invoked") is True
    else:
        samples = report.get("samples", []) + report.get("schema", [])
        matched = matched and len(samples) == expected and all(sample.get("matched") for sample in samples)
    if target == "file_picker_images":
        matched = matched and all(sample.get("differentPixels") == sample.get("maxDelta") == 0
                                  and sample.get("stateMatched") and sample.get("hintMatched")
                                  for sample in report.get("samples", []))
    if isolated_input:
        matched = matched and report.get("backendExitCodes") == {"reference": 0, "widgets": 0}
    row = {"suite": name, "exitCode": exit_code, "matched": matched, "total": report.get("total"),
           "failures": report.get("failures"), "report": str(report_path.resolve())}
    if not capture:
        rows.append(row)
        save()
    print(json.dumps(row), flush=True)
    return row, report


execute("file_picker", "behavior", lambda folder: [args.imports.resolve(), folder.resolve()], 138)
captures = {}
for backend in ["reference", "widgets"]:
    captures[backend] = execute("file_picker", "popup/" + backend,
                                lambda folder: [args.imports.resolve(), folder.resolve(), "open-", backend],
                                12, capture=True)
popup = args.output / "popup"
samples = []
first, second = captures["reference"], captures["widgets"]
if first[0]["matched"] and second[0]["matched"]:
    for reference, widgets in zip(first[1]["samples"], second[1]["samples"], strict=True):
        matched = reference["case"] == widgets["case"] and all(
            reference["reference" + suffix] == widgets["widgets" + suffix]
            for suffix in ["", "Events", "Counts", "Returns"])
        samples.append({"case": reference["case"], "matched": matched,
                        "reference": reference["reference"], "widgets": widgets["widgets"],
                        "referenceEvents": reference["referenceEvents"], "widgetsEvents": widgets["widgetsEvents"],
                        "referenceCounts": reference["referenceCounts"], "widgetsCounts": widgets["widgetsCounts"],
                        "referenceReturns": reference["referenceReturns"], "widgetsReturns": widgets["widgetsReturns"]})
failures = sum(not sample["matched"] for sample in samples)
popup_report = {"total": len(samples), "failures": failures,
                "backendExitCodes": {backend: data[0]["exitCode"] for backend, data in captures.items()},
                "samples": samples}
(popup / "report.json").write_text(json.dumps(popup_report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
rows.append({"suite": "popup", "matched": all(data[0]["matched"] for data in captures.values())
             and len(samples) == 12 and failures == 0, "total": len(samples), "failures": failures,
             "backendExitCodes": popup_report["backendExitCodes"], "report": str((popup / "report.json").resolve())})
save()

for dpr in ["1", "1.25", "1.5", "2"]:
    execute("file_picker_images", "images-dpr" + dpr,
            lambda folder: [args.imports.resolve(), folder.resolve()], 72, dpr)
    execute("input_clear", "input-dpr" + dpr,
            lambda folder: [args.imports.resolve(), folder.resolve()], 16, dpr, isolated_input=True)

for mode in ["value-delete", "value-replace", "clear-delete", "clear-replace", "accept-delete", "accept-replace",
             "path-delete", "reject-delete", "picked-delete", "selected-delete", "mode-delete", "folder-delete",
             "multiple-delete", "title-delete", "filters-delete", "error-delete", "dialog-delete"]:
    execute("file_picker_safety", "safety-" + mode, lambda folder: [folder.resolve(), mode], 1)

raise SystemExit(0 if len(rows) == 27 and all(row["matched"] for row in rows) else 1)
