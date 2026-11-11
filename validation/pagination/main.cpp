#include <QtTest>
#include <QApplication>

#include "EPagination.h"
#include "style/ETheme.h"
#include "EConfigProvider.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::EConfigProvider host;
    host.setAttribute(Qt::WA_DontShowOnScreen);
    host.resize(1600, 200);
    EUI::EPagination pages(&host);
    pages.setTotal(100);
    pages.resize(1500, 50);
    host.show();
    pages.show();
    host.activateWindow();
    app.processEvents();
    int failures     = 0;
    const auto check = [&failures](bool passed, const char *message)
    {
        if (!passed)
        {
            qCritical() << message;
            ++failures;
        }
    };
    const auto button = [&pages](const QString &name, const QString &text = QString()) -> EUI::EButton *
    {
        for (auto *candidate : pages.findChildren<EUI::EButton *>(name, Qt::FindDirectChildrenOnly))
            if (!candidate->isHidden() && (text.isEmpty() || candidate->text() == text))
                return candidate;
        return nullptr;
    };
    auto *next = button("paginationNext");
    next->setFocus();
    app.processEvents();
    check(next->hasFocus(), "hidden native window must support initial focus");
    QSignalSpy changes(&pages, &EUI::EPagination::changed);
    QTest::keyClick(next, Qt::Key_Space);
    app.processEvents();
    check(pages.page() == 2, "Space must advance page");
    check(button("paginationNext")->hasFocus(), "next button must retain focus after refresh");
    if (auto *focused = app.focusWidget())
        QTest::keyClick(focused, Qt::Key_Space);
    check(pages.page() == 3, "consecutive Space presses must advance pages");
    check(changes.count() == 2, "each keyboard activation must emit changed once");
    pages.setPage(9);
    button("paginationNext")->setFocus();
    QTest::keyClick(button("paginationNext"), Qt::Key_Space);
    check(pages.page() == 10 && !button("paginationNext")->isEnabled(), "last page must disable next");
    check(button("paginationPage", "10")->hasFocus(), "disabled next must move focus to current page");
    pages.setPage(2);
    button("paginationPrevious")->setFocus();
    QTest::keyClick(button("paginationPrevious"), Qt::Key_Space);
    check(pages.page() == 1 && button("paginationPage", "1")->hasFocus(), "first page must retain usable focus");
    button("paginationPage", "2")->setFocus();
    QTest::keyClick(button("paginationPage", "2"), Qt::Key_Space);
    check(pages.page() == 2 && button("paginationPage", "2")->hasFocus(), "numbered page must retain focus");
    pages.setPage(8);
    check(button("paginationPage", "8")->hasFocus(), "removed page button must fall back to current page");
    pages.setEnabled(false);
    const int previousChanges = changes.count();
    check(!pages.next() && !pages.previous(), "disabled pagination must reject navigation");
    check(changes.count() == previousChanges, "disabled navigation must not emit changed");
    pages.setEnabled(true);
    EUI::EButton external("Outside", &host);
    external.move(0, 100);
    external.show();
    external.setFocus();
    pages.setTotal(200);
    check(external.hasFocus(), "refresh must not steal focus from external controls");
    pages.setPrevText("Previous page with custom text");
    pages.setNextText("Next page with custom text");
    app.processEvents();
    check(button("paginationPrevious")->width() >= button("paginationPrevious")->sizeHint().width(),
          "custom previous text must fit");
    check(button("paginationNext")->width() >= button("paginationNext")->sizeHint().width(),
          "custom next text must fit");
    host.setLocale(QStringLiteral("en_US"));
    check(button("paginationPrevious")->accessibleName() == "Previous page", "English previous accessible name");
    check(button("paginationNext")->accessibleName() == "Next page", "English next accessible name");
    host.setLocale(QStringLiteral("zh_CN"));
    check(button("paginationNext")->accessibleName() == QStringLiteral("下一页"), "Chinese accessible name");
    const auto output = argc > 1 ? QString::fromLocal8Bit(argv[1]) : QStringLiteral("pagination");
    check(pages.grab().save(output + "-light.png"), "light screenshot must save");
    EUI::ETheme::instance()->setDark(true);
    app.processEvents();
    check(external.hasFocus(), "theme changes must not steal external focus");
    check(pages.grab().save(output + "-dark.png"), "dark screenshot must save");
    qInfo() << "pagination checks failed:" << failures;
    return failures ? 1 : 0;
}
