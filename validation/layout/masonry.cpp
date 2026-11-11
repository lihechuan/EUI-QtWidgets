#include <QDir>
#include <QFile>
#include <QTest>
#include <QtMath>
#include <QJsonArray>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickView>
#include <QJsonObject>
#include <QApplication>
#include <QJsonDocument>
#include <QQmlComponent>

#include "EStaggeredLayout.h"

class Tile : public QWidget
{
public:
    Tile(int height, bool responsive, QWidget *parent) : QWidget(parent), m_height(height), m_responsive(responsive) {}
    QSize sizeHint() const override { return QSize(80, m_height); }
    QSize minimumSizeHint() const override { return QSize(0, 0); }
    bool hasHeightForWidth() const override { return m_responsive; }
    int heightForWidth(int width) const override { return m_responsive ? width / 2 + 10 : m_height; }
    void setHint(int height)
    {
        m_height = height;
        updateGeometry();
    }

private:
    int m_height;
    bool m_responsive;
};

int main(int argc, char **argv)
{
    qputenv("QT_QUICK_BACKEND", "software");
    qputenv("QT_QPA_FONTDIR", qgetenv("WINDIR") + "/Fonts");
    QApplication app(argc, argv);
    if (argc < 3)
        qFatal("masonry_parity imports output [case-filter]");
    QDir output(QString::fromLocal8Bit(argv[2]));
    QDir().mkpath(output.absolutePath());
    QJsonArray samples;
    int failures = 0;
    for (const QString &mode : {QString("normal"),           QString("single-column"),
                                QString("many-columns"),     QString("gap-zero"),
                                QString("gap-negative"),     QString("zero-width"),
                                QString("tiny-width"),       QString("hidden"),
                                QString("zero-height"),      QString("empty"),
                                QString("dynamic-width"),    QString("dynamic-height"),
                                QString("dynamic-hide"),     QString("dynamic-show"),
                                QString("dynamic-columns"),  QString("dynamic-gap"),
                                QString("dynamic-delete"),   QString("height-for-width"),
                                QString("columns-overflow"), QString("one-child"),
                                QString("odd-width"),        QString("zero-to-positive"),
                                QString("positive-to-zero"), QString("dynamic-insert"),
                                QString("auto-columns")})
    {
        if (argc > 3 && !mode.contains(QString::fromLocal8Bit(argv[3])))
            continue;
        const int width       = mode == "zero-width" ? 0 : mode == "tiny-width" ? 12 : mode == "odd-width" ? 301 : 300;
        const int columns     = mode == "single-column"      ? 1
                                : mode == "many-columns"     ? 5
                                : mode == "columns-overflow" ? 65
                                                             : 3;
        const int gap         = mode == "gap-zero" ? 0 : mode == "gap-negative" ? -5 : 12;
        const bool responsive = mode == "height-for-width";
        const QList<int> heights = mode == "one-child" ? QList<int>{40} : QList<int>{40, 60, 25, 55, 30};
        QQuickView view;
        view.setFlag(Qt::Tool);
        view.setFlag(Qt::WindowDoesNotAcceptFocus);
        view.setOpacity(0);
        view.engine()->addImportPath(QString::fromLocal8Bit(argv[1]));
        QString children;
        if (mode != "empty")
            for (int index = 0; index < heights.size(); ++index)
                children +=
                    QString("Item{objectName:'tile%1';height:%2;visible:%3}")
                        .arg(index)
                        .arg(responsive
                                 ? "Math.floor(width/2)+10"
                                 : QString::number((mode == "zero-height" || mode == "zero-to-positive") && index == 1
                                                       ? 0
                                                       : heights[index]))
                        .arg((mode == "hidden" || mode == "dynamic-show") && index == 1 ? "false" : "true");
        QQmlComponent component(view.engine());
        component.setData(QString("import EUI 1.0\nimport QtQuick "
                                  "2.15\nItem{width:400;height:280;EStaggeredLayout{objectName:'tested';width:%1;"
                                  "columns:%2;spacing:%3;%4}}")
                              .arg(width)
                              .arg(columns)
                              .arg(gap)
                              .arg(children)
                              .toUtf8(),
                          QUrl());
        auto *root = component.create();
        if (!root)
            qFatal("%s", qPrintable(component.errorString()));
        view.setContent(QUrl(), &component, root);
        view.resize(400, 280);
        view.show();
        auto *reference = root->findChild<QQuickItem *>("tested");
        QWidget owner;
        owner.setAttribute(Qt::WA_DontShowOnScreen);
        owner.resize(400, 280);
        QWidget actual(&owner);
        actual.resize(width, 220);
        auto *layout = new EUI::EStaggeredLayout(&actual);
        layout->setSizeConstraint(QLayout::SetNoConstraint);
        layout->setColumns(mode == "auto-columns" ? 0 : columns);
        if (mode == "auto-columns")
        {
            layout->setColumnWidth(80);
            reference->setProperty("columns", 3);
        }
        layout->setSpacing(gap);
        QList<Tile *> tiles;
        if (mode != "empty")
            for (int index = 0; index < heights.size(); ++index)
            {
                auto *tile =
                    new Tile((mode == "zero-height" || mode == "zero-to-positive") && index == 1 ? 0 : heights[index],
                             responsive,
                             &actual);
                tile->setObjectName(QString("tile%1").arg(index));
                layout->addWidget(tile);
                tile->setVisible(!((mode == "hidden" || mode == "dynamic-show") && index == 1));
                tiles.append(tile);
            }
        owner.show();
        actual.show();
        QTest::qWait(20);
        if (mode == "zero-to-positive" || mode == "positive-to-zero")
        {
            const int height = mode == "zero-to-positive" ? 70 : 0;
            root->findChild<QQuickItem *>("tile1")->setHeight(height);
            tiles[1]->setHint(height);
        }
        if (mode == "dynamic-insert")
        {
            QQmlComponent item(view.engine());
            item.setData("import QtQuick 2.15\nItem{objectName:'tile5';height:45}", QUrl());
            auto *created = qobject_cast<QQuickItem *>(item.create());
            created->setParent(root);
            created->setParentItem(reference);
            auto *tile = new Tile(45, false, &actual);
            tile->setObjectName("tile5");
            layout->addWidget(tile);
            tile->show();
            tiles.append(tile);
        }
        if (mode == "dynamic-width")
        {
            reference->setWidth(210);
            actual.resize(210, 220);
        }
        if (mode == "dynamic-height")
        {
            root->findChild<QQuickItem *>("tile1")->setHeight(85);
            tiles[1]->setHint(85);
        }
        if (mode == "dynamic-hide" || mode == "dynamic-show")
        {
            root->findChild<QQuickItem *>("tile1")->setVisible(mode == "dynamic-show");
            tiles[1]->setVisible(mode == "dynamic-show");
        }
        if (mode == "dynamic-columns")
        {
            reference->setProperty("columns", 2);
            layout->setColumns(2);
        }
        if (mode == "dynamic-gap")
        {
            reference->setProperty("spacing", 20);
            layout->setSpacing(20);
        }
        if (mode == "dynamic-delete")
        {
            delete root->findChild<QQuickItem *>("tile1");
            delete tiles.takeAt(1);
        }
        QTest::qWait(20);
        bool matched = qAbs(reference->implicitHeight() - layout->heightForWidth(actual.width())) < 1e-6;
        QJsonArray values;
        for (auto *tile : tiles)
        {
            auto *item = root->findChild<QQuickItem *>(tile->objectName());
            const QRectF expected(item->x(), item->y(), item->width(), item->height());
            const auto geometry = tile->property("euiLayoutRect").toRectF();
            const bool visible  = item->isVisible();
            const bool same     = !visible || qAbs(expected.x() - geometry.x()) < 1e-6 &&
                                              qAbs(expected.y() - geometry.y()) < 1e-6 &&
                                              qAbs(expected.width() - geometry.width()) < 1e-6 &&
                                              qAbs(expected.height() - geometry.height()) < 1e-6;
            const bool nativeMatches = !visible || expected.height() <= 0 ||
                                       tile->geometry() == QRect(qRound(expected.x()),
                                                                 qRound(expected.y()),
                                                                 qCeil(expected.width()),
                                                                 qRound(expected.height()));
            matched = matched && same && nativeMatches;
            values.append(QJsonObject{{"name", tile->objectName()},
                                      {"matched", same},
                                      {"referenceX", expected.x()},
                                      {"referenceY", expected.y()},
                                      {"referenceWidth", expected.width()},
                                      {"referenceHeight", expected.height()},
                                      {"widgetsX", geometry.x()},
                                      {"widgetsY", geometry.y()},
                                      {"widgetsWidth", geometry.width()},
                                      {"widgetsHeight", geometry.height()}});
        }
        failures += !matched;
        samples.append(QJsonObject{{"case", mode},
                                   {"matched", matched},
                                   {"referenceHeight", reference->implicitHeight()},
                                   {"widgetsHeight", layout->heightForWidth(actual.width())},
                                   {"items", values}});
    }
    const auto check = [&](const QString &name, bool matched)
    {
        failures += !matched;
        samples.append(QJsonObject{{"case", name}, {"matched", matched}});
    };
    {
        QWidget parent;
        parent.setAttribute(Qt::WA_DontShowOnScreen);
        parent.resize(300, 220);
        auto *layout = new EUI::EStaggeredLayout(&parent);
        layout->setSizeConstraint(QLayout::SetNoConstraint);
        layout->setColumns(2);
        layout->setContentsMargins(10, 5, 20, 7);
        auto *first  = new Tile(40, false, &parent);
        auto *second = new Tile(60, false, &parent);
        layout->addWidget(first);
        layout->addWidget(second);
        parent.show();
        QTest::qWait(10);
        check("native-margins",
              first->geometry() == QRect(10, 5, 129, 40) && second->geometry() == QRect(151, 5, 129, 60) &&
                  layout->heightForWidth(300) == 72);
        layout->setColumns(0);
        layout->setColumnWidth(100);
        QTest::qWait(10);
        check("native-auto-columns", first->geometry().width() == 129 && second->geometry().x() == 151);
        layout->setColumnWidth(40);
        QTest::qWait(10);
        check("native-auto-column-width", first->geometry().width() == 45 && second->geometry().x() == 66);
        auto *removed = layout->takeAt(0);
        first->hide();
        delete removed;
        QTest::qWait(10);
        check("native-take-invalidates", layout->count() == 1 && second->geometry().x() == 10);
        const int before = layout->count();
        check("native-invalid-take", !layout->takeAt(-1) && !layout->takeAt(100) && layout->count() == before);
        layout->addItem(new QSpacerItem(20, 100));
        QTest::qWait(10);
        check("native-spacer-preserved", layout->heightForWidth(300) == 112);
    }
    if (samples.isEmpty())
        qFatal("no masonry cases");
    QFile file(output.filePath("report.json"));
    if (!file.open(QIODevice::WriteOnly))
        qFatal("cannot write masonry report");
    file.write(
        QJsonDocument(QJsonObject{{"total", samples.size()}, {"failures", failures}, {"samples", samples}}).toJson());
    return failures ? 1 : 0;
}
