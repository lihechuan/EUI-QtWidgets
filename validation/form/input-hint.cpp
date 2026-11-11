#include <QFile>
#include <QtMath>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EInput.h"
#include "style/ETheme.h"
#include "style/EControlStyle.h"
int main(int argc, char **argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("QV4_FORCE_INTERPRETER", "1");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("input_hint imports output.json");
    EUI::ETheme::instance()->apply();
    QJsonArray rows;
    int failures = 0;
    for (int size : {0, 1, 2})
        for (bool filled : {false, true})
            for (auto text : {QString("Enter account"),
                              QString("Hello"),
                              QString::fromUtf8("مرحبا بالعالم"),
                              QString::fromUtf8("Hello 中文 é 🙂")})
            {
                QQuickView view;
                view.engine()->addImportPath(argv[1]);
                QQmlComponent component(view.engine());
                component.setData("import EUI 1.0\nEInput{}", QUrl());
                auto *root = component.create();
                if (!root)
                    qFatal("%s", qPrintable(component.errorString()));
                root->setProperty("size", size);
                root->setProperty(filled ? "text" : "placeholderText", text);
                EUI::EInput input;
                input.setSize(EUI::ESize(size));
                if (filled)
                    input.setText(text);
                else
                    input.setPlaceholderText(text);
                auto font = EUI::EControlStyle::font(size);
                const int shared =
                    EUI::EControlStyle::textSize(text, font).width() + EUI::EControlStyle::padding(size) * 2;
                const bool matched = qCeil(root->property("implicitWidth").toDouble()) == input.sizeHint().width();
                failures += !matched;
                rows.append(QJsonObject{{"matched", matched},
                                        {"size", size},
                                        {"filled", filled},
                                        {"text", text},
                                        {"reference", root->property("implicitWidth").toDouble()},
                                        {"widgets", input.sizeHint().width()},
                                        {"shared", shared}});
                delete root;
            }
    QFile output(argv[2]);
    if (!output.open(QIODevice::WriteOnly))
        qFatal("Cannot write input natural width report");
    output.write(
        QJsonDocument(QJsonObject{{"total", rows.size()}, {"failures", failures}, {"samples", rows}}).toJson());
    return failures ? 1 : 0;
}
