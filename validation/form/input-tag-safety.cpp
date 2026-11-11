#include <QDir>
#include <QFile>
#include <QTest>
#include <stdexcept>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>

#include "ETag.h"
#include "EInputTag.h"
#include "style/ETheme.h"

class TagProbe : public EUI::EInputTag
{
public:
    using EInputTag::EInputTag;
    using EInputTag::eventFilter;
};

class HideProbe : public QObject
{
public:
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (event->type() == QEvent::Hide && callback)
        {
            const auto run = std::move(callback);
            run();
        }
        return false;
    }

    std::function<void()> callback;
};

class HintProbe : public QWidget
{
public:
    using QWidget::QWidget;

    QSize sizeHint() const override
    {
        const auto run = callback;
        if (run)
            run();
        return QSize(40, 24);
    }

    std::function<void()> callback;
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("input_tag_safety output case");
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    const auto mode = QString::fromLocal8Bit(argv[2]);
    auto *tags      = new TagProbe;
    tags->setAttribute(Qt::WA_DontShowOnScreen);
    tags->resize(320, 100);
    tags->show();
    tags->setValues({"one", "two"});
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    QPointer<TagProbe> safe(tags);
    bool matched = false;
    if (mode == "values-delete" || mode == "add-delete" || mode == "remove-delete" || mode == "clear-delete")
    {
        tags->setClearable(true);
        QObject::connect(tags, &EUI::EInputTag::valuesChanged, tags, [&] { delete tags; });
        if (mode == "values-delete")
            tags->setValues({"new"});
        if (mode == "add-delete")
            tags->addTag("new");
        if (mode == "remove-delete")
            tags->removeTag(0);
        if (mode == "clear-delete")
            tags->clear();
        matched = !safe;
    }
    if (mode == "tag-destroyed")
    {
        delete tags->findChild<EUI::ETag *>();
        tags->setValues({"new"});
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = tags->findChildren<EUI::ETag *>().size() == 1;
    }
    if (mode == "factory-delete")
    {
        QPointer<QWidget> created;
        tags->setTagDelegate(
            [&](const QString &, int, QWidget *) -> QWidget *
            {
                delete tags;
                created = new QWidget;
                return created;
            });
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = !safe && !created;
        delete created.data();
    }
    if (mode == "factory-reentry")
    {
        int calls = 0;
        tags->setTagDelegate(
            [&](const QString &, int, QWidget *parent) -> QWidget *
            {
                if (++calls == 1)
                    tags->setValues({"latest"});
                auto *widget = new EUI::ETag(parent);
                widget->setText("custom");
                return widget;
            });
        QTest::qWait(25);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched =
            calls == 2 && tags->values() == QStringList{"latest"} && tags->findChildren<EUI::ETag *>().size() == 1;
    }
    if (mode == "factory-duplicate")
    {
        QPointer<QWidget> widget;
        tags->setTagDelegate(
            [&](const QString &, int, QWidget *parent) -> QWidget *
            {
                if (!widget)
                    widget = new EUI::ETag(parent);
                return widget;
            });
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = tags->findChildren<EUI::ETag *>().size() == 2 && widget && widget->property("tagIndex").toInt() == 0;
        tags->setValues({"new"});
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    }
    if (mode == "factory-prefix")
    {
        auto *prefix = new QWidget;
        tags->setPrefixWidget(prefix);
        tags->setTagDelegate([&](const QString &, int, QWidget *) -> QWidget * { return prefix; });
        tags->setValues({"new"});
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = tags->findChildren<EUI::ETag *>().size() == 1 && tags->findChildren<QWidget *>().contains(prefix);
    }
    if (mode == "factory-throw")
    {
        tags->setTagDelegate(
            [](const QString &, int, QWidget *) -> QWidget * { throw std::runtime_error("delegate"); });
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = tags->findChildren<EUI::ETag *>().size() == 2;
    }
    if (mode == "drag-delete")
    {
        const auto widgets = tags->findChildren<EUI::ETag *>();
        auto *tag          = widgets.first();
        const auto point   = widgets.last()->geometry().center() - tag->pos();
        QObject::connect(tags, &EUI::EInputTag::reordered, tags, [&] { delete tags; });
        QMouseEvent press(QEvent::MouseButtonPress, QPointF(1, 1), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        QMouseEvent move(QEvent::MouseMove, QPointF(point), Qt::NoButton, Qt::LeftButton, Qt::NoModifier);
        QMouseEvent release(QEvent::MouseButtonRelease, QPointF(point), Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
        tags->eventFilter(tag, &press);
        tags->eventFilter(tag, &move);
        tags->eventFilter(tag, &release);
        matched = !safe;
    }
    if (mode == "retired-filter")
    {
        QPointer<EUI::ETag> old(tags->findChild<EUI::ETag *>());
        tags->setValues({"new", "other"});
        QMouseEvent press(QEvent::MouseButtonPress, QPointF(1, 1), Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        matched = old && !old->property("tagIndex").isValid();
        if (old)
            QApplication::sendEvent(old, &press);
    }
    if (mode == "retired-close")
    {
        QPointer<EUI::ETag> old(tags->findChild<EUI::ETag *>());
        tags->setValues({"new", "other"});
        QMetaObject::invokeMethod(old, "closed");
        matched = tags->values() == QStringList{"new", "other"};
    }
    if (mode == "hide-reentry")
    {
        HideProbe probe;
        tags->findChild<EUI::ETag *>()->installEventFilter(&probe);
        probe.callback = [&] { tags->setValues({"latest"}); };
        tags->setValues({"intermediate"});
        QTest::qWait(25);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = tags->values() == QStringList{"latest"} && tags->findChildren<EUI::ETag *>().size() == 1;
    }
    if (mode == "hint-delete" || mode == "hint-reentry")
    {
        QPointer<HintProbe> hint;
        tags->setTagDelegate(
            [&](const QString &, int, QWidget *parent) -> QWidget *
            {
                hint = new HintProbe(parent);
                hint->setObjectName("hintTag");
                return hint;
            });
        bool armed     = true;
        hint->callback = [&]
        {
            if (!armed)
                return;
            armed = false;
            if (mode == "hint-delete")
                delete tags;
            else
                tags->setValues({"latest"});
        };
        tags->heightForWidth(320);
        if (mode == "hint-delete")
            matched = !safe;
        else
        {
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
            matched = tags->values() == QStringList{"latest"} && tags->findChildren<QWidget *>("hintTag").size() == 1;
        }
    }
    if (mode == "prefix-ancestor" || mode == "suffix-ancestor" || mode == "prefix-internal" ||
        mode == "suffix-internal")
    {
        QWidget owner;
        tags->setParent(&owner);
        auto *candidate = mode.endsWith("ancestor") ? &owner : static_cast<QWidget *>(tags->editor());
        if (mode.startsWith("prefix"))
            tags->setPrefixWidget(candidate);
        else
            tags->setSuffixWidget(candidate);
        matched =
            owner.parentWidget() == nullptr && tags->parentWidget() == &owner && tags->editor()->parentWidget() == tags;
        tags->setParent(nullptr);
    }
    delete safe.data();
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write tag safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"total", 1}, {"failures", matched ? 0 : 1}}).toJson());
    return matched ? 0 : 1;
}
