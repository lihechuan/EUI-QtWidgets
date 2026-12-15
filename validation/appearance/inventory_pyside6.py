"""Compare the installed EUI-PySide6 library with a Qt 6 default-state inventory."""

import argparse
from collections import Counter
import json
import os
from pathlib import Path
import sys

os.environ.update(
    QT_QPA_PLATFORM="offscreen",
    QT_QUICK_BACKEND="software",
    QT_SCALE_FACTOR="1",
    QT_QUICK_CONTROLS_STYLE="Basic",
    QV4_FORCE_INTERPRETER="1",
)
if sys.platform == "win32":
    os.environ["QT_QPA_FONTDIR"] = str(Path(os.environ["WINDIR"]) / "Fonts")

from PIL import Image, ImageChops
from PySide6.QtCore import QLocale, QObject, QPoint, Qt, QUrl, qVersion
from PySide6.QtGui import QImage
from PySide6.QtQml import QQmlComponent, QQmlEngine
from PySide6.QtQuick import QQuickItem, QQuickView
from PySide6.QtTest import QSignalSpy, QTest
from PySide6.QtWidgets import QApplication

from eui import initialize


def compare_pixels(original, actual):
    size = original.width(), original.height()
    converted = [img.convertToFormat(QImage.Format_RGBA8888) for img in (original, actual)]
    images = [Image.frombytes("RGBA", size, bytes(img.constBits())) for img in converted]
    red, green, blue, alpha = ImageChops.difference(*images).split()
    maximum = ImageChops.lighter(ImageChops.lighter(red, green), ImageChops.lighter(blue, alpha))
    return size[0] * size[1] - maximum.histogram()[0], maximum.getextrema()[1]


def capture(view, row, directory, output):
    name, dark = row["component"], row["dark"]
    prefix = name + ("-dark" if dark else "-light")
    result = dict(component=name, dark=dark, widgetsStatus=row["status"])
    if row["status"] in ("fixture-required", "nonvisual-fixture-required"):
        return dict(result, status=row["status"], referenceError=row.get("referenceError", ""))
    original = QImage(str(directory / (prefix + "-original.png")))
    if original.isNull():
        raise OSError(f"{prefix}: missing reference image")
    background = "#141414" if dark else "#ffffff"
    qml = (
        f"import QtQuick 2.15\nimport EUI 1.0\nRectangle {{ width:640;height:480;color:'{background}';"
        f"Component.onCompleted:ETheme.setDark({str(dark).lower()}); {name} {{ objectName:'reference'; }} }}"
    )
    component = QQmlComponent(view.engine())
    component.setData(qml.encode(), QUrl())
    root = component.create()
    if root is None:
        return dict(result, status="error", detail=component.errorString())
    view.setContent(QUrl(), component, root)
    view.resize(640, 480)
    item = root.findChild(QQuickItem, "reference")
    if item is None:
        return dict(result, status="error", detail="Expected a visual PySide6 item")
    width, height = item.implicitWidth(), item.implicitHeight()
    geometry = width == row["referenceWidth"] and height == row["referenceHeight"]
    if row.get("animationTimeMs") == 0:
        if name == "EBorderBeam":
            item.setProperty("running", False)
        elif name == "ELoading":
            for child in item.findChildren(QObject):
                if child.inherits("QQuickNumberAnimation"):
                    child.setProperty("running", False)
            if item.property("angle") != 0:
                raise RuntimeError("Loading reference moved before the first frame")
    item.setX(20)
    item.setY(20)
    item.setWidth(original.width())
    item.setHeight(original.height())
    view.show()
    QTest.mouseMove(view, QPoint(630, 470))
    QTest.qWait(50)
    grab = root.grabToImage()
    if not grab or (grab.image().isNull() and not QSignalSpy(grab.ready).wait(1000)):
        return dict(result, status="error", detail="PySide6 capture timed out")
    actual = grab.image().copy(20, 20, original.width(), original.height())
    if not actual.save(str(output / (prefix + "-pyside.png"))):
        raise OSError(f"{prefix}: cannot write PySide6 image")
    count, largest = compare_pixels(original, actual)
    status = "match" if geometry and count == 0 else "different"
    if count and geometry:
        if name == "ECaptcha":
            status = "random-content-review"
        elif name in ("EBorderBeam", "ELoading") and "animationTimeMs" not in row:
            status = "animation-frame-review"
    return dict(
        result,
        status=status,
        differentPixels=count,
        maxChannelDelta=largest,
        implicitSizeMatches=geometry,
        referenceWidth=row["referenceWidth"],
        referenceHeight=row["referenceHeight"],
        pysideWidth=width,
        pysideHeight=height,
        cropWidth=original.width(),
        cropHeight=original.height(),
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path, help="Qt 6 eui_appearance_inventory output directory")
    parser.add_argument("output", type=Path, help="directory for Python images and JSON report")
    args = parser.parse_args()
    rows = json.loads((args.directory / "inventory.json").read_text(encoding="utf-8"))
    if not rows:
        parser.error("inventory has no entries")
    keys = {(r["component"], r["dark"]) for r in rows}
    if len(keys) != len(rows) or any((name, not dark) not in keys for name, dark in keys):
        parser.error("expected one inventory entry per component in each theme")
    if any(row.get("qtVersion", qVersion()) != qVersion() for row in rows):
        parser.error(f"generate a reference inventory with Qt {qVersion()} before replaying")
    if any("qtVersion" not in row for row in rows):
        print(
            "Reference inventory omits its Qt version. Check the Qt kit used to produce it.", file=sys.stderr
        )
    args.output.mkdir(parents=True, exist_ok=True)
    app = QApplication([sys.argv[0]])
    QLocale.setDefault(QLocale(QLocale.English, QLocale.UnitedStates))
    app.setStyle("Fusion")
    engine = QQmlEngine()
    view = QQuickView(engine, None)
    view.setFlags(Qt.Window | Qt.FramelessWindowHint)
    initialize(engine, language="en")
    results = [capture(view, row, args.directory, args.output) for row in rows]
    summary = Counter(row["status"] for row in results)
    report = dict(
        qtVersion=qVersion(), locale="en_US", settleMilliseconds=50, summary=dict(summary), results=results
    )
    path = args.output / "inventory-pyside.json"
    path.write_text(json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(f"{len(results)} entries: {dict(summary)}. Report: {path}")
    return int(bool(summary["different"] or summary["error"]))


if __name__ == "__main__":
    sys.exit(main())
