#include <QPalette>
#include <QApplication>
#include <QFontDatabase>

#include "ETheme.h"
#include "EControlStyle.h"
#include "../controls/basic/EBasic.h"

static void initializeResources()
{
    Q_INIT_RESOURCE(eui);
}

namespace EUI
{
ETheme::ETheme(QObject *parent) : QObject(parent)
{
    qRegisterMetaType<ESize>("ESize");
    qRegisterMetaType<EStyle>("EStyle");
    initializeResources();
    QFontDatabase::addApplicationFont(QStringLiteral(":/eui/EFont.ttf"));
}

ETheme *ETheme::instance()
{
    static ETheme theme;
    return &theme;
}

bool ETheme::dark() const
{
    return m_dark;
}
QColor ETheme::primary() const
{
    return m_primary;
}
QColor ETheme::text() const
{
    return EControlStyle::tokens().textRegular;
}
QColor ETheme::border() const
{
    return EControlStyle::tokens().border;
}
QColor ETheme::surface() const
{
    return EControlStyle::tokens().surface;
}
QColor ETheme::background() const
{
    return QColor(m_dark ? "#141414" : "#ffffff");
}

void ETheme::setDark(bool dark)
{
    if (m_dark == dark)
        return;
    m_dark = dark;
    apply();
    emit changed();
}

void ETheme::setPrimary(const QColor &color)
{
    if (!color.isValid() || color == m_primary)
        return;
    m_primary = color;
    apply();
    emit changed();
}

void ETheme::apply()
{
    if (!qApp)
        return;
    auto interfaceFont = QFontDatabase::systemFont(QFontDatabase::GeneralFont);
#ifdef Q_OS_WIN
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const auto families = QFontDatabase::families();
#else
    const QFontDatabase database;
    const auto families = database.families();
#endif
    for (const auto &family :
         {QStringLiteral("Microsoft YaHei UI"), QStringLiteral("Microsoft YaHei"), QStringLiteral("Segoe UI")})
        if (families.contains(family))
        {
            interfaceFont.setFamily(family);
            break;
        }
#endif
    interfaceFont.setPixelSize(13);
    interfaceFont.setWeight(QFont::Normal);
    // A temporary font change during stylesheet propagation can rebuild and destroy description cells.
    const auto galleryFont = qApp->property("euiGalleryFont");
    qApp->setFont(galleryFont.isValid() ? galleryFont.value<QFont>() : interfaceFont);
    const auto tokens = EControlStyle::tokens();
    QPalette palette;
    palette.setColor(QPalette::Window, background());
    palette.setColor(QPalette::Base, surface());
    palette.setColor(QPalette::AlternateBase, background());
    palette.setColor(QPalette::Button, surface());
    palette.setColor(QPalette::Text, text());
    palette.setColor(QPalette::WindowText, text());
    palette.setColor(QPalette::ButtonText, text());
    palette.setColor(QPalette::Highlight, primary());
    palette.setColor(QPalette::HighlightedText, Qt::white);
    palette.setColor(QPalette::ToolTipBase, surface());
    palette.setColor(QPalette::ToolTipText, text());
    palette.setColor(QPalette::PlaceholderText, tokens.textSecondary);
    palette.setColor(QPalette::Disabled, QPalette::Text, tokens.textDisabled);
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, tokens.textDisabled);
    palette.setColor(QPalette::Disabled, QPalette::PlaceholderText, tokens.textDisabled);
    qApp->setPalette(palette);
    const QColor hover      = QColor(m_dark ? "#303033" : "#ebebef");
    const QColor pressed    = QColor(m_dark ? "#363639" : "#e2e3e8");
    const QColor sidebar    = QColor(m_dark ? "#202020" : "#f3f3f3");
    const QColor preview    = QColor(m_dark ? "#25282f" : "#f4f6fa");
    const QColor accentSoft = QColor(m_dark ? "#2b3650" : "#e7eeff");
    QString sheet =
        QStringLiteral(
            "QMainWindow { background:%5; }"
            "QFrame[euiCard='true'] { background:%2; border:1px solid %1; border-radius:4px; }"
            "QPushButton:checked { background:%4; color:white; border-color:%4; }"
            "QPushButton,QToolButton { min-height:32px; border: 1px solid %1; border-radius: 4px; padding: 0 15px; "
            "background: %2; color: %3; }"
            "QPushButton:hover,QToolButton:hover { background:%6; border-color: %4; color: %4; }"
            "QPushButton:pressed,QToolButton:pressed { background: %7; }"
            "QPushButton:disabled,QToolButton:disabled { color: #90949c; }"
            "QPushButton[euiRole='primary'],QPushButton[euiRole='success'],QPushButton[euiRole='danger'] { "
            "color: white; }"
            "QPushButton[euiRole='primary'] { background: %4; border-color: %4; }"
            "QPushButton[euiRole='success'] { background: #67c23a; border-color: #67c23a; }"
            "QPushButton[euiRole='info'] { background: #909399; border-color: #909399; }"
            "QPushButton[euiRole='warning'] { background: #e6a23c; border-color: #e6a23c; }"
            "QPushButton[euiRole='danger'] { background: #f56c6c; border-color: #f56c6c; }"
            "QPushButton[euiRole='text'] { border-color: transparent; background: transparent; color: %4; }"
            "EUI--EButton,EUI--EButton[euiRole] { min-height:0; border:0; padding:0; "
            "background:transparent; }"
            "QLineEdit,QAbstractSpinBox,QComboBox,QTextEdit,QPlainTextEdit { min-height:30px; border: 1px solid %1; "
            "border-radius: 4px; padding: 0 15px; background: %2; color: %3; selection-background-color: %4; }"
            "QLineEdit:hover,QComboBox:hover { border-color:@borderHover@; }"
            "QLineEdit:focus,QTextEdit:focus,QPlainTextEdit:focus,QComboBox:focus { border-color: %4; }"
            "QLineEdit:disabled,QAbstractSpinBox:disabled,QComboBox:disabled,QTextEdit:disabled { "
            "background:@disabledSurface@; border-color:@disabledBorder@; color:@disabledText@; }"
            "QLineEdit[euiInvalid='true'] { border-color: #f56c6c; }"
            "QGroupBox { border: 1px solid %1; border-radius: 4px; margin-top: 15px; padding: 16px; }"
            "QGroupBox::title { subcontrol-origin: margin; left: 16px; padding: 0 5px; }"
            "QHeaderView::section { background: %5; border: 0; border-bottom: 1px solid %1; padding: 9px; }"
            "QTableView,QTreeView,QListView { border: 1px solid %1; border-radius: 4px; background: %2; "
            "alternate-background-color: %5; }"
            "QTreeView::item,QListView::item { padding: 0 8px; min-height:32px; }"
            "QTabWidget::pane { border: 1px solid %1; border-radius: 4px; }"
            "QTabBar::tab { padding: 8px 16px; }"
            "QTabBar::tab:selected { color: %4; border-bottom: 2px solid %4; }"
            "QScrollBar:vertical { width: 10px; background: transparent; }"
            "QScrollBar::handle:vertical { background: %1; border-radius: 5px; min-height: 24px; }"
            "QScrollBar::add-line:vertical,QScrollBar::sub-line:vertical { height: 0; }"
            "QProgressBar { border: 0; border-radius: 5px; background: %5; text-align: center; }"
            "QProgressBar::chunk { background: %4; border-radius: 5px; }"
            "QMenu { background: %2; border: 1px solid %1; padding: 4px; }"
            "QMenu::item { padding: 6px 20px; }"
            "QMenu::item:selected { background: %4; color: white; }"
            "QToolTip { color: %3; background: %2; border: 1px solid %1; padding: 6px; }"
            "QWidget#galleryHeader { background:%8; border-bottom:1px solid %1; }"
            "QWidget#gallerySidebar { background:%8; }"
            "QWidget#galleryWorkspace { background:@canvas@; }"
            "QScrollArea#galleryContent { background:@canvas@; border:0; }"
            "QScrollArea#galleryContent > QWidget { background:@canvas@; }"
            "QWidget#galleryPage { background:@canvas@; }"
            "QToolButton#galleryOverviewButton:checked { background:@selection@; }"
            "QFrame#galleryExamplePanel { background:@gallerySurface@; border:1px solid @galleryLine@; "
            "border-radius:12px; }"
            "QWidget#galleryPreview { background:%9; border-top:1px solid @galleryLine@; border-radius:0; }"
            "QWidget[galleryText='true'] { color:@galleryText@; }"
            "QWidget[galleryMuted='true'] { color:@galleryMuted@; }"
            "QWidget[galleryAccent='true'] { color:@galleryAccent@; }"
            "QWidget[gallerySecondary='true'] { color:@secondary@; }"
            "QWidget[gallerySpecimen='true'] { background:@gallerySurface@; border:1px solid @galleryLine@; "
            "border-radius:8px; }"
            "QFrame#galleryRule { background:@galleryLine@; }"
            "QWidget#galleryCodeToolbar { border-top:1px solid @galleryLine@; }"
            "QToolButton#gallerySourceToggle,QToolButton#gallerySourceCopy,QToolButton#galleryOverviewButton { "
            "border:0; min-height:32px; padding:0 8px; color:@galleryMuted@; background:transparent; }"
            "QToolButton#galleryOverviewButton { color:@galleryText@; text-align:left; padding-left:12px; }"
            "QToolButton#gallerySourceToggle:hover,QToolButton#gallerySourceCopy:hover,QToolButton#"
            "galleryOverviewButton:hover { background:%6; }"
            "QLineEdit#gallerySearch { min-height:32px; background:%2; border-radius:5px; }"
            "QComboBox#galleryLanguage { min-height:28px; border:0; background:transparent; padding:0 8px; }"
            "QTreeWidget#galleryNavigation { border:0; background:transparent; outline:0; }"
            "QTreeWidget#galleryNavigation::item { min-height:32px; padding:0 8px; border-radius:5px; }"
            "QTreeWidget#galleryNavigation::item:hover { background:%6; }"
            "QTreeWidget#galleryNavigation::item:selected { background:%7; color:%3; border-left:3px solid %4; "
            "padding-left:5px; }"
            "QPushButton#galleryHeaderLink { min-height:28px; border:0; border-radius:5px; padding:0 8px; "
            "background:transparent; color:%3; }"
            "QPushButton#galleryHeaderLink:hover { background:%6; color:%4; }"
            "QLabel#galleryComponentIdentifier { background:%6; border-radius:5px; padding:0 8px; "
            "color:@galleryMuted@; }"
            "QWidget#galleryBreadcrumb { border-bottom:1px solid @galleryLine@; }"
            "QWidget#galleryBrand { background:%8; }"
            "QWidget#galleryLogo { background:@accentSoft@; border-radius:6px; }"
            "QScrollArea#galleryContent QScrollBar:vertical { width:8px; }"
            "QScrollArea#galleryContent QScrollBar::handle:vertical { background:@galleryScroll@; border-radius:4px; }"
            "QWidget#galleryComponentTile { background:@accentSoft@; border:1px solid %1; border-radius:14px; }"
            "QLabel#galleryBreadcrumb { color:%3; }")
            .arg(border().name(),
                 surface().name(),
                 text().name(),
                 primary().name(),
                 background().name(),
                 hover.name(),
                 pressed.name(),
                 sidebar.name(),
                 preview.name())
            .replace(QStringLiteral("@accentSoft@"), accentSoft.name())
            .replace(QStringLiteral("@canvas@"), m_dark ? "#202020" : "#f7f7f8")
            .replace(QStringLiteral("@selection@"), m_dark ? "#363639" : "#e2e3e8")
            .replace(QStringLiteral("@galleryLine@"), m_dark ? "#3a3a3d" : "#e0e0e4")
            .replace(QStringLiteral("@gallerySurface@"), m_dark ? "#2b2b2b" : "#ffffff")
            .replace(QStringLiteral("@galleryText@"), m_dark ? "#f3f3f3" : "#202124")
            .replace(QStringLiteral("@galleryMuted@"), m_dark ? "#aaaaaf" : "#686a70")
            .replace(QStringLiteral("@galleryScroll@"), m_dark ? "#565659" : "#c7c7ca")
            .replace(QStringLiteral("@galleryAccent@"), m_dark ? "#7da5ff" : "#3267e8")
            .replace(QStringLiteral("@secondary@"), tokens.textSecondary.name())
            .replace(QStringLiteral("@borderHover@"), tokens.borderHover.name())
            .replace(QStringLiteral("@disabledBorder@"), tokens.borderDisabled.name())
            .replace(QStringLiteral("@disabledText@"), tokens.textDisabled.name())
            .replace(QStringLiteral("@disabledSurface@"), tokens.surfaceDisabled.name());
    qApp->setStyleSheet(sheet);
}
}
