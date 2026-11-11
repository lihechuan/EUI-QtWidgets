#include <QDir>
#include <QFile>
#include <QTest>
#include <QKeyEvent>
#include <QClipboard>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>
#include <QQmlExpression>

#include "EInputOtp.h"
#include "style/ETheme.h"

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QUICK_CONTROLS_STYLE", "Basic");
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("input_otp imports output [safety-case]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    if (argc > 3)
    {
        const auto mode = QString::fromLocal8Bit(argv[3]);
        auto *otp       = new EUI::EInputOtp;
        QPointer<EUI::EInputOtp> safe(otp);
        bool matched = false;
        if (mode == "safety-length" || mode == "safety-numeric")
        {
            otp->setNumericOnly(false);
            otp->setValue("a12345");
            QObject::connect(otp, &EUI::EInputOtp::valueChanged, otp, [&] { delete otp; });
            if (mode == "safety-length")
                otp->setLength(2);
            else
                otp->setNumericOnly(true);
            matched = !safe;
        }
        if (mode == "safety-value" || mode == "safety-input" || mode == "safety-completed")
        {
            if (mode == "safety-completed")
                QObject::connect(otp, &EUI::EInputOtp::completed, otp, [&] { delete otp; });
            else
                QObject::connect(otp, &EUI::EInputOtp::valueChanged, otp, [&] { delete otp; });
            if (mode == "safety-value")
                otp->setValue("123");
            else
                otp->inputAt(0, "123456");
            matched = !safe;
        }
        if (mode == "safety-cell" || mode == "safety-reentry")
        {
            if (mode == "safety-cell")
            {
                delete otp->findChild<EUI::EInput *>("otpDigit1");
                otp->setMasked(true);
                matched = otp->findChildren<EUI::EInput *>().size() == 6 && otp->findChild<EUI::EInput *>("otpDigit1");
            }
            else
            {
                auto *last = otp->findChild<EUI::EInput *>("otpDigit5");
                QObject::connect(last, &QLineEdit::textChanged, otp, [&] { otp->setLength(2); });
                otp->setValue("123456");
                QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
                matched = otp->value() == "12" && otp->findChildren<EUI::EInput *>().size() == 2;
            }
        }
        if (mode == "safety-retired")
        {
            QPointer<EUI::EInput> cell(otp->findChild<EUI::EInput *>("otpDigit5"));
            otp->setLength(2);
            delete otp;
            matched = !safe && !cell;
        }
        delete safe.data();
        QFile report(output.filePath("report.json"));
        if (!report.open(QIODevice::WriteOnly))
            qFatal("Cannot write OTP safety report");
        report.write(QJsonDocument(QJsonObject{{"case", mode}, {"total", 1}, {"failures", matched ? 0 : 1}}).toJson());
        return matched ? 0 : 1;
    }
    const QStringList cases{"default",         "normalize",    "alpha",        "length-four",    "length-zero",
                            "length-negative", "truncate",     "grow",         "numeric-change", "input",
                            "paste",           "replace",      "append-gap",   "erase",          "invalid",
                            "negative-index",  "past-index",   "disabled",     "complete",       "repeat-complete",
                            "clear",           "masked",       "unicode",      "backspace",      "typing",
                            "paste-event",     "type-replace", "type-invalid", "type-alpha"};
    for (const auto &name : cases)
    {
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QQmlComponent component(view.engine());
        component.setData("import EUI 1.0\nimport QtQuick 2.15\nItem{width:400;height:100;property alias otp:o;"
                          "property int completions:0;property string last:'';EInputOtp{id:o;x:20;y:20;"
                          "onCompleted:function(value){parent.completions++;parent.last=value}}}",
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.show();
        const auto evaluate = [&](const QString &script)
        {
            QQmlExpression expression(qmlContext(root), root, script);
            auto result = expression.evaluate();
            if (expression.hasError())
                qFatal("%s", qPrintable(expression.error().toString()));
            return result;
        };
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        EUI::EInputOtp otp(&owner);
        otp.resize(otp.sizeHint());
        owner.resize(400, 100);
        owner.show();
        otp.show();
        int completions = 0;
        QString last;
        QObject::connect(&otp,
                         &EUI::EInputOtp::completed,
                         &owner,
                         [&](const QString &value)
                         {
                             ++completions;
                             last = value;
                         });
        bool actualResult    = true;
        bool referenceResult = true;
        const auto setValue  = [&](const QString &value)
        {
            const auto data = QString::fromUtf8(QJsonDocument(QJsonArray{value}).toJson(QJsonDocument::Compact));
            evaluate("otp.value=(" + data + ")[0]");
            otp.setValue(value);
        };
        const auto setLength = [&](int value)
        {
            evaluate(QString("otp.length=%1").arg(value));
            otp.setLength(value);
        };
        const auto numeric = [&](bool value)
        {
            evaluate(QString("otp.numericOnly=%1").arg(value ? "true" : "false"));
            otp.setNumericOnly(value);
        };
        const auto input = [&](int index, const QString &value)
        {
            const auto data = QString::fromUtf8(QJsonDocument(QJsonArray{value}).toJson(QJsonDocument::Compact));
            referenceResult = evaluate(QString("otp.inputAt(%1,(%2)[0])").arg(index).arg(data)).toBool();
            actualResult    = otp.inputAt(index, value);
        };
        if (name == "normalize")
            setValue("a1 2-3x4567");
        if (name == "alpha")
        {
            numeric(false);
            setValue("aB-12z");
        }
        if (name == "length-four")
        {
            setLength(4);
            setValue("123456");
        }
        if (name == "length-zero")
        {
            setLength(0);
            setValue("12");
            input(0, "9");
        }
        if (name == "length-negative")
        {
            setLength(-3);
            setValue("12");
            input(0, "9");
        }
        if (name == "truncate")
        {
            setValue("123456");
            setLength(3);
        }
        if (name == "grow")
        {
            setLength(3);
            setValue("123");
            setLength(8);
            input(6, "45");
        }
        if (name == "numeric-change")
        {
            numeric(false);
            setValue("a1b2c3");
            numeric(true);
        }
        if (name == "input")
            input(0, "1");
        if (name == "paste")
            input(0, "12-34x56");
        if (name == "replace")
        {
            setValue("123456");
            input(2, "98");
        }
        if (name == "append-gap")
        {
            setValue("12");
            input(4, "9");
        }
        if (name == "erase")
        {
            setValue("12345");
            input(2, "");
        }
        if (name == "invalid")
        {
            setValue("123");
            input(1, "x");
        }
        if (name == "negative-index")
            input(-1, "1");
        if (name == "past-index")
            input(6, "1");
        if (name == "disabled")
        {
            evaluate("otp.enabled=false");
            otp.setEnabled(false);
            input(0, "1");
        }
        if (name == "complete")
        {
            setValue("12345");
            input(5, "6");
        }
        if (name == "repeat-complete")
        {
            setValue("123456");
            input(0, "1");
            input(0, "1");
        }
        if (name == "clear")
        {
            setValue("123456");
            evaluate("otp.value=''");
            otp.clear();
        }
        if (name == "masked")
        {
            evaluate("otp.masked=true");
            otp.setMasked(true);
            setValue("123");
        }
        if (name == "unicode")
        {
            numeric(false);
            setValue(QString::fromUtf8("中文🙂AB"));
        }
        if (name == "backspace")
        {
            setValue("12");
            auto *cell = otp.findChild<EUI::EInput *>("otpDigit2");
            evaluate("otp.contentItem.children[2].forceActiveFocus()");
            QQuickItem *quickCell = nullptr;
            const auto find       = [&](QQuickItem *item, const auto &self) -> void
            {
                if (item->objectName() == "otpDigit2")
                    quickCell = item;
                for (auto *child : item->childItems())
                    self(child, self);
            };
            find(view.contentItem(), find);
            QApplication::setActiveWindow(&owner);
            cell->setFocus();
            QKeyEvent key(QEvent::KeyPress, Qt::Key_Backspace, Qt::NoModifier);
            QApplication::sendEvent(cell, &key);
            QKeyEvent quickKey(QEvent::KeyPress, Qt::Key_Backspace, Qt::NoModifier);
            QApplication::sendEvent(quickCell, &quickKey);
            actualResult    = otp.findChild<EUI::EInput *>("otpDigit1")->hasFocus();
            referenceResult = evaluate("otp.contentItem.children[1].activeFocus").toBool();
        }
        if (name == "typing" || name == "paste-event" || name == "type-replace" || name == "type-invalid" ||
            name == "type-alpha")
        {
            if (name == "type-replace")
                setValue("123");
            if (name == "type-alpha")
                numeric(false);
            auto *cell            = otp.findChild<EUI::EInput *>("otpDigit0");
            QQuickItem *quickCell = nullptr;
            const auto find       = [&](QQuickItem *item, const auto &self) -> void
            {
                if (item->objectName() == "otpDigit0")
                    quickCell = item;
                for (auto *child : item->childItems())
                    self(child, self);
            };
            find(view.contentItem(), find);
            QApplication::setActiveWindow(&owner);
            cell->setFocus();
            evaluate("otp.contentItem.children[0].forceActiveFocus()");
            if (name == "paste-event")
            {
                QApplication::clipboard()->setText("98x76-54");
                QTest::keyClick(cell, Qt::Key_V, Qt::ControlModifier);
                QKeyEvent key(QEvent::KeyPress, Qt::Key_V, Qt::ControlModifier);
                QApplication::sendEvent(quickCell, &key);
            }
            else
            {
                const bool letter  = name == "type-invalid" || name == "type-alpha";
                const auto keyCode = letter ? Qt::Key_A : Qt::Key_9;
                const auto text    = letter ? "a" : "9";
                QTest::keyClick(cell, keyCode);
                QKeyEvent key(QEvent::KeyPress, keyCode, Qt::NoModifier, text);
                QApplication::sendEvent(quickCell, &key);
            }
        }
        QTest::qWait(25);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        const auto expectedValue      = evaluate("otp.value").toString();
        const auto expectedLength     = evaluate("otp.length").toInt();
        const int expectedCompletions = root->property("completions").toInt();
        const int count               = otp.findChildren<EUI::EInput *>().size();
        bool cellsMatch               = true;
        for (int index = 0; index < qMax(1, expectedLength); ++index)
        {
            const auto cell = otp.findChild<EUI::EInput *>(QString("otpDigit%1").arg(index));
            cellsMatch      = cellsMatch && cell && cell->text() == expectedValue.mid(index, 1) &&
                         cell->maxLength() == qMax(1, expectedLength) &&
                         (cell->echoMode() == QLineEdit::Password) == evaluate("otp.masked").toBool() &&
                         (cell->inputMethodHints().testFlag(Qt::ImhDigitsOnly)) == evaluate("otp.numericOnly").toBool();
        }
        const QSize referenceSize(qRound(evaluate("otp.implicitWidth").toDouble()),
                                  qRound(evaluate("otp.implicitHeight").toDouble()));
        const bool matched = otp.value() == expectedValue && otp.length() == expectedLength &&
                             count == qMax(1, expectedLength) && completions == expectedCompletions && cellsMatch &&
                             last == root->property("last").toString() && actualResult == referenceResult &&
                             otp.sizeHint() == referenceSize;
        failures += !matched;
        samples.append(QJsonObject{{"case", name},
                                   {"matched", matched},
                                   {"widgetsValue", otp.value()},
                                   {"referenceValue", expectedValue},
                                   {"widgetsLength", otp.length()},
                                   {"referenceLength", expectedLength},
                                   {"widgetsCompletions", completions},
                                   {"referenceCompletions", expectedCompletions},
                                   {"widgetsResult", actualResult},
                                   {"cellsMatched", cellsMatch},
                                   {"sizeMatched", otp.sizeHint() == referenceSize},
                                   {"referenceResult", referenceResult},
                                   {"cells", count}});
    }
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write OTP report");
    report.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
