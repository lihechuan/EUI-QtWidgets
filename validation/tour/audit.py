import argparse
import hashlib
import json
from pathlib import Path

from PIL import Image, ImageChops


parser = argparse.ArgumentParser()
parser.add_argument("matrices", nargs="+", type=Path)
parser.add_argument("--output", required=True, type=Path)
parser.add_argument("--executables", type=Path)
args = parser.parse_args()
summaries = []
pairs = 0
image_failures = 0
sample_failures = 0
for matrix_path in args.matrices:
    rows = json.loads(matrix_path.read_text(encoding="utf-8-sig"))
    if isinstance(rows, dict):
        rows = [rows]
    for row in rows:
        report_path = Path(row["report"])
        report = json.loads(report_path.read_text(encoding="utf-8"))
        assert report["total"] == len(report["samples"]) == row["total"] == 140, report_path
        failed = [sample for sample in report["samples"] if not sample["matched"]]
        assert report["failures"] == len(failed), report_path
        assert row["exitCode"] == (1 if failed else 0), row
        if args.executables:
            executable = args.executables / f"qt{row['qt']}" / f"{row['target']}.exe"
            assert hashlib.sha256(executable.read_bytes()).hexdigest().upper() == row["executableSha256"].upper()
        pngs = list(report_path.parent.glob("*-reference.png"))
        assert len(pngs) == 140, report_path
        differences = []
        for sample in report["samples"]:
            reference_path = report_path.parent / f"{sample['case']}-reference.png"
            widgets_path = reference_path.with_name(reference_path.name.replace("-reference.png", "-widgets.png"))
            with Image.open(reference_path) as first, Image.open(widgets_path) as second:
                first = first.convert("RGBA")
                second = second.convert("RGBA")
                assert first.size == second.size, reference_path
                identical = first.tobytes() == second.tobytes()
                delta = ImageChops.difference(first, second)
                maximum = max(high for low, high in delta.getextrema())
                different = 0 if identical else sum(a != b for a, b in zip(first.getdata(), second.getdata()))
                assert different == sample["differentPixels"] and maximum == sample["maxDelta"], reference_path
                if different:
                    differences.append({"case": sample["case"], "differentRgbaPixels": different, "maxRgbaDelta": maximum,
                                        "bounds": delta.getbbox(alpha_only=False)})
                pairs += 1
                image_failures += not identical
        sample_failures += len(failed)
        summaries.append({"qt": row["qt"], "dpr": row["dpr"], "exitCode": row["exitCode"], "total": 140,
                          "nonmatchingSamples": len(failed), "differentRgbaPairs": len(differences),
                          "failedCases": [sample["case"] for sample in failed], "differences": differences,
                          "report": str(report_path), "executableSha256": row["executableSha256"]})
result = {"evidenceConsistent": True, "strictPassed": sample_failures == 0, "pairedImages": pairs,
          "differentRgbaPairs": image_failures, "nonmatchingSamples": sample_failures, "axes": summaries}
args.output.parent.mkdir(parents=True, exist_ok=True)
args.output.write_text(json.dumps(result, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
print(json.dumps({key: value for key, value in result.items() if key != "axes"}, ensure_ascii=False))
raise SystemExit(0 if result["strictPassed"] else 1)
