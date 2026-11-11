#include <QDir>
#include <QFile>
#include <QTest>
#include <QAction>
#include <QPointer>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>

#include "EButton.h"
#include "EToolBar.h"

int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("toolbar_safety output mode");
    const QString mode              = QString::fromLocal8Bit(argv[2]);
    QPointer<EUI::EToolBar> toolbar = new EUI::EToolBar;
    toolbar->setAttribute(Qt::WA_DontShowOnScreen);
    toolbar->resize(300, 48);
    toolbar->setModel({QVariantMap{{"text", "One"}, {"command", "one"}}, QVariantMap{{"text", "Two"}}});
    toolbar->show();
    int calls   = 0;
    bool result = false, matched = false;
    QAction action("Action");
    if (mode == "action-destroy-reload")
    {
        auto *temporary = new QAction("Action");
        toolbar->setModel({QVariantMap{{"action", QVariant::fromValue<QObject *>(temporary)}}});
        delete temporary;
        const bool cleared = toolbar->model()[0].toMap().value("action").value<QObject *>() == nullptr;
        toolbar->setModel(toolbar->model());
        matched = cleared && toolbar && toolbar->trigger(0);
    }
    else if (mode == "command-delete")
    {
        QObject::connect(toolbar,
                         &EUI::EToolBar::command,
                         [&]
                         {
                             ++calls;
                             delete toolbar;
                         });
        result  = toolbar->trigger(0);
        matched = result && !toolbar && calls == 1;
    }
    else if (mode == "handler-delete")
    {
        toolbar->setCommandHandler(
            [&](const QVariant &)
            {
                ++calls;
                delete toolbar;
            });
        result  = toolbar->trigger(0);
        matched = result && !toolbar && calls == 1;
    }
    else if (mode == "action-delete" || mode == "action-replace")
    {
        QObject::connect(&action,
                         &QAction::triggered,
                         [&]
                         {
                             ++calls;
                             if (mode == "action-delete")
                                 delete toolbar;
                             else
                                 toolbar->setModel({});
                         });
        toolbar->setModel({QVariantMap{{"action", QVariant::fromValue<QObject *>(&action)}}});
        result  = toolbar->trigger(0);
        matched = result && calls == 1 && (mode == "action-delete" ? !toolbar : toolbar && toolbar->model().isEmpty());
    }
    else if (mode == "refresh-delete" || mode == "refresh-reenter")
    {
        action.setCheckable(true);
        toolbar->setModel({QVariantMap{{"action", QVariant::fromValue<QObject *>(&action)}}});
        auto *control = toolbar->findChild<EUI::EButton *>("toolbarAction0");
        QObject::connect(control,
                         &QPushButton::toggled,
                         [&]
                         {
                             ++calls;
                             if (mode == "refresh-delete")
                                 delete toolbar;
                             else if (toolbar)
                                 toolbar->setModel({QVariantMap{{"text", "Changed"}}});
                         });
        action.setChecked(true);
        matched =
            calls == 1 &&
            (mode == "refresh-delete" ? !toolbar : toolbar && toolbar->model()[0].toMap().value("text") == "Changed");
    }
    else if (mode == "model-delete" || mode == "model-reenter")
    {
        auto *old = toolbar->findChild<EUI::EButton *>("toolbarAction0");
        if (!old)
            qFatal("missing toolbar control");
        QObject::connect(old,
                         &QObject::destroyed,
                         [&]
                         {
                             ++calls;
                             if (mode == "model-delete")
                                 delete toolbar;
                             else if (toolbar)
                                 toolbar->setModel({QVariantMap{{"text", "Reentered"}}});
                         });
        toolbar->setModel({QVariantMap{{"text", "Replacement"}}});
        matched = calls == 1 && (mode == "model-delete" ? !toolbar
                                                        : toolbar && toolbar->model().size() == 1 &&
                                                              toolbar->model()[0].toMap().value("text") == "Reentered");
    }
    else if (mode == "legacy-actions")
    {
        delete toolbar;
        toolbar = new EUI::EToolBar;
        toolbar->setAttribute(Qt::WA_DontShowOnScreen);
        auto *action = toolbar->addAction("Legacy");
        QObject::connect(action, &QAction::triggered, [&] { ++calls; });
        toolbar->addSeparator();
        toolbar->addAction("Next");
        action->trigger();
        matched = calls == 1 && toolbar->actions().size() == 3 && toolbar->sizeHint().width() > 0;
    }
    else
        qFatal("unknown toolbar safety mode");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("cannot write toolbar safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}, {"calls", calls}, {"result", result}})
                     .toJson());
    delete toolbar;
    return matched ? 0 : 1;
}
