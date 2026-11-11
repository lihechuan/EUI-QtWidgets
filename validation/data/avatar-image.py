import os
import sys
import json
import subprocess
from pathlib import Path

executable, imports, destination = sys.argv[1:]
output = Path(destination)
output.mkdir(parents=True, exist_ok=True)
results = []
for kind in ["small", "portrait", "svg", "data", "data-percent", "qrc"]:
    environment = os.environ.copy()
    environment["EUI_AVATAR_IMAGE_KIND"] = kind
    with (output / (kind + ".log")).open("w", encoding="utf-8") as log:
        result = subprocess.run([executable, imports, str(output / kind), "-image"],
                                env=environment, stdout=log, stderr=subprocess.STDOUT)
    report = output / kind / "report.json"
    samples = json.loads(report.read_text(encoding="utf-8")) if report.exists() else []
    results.append({"case": kind, "exitCode": result.returncode,
                    "passed": sum(sample["matched"] for sample in samples),
                    "total": len(samples)})
(output / "report.json").write_text(json.dumps(results, indent=2), encoding="utf-8")
print("Avatar image:", sum(item["passed"] for item in results), "/",
      sum(item["total"] for item in results), "checks passed")
sys.exit(any(item["exitCode"] != 0 or item["total"] != 72 for item in results))
