#include <QTest>
#include <QScrollBar>
#include <QScrollArea>
#include <QApplication>
#include <QScopedPointer>

#include "EUI.h"
#include "../../example/src/ExampleCatalog.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    ExampleEntry entry;
    entry.name = "ETour";
    for (bool chinese : {true, false})
    {
        QScopedPointer<QWidget> page(createExampleApi(entry, chinese, nullptr));
        auto *frame = page->findChild<QScrollArea *>("galleryApiTableFrame");
        auto *table = page->findChild<QWidget *>("galleryApiTable");
        if (!frame || !table || table->findChildren<EUI::ECopyableText *>("galleryApiPropertyName").isEmpty())
            return 2;

        page->setAttribute(Qt::WA_DontShowOnScreen);
        page->show();
        for (int width : {997, 540, 760, 1280, 540, 997})
        {
            page->resize(width, 500);
            const auto fits = [=]
            {
                return table->size() == frame->viewport()->size() && frame->verticalScrollBar()->maximum() == 0 &&
                       frame->horizontalScrollBar()->maximum() == 0;
            };
            if (!QTest::qWaitFor(fits, 1000))
            {
                qWarning() << "Gallery API" << chinese << width << table->size() << frame->viewport()->size();
                return 1;
            }
        }
    }
    return 0;
}
