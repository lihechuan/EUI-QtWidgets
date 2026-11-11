#include <EUI.h>
#include <QApplication>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    EUI::EButton button("Save");
    button.setStyleType(EUI::EStyle::Primary);
    button.show();
    return app.exec();
}
