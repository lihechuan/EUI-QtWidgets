import os
import sys
import json
import subprocess
from pathlib import Path

executable, imports, destination = sys.argv[1:4]
selected = set(sys.argv[4:])
output = Path(destination)
output.mkdir(parents=True, exist_ok=True)
scenarios = [("default", {}, "", 156)]
scenarios += [(name, {"KIND": name}, "", 84) for name in ["portrait", "small", "svg"]]
scenarios += [("loading-" + str(time), {"LOADING_TIME": str(time)}, "-loading", 24)
              for time in [125, 375, 750]]
scenarios += [("error-text", {"ERROR_TEXT": "Failed to load a very long image URL\nTry another source"}, "0-error", 12),
              ("font", {"CUSTOM_FONT": "1"}, "-empty", 12)]
results = []
for name, settings, case_filter, count in scenarios:
    if selected and name not in selected:
        continue
    environment = os.environ.copy()
    for key, value in settings.items():
        environment["EUI_IMAGE_" + key] = value
    command = [executable, imports, str(output / name)]
    if case_filter:
        command.append(case_filter)
    with (output / (name + ".log")).open("w", encoding="utf-8") as log:
        result = subprocess.run(command, env=environment, stdout=log, stderr=subprocess.STDOUT)
    report = output / name / "report.json"
    samples = json.loads(report.read_text(encoding="utf-8")) if report.exists() else []
    results.append({"case": name, "exitCode": result.returncode,
                    "passed": sum(sample["matched"] for sample in samples),
                    "total": len(samples), "expected": count})
(output / "report.json").write_text(json.dumps(results, indent=2), encoding="utf-8")
print("Image variants:", sum(item["passed"] for item in results), "/",
      sum(item["total"] for item in results), "checks passed")
sys.exit(not results or any(item["exitCode"] != 0 or item["total"] != item["expected"] for item in results))
