#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <QJsonArray>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "ETextArea.h"
#include "EIftaLabel.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    qputenv("QT_FONT_DPI", "96");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3 || QGuiApplication::platformName() != "offscreen" || !QFontMetrics(app.font()).inFont(QChar('A')))
        qFatal("labels_padding imports output; offscreen and working font required");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray checks;
    int failures = 0;
    for (int size : {0, 1, 2})
    {
        const auto record = [&](const QString &name, bool passed)
        {
            checks.append(QJsonObject{{"size", size}, {"case", name}, {"passed", passed}});
            failures += !passed;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(500, 300);
        owner.show();
        auto *area = new EUI::ETextArea(&owner);
        area->setSize(EUI::ESize(size));
        area->setPlainText("Text");
        area->resize(220, area->sizeHint().height());
        area->show();
        QTest::qWait(20);
        const int originalHeight = area->height(), originalTop = area->viewport()->y();
        const auto originalMinimum = area->minimumSize(), originalMaximum = area->maximumSize();
        auto *label = new EUI::EIftaLabel(&owner);
        label->setLabel("Inside");
        label->setControl(area);
        label->resize(220, label->sizeHint().height());
        label->show();
        QTest::qWait(20);
        record("applies-top-and-bottom",
               area->property("euiLabelPadding").toInt() == 18 && area->viewport()->y() == 18 &&
                   area->height() == qRound(area->lineHeight() + 36));
        area->clear();
        record("clear-keeps-padding",
               area->property("euiLabelPadding").toInt() == 18 && area->viewport()->y() == 18 &&
                   area->toPlainText().isEmpty());
        area->setPlainText("Text");
        label->setFixed(false);
        QTest::qWait(20);
        record("fixed-false-restores",
               !area->property("euiLabelPadding").isValid() && area->height() == originalHeight &&
                   area->viewport()->y() == originalTop && area->minimumSize() == originalMinimum &&
                   area->maximumSize() == originalMaximum);
        auto *other = new EUI::ETextArea(&owner);
        other->setSize(EUI::ESize(size));
        other->setPlainText("Other");
        other->show();
        QTest::qWait(10);
        label->setFixed(true);
        label->setTarget(other);
        QTest::qWait(20);
        record("retarget-restores-old",
               !area->property("euiLabelPadding").isValid() && area->height() == originalHeight &&
                   area->viewport()->y() == originalTop);
        record("retarget-applies-new",
               other->property("euiLabelPadding").toInt() == 18 && other->viewport()->y() == 18);
        label->setTarget(nullptr);
        label->setControl(nullptr);
        QTest::qWait(20);
        record("clear-target-restores", !other->property("euiLabelPadding").isValid() && !label->target());
        delete label;
        QPointer<EUI::ETextArea> areaGuard(area);
        auto *external = new EUI::EIftaLabel(&owner);
        external->resize(220, 80);
        external->setTarget(area);
        external->show();
        QTest::qWait(20);
        delete external;
        QTest::qWait(20);
        record("external-destruction-restores",
               areaGuard && !area->property("euiLabelPadding").isValid() && area->height() == originalHeight &&
                   area->viewport()->y() == originalTop);
        auto *owned = new EUI::EIftaLabel(&owner);
        owned->setControl(area);
        delete owned;
        record("owned-destruction", !areaGuard);
        delete other;
    }
    QFile file(output.filePath("report.json"));
    file.open(QIODevice::WriteOnly);
    file.write(QJsonDocument(QJsonObject{{"qtVersion", qVersion()},
                                         {"dpr", app.devicePixelRatio()},
                                         {"checks", checks},
                                         {"total", checks.size()},
                                         {"failures", failures}})
                   .toJson());
    return failures ? 1 : 0;
}
