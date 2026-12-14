#include "binaryfile.h"

#include <QApplication>
#include <QDir>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget window;
    window.setWindowTitle(QObject::tr("Практическое занятие №8 — Двоичные потоки"));
    window.resize(560, 230);

    const QString path = QDir::current().filePath(QStringLiteral("data.bin"));
    auto *fileLabel = new QLabel(QDir::toNativeSeparators(path));
    fileLabel->setTextFormat(Qt::PlainText);
    fileLabel->setWordWrap(true);
    fileLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    auto *message = new QLineEdit(QStringLiteral("Hello World!"));
    auto *integer = new QLineEdit(QStringLiteral("25"));
    auto *real = new QLineEdit(QStringLiteral("17.2"));
    auto *form = new QFormLayout;
    form->addRow(QObject::tr("Файл"), fileLabel);
    form->addRow(QObject::tr("Строка (QString)"), message);
    form->addRow(QObject::tr("Целое число (qint32)"), integer);
    form->addRow(QObject::tr("Вещественное число (double)"), real);

    auto *save = new QPushButton(QObject::tr("Записать"));
    auto *open = new QPushButton(QObject::tr("Прочитать"));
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
    layout->addStretch();
    layout->addWidget(status);

    QObject::connect(save, &QPushButton::clicked, &window, [=] {
        bool validInteger;
        bool validReal;
        const qint32 integerValue = integer->text().toInt(&validInteger);
        const double realValue = real->text().toDouble(&validReal);
        if (!validInteger || !validReal) {
            status->setText(QObject::tr("Ошибка. Введите целое и вещественное числа. "
                                        "Для десятичной дроби используйте точку."));
            return;
        }
        const QString error = binaryfile::write(path, {message->text(), integerValue, realValue});
        status->setText(error.isEmpty() ? QObject::tr("Данные записаны.") :
                                          QObject::tr("Ошибка записи. %1").arg(error));
    });
    QObject::connect(open, &QPushButton::clicked, &window, [=] {
        binaryfile::Record record{};
        const QString error = binaryfile::read(path, record);
        if (!error.isEmpty()) {
            status->setText(QObject::tr("Ошибка чтения. %1").arg(error));
            return;
        }
        message->setText(record.message);
        integer->setText(QString::number(record.integer));
        real->setText(QLocale::c().toString(record.real, 'g', QLocale::FloatingPointShortest));
        status->setText(QObject::tr("Данные прочитаны."));
    });

    window.show();
    return app.exec();
}
