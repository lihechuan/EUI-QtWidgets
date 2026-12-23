import argparse
import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path


parser = argparse.ArgumentParser()
parser.add_argument("--executable", type=Path, required=True)
parser.add_argument("--qt-bin", type=Path, required=True)
parser.add_argument("--imports", type=Path, required=True)
parser.add_argument("--output", type=Path, required=True)
parser.add_argument("--extension-executable", type=Path)
arguments = parser.parse_args()
arguments.output.mkdir(parents=True, exist_ok=True)
environment = os.environ.copy()
environment["PATH"] = str(arguments.qt_bin) + os.pathsep + environment["PATH"]
environment.pop("SPINBOX_CASES", None)
safety_cases = (
    "parser-delete", "parser-delete-throw", "formatter-delete", "formatter-delete-throw",
    "parser-replace", "formatter-replace", "changed-delete", "business-delete", "step-delete",
    "parser-reenter", "formatter-reenter", "clear-delete", "clear-delete-throw", "clear-reenter",
    "rejected-delete", "formatting-failed-delete", "window-enter-delete", "window-blur-delete",
    "window-editing-delete",
    "rejected-reenter", "business-reenter",
    "slot-hide-delete-later-owner", "slot-hide-delete-later-self",
    "slot-hide-reenter-clear", "slot-show-reenter-other", "slot-suffix-hide-delete-later-owner",
    "slot-move", "slot-property-delete-owner", "slot-property-delete-self",
    "slot-parent-delete-later-owner", "slot-parent-delete-later-self",
    "slot-show-delete-later-owner", "slot-show-delete-later-self",
    "slot-suffix-parent-delete-later-owner", "slot-suffix-parent-delete-later-self",
    "slot-suffix-show-delete-later-owner", "slot-suffix-show-delete-later-self",
)
limitation_cases = (
    "slot-parent-delete-owner", "slot-show-delete-owner", "slot-parent-delete-self", "slot-show-delete-self",
    "native-parent-delete-owner", "native-show-delete-owner", "native-parent-delete-self", "native-show-delete-self",
    "slot-hide-delete-self", "native-hide-delete-self",
    "slot-hide-delete-owner", "slot-suffix-hide-delete-owner", "native-hide-delete-owner",
)
results = []
limitations = []
for scale in ("1", "1.25", "1.5", "2"):
    environment["QT_SCALE_FACTOR"] = scale
    folder = arguments.output / ("dpr" + scale)
    folder.mkdir(parents=True, exist_ok=True)
    commands = [
        ("behavior", [sys.executable, str(Path(__file__).with_name("compare.py")),
                      str(arguments.executable), str(arguments.imports), str(folder / "behavior")]),
        ("appearance", [str(arguments.executable), str(arguments.imports), str(folder / "appearance"), "appearance"]),
    ]
    if arguments.extension_executable:
        commands.extend([
            ("extensions-behavior", [sys.executable, str(Path(__file__).with_name("compare.py")),
                                    str(arguments.extension_executable), str(arguments.imports),
                                    str(folder / "extensions-behavior")]),
            ("extensions-appearance", [str(arguments.extension_executable), str(arguments.imports),
                                      str(folder / "extensions-appearance"), "appearance"]),
        ])
    commands.extend(("safety/" + case, [str(arguments.executable), str(arguments.imports),
                                      str(folder / "safety" / case), "safety", case]) for case in safety_cases)
    if scale == "1":
        commands.extend(("native-limitations/" + case, [str(arguments.executable), str(arguments.imports),
                            str(folder / "native-limitations" / case), "safety", case]) for case in limitation_cases)
    for name, command in commands:
        report_path = folder / name / "report.json"
        report_path.unlink(missing_ok=True)
        result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=environment)
        log = folder / (name.replace("/", "-") + ".log")
        log.write_bytes(result.stdout)
        report = json.loads(report_path.read_text()) if report_path.exists() else {}
        # A process can crash during teardown after writing a successful report.
        failures = max(report.get("failures", 1), int(result.returncode != 0))
        row = {"dpr": scale, "suite": name, "exitCode": result.returncode,
               "total": report.get("total", 0), "failures": failures,
               "report": str(report_path),
               "failedCases": [row for row in report.get("samples", []) if not row["matched"]]}
        (limitations if name.startswith("native-limitations/") else results).append(row)
        outcome = f"{failures}/{row['total']} failed" if report else "no report"
        print(f"DPR {scale} {name}: {outcome}, exit {result.returncode}", flush=True)
reference = arguments.imports / "EUI/controls/form/ESpinBox.qml"
summary = {"executable": str(arguments.executable), "reference": str(reference),
           "referenceSha256": hashlib.sha256(reference.read_bytes()).hexdigest(),
           "total": sum(row["total"] for row in results),
           "failures": sum(row["failures"] for row in results), "results": results, "nativeLimitations": limitations}
(arguments.output / "summary.json").write_text(json.dumps(summary, indent=2))
raise SystemExit(bool(summary["failures"]))
