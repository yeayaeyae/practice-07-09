#include "studentjson.h"

#include <QApplication>
#include <QDir>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QWidget>

#include <limits>

static QSpinBox *makeExamField(int value)
{
    auto *field = new QSpinBox;
    field->setRange(std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
    field->setValue(value);
    return field;
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle(QObject::tr("Практическое занятие №9 — Форматирование данных (JSON)"));
    window.resize(570, 375);

    const QString path = QDir::current().filePath(QStringLiteral("data.json"));
    auto *fileLabel = new QLabel(QDir::toNativeSeparators(path));
    fileLabel->setTextFormat(Qt::PlainText);
    fileLabel->setWordWrap(true);
    fileLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    auto *name = new QLineEdit(QStringLiteral("Иван"));
    auto *group = new QLineEdit(QStringLiteral("ЭФБО-01-22"));
    auto *russian = makeExamField(90);
    auto *math = makeExamField(95);
    auto *informatics = makeExamField(93);
    auto *phones = new QPlainTextEdit(QStringLiteral("88121231234\n89161234567"));
    phones->setPlaceholderText(QObject::tr("Один номер на строку"));

    auto *form = new QFormLayout;
    form->addRow(QObject::tr("Файл"), fileLabel);
    form->addRow(QObject::tr("Имя"), name);
    form->addRow(QObject::tr("Группа"), group);
    form->addRow(QObject::tr("Русский язык"), russian);
    form->addRow(QObject::tr("Математика"), math);
    form->addRow(QObject::tr("Информатика"), informatics);
    form->addRow(QObject::tr("Телефоны"), phones);

    auto *save = new QPushButton(QObject::tr("Записать JSON"));
    auto *open = new QPushButton(QObject::tr("Прочитать JSON"));
    auto *actions = new QHBoxLayout;
    actions->addWidget(save);
    actions->addWidget(open);
    actions->addStretch();

    auto *status = new QLabel(QObject::tr("Выберите действие."));
    status->setWordWrap(true);
    status->setTextFormat(Qt::PlainText);
    auto *layout = new QVBoxLayout(&window);
    layout->addLayout(form);
    layout->addLayout(actions);
    layout->addWidget(status);

    QObject::connect(save, &QPushButton::clicked, &window, [=] {
        const QStringList numbers = phones->toPlainText().split('\n', Qt::SkipEmptyParts);
        const studentjson::Student student{name->text(), group->text(), russian->value(),
                                           math->value(), informatics->value(), numbers};
        const QString error = studentjson::write(path, student);
        status->setText(error.isEmpty() ? QObject::tr("Файл JSON записан.") :
                                          QObject::tr("Ошибка записи. %1").arg(error));
    });
    QObject::connect(open, &QPushButton::clicked, &window, [=] {
        studentjson::Student student{};
        const QString error = studentjson::read(path, student);
        if (!error.isEmpty()) {
            status->setText(QObject::tr("Ошибка чтения. %1").arg(error));
            return;
        }
        name->setText(student.name);
        group->setText(student.group);
        russian->setValue(student.russian);
        math->setValue(student.math);
        informatics->setValue(student.informatics);
        phones->setPlainText(student.phoneNumbers.join('\n'));
        status->setText(QObject::tr("Файл JSON прочитан."));
    });

    window.show();
    return app.exec();
}
