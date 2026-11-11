#include <QDir>
#include <QFile>
#include <QTest>
#include <QJsonArray>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EToolTip.h"
#include "ETextArea.h"
#include "style/ETheme.h"
int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    QApplication app(argc, argv);
    if (argc < 2 || qgetenv("EUI_ISOLATED_DESKTOP") != "1" || QGuiApplication::platformName() != "windows"
        || !QFontMetrics(app.font()).inFont(QChar('H')))
        qFatal("Isolated Windows desktop and working font required");
    EUI::ETheme::instance()->apply();
    QWidget owner;
    owner.resize(400, 250);
    EUI::ETextArea area(&owner);
    area.setGeometry(80, 100, 220, area.sizeHint().height());
    area.setPlainText("Hello EUI");
    owner.show();
    owner.activateWindow();
    area.setFocus();
    QTest::qWait(100);
    QApplication::setActiveWindow(&owner);
    area.setFocus();
    area.setValidationState(3);
    area.setValidationMessage("Validation failed");
    auto *tooltip = area.findChild<EUI::EToolTip *>("inputValidationTooltip");
    if (qEnvironmentVariableIsSet("EUI_TOOLTIP_RAW_ACTIVATION") && tooltip)
        tooltip->setAttribute(Qt::WA_ShowWithoutActivating, false);
    QJsonArray frames;
    int last = 0, failures = 0;
    for (int time : {0, 150, 350, 550})
    {
        if (time)
            QTest::qWait(time - last);
        auto *tip         = area.findChild<EUI::EToolTip *>("inputValidationTooltip");
        const bool passed = area.hasFocus() && tip && tip->isVisible() == (time >= 300) && !tip->isActiveWindow();
        failures += !passed;
        frames.append(QJsonObject{{"time", time},
                                  {"passed", passed},
                                  {"focus", area.hasFocus()},
                                  {"visible", tip && tip->isVisible()},
                                  {"active", tip && tip->isActiveWindow()},
                                  {"ownerActive", owner.isActiveWindow()},
                                  {"withoutActivating", tip && tip->testAttribute(Qt::WA_ShowWithoutActivating)},
                                  {"noFocusFlag", tip && bool(tip->windowFlags() & Qt::WindowDoesNotAcceptFocus)}});
        last = time;
    }
    QFile report(QString::fromLocal8Bit(argv[1]));
    report.open(QIODevice::WriteOnly);
    report.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                           {"platform", QGuiApplication::platformName()},
                                           {"frames", frames},
                                           {"total", frames.size()},
                                           {"failures", failures}})
                     .toJson());
    return failures ? 1 : 0;
}
