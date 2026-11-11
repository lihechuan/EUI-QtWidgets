import json
import os
import subprocess
import sys
from pathlib import Path


qt, phase = int(sys.argv[1]), sys.argv[2]
prefix = sys.argv[3] if len(sys.argv) > 3 else "input-group-main5"
target = sys.argv[4] if len(sys.argv) > 4 else "input_group_input"
dpr = sys.argv[5] if len(sys.argv) > 5 else "1"
root = Path(__file__).resolve().parents[3]
sdk = Path("D:/application/qt/5.15.2/msvc2019_64" if qt == 5 else "D:/code/EUI/build/doc-refresh/qt6-sdk/6.8.3/msvc2022_64")
environment = os.environ.copy()
environment.update(PATH=str(sdk / "bin") + ";" + environment["PATH"], QT_PLUGIN_PATH=str(sdk / "plugins"),
                   QT_QPA_PLATFORM="offscreen", QT_QPA_FONTDIR=os.environ["WINDIR"] + "/Fonts", QT_FONT_DPI="96",
                   QT_SCALE_FACTOR=dpr, QT_QUICK_BACKEND="software", QT_QUICK_CONTROLS_STYLE="Basic",
                   QV4_FORCE_INTERPRETER="1", QT_FORCE_STDERR_LOGGING="1")
output = root / f"build/input-group-input-{phase}-dpr{dpr}-qt{qt}"
output.mkdir(parents=True, exist_ok=True)
reports = {}
processes = []
for backend in ("reference", "widgets"):
    folder = output / backend
    result = subprocess.run([str(root / f"build/{prefix}-qt{qt}/{target}.exe"),
                             f"D:/code/EUI/build/doc-refresh/qt{qt}/bin", str(folder), backend],
                            capture_output=True, env=environment, creationflags=0x08000000)
    (output / f"{backend}.log").write_bytes(result.stdout + result.stderr)
    processes.append({"backend": backend, "exitCode": result.returncode, "reportExists": (folder / "report.json").exists()})
    assert result.returncode == 0 and (folder / "report.json").exists(), processes[-1]
    reports[backend] = json.loads((folder / "report.json").read_text(encoding="utf-8"))
    assert reports[backend]["total"] == 96 and reports[backend]["dpr"] == float(dpr), backend
checks = []
for source, widgets in zip(reports["reference"]["actions"], reports["widgets"]["actions"], strict=True):
    assert source["case"] == widgets["case"]
    checks.append({"case": source["case"], "passed": source == widgets, "reference": source, "widgets": widgets})
failed = sum(not entry["passed"] for entry in checks)
result = {"qt": qt, "dpr": float(dpr), "total": len(checks), "failures": failed, "checks": checks, "processes": processes}
(output / "report.json").write_text(json.dumps(result, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
print(f"Qt{qt} DPR{dpr}: {len(checks) - failed}/{len(checks)}, native exits {[row['exitCode'] for row in processes]}")
raise SystemExit(bool(failed))
