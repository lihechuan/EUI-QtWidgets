#include <EUI.h>
#include <QFileInfo>
#include <QScrollBar>
#include <QHeaderView>
#include <QDirIterator>
#include <QImageReader>

using namespace EUI;

namespace
{
enum class AvatarMode
{
    Query,
    Editing,
    Details
};

QVariantList avatarRows(ETable *table, AvatarMode mode)
{
    QDirIterator files(":/example/images/48", {"*.png"}, QDir::Files, QDirIterator::Subdirectories);
    QStringList paths;
    while (files.hasNext())
        paths.append(files.next());
    paths.sort();

    QVariantList rows;
    rows.reserve(paths.size());
    for (const auto &path : paths)
    {
        const QFileInfo file(path);
        const int index = rows.size();
        QVariantMap row{{"id", index + 1}, {"avatar", "qrc" + path}, {"name", file.completeBaseName()}};
        if (mode == AvatarMode::Editing)
        {
            row["department"] = EConfigProvider::textFor(table, index % 2 ? "Design" : "DemoDevelopment");
            row["score"]      = 60 + index % 41;
            row["joined"]     = "2026-10-01";
            row["active"]     = index % 3 != 0;
        }
        else
            row["category"] = path.section('/', -2, -2);
        if (mode == AvatarMode::Details)
        {
            const auto size = QImageReader(path).size();
            row["dimensions"] = QStringLiteral("%1 × %2").arg(size.width()).arg(size.height());
            row["fileSize"]   = QString::number(file.size() / 1024., 'f', 1) + " KB";
            row["format"]     = file.suffix().toUpper();
        }
        rows.append(row);
    }
    return rows;
}

class AvatarPager : public EPagination
{
public:
    using EPagination::EPagination;

protected:
    void resizeEvent(QResizeEvent *event) override
    {
        EPagination::resizeEvent(event);
        const bool wide = width() >= 720;
        setPagerCount(wide ? 7 : 5);
        setPageLayout(wide ? "total, sizes, prev, pager, next, jumper" : "total, sizes, prev, pager, next");
    }
};

QWidget *cell(QWidget *widget, QWidget *parent, bool left = false)
{
    auto *host = new QWidget(parent);
    host->setAttribute(Qt::WA_TransparentForMouseEvents);
    auto *layout = new QHBoxLayout(host);
    layout->setContentsMargins(left ? 16 : 0, 0, 0, 0);
    layout->addWidget(widget, 0, left ? Qt::AlignLeft | Qt::AlignVCenter : Qt::AlignCenter);
    return host;
}
}

void populateAvatarTable(EContainer *preview, bool editing)
{
    const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
    auto *table     = new ETable(preview);
    table->setObjectName(editing ? "advancedEditingTable" : "avatarDataTable");
    table->setRowKey(editing ? "id" : "avatar");
    table->setStripe(true);
    table->setBorderMode("full");
    table->setPagination(editing);
    table->setRowHeight(editing ? 56 : 64);
    table->setFixedHeight(editing ? 450 : 494);
    table->horizontalHeader()->setStretchLastSection(false);
    auto *pager = editing ? table->paginationWidget() : new AvatarPager(preview);
    pager->setPageSizes({10, 20, 50});
    pager->setPageLayout("total, sizes, prev, pager, next, jumper");
    preview->addWidget(table);

    QVariantList columns;
    if (editing)
        columns.append(QVariantMap{{"type", "selection"}, {"width", 48}});
    columns.append(QVariantMap{{"prop", "id"}, {"label", text("RecordId")}, {"width", editing ? 100 : 76},
                               {"editable", false}, {"sortable", editing}});
    columns.append(QVariantMap{{"prop", "avatar"}, {"label", text("Avatar")}, {"width", editing ? 76 : 88},
                               {"align", editing ? "left" : "center"}, {"editable", false}});
    columns.append(QVariantMap{{"prop", "name"}, {"label", text("Name2")}, {"minWidth", editing ? 160 : 180},
                               {"sortable", editing}});
    if (editing)
    {
        const QVariantList departments{text("Design"), text("DemoDevelopment")};
        columns.append(QVariantMap{{"prop", "department"}, {"label", text("TableDepartment")}, {"width", 150},
                                   {"editRender", QVariantMap{{"type", "select"}, {"options", departments}}}});
        columns.append(QVariantMap{{"prop", "score"}, {"label", text("TableScore")}, {"width", 100},
                                   {"sortable", true}, {"editRender", QVariantMap{{"type", "number"}}}});
        columns.append(QVariantMap{{"prop", "joined"}, {"label", text("TableJoined")}, {"width", 150},
                                   {"editRender", QVariantMap{{"type", "date"}}}});
        columns.append(QVariantMap{{"prop", "active"}, {"label", text("TableActive")}, {"width", 90},
                                   {"editRender", QVariantMap{{"type", "checkbox"}}}});
        table->setEditable(true);
        table->setKeepSource(true);
        table->setShowToolbar(true);
        table->setColumnDraggable(true);
        table->setShowColumnSettings(true);
        table->setEditRules({{"name", QVariantList{QVariantMap{{"required", true}}}},
                             {"score", QVariantList{QVariantMap{{"type", "number"}, {"min", 0}, {"max", 100}}}}});
    }
    else
    {
        columns.append(QVariantMap{{"prop", "category"}, {"label", text("AvatarCategory")}, {"width", 120}});
        columns.append(QVariantMap{{"prop", "dimensions"}, {"label", text("ImageDimensions")}, {"width", 140}});
        columns.append(QVariantMap{{"prop", "fileSize"}, {"label", text("FileSize")}, {"width", 128}, {"align", "right"}});
        columns.append(QVariantMap{{"prop", "format"}, {"label", text("ImageFormat")}, {"width", 90}, {"align", "center"}});
    }
    table->setColumnDefinitions(columns);
    table->horizontalHeader()->setSectionResizeMode(editing ? 3 : 2, QHeaderView::Stretch);
    const auto empty = [](const QVariant &, const QVariantMap &, int) { return QString(); };
    table->setFormatter("avatar", empty);
    table->setFormatter(editing ? "active" : "category", empty);
    table->setCellFactory("avatar",
                          [editing](const QVariantMap &row, const QVariantMap &, QWidget *parent)
                          {
                              auto *avatar = new EAvatar(parent);
                              avatar->setShape("square");
                              avatar->setAvatarSize(editing ? 40 : 48);
                              avatar->setAlt(row.value("name").toString());
                              avatar->setSource(row.value("avatar").toString());
                              return cell(avatar, parent);
                          });
    table->setCellFactory(editing ? "active" : "category",
                          [editing, text](const QVariantMap &row, const QVariantMap &, QWidget *parent)
                          {
                              auto *tag = new ETag(parent);
                              tag->setSize(ESize::Small);
                              tag->setEffect("light");
                              if (editing)
                              {
                                  const bool active = row.value("active").toBool();
                                  tag->setStyleType(active ? EStyle::Success : EStyle::Default);
                                  tag->setText(text(active ? "TableEnabled" : "TableDisabled"));
                              }
                              else
                              {
                                  const bool hero = row.value("category") == "heroes";
                                  tag->setStyleType(hero ? EStyle::Primary : EStyle::Warning);
                                  tag->setText(text(hero ? "AvatarHeroes" : "AvatarMonsters"));
                              }
                              return cell(tag, parent, !editing);
                          });
    if (!editing)
    {
        const auto rows = avatarRows(table, AvatarMode::Details);
        preview->setSpacing(16);
        pager->setObjectName("avatarTablePagination");
        pager->setTotal(rows.size());
        const auto refresh = [table, rows](int page, int size)
        {
            const auto visible = rows.mid((page - 1) * size, size);
            table->setRows(visible);
            table->setFixedHeight(46 + 64 * qMin(7, int(visible.size())));
            table->verticalScrollBar()->setValue(0);
        };
        QObject::connect(pager, &EPagination::changed, table, refresh);
        refresh(pager->page(), pager->pageSize());
        preview->addWidget(pager);
        return;
    }

    table->setRows(avatarRows(table, AvatarMode::Editing));
    table->setLayoutKey("gallery-business-table");
    preview->setSpacing(12);
    auto *actions = new ESpace(preview);
    auto *revert  = new EButton(text("TableRevert"), actions);
    auto *edit    = new EButton(text("TableRowEdit"), actions);
    actions->setSize(8);
    actions->addWidget(revert);
    actions->addWidget(edit);
    actions->contentLayout()->addStretch();
    preview->addWidget(actions);
    QObject::connect(revert, &EButton::clicked, table, &ETable::revertData);
    QObject::connect(edit,
                     &EButton::clicked,
                     table,
                     [table]
                     {
                         table->cancelEdit();
                         table->setEditConfig({{"mode", "row"}, {"trigger", "dblclick"}});
                         const auto rows = table->displayRows();
                         if (!rows.isEmpty())
                             table->editCell(rows.first().toMap().value("key"), "name");
                     });
}

void populateAvatarQuery(EContainer *preview)
{
    const auto text = [preview](const QString &key) { return EConfigProvider::textFor(preview, key); };
    preview->setSpacing(12);
    auto *actions = new ESpace(preview);
    auto *input   = new EInput(actions);
    auto *query   = new EButton(text("TableQuery"), actions);
    auto *fail    = new EButton(text("TableDemoError"), actions);
    actions->setSize(8);
    input->setFixedWidth(200);
    input->setObjectName("tableQueryInput");
    input->setPlaceholderText(text("Name2"));
    query->setObjectName("tableQuery");
    fail->setObjectName("tableQueryFailure");
    actions->addWidget(input);
    actions->addWidget(query);
    actions->addWidget(fail);
    actions->contentLayout()->addStretch();
    preview->addWidget(actions);

    auto *table = new ETable(preview);
    table->setFixedHeight(350);
    table->setRowKey("id");
    table->setPagination(true);
    table->setShowToolbar(true);
    table->setObjectName("advancedProxyTable");
    table->setColumnDefinitions({QVariantMap{{"prop", "id"}, {"label", text("RecordId")}, {"width", 90}},
                                 QVariantMap{{"prop", "name"}, {"label", text("Name2")}},
                                 QVariantMap{{"prop", "category"}, {"label", text("AvatarCategory")}}});
    table->horizontalHeader()->setStretchLastSection(false);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    table->setQuery(
        [records = avatarRows(table, AvatarMode::Query), text](const QVariantMap &context, auto done)
        {
            const auto form = context.value("form").toMap();
            if (form.value("fail").toBool())
            {
                done({}, text("TableDemoFailure"));
                return;
            }
            const auto name = form.value("name").toString();
            QVariantList matches;
            for (const auto &record : records)
                if (record.toMap().value("name").toString().contains(name, Qt::CaseInsensitive))
                    matches.append(record);
            const int size  = context.value("pageSize").toInt();
            const int start = (context.value("page").toInt() - 1) * size;
            done(QVariantMap{{"rows", matches.mid(start, size)}, {"total", matches.size()}}, {});
        });
    QObject::connect(query, &EButton::clicked, table, [table, input]
    {
        table->setQueryForm({{"name", input->text()}});
        table->commitProxy("reload");
    });
    QObject::connect(fail, &EButton::clicked, table, [table]
    {
        table->setQueryForm({{"fail", true}});
        table->commitProxy();
    });
    QObject::connect(table, &ETable::operationFailed, table, [table](const QString &, const QString &message)
    {
        EMessage::show(table->window(), message);
    });
    preview->addWidget(table);
    table->commitProxy();
}
