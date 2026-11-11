import os
import sys
import json
import subprocess
from pathlib import Path

executable, imports, destination = sys.argv[1:]
output = Path(destination)
output.mkdir(parents=True, exist_ok=True)
results = []
for name, text in [("multiline", "A\nB"), ("chinese", "头像"),
                   ("long", "Long avatar text"), ("rich", "<b>EU</b>"),
                   ('rich-color', '<font color="#e08050">EU</font>'),
                   ("empty", ""), ("blank-line", "A\n\nB")]:
    environment = os.environ.copy()
    environment["EUI_AVATAR_TEXT"] = text
    with (output / (name + ".log")).open("w", encoding="utf-8") as log:
        result = subprocess.run([executable, imports, str(output / name)],
                                env=environment, stdout=log, stderr=subprocess.STDOUT)
    report = output / name / "report.json"
    samples = json.loads(report.read_text(encoding="utf-8")) if report.exists() else []
    results.append({"case": name, "exitCode": result.returncode,
                    "passed": sum(sample["matched"] for sample in samples),
                    "total": len(samples)})
(output / "report.json").write_text(json.dumps(results, indent=2), encoding="utf-8")
print("Avatar text:", sum(item["passed"] for item in results), "/",
      sum(item["total"] for item in results), "checks passed")
sys.exit(any(item["exitCode"] != 0 or item["total"] != 12 for item in results))
