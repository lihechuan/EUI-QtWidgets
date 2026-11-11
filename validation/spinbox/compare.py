import json
import os
import subprocess
import sys
from pathlib import Path


executable, imports, destination = map(Path, sys.argv[1:4])
destination.mkdir(parents=True, exist_ok=True)
for backend in ("reference", "widgets"):
    folder = destination / backend
    result = subprocess.run(
        [str(executable), str(imports), str(folder), "behavior-" + backend],
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        env=os.environ,
    )
    (destination / (backend + ".log")).write_bytes(result.stdout)
    if result.returncode:
        raise SystemExit(result.returncode)

reference = json.loads((destination / "reference/report.json").read_text())
widgets = json.loads((destination / "widgets/report.json").read_text())
samples = []
for expected, actual in zip(reference["samples"], widgets["samples"], strict=True):
    assert expected["case"] == actual["case"]
    samples.append(
        {
            "case": expected["case"],
            "matched": expected["reference"] == actual["widgets"],
            "reference": expected["reference"],
            "widgets": actual["widgets"],
        }
    )
failures = sum(not row["matched"] for row in samples)
(destination / "report.json").write_text(
    json.dumps({"total": len(samples), "failures": failures, "samples": samples}, indent=2)
)
print(f"{failures}/{len(samples)} failed")
raise SystemExit(bool(failures))
