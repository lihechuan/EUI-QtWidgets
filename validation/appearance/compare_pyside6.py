"""Replay the native appearance matrix using the installed EUI-PySide6 library."""

import argparse
import json
import os
import sys
from pathlib import Path

os.environ["QT_QPA_PLATFORM"] = "offscreen"
os.environ["QT_QUICK_BACKEND"] = "software"
os.environ["QT_QUICK_CONTROLS_STYLE"] = "Basic"
os.environ["QT_SCALE_FACTOR"] = "1"
os.environ["QV4_FORCE_INTERPRETER"] = "1"
if sys.platform == "win32":
    os.environ["QT_QPA_FONTDIR"] = str(Path(os.environ["WINDIR"]) / "Fonts")

from PySide6.QtCore import QPoint, QSizeF, Qt, QUrl, qVersion
from PySide6.QtGui import QCursor, QImage
from PySide6.QtQml import QQmlComponent
from PySide6.QtQuick import QQuickItem, QQuickView
from PySide6.QtTest import QSignalSpy, QTest
from PySide6.QtWidgets import QApplication

from eui import initialize


def replay(view, case, directory):
    name, state = case["component"], case["state"]
    prefix = "-".join((name, "dark" if case["dark"] else "light", case["variant"], state))
    pointer = QPoint(30, 30)
    outside = QPoint(380, 280)
    position = pointer if state in ("hover", "pressed") else outside
    QCursor.setPos(view.mapToGlobal(position))
    component = QQmlComponent(view.engine())
    component.setData(case["qml"].encode(), QUrl())
    root = component.create()
    if root is None:
        raise RuntimeError(f"{prefix}: {component.errorString()}")
    view.setContent(QUrl(), component, root)
    view.resize(QSizeF(root.width(), root.height()).toSize())
    view.show()
    item = root.findChild(QQuickItem, "reference")
    item.setProperty("hoverEnabled", True)
    QTest.mouseMove(view, position)
    if state == "pressed":
        QTest.mousePress(view, Qt.LeftButton, Qt.NoModifier, pointer)
        if name == "EInput":
            view.requestActivate()
            item.forceActiveFocus()
            item.setProperty("cursorPosition", 0)
    QTest.qWait(case["settleMs"])
    capture = root.grabToImage()
    if not capture or (capture.image().isNull() and not QSignalSpy(capture.ready).wait(2000)):
        raise RuntimeError(f"{prefix}: capture timed out")
    margin = case["captureMargin"]
    position = item.position().toPoint()
    size = QSizeF(item.width(), item.height()).toSize()
    actual = (
        capture.image()
        .copy(
            position.x() - margin,
            position.y() - margin,
            size.width() + 2 * margin,
            size.height() + 2 * margin,
        )
        .convertToFormat(QImage.Format_ARGB32)
    )
    expected = QImage(str(directory / f"{prefix}-original.png"))
    if expected.isNull():
        raise RuntimeError(f"{prefix}: missing reference image")
    pixels = actual == expected.convertToFormat(QImage.Format_ARGB32)
    width = item.width() if name == "EIcon" else item.implicitWidth()
    geometry = width == case["originalWidth"] and item.implicitHeight() == case["originalHeight"]
    interaction = all(bool(item.property(key)) == case[key] for key in ("hovered", "pressed"))
    if state == "pressed":
        QCursor.setPos(view.mapToGlobal(outside))
        QTest.mouseRelease(view, Qt.LeftButton, Qt.NoModifier, outside)
    if not pixels and not actual.save(str(directory / f"{prefix}-pyside6.png")):
        raise OSError(f"{prefix}: cannot save comparison image")
    return dict(
        case=prefix,
        pixels=pixels,
        geometry=geometry,
        interaction=interaction,
        widgets=case["pass"],
        passed=pixels and geometry and interaction and case["pass"],
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path, help="Qt 6 eui_appearance_parity output directory")
    args = parser.parse_args()
    cases = json.loads((args.directory / "report.json").read_text(encoding="utf-8"))
    if not cases or any(case.get("qtVersion") != qVersion() for case in cases):
        parser.error(f"generate a reference report with Qt {qVersion()} before replaying")
    app = QApplication([sys.argv[0]])
    app.setStyle("Fusion")
    view = QQuickView()
    initialize(view.engine(), language="en")
    results = [replay(view, case, args.directory) for case in cases]
    report = args.directory / "pyside6-report.json"
    report.write_text(json.dumps(results, indent=2) + "\n", encoding="utf-8")
    passed = sum(row["passed"] for row in results)
    print(f"Three-edition appearance: {passed}/{len(results)} cases match. Report: {report}")
    return 0 if passed == len(results) else 1


if __name__ == "__main__":
    sys.exit(main())
