import argparse
import json
import os
import subprocess
import sys
from pathlib import Path


parser = argparse.ArgumentParser(description="Run ERate paired regressions against a matching Widgets build")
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


def execute(target, name, arguments, scale="1", paired_input=False):
    folder = args.output / name
    folder.mkdir(parents=True, exist_ok=True)
    report = folder / "report.json"
    report.unlink(missing_ok=True)
    executable = (args.bin / (target + executable_suffix)).resolve()
    command = [str(executable), *map(str, arguments(folder))]
    if paired_input:
        command = [sys.executable, str(Path(__file__).with_name("run-input.py")), *command]
    env = environment | {"QT_SCALE_FACTOR": scale}
    try:
        with (args.output / (name + ".log")).open("w", encoding="utf-8") as output:
            result = subprocess.run(command, env=env, stdout=output, stderr=subprocess.STDOUT,
                                    timeout=180, creationflags=creation_flags)
        exit_code = result.returncode
    except subprocess.TimeoutExpired:
        exit_code = None
    data = json.loads(report.read_text(encoding="utf-8")) if report.exists() else {}
    total = data.get("total")
    failures = data.get("failures")
    matched = exit_code == 0 and isinstance(total, int) and total > 0 and failures == 0
    if target == "rate_images":
        matched = matched and all(sample["matched"] and sample["differentPixels"] == 0 and sample["maxDelta"] == 0
                                  for sample in data.get("samples", [])) and len(data.get("samples", [])) == total
    if paired_input:
        matched = matched and data.get("backendExitCodes") == {"reference": 0, "widgets": 0}
    row = {"suite": name, "exitCode": exit_code, "matched": matched, "total": total,
           "failures": failures, "report": str(report.resolve())}
    rows.append(row)
    (args.output / "summary.json").write_text(json.dumps({"matched": all(row["matched"] for row in rows),
                                                          "suites": rows}, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(row), flush=True)


for dpr in ["1", "1.25", "1.5", "2"]:
    for target in ["rate_behavior", "rate_images", "rate_input"]:
        execute(target, f"{target}-dpr{dpr}", lambda folder: [args.imports.resolve(), folder.resolve()], dpr,
                paired_input=target == "rate_input")

for target in ["rate_accessibility", "rate_enum_properties", "rate_overflow"]:
    execute(target, target, lambda folder: [args.imports.resolve(), folder.resolve()]
            if target != "rate_enum_properties" else [folder.resolve()])

for mode in ["normal", "size-delete", "size-replace", "max-delete", "max-replace", "value-delete", "rating-delete",
             "rated-delete", "value-reenter", "rating-reenter", "normalize-delete", "overflow-delete",
             "accessible-value-delete", "accessible-value-reenter", "accessible-increase-delete",
             "accessible-increase-reenter", "mouse-delete", "mouse-parent-delete"]:
    execute("rate_safety", "safety-" + mode, lambda folder: [folder.resolve(), mode])

raise SystemExit(0 if all(row["matched"] for row in rows) else 1)
