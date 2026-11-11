#include <QDir>
#include <QFile>
#include <memory>
#include <utility>
#include <stdexcept>
#include <QJsonObject>
#include <QMouseEvent>
#include <QApplication>
#include <QJsonDocument>

#include "EInput.h"
#include "style/ETheme.h"

class InputProbe : public EUI::EInput
{
public:
    using EUI::EInput::mousePressEvent;
    using EUI::EInput::mouseReleaseEvent;
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    EUI::ETheme::instance()->apply();
    if (argc < 3)
        qFatal("input_safety output case");
    const QString mode = QString::fromLocal8Bit(argv[2]);
    QDir output(QString::fromLocal8Bit(argv[1]));
    QDir().mkpath(output.absolutePath());
    auto *input = new InputProbe;
    QPointer<EUI::EInput> safe(input);
    bool matched = false;
    if (mode == "parser-delete" || mode == "parser-delete-throw" || mode == "editing-delete")
    {
        int formatted = 0;
        input->setFormatter(
            [&](const QString &text)
            {
                ++formatted;
                return text;
            });
        input->setParser(
            [&, mode](const QString &text)
            {
                delete input;
                if (mode == "parser-delete-throw")
                    throw std::runtime_error("deleted parser");
                return text;
            });
        if (mode == "editing-delete")
            QMetaObject::invokeMethod(input, "editingFinished", Qt::DirectConnection);
        else
            input->formatInput("value");
        matched = !safe && !formatted;
    }
    if (mode == "formatter-delete" || mode == "formatter-delete-throw")
    {
        input->setFormatter(
            [&, mode](const QString &text)
            {
                delete input;
                if (mode == "formatter-delete-throw")
                    throw std::runtime_error("deleted formatter");
                return text;
            });
        input->formatInput("value");
        matched = !safe;
    }
    if (mode == "parser-replace" || mode == "formatter-replace")
    {
        auto token = std::make_shared<int>(1);
        const std::weak_ptr<int> weak(token);
        bool alive = false;
        {
            auto callback = [&, lifetime = token](const QString &text)
            {
                if (mode == "parser-replace")
                    input->setParser({});
                else
                    input->setFormatter({});
                alive = !weak.expired();
                return text + "!";
            };
            if (mode == "parser-replace")
                input->setParser(std::move(callback));
            else
                input->setFormatter(std::move(callback));
        }
        token.reset();
        matched = input->formatInput("value") == "value!" && alive;
    }
    if (mode == "formatter-updated")
    {
        input->setFormatter([](const QString &text) { return text + "old"; });
        input->setParser(
            [&](const QString &text)
            {
                input->setFormatter([](const QString &value) { return value + "new"; });
                return text + "-";
            });
        matched = input->formatInput("value") == "value-new";
    }
    if (mode == "failure-delete")
    {
        input->setParser([](const QString &) -> QString { throw std::runtime_error("invalid"); });
        QObject::connect(input, &EUI::EInput::formatFailed, input, [&] { delete input; });
        matched = input->formatInput("value") == "value" && !safe;
    }
    if (mode == "clear-notification" || mode == "clear-text" || mode == "clear-text-deferred")
    {
        input->setClearable(true);
        input->setText("value");
        input->resize(200, 32);
        int cleared = 0;
        if (mode == "clear-text-deferred")
        {
            QObject::connect(input, &EUI::EInput::cleared, [&] { ++cleared; });
            QObject::connect(input, &QLineEdit::textChanged, input, &QObject::deleteLater);
        }
        else if (mode == "clear-notification")
            QObject::connect(input, &EUI::EInput::cleared, input, [&] { delete input; });
        else
            QObject::connect(input, &QLineEdit::textChanged, input, [&] { delete input; });
        const QPoint position(180, 16);
        QMouseEvent press(QEvent::MouseButtonPress, position, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        input->mousePressEvent(&press);
        QMouseEvent release(QEvent::MouseButtonRelease, position, Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
        input->mouseReleaseEvent(&release);
        if (mode == "clear-text-deferred")
            QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        matched = !safe && (mode != "clear-text-deferred" || cleared == 1);
    }
    if (mode == "normal" || mode == "editing-normal")
    {
        input->setParser([](const QString &text) { return text.trimmed(); });
        input->setFormatter([](const QString &text) { return text.toUpper(); });
        if (mode == "normal")
            matched = input->formatInput(" value ") == "VALUE";
        else
        {
            input->setText(" value ");
            QMetaObject::invokeMethod(input, "editingFinished", Qt::DirectConnection);
            matched = input->text() == "VALUE";
        }
    }
    if (mode == "parser-error" || mode == "formatter-error" || mode == "parser-unknown" || mode == "formatter-unknown")
    {
        int errors = 0;
        QObject::connect(
            input, &EUI::EInput::formatFailed, input, [&](const QString &text) { errors += !text.isEmpty(); });
        const auto callback = [&](const QString &) -> QString
        {
            if (mode.endsWith("unknown"))
                throw 1;
            throw std::runtime_error("invalid");
        };
        if (mode.startsWith("parser"))
            input->setParser(callback);
        else
            input->setFormatter(callback);
        matched = input->formatInput("value") == "value" && errors == 1;
    }
    if (mode == "clear-normal" || mode == "password-normal")
    {
        input->setClearable(true);
        input->setText("value");
        input->setPassword(mode == "password-normal");
        input->resize(200, 32);
        int cleared = 0;
        QObject::connect(input, &EUI::EInput::cleared, input, [&] { ++cleared; });
        const QPoint position(180, 16);
        QMouseEvent press(QEvent::MouseButtonPress, position, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier);
        input->mousePressEvent(&press);
        QMouseEvent release(QEvent::MouseButtonRelease, position, Qt::LeftButton, Qt::NoButton, Qt::NoModifier);
        input->mouseReleaseEvent(&release);
        matched = mode == "clear-normal"
                      ? input->text().isEmpty() && cleared == 1
                      : input->text() == "value" && input->echoMode() == QLineEdit::Normal && !cleared;
    }
    delete safe.data();
    QFile report(output.filePath("report.json"));
    if (!report.open(QIODevice::WriteOnly))
        qFatal("Cannot write input safety report");
    report.write(QJsonDocument(QJsonObject{{"case", mode}, {"total", 1}, {"failures", matched ? 0 : 1}}).toJson());
    return matched ? 0 : 1;
}
