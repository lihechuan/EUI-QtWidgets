import os
import sys
import json
import subprocess
from pathlib import Path

executable, imports, destination = sys.argv[1:4]
selected = set(sys.argv[4:])
output = Path(destination)
output.mkdir(parents=True, exist_ok=True)
scenarios = [("default", {}), ("narrow", {"WIDTH": "320"}),
             ("many", {"WIDTH": "320", "COUNT": "10"}),
             ("bottom", {"WIDTH": "320", "X": "260", "Y": "240"})]
scenarios += [(name, {"MUTATE": name}) for name in ["text", "source", "fill", "icon", "model", "resize", "move", "pending-close", "escape", "outside", "size", "shape", "theme", "move-text"]]
results = []
for name, settings in scenarios:
    if selected and name not in selected:
        continue
    environment = os.environ.copy()
    environment["EUI_AVATAR_GROUP_POPUP"] = "1"
    for key, value in settings.items():
        environment["EUI_AVATAR_GROUP_" + key] = value
    with (output / (name + ".log")).open("w", encoding="utf-8") as log:
        result = subprocess.run([executable, imports, str(output / name)], env=environment,
                                stdout=log, stderr=subprocess.STDOUT)
    report = output / name / "report.json"
    samples = json.loads(report.read_text(encoding="utf-8")) if report.exists() else []
    results.append({"case": name, "exitCode": result.returncode,
                    "passed": sum(sample["matched"] for sample in samples), "total": len(samples)})
(output / "report.json").write_text(json.dumps(results, indent=2), encoding="utf-8")
print("AvatarGroup popup:", sum(item["passed"] for item in results), "/",
      sum(item["total"] for item in results), "checks passed")
sys.exit(not results or any(item["exitCode"] != 0 or item["total"] != 24 for item in results))
