#include <QtTest>
#include <QApplication>

#include "ECarousel.h"
#include "style/ETheme.h"
#include "EConfigProvider.h"

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::EConfigProvider host;
    host.setAttribute(Qt::WA_DontShowOnScreen);
    host.resize(700, 350);
    EUI::ECarousel carousel(&host);
    carousel.setAutoplay(false);
    carousel.resize(600, 260);
    carousel.setSlideFactory(
        [](const QVariant &, int index, QWidget *parent)
        {
            auto *slide = new QLabel(QStringLiteral("Slide %1").arg(index + 1), parent);
            slide->setObjectName(QStringLiteral("carouselTestSlide%1").arg(index));
            slide->setAlignment(Qt::AlignCenter);
            slide->setStyleSheet("background:#3176b5;color:white;font-size:24px");
            return slide;
        });
    carousel.setModel(
        {QVariantMap{{"label", "First"}}, QVariantMap{{"label", "Second"}}, QVariantMap{{"label", "Third"}}});
    host.show();
    carousel.show();
    host.activateWindow();
    app.processEvents();
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    int failures     = 0;
    const auto check = [&failures](bool passed, const char *message)
    {
        if (!passed)
        {
            qCritical() << message;
            ++failures;
        }
    };
    const auto indicators = [&carousel] { return carousel.findChildren<EUI::EButton *>("carouselIndicator"); };
    auto *second          = indicators().at(1);
    QPointer<EUI::EButton> original(second);
    second->setFocus();
    app.processEvents();
    check(second->hasFocus(), "initial indicator focus");
    QSignalSpy changes(&carousel, &EUI::ECarousel::changed);
    QSignalSpy indices(&carousel, &EUI::ECarousel::indexChanged);
    QTest::keyClick(second, Qt::Key_Space);
    check(carousel.index() == 1 && changes.count() == 1 && indices.count() == 1, "indicator activation must emit once");
    check(indicators().at(1) == second && second->hasFocus(), "indicator activation must preserve object and focus");
    for (int step = 0; step < 30; ++step)
        carousel.next();
    check(indicators().size() == 3, "navigation must not accumulate deferred indicator widgets");
    check(indicators().at(1) == second, "navigation must reuse indicators");
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    check(original && original->hasFocus(), "navigation must preserve focused indicator lifetime");
    carousel.setTrigger("hover");
    QEvent enter(QEvent::Enter);
    QApplication::sendEvent(indicators().at(2), &enter);
    check(carousel.index() == 2, "hover activation must retain index mapping");
    carousel.setTrigger("click");
    indicators().last()->setFocus();
    carousel.setModel({QVariantMap{{"label", "Alpha"}}, QVariantMap{{"label", "Beta"}}});
    check(indicators().size() == 2, "shrinking model must remove excess indicators");
    check(indicators().at(1)->text() == "Beta", "reused indicator must update label");
    check(indicators().first()->hasFocus(), "removing focused indicator must focus current slide indicator");
    changes.clear();
    QTest::mouseClick(indicators().at(1), Qt::LeftButton);
    check(carousel.index() == 1 && changes.count() == 1, "reused indicator must not duplicate connections");
    carousel.setModel({1, 2, 3, 4});
    check(indicators().size() == 4 && indicators().last()->text().isEmpty(),
          "growing unlabeled model must update indicators");
    check(indicators().first()->width() == 18 && indicators().last()->width() == 6,
          "dot sizes must follow active index");
    for (auto *indicator : indicators())
        check(!indicator->isHidden() && indicator->parentWidget()->rect().contains(indicator->geometry()),
              "all added indicators must be visible and fit their container");
    host.setLocale(QStringLiteral("en_US"));
    for (auto *button : carousel.findChildren<EUI::EButton *>(QString(), Qt::FindDirectChildrenOnly))
        if (button->text() == QStringLiteral("›"))
            check(button->accessibleName() == "Next", "next name must switch to English");
    host.setLocale(QStringLiteral("zh_CN"));
    EUI::EButton *next     = nullptr;
    EUI::EButton *previous = nullptr;
    for (auto *button : carousel.findChildren<EUI::EButton *>(QString(), Qt::FindDirectChildrenOnly))
    {
        if (button->text() == QStringLiteral("›"))
            next = button;
        if (button->text() == QStringLiteral("‹"))
            previous = button;
    }
    check(next && next->accessibleName() == EUI::EConfigProvider::textFor(&carousel, "Next"),
          "next name must follow locale");
    check(previous && previous->accessibleName() == EUI::EConfigProvider::textFor(&carousel, "Previous"),
          "previous name must follow locale");
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    carousel.setType("card");
    check(carousel.findChild<QWidget *>("carouselTestSlide1")->width() == 420,
          "card neighbors must keep full layout width while their rendered content scales");
    check(carousel.findChild<QWidget *>("carouselTestSlide3")->isHidden(),
          "looping must not add a previous card before the first slide");
    carousel.setCardScale(.7);
    check(carousel.findChild<QWidget *>("carouselTestSlide1")->width() == 420,
          "changing card scale must not reflow neighbor content");
    const auto output = argc > 1 ? QString::fromLocal8Bit(argv[1]) : QStringLiteral("carousel");
    check(carousel.grab().save(output + "-light.png"), "light screenshot must save");
    auto *first = indicators().first();
    EUI::ETheme::instance()->setDark(true);
    check(indicators().first() == first, "theme change must reuse indicators");
    app.processEvents();
    check(carousel.grab().save(output + "-dark.png"), "dark screenshot must save");
    carousel.setModel({});
    check(carousel.count() == 0 && carousel.index() == -1 && indicators().isEmpty(),
          "empty model must clear indicators");
    qInfo() << "carousel checks failed:" << failures;
    return failures ? 1 : 0;
}
