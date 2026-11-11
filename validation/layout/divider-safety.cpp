#include <QDir>
#include <QFile>
#include <QTest>
#include <QPointer>
#include <functional>
#include <QAccessible>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include "EText.h"
#include "EDivider.h"
class ResizeContent : public QWidget
{
public:
    std::function<void()> callback;
    QSize sizeHint() const override { return QSize(56, 24); }

protected:
    void resizeEvent(QResizeEvent *) override
    {
        if (callback)
            callback();
    }
};
int main(int argc, char **argv)
{
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc != 3)
        qFatal("divider_safety output mode");
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QAccessible::setActive(true);
    QPointer<EUI::EDivider> divider = new EUI::EDivider;
    divider->setAttribute(Qt::WA_DontShowOnScreen);
    divider->resize(200, 30);
    divider->show();
    divider->setText("Caption");
    auto *content = new QWidget;
    content->setMinimumSize(40, 20);
    divider->setContentWidget(content);
    QPointer<QWidget> old = content;
    int calls             = 0;
    bool matched          = false;
    if (mode == "resize-delete-owner")
    {
        auto *value = new ResizeContent;
        divider->setContentWidget(value);
        value->callback = [&]
        {
            ++calls;
            delete divider;
        };
        divider->setContentSpacing(95);
        matched = !divider && calls == 1;
    }
    else if (mode == "accessibility")
    {
        auto *access = QAccessible::queryAccessibleInterface(divider);
        qInfo("Divider role %d expected %d name %s",
              access ? int(access->role()) : -1,
              int(QAccessible::Separator),
              access ? qPrintable(access->text(QAccessible::Name)) : "missing");
        matched = access && access->role() == QAccessible::Separator && access->text(QAccessible::Name) == "Caption";
    }
    else if (mode == "external-delete")
    {
        delete content;
        QTest::qWait(20);
        auto *label = divider->findChild<EUI::EText *>("dividerLabel");
        matched     = divider->contentWidget() == nullptr && label && label->isVisible();
    }
    else if (mode == "internal" || mode == "internal-lines" || mode == "internal-layer")
    {
        auto *label = divider->findChild<QWidget *>(mode == "internal-lines"   ? "dividerLines"
                                                    : mode == "internal-layer" ? "dividerContent"
                                                                               : "dividerLabel");
        divider->setContentWidget(label);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = divider->contentWidget() == content && label && old;
    }
    else if (mode == "repeat")
    {
        divider->setContentWidget(content);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = old && divider->contentWidget() == content;
    }
    else if (mode == "reenter" || mode == "delete-owner")
    {
        QPointer<QWidget> next = new QWidget;
        auto *replacement      = new QWidget;
        replacement->setMinimumSize(50, 20);
        QObject::connect(content,
                         &QObject::destroyed,
                         [&]
                         {
                             ++calls;
                             if (mode == "delete-owner")
                                 delete divider;
                             else if (divider)
                                 divider->setContentWidget(next);
                         });
        divider->setContentWidget(replacement);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = calls == 1 && (mode == "delete-owner" ? !divider
                                                        : divider && next && divider->contentWidget() == next &&
                                                              divider->isAncestorOf(next));
        if (next && (!divider || !divider->isAncestorOf(next)))
            delete next;
    }
    else if (mode == "ancestor")
    {
        auto *host = new QWidget;
        divider->setParent(host);
        divider->setContentWidget(host);
        matched = divider->contentWidget() == content && host->parentWidget() == nullptr;
        divider->setParent(nullptr);
        delete host;
    }
    else
        qFatal("unknown divider safety mode");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("cannot write divider safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"matched", matched}, {"calls", calls}}).toJson());
    delete divider;
    return matched ? 0 : 1;
}
