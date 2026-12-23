#include <QTest>
#include <QListView>
#include <QScroller>
#include <QJsonArray>
#include <QScrollBar>
#include <QApplication>

#include "../../example/src/ExampleWindow.h"
#include "../../example/src/ExampleCatalog.h"

using namespace EUI;

int main(int argc, char **argv)
{
    QApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    ETheme::instance()->apply();
    installGalleryStyle();
    ExampleWindow window;
    window.setAttribute(Qt::WA_DontShowOnScreen);
    auto *content = window.findChild<EScrollbar *>("galleryContent");
    int failures  = 0;
    const auto check = [&](bool passed, const char *name)
    {
        if (!passed)
        {
            qWarning() << name;
            ++failures;
        }
    };
    check(content && !content->widget(), "A hidden window eagerly built the overview");
    check(!window.selectComponent("UnknownComponent") && !content->widget(), "Unknown component created a page");
    window.show();
    check(content->widget() && content->widget()->findChild<QWidget *>("galleryFeaturedGrid"),
          "The first show must display the overview");
    auto *brand    = window.findChild<QWidget *>("galleryBrandText");
    auto *title    = brand ? brand->findChild<ETypography *>() : nullptr;
    auto *subtitle = window.findChild<EText *>("galleryBrandSubtitle");
    check(title && subtitle && subtitle->y() == title->sizeHint().height() + 3, "Sidebar title or spacing compressed");
    auto *summary = content->widget()->findChild<EText *>("galleryOverviewSummary");
    check(summary && summary->text() == QStringLiteral("204 个组件 · 交互示例"), "Gallery component count");
    auto *tablePreview = content->widget()->findChild<ETable *>("galleryTablePreview");
    for (int width : {820, 1280})
    {
        window.resize(width, 840);
        QTest::qWait(50);
        check(tablePreview && tablePreview->horizontalScrollBar()->maximum() == 0 &&
                  tablePreview->columnWidth(0) + tablePreview->columnWidth(1) == tablePreview->viewport()->width(),
              "Both overview columns must fit without an overlay scrollbar");
    }
    window.setChinese(false);
    summary = content->widget()->findChild<EText *>("galleryOverviewSummary");
    check(summary && summary->text() == QStringLiteral("204 components · Interactive examples"),
          "English gallery component count");
    window.setChinese(true);
    {
        ExampleWindow direct(false);
        direct.setAttribute(Qt::WA_DontShowOnScreen);
        auto *target = direct.findChild<EScrollbar *>("galleryContent");
        check(direct.selectComponent("EButton"), "Cannot open a component before show");
        auto *first = target->widget();
        direct.show();
        check(first && first == target->widget() && first->findChild<QWidget *>("EButton"),
              "Showing the window replaced the requested component");
    }
    const auto open = [&](const QString &name)
    {
        if (!window.selectComponent(name))
            qFatal("Missing gallery page: %s", qPrintable(name));
        QTest::qWait(60);
        return content->widget();
    };
    if (QApplication::platformName() == "windows" && app.font().family() == "Microsoft YaHei UI")
    {
        const auto checkTypography = [&](const QString &name, int panelY, int previewY)
        {
            auto *page    = open(name);
            auto *heading = page->findChild<EText *>("galleryComponentTitle");
            auto *panel   = page->findChildren<QWidget *>("galleryExamplePanel").value(0);
            auto *preview = panel ? panel->findChild<QWidget *>("galleryPreview") : nullptr;
            check(heading && heading->height() == 39, "Gallery title line height");
            check(panel && panel->mapTo(page, QPoint()).y() == panelY, "First example panel position");
            check(preview && preview->mapTo(page, QPoint()).y() == previewY, "First preview position");
        };
        checkTypography("EButton", 153, 208);
        checkTypography("EInput", 202, 257);
        checkTypography("ETable", 153, 275);
    }
    {
        auto *dialog = open("ECommandPalette")->findChild<ECommandPalette *>();
        check(dialog, "Missing command palette");
        if (dialog)
        {
            dialog->setAttribute(Qt::WA_DontShowOnScreen);
            dialog->open();
            QTest::qWait(50);
            const auto shade = window.grab(QRect(800, 112, 1, 1)).toImage().pixelColor(0, 0);
            check(qAbs(shade.red() - 144) <= 1 && qAbs(shade.green() - 144) <= 1 && qAbs(shade.blue() - 146) <= 1,
                  "Command palette dimming differs from the Gallery canvas");
            dialog->close();
        }
        for (bool chinese : {false, true})
        {
            window.setChinese(chinese);
            auto *palette = open("ECommandPalette")->findChild<ECommandPalette *>();
            auto *input   = palette ? palette->findChild<EInput *>() : nullptr;
            check(input && input->placeholderText() == EConfigProvider::textFor(&window, "CommandSearch"),
                  "Command palette search must use the Gallery language");
        }
    }
    const auto showCase = [content](QWidget *page, int index)
    {
        auto *card = page->findChildren<QWidget *>("galleryPreview").value(index);
        if (!card)
            qFatal("Missing preview %d", index);
        content->verticalScrollBar()->setValue(card->mapTo(page, QPoint()).y() - 50);
        QTest::qWait(120);
        return card;
    };
    for (const auto &name : {QStringLiteral("ERadioGroup"), QStringLiteral("ECheckBoxGroup")})
    {
        auto *group = open(name)->findChildren<QWidget *>("galleryPreview").value(2);
        check(group && group->height() == 176, "Button groups wrapped despite sufficient preview space");
    }
    for (const auto &name : {"ERadio", "ECheckBox", "ERadioButton", "ECheckBoxButton"})
    {
        const auto cards = open(name)->findChildren<QWidget *>("galleryExamplePanel");
        const int first  = QByteArray(name) == "ECheckBox" ? 6 : 5;
        const int extra  = QByteArray(name).endsWith("Button") ? 1 : 2;
        check(cards.size() == first + extra, "Choice example count");
        for (int index = first; index < cards.size(); ++index)
        {
            auto *preview = cards[index]->findChild<QWidget *>("galleryPreview");
            auto *sample  = cards[first - 1]->findChild<QWidget *>("galleryPreview");
            check(preview && sample && preview->y() == sample->y(), "Choice examples must share the same heading height");
        }
    }
    auto *configuredTable = showCase(open("EConfigProvider"), 6)->findChild<ETable *>();
    check(configuredTable && configuredTable->columnWidth(0) == 150 && configuredTable->showOverflowTooltip(),
          "The configured table must keep the narrow column for its overflow tooltip");
    auto *beamPage = open("EBorderBeam");
    auto *beam     = showCase(beamPage, 0)->findChild<EBorderBeam *>();
    check(beam && beam->findChild<EText *>() && beam->findChild<EText *>()->text() == QStringLiteral("项目 Alpha"),
          "Border beam example label");
    for (int width : {820, 1280})
    {
        window.resize(width, 840);
        QTest::qWait(50);
        auto *card = showCase(beamPage, 0);
        check(beam && beam->width() == card->contentsRect().width() - 48 && beam->height() == 96,
              "Border beam must fill the preview after a resize");
    }
    if (beam)
        for (bool dark : {true, false})
        {
            ETheme::instance()->setDark(dark);
            QTest::qWait(50);
            const auto sample = beam->grab().toImage();
            const auto fill   = sample.pixelColor(sample.width() / 8, sample.height() / 2);
            check(fill.rgba() == ETheme::instance()->surface().rgba(), "Border beam must follow the theme surface");
        }
    auto *paused     = showCase(beamPage, 4)->findChild<EBorderBeam *>();
    auto *beamToggle = paused ? paused->findChild<EButton *>() : nullptr;
    check(beamToggle && beamToggle->text() == QStringLiteral("保存") && !paused->running(), "Border beam motion preview");
    if (beamToggle)
    {
        beamToggle->click();
        check(paused->running(), "Border beam did not resume");
        beamToggle->click();
        check(!paused->running(), "Border beam did not pause");
    }
    auto *surface = showCase(open("EShadow"), 0)->findChild<ERectangle *>();
    check(surface && surface->size() == QSize(220, 100), "Shadow preview surface");
    if (surface)
    {
        const auto image = surface->grab().toImage();
        const int center = image.width() / 2;
        check(image.pixelColor(center, 0) == image.pixelColor(center, image.height() / 8),
              "The shadow example adds a border to a borderless surface");
    }
    window.setChinese(false);
    auto *viewerButton = showCase(open("EImageViewer"), 0)->findChild<EButton *>();
    check(viewerButton && viewerButton->width() == viewerButton->sizeHint().width(),
          "A layout wrapper forced the preview button to a fixed width");
    auto *treePreview = showCase(open("ETree"), 0);
    bool partial = false;
    for (auto *label : treePreview->findChildren<EText *>())
        if (label->text().startsWith("Checked: "))
            partial = label->text().contains("    Partial: ");
    check(partial, "Tree selection summary must use the current translation");
    auto *rating = showCase(open("ERate"), 0)->findChild<ERate *>();
    check(rating && rating->width() == rating->sizeHint().width(), "Rating preview ignores the label width");
    auto *toggleRow   = showCase(open("ESwitch"), 1);
    auto *firstSwitch = toggleRow->findChild<ESwitch *>();
    check(firstSwitch && firstSwitch->width() == firstSwitch->sizeHint().width(), "Switch preview ignores its font");
    if (firstSwitch)
    {
        firstSwitch->setText("A longer switch label");
        QTest::qWait(20);
        check(firstSwitch->width() >= firstSwitch->sizeHint().width(), "Switch label clipped after a text change");
    }
    window.setChinese(true);
    auto *navigation = window.findChild<QTreeWidget *>("galleryNavigation");
    auto *panelPage  = open("ESplitterPanel");
    for (auto *splitter : panelPage->findChildren<ESplitter *>())
    {
        auto *owner = splitter->parentWidget();
        while (owner && owner != panelPage && owner->objectName() != "galleryPreview")
            owner = owner->parentWidget();
        check(owner && owner != panelPage, "Unlisted splitter is visible outside the preview");
    }
    auto *statusPage = open("EStatusView");
    auto *status     = statusPage->findChild<EStatusView *>();
    auto *selector   = statusPage->findChild<ESegmented *>();
    auto *ready      = status ? status->activeView()->findChild<EText *>() : nullptr;
    check(ready && selector && ready->geometry() == status->rect(), "Status preview content must fill the view");
    if (ready && selector)
    {
        for (int index : {1, 2, 3, 0})
        {
            selector->setCurrentIndex(index);
            check(ready->isVisibleTo(status) == (index == 0), "Status content did not follow the selected state");
        }
    }
    window.resize(820, 600);
    QTest::qWait(50);
    const auto selected = navigation->visualItemRect(navigation->currentItem());
    check(selected.isValid() && selected.top() >= 0 && selected.top() + 32 <= navigation->viewport()->height(),
          "Resizing hid the current navigation highlight");
    window.resize(1280, 840);
    QTest::qWait(40);
    open("ETabs");
    navigation->verticalScrollBar()->setValue(100);
    open("ESteps");
    check(navigation->verticalScrollBar()->value() == 100, "Selecting a visible page reset the navigation");
    auto *page = open("ERow");
    check(navigation->visualItemRect(navigation->currentItem()).top() >= 0, "Selected navigation entry clipped");
    auto *row  = page->findChild<ERow *>("ERow");
    for (int width : {1280, 820, 1420, 1280})
    {
        const int previousWidth = row->width();
        const bool resizing     = width != window.width();
        window.resize(width, 840);
        check(QTest::qWaitFor(
                  [&]
                  {
                      const int lines = row->width() < 768 ? 3 : row->width() < 992 ? 2 : 1;
                      return (!resizing || row->width() != previousWidth) && row->height() == 68 * lines - 12;
                  }),
              "Grid breakpoint must follow the available preview width");
    }
    for (const auto &name : {"ESlider", "ERangeSlider", "ETextArea", "EMegaMenu", "EProgress", "ECollapse"})
    {
        page = open(name);
        auto *sample = page->findChild<EContainer *>(name);
        auto *field  = sample ? sample->findChild<QWidget *>(QString(), Qt::FindDirectChildrenOnly) : nullptr;
        check(field, name);
        if (!field)
            continue;
        const int preferred = field->width();
        for (int width : {820, 1280})
        {
            window.resize(width, 840);
            QTest::qWait(50);
            check(field->width() == qMin(preferred, sample->width()), name);
            if (auto *slider = qobject_cast<ESlider *>(field))
            {
                auto *input = slider->findChild<ESpinBox *>("sliderInput");
                if (input)
                    check(sample->rect().contains(input->mapTo(sample, input->rect().bottomRight())),
                          "Slider input was clipped");
            }
        }
    }
    page = open("EIcon");
    auto *icons      = page->findChild<QListView *>("galleryIconGrid");
    auto *iconCopy   = page->findChild<EButton *>("galleryIconCopyCode");
    auto *iconSearch = page->findChild<EInput *>("galleryIconSearch");
    check(iconCopy && iconCopy->text() == QStringLiteral("复制源码"), "Icon copy action must describe its source");
    check(icons && iconSearch, "Missing icon browser");
    if (icons && iconSearch)
    {
        for (int width : {820, 913, 914, 915, 1201, 1280})
        {
            window.resize(width, 840);
            QTest::qWait(60);
            const int columns = qMax(1, icons->width() / 144);
            const auto cell   = [icons](int i) { return icons->visualRect(icons->model()->index(i, 0)); };
            check(cell(0).isValid() && cell(columns - 1).top() == cell(0).top() &&
                      cell(columns).top() == cell(0).top() + 96,
                  "The last icon column wrapped to the next row");
        }
        const auto count = icons->model()->rowCount();
        iconSearch->setText("EIcons.ABBR_API");
        check(icons->model()->rowCount() == 1 && icons->height() == 96, "Icon search did not shrink the grid");
        iconSearch->clear();
        check(icons->model()->rowCount() == count && icons->height() == 384, "Icon grid was not restored");
    }
    page = open("EPagination");
    auto *pagination = page->findChild<QWidget *>("EPagination");
    auto *pages      = pagination ? pagination->findChild<EPagination *>() : nullptr;
    auto *initial    = page->findChild<QWidget *>("EPagination4");
    auto *third      = initial ? initial->findChild<EPagination *>() : nullptr;
    check(third && third->page() == 3 && third->pageSize() == 20, "The preset pagination example must start on page 3");
    check(pages && pages->setPage(4), "Set the initial page before resizing");
    window.resize(820, 620);
    QTest::qWait(80);
    auto *numbers = page->findChild<EPagination *>("galleryPageNumbers");
    check(pages && numbers && numbers->isVisible() && numbers->y() >= pages->height() + 12 && numbers->page() == 4,
          "Narrow pagination must wrap the page numbers and keep the current page");
    if (numbers && pages)
    {
        numbers->next();
        check(pages->page() == 5, "Page buttons must update the page jumper");
        pages->setPageSize(20);
        check(numbers->pageSize() == 20 && numbers->pageCount() == 13, "Changing the page size must update both rows");
        window.resize(1280, 840);
        QTest::qWait(60);
        check(!numbers->isVisible() && pages->page() == 5 && pages->pageSize() == 20 &&
                  pages->findChild<EButton *>("paginationPrevious"),
              "The full pagination row must preserve the selection");
        window.resize(820, 620);
        QTest::qWait(60);
    }
    page = open("EDescriptions");
    auto *descriptions = page->findChild<EDescriptions *>();
    check(descriptions && descriptions->columns() == 2, "Narrow descriptions must use two columns");
    window.resize(1280, 840);
    QSize previousSize;
    check(descriptions && QTest::qWaitFor(
                              [&]
                              {
                                  const auto size   = descriptions->size();
                                  const bool stable = size == previousSize;
                                  previousSize      = size;
                                  return stable && descriptions->columns() == 3 &&
                                         size.height() == descriptions->sizeHint().height();
                              }),
          "Wide descriptions must restore three columns");
    if (descriptions)
    {
        const auto initialFont = descriptions->font();
        const auto initialSize = descriptions->size();
        for (bool dark : {true, false})
        {
            ETheme::instance()->setDark(dark);
            QCoreApplication::processEvents();
            check(QTest::qWaitFor(
                      [&] { return descriptions->font() == initialFont && descriptions->size() == initialSize; }),
                  "Changing theme must preserve description cell fonts and layout");
        }
    }
    page           = open("ETimeline");
    auto *timeline = page->findChild<ETimeline *>();
    check(timeline && timeline->width() == 600, "A wide timeline must reach its configured width limit");
    window.resize(820, 620);
    QTest::qWait(60);
    check(timeline && timeline->width() == timeline->parentWidget()->width(), "The timeline must fit its preview");
    page = open("EMessage");
    auto *actions      = page->findChild<QWidget *>("EMessage");
    const auto buttons = actions ? actions->findChildren<EButton *>() : QList<EButton *>();
    check(buttons.size() == 5 && buttons.last()->y() > buttons.first()->y() &&
              buttons.last()->parentWidget()->rect().contains(buttons.last()->geometry()),
          "Message actions must remain visible after wrapping");
    window.resize(1280, 840);
    page = open("ETabs");
    auto *tabs  = page->findChild<ETabs *>("webNavigationTabs");
    auto *allow = page->findChild<ESwitch *>("webNavigationAllowLeave");
    check(tabs && allow && tabs->width() == 942 && tabs->count() == 2, "Guarded tab layout");
    if (tabs && allow)
    {
        allow->setChecked(false);
        check(!tabs->select(1) && tabs->currentIndex() == 0, "Disabled tab switching");
        allow->setChecked(true);
        check(tabs->select(1) && tabs->currentIndex() == 1, "Enabled tab switching");
    }
    auto *editable = page->findChild<ETabs *>("galleryEditableTabs");
    auto *resetTabs = page->findChild<EButton *>("galleryRestoreTabs");
    auto *currentTab = page->findChild<EText *>("galleryCurrentTab");
    check(editable && resetTabs && currentTab && editable->count() == 4 && editable->width() == 942 &&
              editable->height() == 40 && !editable->isTabEnabled(3),
          "Editable tab bar, current label and restore button");
    if (editable && resetTabs && currentTab)
    {
        check(editable->select(1) && currentTab->text().endsWith(editable->tabText(1)), "Tab label after selection");
        check(editable->requestAdd() && editable->count() == 5 && editable->select(4) &&
                  currentTab->text().endsWith(editable->tabText(4)),
              "New tab and active label");
        check(editable->closeTab(4) && editable->closeTab(1) && editable->count() == 3,
              "Closing an editable tab");
        resetTabs->click();
        check(editable->count() == 4 && currentTab->text().endsWith(editable->tabText(editable->currentIndex())),
              "Restoring the original tabs");
    }
    page = open("EStatistic");
    const auto statistics = page->findChildren<EStatistic *>();
    check(statistics.size() >= 2 && statistics.first()->width() == statistics.first()->sizeHint().width() &&
              statistics[1]->x() - statistics.first()->geometry().right() == 49,
          "Statistics must use the current font metrics and keep the gap");
    page = open("ETransfer");
    auto *items = page->findChild<QListWidget *>("transferSource");
    check(items && items->count() == 4 && items->viewport()->height() >= 128 &&
              items->item(1)->text() == QStringLiteral("网页端") &&
              !(items->item(2)->flags() & Qt::ItemIsEnabled),
          "Transfer options must use the active language and respect locked items");
    auto *targetList = page->findChild<QListWidget *>("transferTarget");
    auto *emptyText  = targetList ? targetList->viewport()->findChild<EText *>() : nullptr;
    for (int width : {821, 1280})
    {
        window.resize(width, 840);
        QTest::qWait(40);
        check(emptyText && emptyText->isVisibleTo(targetList) && emptyText->size() == emptyText->sizeHint() &&
                  emptyText->x() == qRound(targetList->viewport()->width() / 2.) - qRound(emptyText->width() / 2.),
              "Empty transfer label lost its center after resize");
    }
    const auto transfers = page->findChildren<ETransfer *>();
    if (!transfers.isEmpty() && emptyText)
    {
        transfers.first()->setLocale(QLocale(QLocale::English));
        check(emptyText->text() == "No options" && emptyText->size() == emptyText->sizeHint(),
              "Empty transfer label did not follow the new locale");
        transfers.first()->setLocale(QLocale(QLocale::Chinese));
    }
    check(items && items->sizeHintForRow(0) == 32 && transfers.size() == 7 && transfers[1]->value() == QVariantList{2} &&
              transfers[2]->value() == QVariantList{"qt"} && transfers[3]->value().isEmpty() &&
              !transfers[4]->isEnabled() && transfers[5]->value() == QVariantList{2, 3} &&
              transfers[6]->width() == 700 && transfers[6]->value() == QVariantList{3},
          "Transfer examples must match the selection, order and drag descriptions");
    if (transfers.size() == 7)
    {
        auto *order = transfers[5];
        const auto arrows = order->findChildren<ETextButton *>("transferReorder");
        check(arrows.size() == 4 && !arrows.last()->isEnabled(), "Reorder before selection");
        order->checkKey(2, true, true);
        if (arrows.size() == 4)
        {
            arrows.last()->click();
            check(order->value() == QVariantList{3, 2}, "Reorder selected entries in the target panel");
        }
    }
    page = open("ESpinBox");
    const auto spinBoxes = page->findChild<QWidget *>("galleryPreview")->findChildren<ESpinBox *>();
    check(spinBoxes.size() == 2 && spinBoxes[0]->sizeHint().width() == 140 && spinBoxes[1]->sizeHint().width() == 117,
          "The spin box padding must not depend on the Qt style");
    page = open("EMediaPlayer");
    auto *media = page->findChild<QWidget *>("galleryPreview");
    auto *player = media->findChild<EMediaPlayer *>();
    auto *mute = media->findChild<ESwitch *>();
    auto *play = media->findChild<EButton *>();
    auto *progress = media->findChild<ESlider *>("mediaProgress");
    check(player && mute && play && !play->isEnabled() && progress && !progress->isEnabled() &&
              progress->width() == 480 && page->findChildren<EMediaPlayer *>().size() == 1,
          "Media player preview needs playback, mute and seek controls without loading other players");
    if (player && mute)
    {
        if (player->available())
            check(player->grab().toImage().pixelColor(12, 12) == QColor("#141414"),
                  "An empty video surface must use the media background color");
        mute->click();
        check(player->muted(), "Media mute switch did not reach the player");
    }
    const auto players = page->findChildren<QWidget *>("galleryPreview");
    const auto errorPlaceholder = players.value(4) ? players[4]->height() : 0;
    for (int index = 1; index < players.size(); ++index)
    {
        auto *stage = players[index];
        content->verticalScrollBar()->setValue(stage->mapTo(page, QPoint()).y() - 80);
        QTest::qWait(70);
        auto *video = stage->findChild<EMediaPlayer *>();
        check(video && video->size() == QSize(640, 220) && video->controlsVisible() == (index != 3),
              "Player size and controls after scrolling");
    }
    check(players.size() == 5 && errorPlaceholder == players[4]->height(),
          "Media error feedback must not shift the preview when loaded");
    if (auto *stage = players.value(4))
    {
        auto *path    = stage->findChild<EInput *>();
        auto *missing = path ? path->findChild<EButton *>() : nullptr;
        auto *error   = stage->findChild<EText *>("mediaStatus");
        auto *video   = stage->findChild<EMediaPlayer *>();
        check(path && path->clearable() && missing && video && error, "Media error controls");
        if (path && missing && video && video->available() && error)
        {
            const auto waiting = error->text();
            missing->click();
            check(QTest::qWaitFor([&] { return !video->errorString().isEmpty(); }, 5000) &&
                      error->text() == video->errorString(),
                  "Missing media must display the playback error");
            QTest::mouseClick(path, Qt::LeftButton, Qt::NoModifier,
                              QPoint(path->width() - path->textMargins().right(), path->height() / 2));
            check(video->source().isEmpty() && video->errorString().isEmpty() && error->text() == waiting,
                  "Clearing the path must restore the waiting state");
        }
    }
    page = open("EWizard");
    const auto wizards = page->findChildren<EWizard *>();
    auto *wizard       = wizards.value(0);
    auto *input        = wizard ? qobject_cast<EInput *>(wizard->currentPage()) : nullptr;
    check(wizard && wizard->width() == 520 && input && input->visibleRegion().boundingRect().height() == 160,
          "Wizard input must fill the visible page on entry");
    if (input)
    {
        input->setText("Project");
        check(wizard->next() && wizard->current() == 1 && wizard->currentPage() != input, "Wizard next page");
        check(wizard->previous() && wizard->currentPage() == input && input->text() == "Project",
              "Wizard must keep input on return");
    }
    wizard = wizards.value(1);
    input  = wizard ? qobject_cast<EInput *>(wizard->currentPage()) : nullptr;
    check(input && !wizard->next() && wizard->current() == 0, "Wizard empty input validation");
    if (input)
    {
        input->setText("Project");
        check(wizard->next() && wizard->current() == 1, "Wizard valid input");
    }
    page = open("ESteps");
    auto *steps = page->findChild<ESteps *>();
    auto *next  = page->findChild<EButton *>("galleryNextStep");
    check(next && steps && steps->width() == 942 && steps->current() == 1, "Project steps layout");
    if (next && steps)
    {
        for (int i : {2, 3, 0})
        {
            next->click();
            check(steps->current() == i, "Step progression and restart");
        }
    }
    page = open("EAnchor");
    auto *anchor = page->findChild<EAnchor *>();
    check(anchor && anchor->items().size() == 3 && anchor->target() && anchor->target()->height() == 180,
          "Anchor section model and viewport");
    if (anchor && anchor->target())
    {
        anchor->setDuration(0);
        check(anchor->scrollTo(2) && anchor->target()->verticalScrollBar()->value() == 440,
              "Anchor did not scroll to the resources section");
    }
    page = open("EAffix");
    auto *affix = page->findChild<EAffix *>();
    check(affix && affix->target() && affix->target()->height() == 180 && !affix->fixed(), "Initial affix state");
    if (affix && affix->target())
    {
        affix->target()->verticalScrollBar()->setValue(120);
        QTest::qWait(20);
        check(affix->fixed(), "Scrolled affix state");
    }
    page = open("EBacktop");
    auto *back     = page->findChild<EBacktop *>();
    auto *backArea = page->findChild<QScrollArea *>();
    check(back && backArea && !back->isVisible(), "Backtop should start hidden");
    if (back && backArea)
    {
        auto *bar = backArea->verticalScrollBar();
        bar->setValue(100);
        check(back->isVisible() && backArea->height() == 180, "Backtop threshold");
        back->setDuration(0);
        back->click();
        check(!bar->value() && !back->isVisible(), "Backtop click did not return to the beginning");
    }
    auto *retarget    = showCase(page, 6);
    const auto lists  = retarget->findChildren<EScrollbar *>();
    auto *switcher    = retarget->findChild<EButton *>("galleryBacktopSwitch");
    auto *targetLabel = retarget->findChild<EText *>("galleryBacktopTarget");
    auto *returnTop   = retarget->findChild<EBacktop *>();
    check(switcher && targetLabel && returnTop && lists.size() == 2, "Backtop retarget controls");
    if (switcher && targetLabel && returnTop && lists.size() == 2)
    {
        auto *first  = lists.first()->verticalScrollBar();
        auto *second = lists.last()->verticalScrollBar();
        returnTop->setDuration(0);
        check(switcher->text() == QStringLiteral("切换回顶目标") && targetLabel->text().endsWith("A") &&
                  first->value() == 260 && second->value() == 260,
              "Backtop should start on list A");
        first->setValue(156);
        switcher->click();
        check(targetLabel->text().endsWith("B") && second->value() == 260, "Backtop did not switch to list B");
        returnTop->click();
        check(!second->value() && first->value() == 156, "Backtop should only scroll list B");
        switcher->click();
        check(targetLabel->text().endsWith("A") && returnTop->isVisible() && first->value() == 156,
              "Backtop did not preserve list A when switching back");
        returnTop->click();
        switcher->click();
        check(!first->value() && !second->value(), "Switching targets moved a list away from the beginning");
    }
    page = open("EForm");
    auto *validationPanel = showCase(page, 1);
    auto *formNote        = validationPanel->findChild<EText *>("galleryFormStatus");
    auto *formActions     = validationPanel->findChild<ESpace *>();
    auto *validateButton  = formActions ? formActions->findChild<EButton *>() : nullptr;
    check(formNote && validateButton && formNote->mapTo(validationPanel, QPoint()).y() ==
              validateButton->mapTo(validationPanel, QPoint()).y() + validateButton->height() + 10,
          "Form actions and feedback must use the same row spacing");
    page = open("EFormItem");
    auto *email      = page->findChild<EFormItem *>("galleryFormItem");
    auto *reset      = page->findChild<EButton *>("galleryFormReset");
    auto *validate   = page->findChild<EButton *>("galleryFormValidate");
    auto *formStatus = page->findChild<EDescriptions *>("galleryFormFeedback");
    check(email && validate && reset && formStatus && email->width() == 560 &&
              email->value().toString() == "demo@example.com" && email->validationState() == 1,
          "Standalone form item must show its email and validation feedback");
    if (email && validate && reset)
    {
        email->setValue("invalid");
        validate->click();
        check(email->validationState() == 3 && !email->message().isEmpty(), "Invalid email accepted");
        email->setValue("valid@example.com");
        validate->click();
        check(email->validationState() == 1, "Valid email rejected");
        reset->click();
        check(email->validationState() == 0 && email->value().toString() == "demo@example.com", "Email reset");
    }
    for (int index = 1; index <= 4; ++index)
    {
        auto *preview = showCase(page, index);
        auto *field   = preview->findChild<EFormItem *>();
        auto *editor  = preview->findChild<EInput *>();
        check(field && editor && field->validationState() == 3 && !field->message().isEmpty() &&
                  editor->isEnabled() == (index != 4), "Required, aligned, automatic and disabled form examples");
        if (index == 3 && field && editor)
        {
            editor->setText("OK");
            QTest::qWait(25);
            check(field->validationState() == 3, "Short project name accepted");
            editor->setText("Project");
            QTest::qWait(25);
            check(field->validationState() == 1, "Valid project name rejected");
        }
    }
    auto *account = showCase(page, 5)->findChild<EInput *>();
    check(account && account->width() == 280, "Account field should fill the focus example");
    page = open("ECaptcha");
    auto *captcha   = page->findChild<ECaptcha *>();
    auto *code      = page->findChild<EInput *>("galleryCaptchaInput");
    auto *verify    = page->findChild<EButton *>("galleryVerifyCaptcha");
    auto *result    = page->findChild<EText *>("galleryCaptchaStatus");
    check(captcha && code && verify && result && captcha->length() == 5, "Captcha verification controls");
    if (captcha && code && verify && result)
    {
        verify->click();
        const auto invalid = result->text();
        code->setText(captcha->code());
        verify->click();
        check(!invalid.isEmpty() && result->text() != invalid && !result->text().isEmpty(), "Captcha feedback");
    }
    page = open("ECascader");
    auto *cascader = page->findChild<ECascader *>("webFormCascader");
    check(cascader && cascader->width() == 440 && cascader->value().toList().isEmpty(), "Empty cascader");
    page = open("ETreeSelect");
    auto *treeChoice = page->findChild<ETreeSelect *>("webFormTreeSelect");
    auto *strict     = page->findChild<ESwitch *>("galleryIndependentSelection");
    check(treeChoice && strict && treeChoice->width() == 360 && treeChoice->isSelected("archived"),
          "Tree selection and cached item");
    if (strict && treeChoice)
    {
        strict->setChecked(true);
        treeChoice->selectValue("engineering");
        check(treeChoice->isSelected("engineering") && !treeChoice->isSelected("desktop"), "Independent selection");
    }
    page = open("EAutocomplete");
    auto *technology = showCase(page, 2)->findChild<EAutocomplete *>();
    check(technology && technology->placeholderText() == QStringLiteral("输入 Qt 或 QML"),
          "Missing autocomplete placeholder");
    auto *city = page->findChild<EAutocomplete *>("webUploadAutocomplete");
    auto *query = page->findChild<EText *>("galleryCityQuery");
    check(city && query && city->width() == 420, "City autocomplete preview");
    if (city && query)
    {
        city->setText("Seattle");
        check(query->text().endsWith("Seattle"), "City autocomplete feedback");
    }
    page = open("EListy");
    auto *locate = showCase(page, 4)->findChild<EButton *>();
    check(locate && locate->width() == locate->sizeHint().width(), "List header action fills the entire row");
    page = open("EBadge");
    auto *visibility = showCase(page, 4);
    auto *hideBadge  = visibility->findChild<ESwitch *>();
    auto *badge      = visibility->findChild<EBadge *>();
    check(badge && hideBadge && badge->width() == badge->sizeHint().width() && badge->badgeVisible(),
          "Badge anchor must match the notification button");
    if (badge && hideBadge)
    {
        hideBadge->setChecked(true);
        check(!badge->badgeVisible(), "Hidden badge is still visible");
        hideBadge->setChecked(false);
        check(badge->badgeVisible(), "Badge did not return after toggling");
    }
    page = open("EInputGroup");
    auto *gapPreview = showCase(page, 5);
    auto *gap        = gapPreview->findChild<ESpinBox *>();
    auto *inputs     = gapPreview->findChild<EInputGroup *>();
    check(gap && inputs && gap->mapTo(gapPreview, QPoint()).y() < inputs->mapTo(gapPreview, QPoint()).y(),
          "Input spacing editor must come before the fields");
    if (gap && inputs)
    {
        const auto fields = inputs->findChildren<EInput *>(QString(), Qt::FindDirectChildrenOnly);
        check(fields.size() == 2 && fields[0]->placeholderText() == "First" &&
                  fields[1]->placeholderText() == QStringLiteral("最后一项"),
              "Custom spacing input placeholders");
        if (fields.size() == 2)
            for (int space : {0, 48, 16})
            {
                gap->setValue(space);
                QTest::qWait(25);
                check(fields[1]->x() - fields[0]->geometry().right() - 1 == space,
                      "Input group did not follow the spacing editor");
            }
    }
    page = open("EListbox");
    auto *customList = showCase(page, 4)->findChild<EListbox *>();
    check(customList && customList->count() == 4 && !customList->item(2)->flags().testFlag(Qt::ItemIsEnabled),
          "Custom listbox option state");
    if (customList)
    {
        int labels = 0;
        for (auto *label : customList->findChildren<EText *>())
            if (label->text().startsWith(QStringLiteral("★ ")))
                ++labels;
        check(labels == 4, "Listbox preview must use the custom label for every option");
    }
    page = open("EMention");
    auto *member = showCase(page, 2)->findChild<EMention *>();
    check(member && member->placeholderText() == QStringLiteral("输入 @Alice 或 @Bob"), "Member mention placeholder");
    if (member)
    {
        member->setText("@Da");
        member->moveCursor(QTextCursor::End);
        check(member->matches() == QVariantList{QString("David")}, "Missing mention candidate");
        member->close();
    }
    auto *mention = page->findChild<EMention *>("webUploadMention");
    auto *actual  = page->findChild<EText *>("galleryMentionText");
    check(mention && actual && mention->size() == QSize(520, 80), "Multiline mention preview");
    if (mention && actual)
    {
        mention->setText("@alice");
        check(actual->text().endsWith("@alice"), "Mention feedback");
    }
    page = open("ETimeSelect");
    auto *time = page->findChild<ETimeSelect *>("webDatesTimeSelect");
    auto *timeStatus = page->findChild<EText *>("gallerySelectedTime");
    check(time && timeStatus && time->width() == 260 && time->value().toString().isEmpty() &&
              time->timeOptions().size() == 20 && time->timeOptions().last() == "18:10",
          "Time slots must be empty initially and include the requested end time");
    if (time && timeStatus)
    {
        check(time->lineEdit() && !time->lineEdit()->placeholderText().isEmpty(), "Editable time has no placeholder");
        time->setValue("09:30");
        check(timeStatus->text().endsWith("09:30"), "Time selection did not update the status");
    }
    const QLocale chinese(QLocale::Chinese, QLocale::China);
    page = open("EDatePicker");
    auto *type = page->findChild<ESelect *>("webFormDateType");
    auto *date = page->findChild<EDatePicker *>("webFormDatePicker");
    check(type && date && type->width() == 240 && date->width() == 480 && date->type() == "date" &&
              type->y() < date->y() && type->options().size() == 13,
          "Date selector and calendar field layout");
    if (type && date)
    {
        check(date->panel()->firstDayOfWeek() == chinese.firstDayOfWeek() &&
                  date->endPanel()->firstDayOfWeek() == chinese.firstDayOfWeek(),
              "Both date picker panels must use the Chinese locale");
        date->setValue("2026-10-12");
        type->selectValue("monthrange");
        check(date->type() == "monthrange" && date->text().isEmpty(), "Date mode change retained an invalid value");
    }
    window.setChinese(false);
    page = open("ECalendar");
    auto *calendar = page->findChild<ECalendar *>();
    bool release = false;
    if (calendar)
        for (auto *label : calendar->findChildren<EText *>())
            if (label->property("date").toDate() == QDate(2026, 10, 10))
                release = label->text() == "10\nRelease";
    check(release, "Calendar example must use the English release label");
    page = open("EDatePicker");
    auto *englishDate = page->findChild<EDatePicker *>("webFormDatePicker");
    check(englishDate && englishDate->panel()->firstDayOfWeek() == Qt::Sunday &&
              englishDate->endPanel()->firstDayOfWeek() == Qt::Sunday,
          "Both date picker columns must use the input locale");
    page = open("EDatePickerPanel");
    auto *english = page->findChild<EDatePickerPanel *>("webFormDatePanel");
    check(english && english->firstDayOfWeek() == Qt::Sunday, "The English date panel must start on Sunday");
    window.setChinese(true);
    page = open("EDatePickerPanel");
    auto *panel = page->findChild<EDatePickerPanel *>("webFormDatePanel");
    check(panel && panel->width() == 360 && panel->type() == "daterange" && panel->value().toList().isEmpty(),
          "Date panel must open without an example range already selected");
    if (panel)
    {
        check(panel->firstDayOfWeek() == chinese.firstDayOfWeek(), "Chinese date panel week start");
        panel->setLocale(QLocale(QLocale::English, QLocale::UnitedStates));
        check(panel->firstDayOfWeek() == Qt::Sunday, "A locale change must update the date columns");
        panel->setLocale(QLocale(QLocale::English, QLocale::UnitedKingdom));
        check(panel->firstDayOfWeek() == Qt::Monday, "The UK week must start on Monday");
        panel->setLocale(chinese);
        check(panel->firstDayOfWeek() == chinese.firstDayOfWeek(), "Restoring the locale must restore the date columns");
        check(panel->selectDate(QDate::currentDate()) && panel->selectDate(QDate::currentDate().addDays(2)) &&
                  panel->value().toList().size() == 2,
              "Date panel range selection");
    }
    page = open("EMeterGroup");
    auto *meter = page->findChild<EMeterGroup *>();
    check(meter && meter->width() == 360 && meter->values().value(0).toMap().value("value").toInt() == 40,
          "Segmented meter model or geometry");
    page = open("EImage");
    for (auto *viewer : window.findChildren<EImageViewer *>())
        check(!viewer->isVisible(), "Opening the page also opened an image viewer");
    page = open("EImageViewer");
    const auto previews = page->findChildren<QWidget *>("galleryPreview");
    if (previews.size() == 7)
    {
        const auto openViewer = [&](int index) -> EImageViewer *
        {
            auto *trigger = previews[index]->findChild<EButton *>();
            if (!trigger)
                return nullptr;
            trigger->click();
            for (auto *viewer : window.findChildren<EImageViewer *>())
                if (viewer->isVisible())
                {
                    viewer->close();
                    return viewer;
                }
            return nullptr;
        };
        auto *single = openViewer(1);
        auto *second = openViewer(2);
        auto *options = openViewer(3);
        auto *steps = openViewer(4);
        check(single && single->urlList().size() == 1 && !single->isVisible(), "Single image viewer");
        check(second && second->urlList().size() == 5 && second->currentIndex() == 1 && !second->infinite(),
              "Initial image and bounds");
        check(options && options->minScale() == .5 && options->maxScale() == 2 && options->hideOnClickModal() &&
                  !options->showProgress() && steps && steps->zoomRate() == 1.5,
              "Viewer zoom and closing options");
        for (int index : {5, 6})
        {
            auto *image = previews[index]->findChild<EImage *>();
            check(image && image->size() == QSize(260, 160) && image->showThumbnails() &&
                      image->allowDownload() == (index == 5),
                  "Viewer thumbnail and download examples");
        }
    }
    else
        check(false, "Image viewer example count");
    page = open("EParallaxView");
    auto *view = page->findChild<EParallaxView *>();
    check(view && view->size() == QSize(942, 280) && view->verticalScrollBar()->maximum() == 416,
          "Parallax viewport or content height");
    page = open("EClip");
    auto *clip   = page->findChild<EClip *>();
    auto *button = clip ? clip->findChild<EButton *>() : nullptr;
    check(clip && clip->radius() == 32 && button, "Missing interactive clip");
    if (button)
    {
        const auto previous = button->text();
        button->click();
        check(previous != button->text(), "Clipped button did not respond");
    }
    page = open("EAcrylic");
    auto *glass = page->findChild<EAcrylic *>();
    check(glass && glass->size() == QSize(320, 170) && glass->sourceItem() && glass->sourceItem()->height() == 240,
          "Acrylic backdrop or glass geometry");
    page = open("ECarousel");
    auto *slides = page->findChild<QWidget *>("ECarousel");
    auto *carousel = slides->findChild<ECarousel *>();
    check(carousel && carousel->size() == QSize(600, 220), "Carousel should use the available stage width");
    auto *jump = slides->findChild<EButton *>("galleryNextSlide");
    if (jump)
        jump->click();
    check(jump && carousel && carousel->index() == 1, "Named slide navigation");
    const auto stages = page->findChildren<QWidget *>("galleryPreview");
    check(stages.size() == 5, "Carousel example count");
    for (int index = 0; index < stages.size(); ++index)
    {
        auto *preview = stages[index];
        content->verticalScrollBar()->setValue(preview->mapTo(page, QPoint()).y() - 100);
        QTest::qWait(40);
        auto *slider = preview->findChild<ECarousel *>();
        check(slider && slider->count() == 3, "Scrolling did not load the carousel");
        if (!slider)
            continue;
        if (index == 2)
            check(slider->type() == "card" && slider->indicatorPosition() == "outside" && !slider->autoplay(),
                  "Carousel cards and outside indicators");
        if (index == 3)
        {
            check(slider->direction() == "vertical" && slider->index() == 1 && !slider->loop() && !slider->autoplay(),
                  "Vertical carousel must start on the second slide");
            slider->setMotionBlur(true);
            slider->next();
            QTest::qWait(350);
            slider->next();
            check(slider->index() == 2, "Vertical carousel must stop at the last slide");
        }
        if (index == 4)
        {
            auto *status = preview->findChild<EText *>("gallerySlideNumber");
            slider->next();
            check(status && status->text().endsWith("2"), "Manual carousel index feedback");
        }
    }
    content->verticalScrollBar()->setValue(0);
    QTest::qWait(40);
    page = open("EQRCode");
    auto *qr = page->findChild<QWidget *>("EQRCode");
    input = qr->findChild<EInput *>();
    check(input && input->text() == "https://example.com", "QR code input missing");
    if (input)
    {
        input->setText("EUI");
        check(qr->findChild<EQRCode *>()->text() == "EUI", "QR code input did not update the preview");
    }
    const auto codes = page->findChildren<EQRCode *>();
    const auto qrInputs = page->findChildren<EInput *>();
    check(codes.size() == 10 && codes[4]->text() == QStringLiteral("EUI 设计系统") &&
              codes[5]->text() == "EUI / Qt Quick" && codes[8]->errorCorrection() == 3,
          "QR color and error correction content");
    if (qrInputs.size() == 2 && codes.size() == 10)
    {
        auto *live = qrInputs.last();
        check(live->width() == 480 && live->y() < codes.last()->y() && live->text() == "EUI",
              "QR live input position and initial text");
        live->setText("1234");
        check(codes.last()->text() == "1234", "QR live updates");
    }
    else
        check(false, "QR live input missing");
    for (const QString &name : {"EFilePicker", "EFolderPicker"})
    {
        page = open(name);
        auto *chooser = page->findChild<EFilePicker *>();
        check(chooser && chooser->width() == 420 && page->findChild<QWidget *>("galleryPreview")->height() == 96,
              "File picker width or empty status height");
        if (name == "EFolderPicker")
        {
            auto *custom  = showCase(page, 3)->findChild<EFolderPicker *>();
            auto *compact = showCase(page, 4)->findChild<EFolderPicker *>();
            check(custom && !custom->clearable() && custom->dialogTitle() == QStringLiteral("选择项目目录"),
                  "Folder picker title or clear button");
            check(compact && chooser && compact->height() < chooser->height(), "Compact folder picker size");
        }
    }
    page = open("EUpload");
    auto *upload = page->findChild<EUpload *>("webFormUpload");
    auto *url    = page->findChild<EInput *>("galleryUploadEndpoint");
    auto *send   = page->findChild<EButton *>("galleryQueueSubmit");
    auto *cancel = page->findChild<EButton *>("galleryQueueCancel");
    check(upload && url && send && cancel, "Missing upload endpoint or queue actions");
    auto *directory = page->findChild<EUpload *>("webUploadDirectory");
    const auto tipFits = [](EUpload *control)
    {
        if (control)
            for (auto *tip : control->findChildren<EText *>(QString(), Qt::FindDirectChildrenOnly))
                if (tip->isVisible() && tip->wordWrap() && !tip->text().isEmpty())
                    return tip->height() >= tip->heightForWidth(tip->width()) &&
                           control->contentsRect().contains(tip->geometry()) &&
                           control->height() >= control->heightForWidth(control->width());
        return false;
    };
    check(tipFits(directory), "Directory picker tip was truncated");
    const auto uploads = page->findChildren<EUpload *>();
    if (uploads.size() == 7)
    {
        auto *wall = uploads[2];
        check(tipFits(wall), "Picture upload tip was truncated");
        auto *start = page->findChild<EButton *>("galleryUploadAll");
        auto *clear = page->findChild<EButton *>("galleryUploadClear");
        auto *status = page->findChild<EText *>("galleryUploadPreview");
        auto *cards = wall->findChild<QListWidget *>("uploadFileList");
        auto *small = uploads[6]->findChild<QListWidget *>("uploadFileList");
        check(wall->fileList().size() == 3 && cards && cards->count() == 4 && cards->height() == 296 &&
                  small && small->count() == 4 && small->height() == 200 &&
                  cards->visualItemRect(cards->item(0)) == QRect(0, 0, 144, 144) &&
                  !cards->verticalScrollBar()->isVisible() && !small->verticalScrollBar()->isVisible(),
              "Picture card dimensions and file list");
        check(start && clear && status && wall->preview(1) && status->text().endsWith("tree.jpg"),
              "Upload preview must report the selected file");
        check(uploads[3]->parentWidget()->findChild<EInput *>() && uploads[4]->fileList().isEmpty() &&
                  uploads[5]->acceptDrops(),
              "Upload address, manual selection and drop zone");
        if (start && clear)
        {
            start->click();
            const auto finished = [wall]
            {
                return !wall->busy() && wall->fileList().value(2).toMap().value("status") == "success";
            };
            check(QTest::qWaitFor(finished), "Simulated queue did not finish");
            clear->click();
            check(wall->fileList().isEmpty() && cards && cards->count() == 1, "Clear completed uploads");
        }
    }
    else
        check(false, "Upload example count");
    if (upload && url && send && cancel)
    {
        check(!send->isEnabled() && !cancel->isEnabled() && upload->acceptDrops(), "Initial upload state");
        upload->setFileList({QVariantMap{{"name", "test.jpg"}, {"url", "qrc:/example/images/gallery/tree.jpg"}}});
        check(!send->isEnabled() && !upload->busy(), "Files must wait for a destination");
        url->setText("https://example.com/upload");
        check(send->isEnabled() && !upload->busy(), "Queue should wait for explicit submission");
        url->clear();
        check(!send->isEnabled(), "Clearing the endpoint did not disable submission");
    }
    window.setChinese(false);
    page = open("EUpload");
    for (int index : {4, 6})
        check(tipFits(showCase(page, index)->findChild<EUpload *>()), "Wrapped English upload tip was truncated");
    page = open("EWizard");
    auto *englishWizard = showCase(page, 4)->findChild<EWizard *>();
    check(englishWizard && englishWizard->height() >= englishWizard->heightForWidth(englishWizard->width()),
          "Wrapped English wizard titles compressed the content");
    window.resize(820, 840);
    page = open("ETaskBoard");
    auto *guarded = page->findChild<QWidget *>("ETaskBoard5");
    auto *hint = guarded ? guarded->findChild<EText *>(QString(), Qt::FindDirectChildrenOnly) : nullptr;
    check(hint && hint->wordWrap() && hint->height() >= hint->heightForWidth(hint->width()),
          "Narrow board move hint was truncated");
    page = open("ETable");
    for (int index : {2, 4})
    {
        auto *heading = page->findChildren<QWidget *>("galleryExamplePanel").at(index)
                            ->findChild<QWidget *>("galleryHeaderContent");
        auto *label = heading ? heading->findChild<EText *>() : nullptr;
        check(label && label->wordWrap() && label->height() >= label->heightForWidth(label->width()),
              "Long table title did not fit its header");
    }
    auto *deferredTable = showCase(page, 10)->findChild<EDeferred *>();
    check(deferredTable && deferredTable->item() && deferredTable->height() == deferredTable->item()->height(),
          "Wrapped table actions overflowed the deferred preview");
    window.resize(1280, 840);
    QTest::qWait(60);
    check(deferredTable && deferredTable->item() && deferredTable->height() == deferredTable->item()->height(),
          "Deferred table height did not recover after restoring the window");
    window.setChinese(true);
    page = open("EAnimation");
    auto *category = page->findChild<ESelect *>("animationCategorySelector");
    auto *effects  = page->findChild<ESelect *>("animationEffectSelector");
    auto *distance = page->findChild<ESlider *>("animationDistanceInput");
    auto *duration = page->findChild<ESpinBox *>("animationDurationInput");
    auto *sample   = page->findChild<ECopyableText *>("animationInvocation");
    check(category && effects && distance && duration && sample, "Animation controls missing");
    if (category && effects && distance && duration && sample)
    {
        category->setValue("bounce");
        check(effects->value().toString().startsWith("bounce"), "Animation filter did not reset the effect");
        distance->setValue(42);
        duration->setValue(550);
        check(sample->text().contains("42") && sample->text().contains("550") && sample->text().contains("bounce"),
              "Animation sample did not update");
    }
    auto *fade = showCase(page, 3);
    auto *fadeLabel = fade->findChild<EText *>("animationFadeLabel");
    const auto fades = fade->findChildren<EButton *>();
    check(fadeLabel && fadeLabel->font().pixelSize() == 24 && fades.size() == 2 &&
              fades.first()->y() == fades.last()->y() && fades.first()->x() < fades.last()->x(),
          "Animation label font and horizontal fade actions");
    auto *slide = showCase(page, 4);
    auto *slideButton = slide->findChild<EButton *>();
    check(slideButton && slide->height() == 188 &&
              (slideButton->mapTo(slide, slideButton->rect().center()) - slide->rect().center()).manhattanLength() <= 2,
          "Slide button must be centered in the preview");
    page = open("ECard");
    auto *card = showCase(page, 0)->findChild<ECard *>();
    EText *body = nullptr;
    if (card)
        for (auto *text : card->findChildren<EText *>())
            if (text->wordWrap() && text->parentWidget() != card)
                body = text;
    check(body, "Missing card body");
    if (body)
    {
        const auto original = body->text();
        const auto fits = [card, body]
        {
            return body->height() == body->heightForWidth(body->width()) &&
                   card->height() == card->heightForWidth(card->width());
        };
        const int compact = card->height();
        body->setText(QStringLiteral("Card body with multiple lines of text. ").repeated(4));
        check(QTest::qWaitFor([&] { return fits() && card->height() > compact; }, 800), "Card clipped wrapped text");
        const int wide = card->height();
        card->setFixedWidth(280);
        check(QTest::qWaitFor([&] { return fits() && card->height() > wide; }, 800), "Narrow card clipped its body");
        card->setFixedWidth(480);
        body->setText(original);
        check(QTest::qWaitFor([&] { return fits() && card->height() == compact; }, 800), "Card retained extra lines");
    }
    page = open("EChart");
    auto *chart = page->findChild<EChart *>();
    auto *chartType = page->findChild<ESegmented *>();
    check(chartType && chart && chart->type() == EChart::Line, "Missing chart type selector");
    if (chartType && chart)
        for (int index : {1, 2, 0})
        {
            chartType->setCurrentIndex(index);
            check(chart->type() == index && chart->model().size() == 7, "Chart lost data on type change");
        }
    auto *updates = showCase(page, 4);
    auto *plot    = updates->findChild<EChart *>();
    auto *update  = updates->findChild<EButton *>();
    check(plot && update && plot->size() == QSize(640, 220), "Update chart collapsed to the button width");
    if (plot && update)
    {
        window.resize(820, 620);
        QTest::qWait(60);
        update->click();
        check(plot->width() == plot->parentWidget()->width() && plot->model().value(0).toMap().value("value") == 80,
              "Update chart must fit its preview and respond to clicks");
        window.resize(1280, 840);
        QTest::qWait(60);
        check(plot->width() == 640, "Update chart did not recover its width");
    }
    page = open("EECharts");
    auto *live = page->findChild<ESwitch *>("galleryChartLive");
    auto *apache = page->findChild<EECharts *>("galleryApacheChart");
    auto *plotType = page->findChild<ESelect *>("galleryChartType");
    auto *resetPlot = page->findChild<EButton *>("galleryChartReset");
    check(live && apache && plotType && resetPlot, "Missing ECharts controls");
    if (live && apache && plotType && resetPlot)
    {
        const auto line = apache->option();
        check(plotType->count() == 36 && apache->size() == QSize(942, 400) &&
                  line.value("series").toArray().first().toObject().value("name") == QStringLiteral("移动端"),
              "ECharts initial option, language or geometry");
        check(page->findChildren<EECharts *>().size() == 1, "Offscreen charts loaded on entry");
        live->setChecked(true);
        plotType->setValue("radar");
        check(!live->isChecked() && !live->isEnabled() && apache->option().contains("radar"),
              "Unsupported chart kept live updates enabled");
        plotType->setValue("line");
        live->setChecked(true);
        apache->setOption(QJsonObject{{"series", QJsonArray()}});
        resetPlot->click();
        check(live->isEnabled() && !live->isChecked() && apache->option() == line,
              "Reset did not restore the selected chart data");
    }
    page = open("EInfiniteScroll");
    auto *records = page->findChild<EInfiniteScroll *>();
    check(records && records->size() == QSize(480, 200) && records->model().size() == 8,
          "Initial list did not fill the viewport");
    if (records && records->height() == 200)
    {
        for (int count : {12, 16, 20})
        {
            records->setScrollTop(records->verticalScrollBar()->maximum());
            QTest::qWait(250);
            check(records->model().size() == count && !records->loading(), "List load did not complete");
        }
        check(records->finished() && !records->checkLoad(), "List did not stop at the last record");
    }
    page = open("ETaskBoard");
    const auto boards = page->findChildren<ETaskBoard *>();
    check(boards.size() == 7 && boards[0]->tasks().size() == 4 && boards[1]->filterable() &&
              boards[2]->columns().value(1).toMap().value("limit") == 1 && boards[4]->readOnly(),
          "Board examples do not match their headings");
    if (!boards.isEmpty())
    {
        auto *board = boards.first();
        check(board->columns().value(2).toMap().value("title") == QStringLiteral("已完成"),
              "Use the localized task board column title");
        auto *list = board->findChild<QListWidget *>("taskBoardColumn");
        check(list && list->count() == 2 &&
                  list->viewport()->mapTo(board, list->visualItemRect(list->item(0)).topLeft()) == QPoint(12, 52) &&
                  list->visualItemRect(list->item(0)).size() == QSize(236, 72),
              "Board margins must remain constant on a wide viewport");
    }
    auto *taggedBoard = showCase(page, 6)->findChild<ETaskBoard *>();
    const auto tags   = taggedBoard ? taggedBoard->findChildren<ETag *>() : QList<ETag *>();
    check(tags.size() == 3, "Each custom task card must show its status");
    for (auto *tag : tags)
        check(tag->height() >= tag->sizeHint().height(), "Task status tag clipped inside a custom card");
    page = open("ETextEditor");
    const auto editors = page->findChildren<ETextEditor *>();
    check(editors.size() >= 5 && !editors[0]->editor()->toPlainText().isEmpty() && editors[1]->editor()->isReadOnly() &&
              editors[4]->editor()->toPlainText().isEmpty(),
          "Rich text examples do not match their headings");
    if (!editors.isEmpty())
    {
        auto *richText = editors.first();
        auto *bold = richText->findChild<ETextButton *>("textEditorFormat_bold");
        check(bold && bold->isChecked() && richText->currentFormat().value("bold").toBool(),
              "Editor toolbar did not reflect the initial heading");
    }
    page = open("ETerminal");
    auto *terminal = page->findChild<ETerminal *>();
    check(terminal && terminal->history().isEmpty() && terminal->welcome().contains("echo hello"),
          "Terminal must start without running a demo command");
    page = open("EAnimateOnScroll");
    const auto animations = page->findChildren<EAnimateOnScroll *>();
    check(animations.size() == 5, "Missing scroll animation previews");
    for (int i = 0; i < animations.size(); ++i)
    {
        auto *animation = animations[i];
        auto *area      = animation->parent()->findChild<QScrollArea *>();
        check(area && area->widget() && area->viewport()->size() == QSize(340, 180) &&
                  area->verticalScrollBar()->maximum() == 320 && area->widget()->width() == 340 &&
                  area->verticalScrollBarPolicy() == Qt::ScrollBarAlwaysOff && animation->once() == (i == 2) &&
                  QScroller::hasScroller(area->viewport()),
              "Scroll animation viewport or repeat mode");
        auto *caption = animation->target() ? animation->target()->findChild<EText *>() : nullptr;
        check(caption && caption->text() == QStringLiteral("滚动动画"),
              "Missing localized animation caption");
        if (i == 0 && area)
        {
            check(!animation->inViewport(), "Scroll animation was already visible");
            area->verticalScrollBar()->setValue(210);
            check(QTest::qWaitFor([animation] { return animation->inViewport(); }), "Animation did not enter");
            area->verticalScrollBar()->setValue(0);
            check(QTest::qWaitFor([animation] { return !animation->inViewport(); }), "Animation did not exit");
        }
    }
    page = open("EDeferred");
    auto *viewport = page->findChild<QScrollArea *>("deferredViewport");
    auto *deferred = viewport ? viewport->findChild<EDeferred *>() : nullptr;
    check(viewport && viewport->size() == QSize(340, 180) && deferred && !deferred->loaded(),
          "Deferred content appeared before scrolling");
    if (deferred)
    {
        viewport->verticalScrollBar()->setValue(220);
        QTest::qWait(40);
        check(deferred->loaded() && deferred->item(), "Scrolling did not load deferred content");
        viewport->verticalScrollBar()->setValue(0);
        QTest::qWait(40);
        check(deferred->loaded(), "The default deferred item should load once");
    }
    page = open("EDock");
    const auto docks = page->findChildren<EDock *>();
    check(docks.value(2) && docks[2]->sizeHint().height() == 97,
          "A 60-pixel dock icon at 1.35x needs exactly 81 pixels plus margins");
    for (int i : {0, 1})
    {
        auto *dock = docks.value(i);
        check(dock && dock->size() == dock->sizeHint() && !dock->visibleRegion().isEmpty(),
              "Dock disappeared in the gallery layout");
        if (dock)
        {
            dock->setPlacement(i ? "bottom" : "right");
            QTest::qWait(20);
            check(dock->size() == dock->sizeHint(), "Dock placement did not resize the preview");
        }
    }
    auto *commandDock = showCase(page, 4)->findChild<EDock *>();
    auto *commandNote = commandDock ? commandDock->findChild<EMessage *>() : nullptr;
    check(commandDock && commandDock->trigger(1) && commandNote && commandNote->type() == EStyle::Success &&
              commandNote->optionsFor(commandNote->keys().value(0)).value("message") == "files",
          "Dock commands must show a success message");
    page = open("ECompare");
    const auto comparisons = page->findChildren<ECompare *>();
    auto *comparison = comparisons.value(1);
    check(comparison && comparison->isVisible(), "Hover comparison did not load");
    if (comparison)
    {
        auto *comparisonPanel = page->findChildren<QWidget *>("galleryExamplePanel").value(1);
        const QImage image = window.grab().toImage();
        const auto gutter = comparisonPanel->mapTo(&window, QPoint(-10, 40)) * image.devicePixelRatio();
        check(image.pixelColor(gutter) == image.pixelColor(gutter - QPoint(0, 80) * image.devicePixelRatio()),
              "Comparison image escaped the preview");
    }
    auto *keyboard = showCase(page, 4)->findChild<ECompare *>();
    check(keyboard && keyboard->accessibleDescription().contains("Home") && keyboard->value() == 0,
          "Keyboard image comparison instructions");
    page = open("ECalendar");
    auto *days = page->findChild<ECalendar *>();
    check(days && days->selectedDay() == QDate(2026, 10, 10), "Calendar release date");
    if (days)
    {
        days->setValue("2026-11-04");
        QTest::qWait(50);
        int labels = 0;
        for (auto *cell : days->findChildren<EText *>())
            if (cell->property("date").toDate().isValid())
            {
                ++labels;
                check(cell->text().startsWith(cell->property("date").toDate().toString("dd")),
                      "Calendar delegate retained stale day text");
            }
        check(labels == 42, "Calendar cell count after changing months");
    }
    auto *bounded = showCase(page, 1)->findChild<ECalendar *>();
    check(bounded && bounded->minimumDate() == QDate(2026, 1, 1) && bounded->maximumDate() == QDate(2026, 12, 31) &&
              bounded->selectedDay() == QDate(2026, 10, 10) && bounded->displayedMonths() == 1,
          "Calendar min/max example");
    auto *range = showCase(page, 2)->findChild<ECalendar *>();
    check(range && range->range() == QVariantList{QDate(2026, 10, 1), QDate(2026, 10, 31)} &&
              range->validatedRange().isEmpty(), "Calendar incomplete weeks must use the normal view");
    auto *picker = showCase(page, 3)->findChild<ECalendar *>();
    check(picker && picker->controllerType() == "select" && picker->monthShown() == QDate::currentDate().month(),
          "Month selector must use the current month");
    page = open("EScheduler");
    auto *scheduler = page->findChild<EScheduler *>();
    check(scheduler && scheduler->size() == QSize(860, 500), "Scheduler geometry");
    check(page->findChildren<EScheduler *>().size() == 1, "Offscreen calendars loaded on entry");
    auto *callbacks = showCase(page, 3)->findChild<EScheduler *>();
    auto *note      = callbacks ? callbacks->findChild<EMessage *>() : nullptr;
    check(callbacks && callbacks->size() == QSize(860, 500) && note && note->type() == EStyle::Info,
          "Scheduler callbacks must use the full calendar and an info message");
    if (callbacks && note)
    {
        auto *event = callbacks->findChild<EButton *>("schedulerEvent");
        if (event)
            event->click();
        check(note->optionsFor(note->keys().value(0)).value("message") == QStringLiteral("设计评审"),
              "Scheduler event title feedback");
        for (auto *day : callbacks->findChildren<QWidget *>("schedulerDay"))
            if (day->property("date").toDate() == QDate(2026, 10, 17))
                if (auto *label = day->findChild<ETextButton *>("schedulerDayLabel"))
                    label->click();
        check(note->optionsFor(note->keys().value(1)).value("message") == "2026-10-17", "Scheduler slot feedback");
    }
    page = open("EOrgChart");
    auto *org = page->findChild<EOrgChart *>();
    if (org)
    {
        const auto root = org->model().toMap();
        const auto dev  = root.value("children").toList().value(1).toMap();
        const auto qa   = dev.value("children").toList().value(0).toMap();
        check(root.value("label") == QStringLiteral("团队") && dev.value("label") == QStringLiteral("开发") &&
                  qa.value("label") == QStringLiteral("测试"), "Org chart example translations");
        check(org->viewport()->findChildren<QScrollBar *>(QString(), Qt::FindDirectChildrenOnly).size() == 2,
              "Org chart must inherit a single pair of scroll handles");
    }
    else
        check(false, "Org chart preview missing");
    page = open("ETree");
    auto *tree = page->findChild<ETree *>();
    check(tree && tree->width() == 440 && tree->height() == 170, "Tree geometry");
    check(page->findChild<QWidget *>("ETree")->findChild<EInput *>() != nullptr, "Tree filter missing");
    if (tree)
    {
        const auto click = [tree](int x, int y)
        {
            QTest::mouseClick(tree->viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(x, y));
        };
        tree->setCurrentKey({});
        click(38, 17);
        check(tree->isChecked("design") && tree->isExpanded("team") && tree->currentKey().isEmpty(),
              "Tree checkbox must leave expansion and selection unchanged");
        tree->setExpandedKeys({"team"});
        tree->setCheckedKeys({});
        tree->setCurrentKey({});
        tree->setExpandOnClickNode(false);
        click(23, 17);
        check(!tree->isExpanded("team") && tree->currentKey().isEmpty(), "Tree disclosure right edge");
        click(12, 17);
        check(tree->isExpanded("team") && tree->currentKey().isEmpty(), "Tree disclosure center");
        click(80, 17);
        check(tree->currentKey() == "team" && tree->isExpanded("team"), "Tree label must still select the row");
        click(56, 119);
        check(!tree->isChecked("archived") && tree->currentKey() == "team", "Disabled tree checkbox");
        QTest::keyClick(tree, Qt::Key_Left);
        check(!tree->isExpanded("team"), "Tree collapse from keyboard");
        QTest::keyClick(tree, Qt::Key_Right);
        check(tree->isExpanded("team"), "Tree expand from keyboard");
        QTest::mousePress(tree->viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(38, 17));
        QTest::mouseRelease(tree->viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(80, 17));
        check(tree->checkedKeys().isEmpty(), "Releasing outside the checkbox must cancel the action");
        tree->setLayoutDirection(Qt::RightToLeft);
        click(tree->viewport()->width() - 39, 17);
        check(tree->isChecked("design") && tree->isExpanded("team"), "Mirrored tree checkbox");
        tree->setLayoutDirection(Qt::LeftToRight);
        check(tree->canDrop("engineering", "operations", "inner") && tree->moveNode("engineering", "operations", "inner")
                  && tree->getNode("operations").value("children").toList().size() == 2,
              "Tree drag and drop model");
    }
    if (auto *large = showCase(page, 2)->findChild<ETree *>())
    {
        auto *scroll = large->verticalScrollBar();
        check(large->viewport()->width() == large->width() && scroll->maximum() > 0 &&
                  large->viewport()->findChildren<QScrollBar *>(QString(), Qt::FindDirectChildrenOnly).size() == 2,
              "Large tree needs overlay scroll handles without a reserved gutter");
        scroll->setValue(scroll->maximum());
        check(large->visualItemRect(large->topLevelItem(999)).intersects(large->viewport()->rect()),
              "Large tree must scroll to the last row");
    }
    page = open("ETable");
    auto *table = page->findChild<ETable *>();
    check(page->findChildren<QWidget *>("galleryExamplePanel").size() == 14, "Table example count");
    check(table && table->rows().size() == 190 && table->pageCount() == 19 && table->columnCount() == 8,
          "Business table data and pagination");
    check(page->findChildren<ETable *>().size() == 1, "Offscreen tables loaded on entry");
    check(!page->findChild<ECodeView *>("galleryCode"), "Hidden source loaded on entry");
    auto *sourcePanel      = page->findChild<QWidget *>("galleryExamplePanel");
    auto *toggle           = sourcePanel->findChild<ETextButton *>("gallerySourceToggle");
    const int closedHeight = sourcePanel->height();
    const auto fitsSource  = [&](int height)
    {
        return QTest::qWaitFor([&] { return sourcePanel->height() == closedHeight + height; }, 800);
    };
    toggle->click();
    check(fitsSource(360), "Long source pane height");
    auto *source = sourcePanel->findChild<ECodeView *>("galleryCode");
    check(source && source->isVisible() && source->code().contains("setPagination"), "Business table source");
    if (source)
    {
        check(!source->showCopy(), "The source toolbar already has a copy button");
        const auto tableSource = source->code();
        source->setCode("auto *button = new EButton;");
        check(fitsSource(qRound(source->contentHeight())), "Short source pane must fit its contents");
        source->setCode(tableSource);
        check(fitsSource(360), "Restoring long source must preserve the preview height");
        for (bool dark : {true, false})
        {
            ETheme::instance()->setDark(dark);
            QTest::qWait(50);
            check(source->height() == 360 && fitsSource(360), "Changing theme must preserve the expanded layout");
        }
    }
    toggle->click();
    check(fitsSource(0), "Hiding source must restore the original layout");
    auto *bar = content->verticalScrollBar();
    const auto openTable = [&](int index, const QString &name) -> ETable *
    {
        return showCase(page, index)->findChild<ETable *>(name);
    };
    auto *sheet = openTable(1, "advancedSpreadsheetTable");
    auto *paste = page->findChild<EButton *>("pasteSampleRows");
    check(sheet && paste && sheet->rowCount() == 3 && sheet->columnCount() == 3, "Spreadsheet example");
    if (sheet && paste)
    {
        paste->click();
        check(QTest::qWaitFor([sheet] { return !sheet->validating(); }), "Pasted rows did not finish validation");
        check(sheet->rows().value(0).toMap().value("name") == "Ada" &&
                  sheet->rows().value(1).toMap().value("score").toInt() == 88,
              "Paste sample rows");
        check(sheet->undo() && sheet->rows().value(0).toMap().value("name") == "Alice", "Undo pasted rows");
    }
    auto *grouped = openTable(2, "advancedGroupingTable");
    auto *pivot   = page->findChild<ETable *>("advancedPivotTable");
    check(grouped && grouped->rowCount() == 7 && grouped->item(0, 2) && grouped->item(0, 2)->text() == "150" &&
              grouped->item(5, 2)->text() == "240" && grouped->item(6, 2)->text() == "80" &&
              pivot && pivot->rowCount() == 2 && pivot->columnCount() == 4 && page->findChild<EChart *>(),
          "Grouped scores, totals, pivot and chart");
    if (grouped && grouped->rowCount() == 7)
    {
        const auto group = grouped->displayRows().first().toMap().value("key").toString();
        check(grouped->toggleGroup(group) && grouped->rowCount() == 5 && grouped->item(0, 2) &&
                  grouped->item(0, 2)->text() == "150" && grouped->item(3, 2)->text() == "90" &&
                  grouped->toggleGroup(group) && grouped->rowCount() == 7, "Collapsed group totals");
    }
    auto *drag = openTable(4, "advancedDragTable");
    check(drag && drag->columnDefinitions().first().toMap().value("type") == "radio" && drag->moveRow(0, 1) &&
              drag->rows().first().toMap().value("name") == "Bob", "Drag and radio table");
    auto *remote = openTable(5, "advancedProxyTable");
    auto *search = page->findChild<EInput *>("tableQueryInput");
    auto *reload = page->findChild<EButton *>("tableQuery");
    auto *fail   = page->findChild<EButton *>("tableQueryFailure");
    check(remote && search && reload && fail && remote->total() == 190 && remote->pageCount() == 19,
          "Avatar query and pagination");
    if (remote && search && reload && fail)
    {
        int errors = 0;
        const auto failure = QObject::connect(remote, &ETable::operationFailed, remote, [&errors] { ++errors; });
        search->setText("AaTrOx");
        reload->click();
        QTest::qWait(30);
        check(remote->total() == 1 && remote->rows().value(0).toMap().value("name") == "aatrox",
              "Case-insensitive avatar query");
        fail->click();
        QTest::qWait(30);
        check(errors == 1 && remote->total() == 1 && !remote->loading(), "Query failure lost displayed data");
        QObject::disconnect(failure);
        search->clear();
        reload->click();
        QTest::qWait(30);
        check(remote->total() == 190 && remote->page() == 1, "Reload after query failure");
    }
    auto *avatars = openTable(6, "avatarDataTable");
    auto *pager   = page->findChild<EPagination *>("avatarTablePagination");
    check(avatars && pager && avatars->rowCount() == 10 && avatars->height() == 494 && pager->total() == 190,
          "Avatar page and standalone pager");
    if (avatars && pager)
    {
        pager->setPage(2);
        QTest::qWait(20);
        check(avatars->rows().value(0).toMap().value("id").toInt() == 11, "Second avatar page");
    }
    auto *selection = openTable(7, "webTableSelection");
    check(selection && selection->columnCount() == 7 && selection->toggleRowSelection(1) &&
              !selection->toggleRowSelection(4) && selection->selectedRows().size() == 1,
          "Selection table disabled row");
    if (selection)
    {
        const auto views = selection->findChildren<ETextButton *>("tableViewRow");
        check(views.size() == 4 && !views.last()->isEnabled() &&
                  selection->childAt(views.first()->mapTo(selection, views.first()->rect().center())) == views.first(),
              "Fixed action column obscures its buttons");
        if (views.size() == 4)
            views.first()->click();
        selection->setFilter("status", {"Active"});
        check(selection->rowCount() == 3 && selection->item(2, 5) && selection->item(2, 5)->text() == "190",
              "Summary of filtered rows");
    }
    auto *projects = openTable(8, "webTableTree");
    check(projects && projects->rowCount() == 4 && projects->toggleRowExpansion("remote", true),
          "Tree table initial state");
    QTest::qWait(30);
    check(projects && projects->rowCount() == 6 && projects->item(5, 2)->text() == "54%", "Lazy tree table expansion");
    auto *details = openTable(9, "webTableDetails");
    auto *merged  = page->findChild<ETable *>("webTableMerged");
    check(details && merged && details->rowCount() == 2 && merged->rowSpan(0, 0) == 2 &&
              details->toggleRowExpansion(details->displayRows().first().toMap().value("key"), true) &&
              details->rowCount() == 3 && details->cellWidget(1, 0), "Expanded details and merged cells");
    auto *basic = openTable(10, "galleryTable");
    check(basic && basic->rowCount() == 6 && basic->rowHeight(0) == 46 && basic->sort("age", "ascending") &&
              basic->item(0, 3)->text() == "22", "Basic table sorting");
    auto *large = openTable(11, "galleryLargeTable");
    check(large && large->rowCount() == 1000 && large->columnCount() == 2 && large->height() == 260,
          "Large table dimensions");
    auto *compact = openTable(12, "gallerySummaryTable");
    check(compact && compact->rowHeight(0) == 32 && compact->item(3, 2) && compact->item(3, 2)->text() == "256",
          "Compact table summary");
    auto *current = openTable(13, "galleryCurrentRowTable");
    check(current && current->currentRowData().value("score").toInt() == 86, "Highlighted current row");
    bar->setValue(bar->maximum());
    page = open("EText");
    check(!page->findChild<QWidget *>("galleryApiTable") && bar->value() == 0, "Deferred work survived navigation");
    for (bool inChinese : {true, false})
    {
        window.setChinese(inChinese);
        int examples = 0;
        for (const auto &entry : exampleCatalog())
        {
            const auto prefix = "Demo" + entry.name.mid(1) + "Scene";
            if (galleryText(prefix + "1", inChinese) == prefix + "1")
                continue;
            auto *workbench       = open(entry.name);
            const auto cards      = workbench->findChildren<QWidget *>("galleryExamplePanel");
            const int count       = galleryText(prefix + "2", inChinese) == prefix + "2" ? 1 : 5;
            const auto *pageTitle = workbench->findChild<EText *>("galleryComponentTitle");
            check(pageTitle && pageTitle->text() == (inChinese ? entry.chinese : entry.english),
                  qPrintable(entry.name));
            if (cards.size() < 5)
            {
                check(false, qPrintable(entry.name + " missing examples"));
                continue;
            }
            for (int i = 0; i < count; ++i)
            {
                auto *examplePanel = cards.at(cards.size() - count + i);
                auto *preview      = examplePanel->findChild<QWidget *>("galleryPreview");
                auto *sourceToggle = examplePanel->findChild<ETextButton *>("gallerySourceToggle");
                check(preview && preview->width() > 0 && preview->height() > 0, qPrintable(entry.name + " preview"));
                if (!sourceToggle)
                {
                    check(false, qPrintable(entry.name + " missing source toggle"));
                    continue;
                }
                sourceToggle->click();
                const auto *snippet = examplePanel->findChild<ECodeView *>("galleryCode");
                const auto call     = "make" + entry.name + "(parent, " + (inChinese ? "true" : "false") + ", " +
                                  QString::number(i + 1) + ");";
                check(snippet && snippet->isVisible() && snippet->code().contains("QWidget *make" + entry.name + "(") &&
                          snippet->code().contains(call),
                      qPrintable(entry.name + " source " + QString::number(i + 1)));
                sourceToggle->click();
                ++examples;
            }
            bar->setValue(bar->maximum());
            ETextButton *api = nullptr;
            if (QTest::qWaitFor(
                    [&] { return (api = workbench->findChild<ETextButton *>("galleryApiToggle")) != nullptr; }, 1500))
                api->click();
            auto *apiView = workbench->findChild<ECodeView *>("galleryApi");
            check(apiView && apiView->isVisible() && apiView->code().contains("class " + entry.name + " : public"),
                  qPrintable(entry.name + " API"));
        }
        check(examples == 264, "Workbench examples and translations");
    }
    return failures ? 1 : 0;
}
