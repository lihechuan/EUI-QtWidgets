import hashlib
import json
from pathlib import Path

from PIL import Image


def read(path):
    return json.loads(path.read_text(encoding="utf-8"))


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


root = Path(__file__).resolve().parents[2]
build = root / "build"
phase = "final-main4"
provenance = read(build / "labels-main4/provenance.json")
reports = []
png_pairs = 0
checks = 0
missing_wrapper_exits = []
variants = (
    ("", "labels_parity", 360, "samples", True),
    ("-types", "labels_target_types", 48, "samples", True),
    ("-inherited", "labels_inherited", 18, "samples", True),
    ("-timeline", "labels_timeline", 37, "frames", True),
    ("-behavior", "labels_behavior", 29, "checks", False),
    ("-lifecycle", "labels_lifecycle", 12, "samples", False),
    ("-padding", "labels_padding", 24, "checks", False),
    ("-input", "labels_input", 30, "checks", False),
)
for qt in (5, 6):
    outcomes = read(build / f"labels-{phase}-qt{qt}-outcomes.json")
    assert len(outcomes) == 9 and all(row["qt"] == qt for row in outcomes), outcomes
    for row in outcomes:
        if row["exitCode"] is None:
            assert row["target"] == "labels_parity" and row["phase"] == phase, row
            missing_wrapper_exits.append(row)
        else:
            assert row["exitCode"] == 0, row
    assert {row["target"] for row in outcomes} == {row[1] for row in variants} | {"labels_safety"}
    for suffix, target, expected, collection, pixels in variants:
        tag = phase + suffix
        matrix = read(build / f"labels-{tag}-qt{qt}-matrix.json")
        assert len(matrix) == 4 and {row["expectedDpr"] for row in matrix} == {1, 1.25, 1.5, 2}, matrix
        assert all(row["exitCode"] == 0 and row["reportExists"] and row["total"] == expected
                   and row["failures"] == 0 and row["failedStates"] == 0 for row in matrix), matrix
        for dpr in ("1", "1.25", "1.5", "2"):
            directory = build / f"labels-{tag}-qt{qt}-dpr{dpr}"
            report = read(directory / "report.json")
            assert report["total"] == expected and report["failures"] == 0, directory
            assert report["dpr"] == float(dpr) and report["qtVersion"].startswith(f"{qt}."), directory
            rows = report[collection]
            assert len(rows) == expected - (target == "labels_timeline"), directory
            assert all(row["passed"] and row.get("statePassed", True) for row in rows), directory
            if target == "labels_timeline":
                assert report["animated"] and report["referenceChanges"] >= 6 and report["widgetsChanges"] >= 6
                assert {row["case"] for row in rows} == {"fill", "clear", "fixed", "retarget", "focus-in", "focus-out"}
                for scenario in {row["case"] for row in rows}:
                    frames = [row for row in rows if row["case"] == scenario]
                    assert [row["time"] for row in frames] == [0, 30, 60, 90, 120, 180]
                    assert all(row["captureEnded"] >= row["captureStarted"] >= row["time"] for row in frames)
            if pixels:
                assert report.get("imageTolerance", 0) == 0
                assert all(row["differentPixels"] == 0 and row["maxRgbaDelta"] == 0 for row in rows), directory
                size = (352, 192) if target == "labels_timeline" else (420, 252)
                physical = tuple(round(value * float(dpr)) for value in size)
                images = list(directory.glob("*-reference.png"))
                assert len(images) == len(rows), directory
                for source in images:
                    widgets = source.with_name(source.name.replace("-reference.png", "-widgets.png"))
                    with Image.open(source) as first, Image.open(widgets) as second:
                        first = first.convert("RGBA")
                        second = second.convert("RGBA")
                        assert first.size == second.size == physical, source
                        assert first.tobytes() == second.tobytes(), source
                    png_pairs += 1
            reports.append({"qt": qt, "dpr": float(dpr), "target": target, "checks": expected,
                            "exactRgbaPngPairs": len(rows) if pixels else 0, "report": str(directory / "report.json")})
            checks += expected
    safety = read(build / f"labels-safety-{phase}-qt{qt}-matrix.json")
    assert len(safety) == 17 and len({row["case"] for row in safety}) == 17
    assert all(row["qt"] == qt and row["passed"] and row["exitCode"] == 0 and row["reportExists"] for row in safety)
    for row in safety:
        case = read(Path(row["report"]))
        assert case["case"] == row["case"] and case["passed"] and case["failures"] == 0 and case["total"] == 1
    checks += len(safety)
    for name, expected_sha in provenance["executables"][str(qt)].items():
        assert sha(build / f"labels-verified-qt{qt}/{name}.exe") == expected_sha, name

for record in provenance["libraries"]:
    assert sha(Path(record["library"])) == record["sha256"], record
for record in provenance["referenceQml"]:
    assert record["matchesOriginalBody"] and sha(Path(record["path"])) == record["sha256"]
    assert sha(Path(record["sourcePath"])) == record["sourceSha256"]
for path, expected_sha in provenance["sources"].items():
    if path.replace("\\", "/").startswith("validation/labels/") and path.endswith(".cpp"):
        assert sha(root / path) == expected_sha, path
controls = (root / "source/controls/form/EFormControls.cpp").read_text(encoding="utf-8")
header = (root / "source/controls/form/EFormControls.h").read_text(encoding="utf-8")
fields = (root / "source/controls/form/EFormFields.cpp").read_text(encoding="utf-8")
scopes = {
    "labelsCpp": controls[controls.index("namespace\n{\nthread_local const QMouseEvent *forwardedLabelEvent"):],
    "labelsHeader": header[header.index("class ELabel :"):header.index("class ETextEditor :")],
    "textAreaCpp": fields[fields.index("ETextArea::ETextArea"):fields.index("\nnamespace\n{\nclass RateAccessible")],
}
for name, contents in scopes.items():
    assert hashlib.sha256(contents.encode()).hexdigest() == provenance["ownedScopes"][name], name

assert png_pairs == 3696 and checks == 4498, (png_pairs, checks)
summary = {"batch": "main4", "checks": checks, "reportCount": len(reports) + 34,
           "exactRgbaPngPairs": png_pairs, "allNativeExitCodesZero": True, "reports": reports,
           "missingPhaseWrapperExitCodes": missing_wrapper_exits,
           "orchestrationRaw": read(build / "labels-main4/orchestration-raw.json"),
           "safetyChecks": 34, "provenance": str(build / "labels-main4/provenance.json")}
(build / "labels-main4-independent-audit.json").write_text(json.dumps(summary, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
print(json.dumps({"checks": checks, "reports": len(reports) + 34, "exactRgbaPngPairs": png_pairs,
                  "allNativeExitCodesZero": True, "missingPhaseWrapperExitCodes": len(missing_wrapper_exits)}))
