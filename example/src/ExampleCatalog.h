#pragma once

#include <QString>
#include <QWidget>
#include <functional>

namespace EUI
{
class ECodeView;
class EDeferred;
class EContainer;
}

struct ExampleEntry
{
    QString name;
    QString group;
    QString chinese;
    QString english;
    QString source;
    QString api;
    std::function<QWidget *(QWidget *)> create;
};

struct ExampleCase
{
    QString title;
    QString source;
    QWidget *preview;
    QString introduction;
    QString description;
    bool fixedHeader = true;
    std::function<void(EUI::ECodeView *)> bindSource;
    int spacingBefore = 24;
};

int componentIcon(const QString &name);
const QList<ExampleEntry> &exampleCatalog();
void configureExample(QWidget *widget, bool chinese);
void populateAvatarQuery(EUI::EContainer *preview);
QString galleryText(const QString &key, bool chinese);
void populateAvatarTable(EUI::EContainer *preview, bool editing);
QList<ExampleCase> coreExamples(const QString &name, bool chinese, QWidget *parent);
QWidget *createExampleApi(const ExampleEntry &entry, bool chinese, QWidget *parent);
QList<ExampleCase> fileExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> formExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> iconExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> linkExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> listExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> textExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> basicExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> colorExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> buttonExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> choiceExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> effectExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> layoutExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> numberExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> pickerExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> sliderExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> uploadExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> dataViewExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> feedbackExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> formExtraExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> formFieldExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> workbenchExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> treeChoiceExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> choiceGroupExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> navigationFlowExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> navigationMenuExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> navigationPanelExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> navigationScrollExamples(const QString &name, bool chinese, QWidget *parent);
QList<ExampleCase> navigationPaletteExamples(const QString &name, bool chinese, QWidget *parent);
EUI::EDeferred *deferredPreview(QWidget *parent, int height, const std::function<void(EUI::EContainer *)> &build);
