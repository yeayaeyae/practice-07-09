#include "textfile.h"

#include <QApplication>
#include <QDir>
#include <QFileDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QVBoxLayout>
#include <QWidget>

class TextWindow : public QWidget
{
public:
    TextWindow()
    {
        setWindowTitle(tr("Практическое занятие №7 — Текстовые потоки и файлы"));
        resize(600, 370);

        auto *tabs = new QTabWidget;
        tabs->addTab(makeTextPage(), tr("QFile"));
        tabs->addTab(makeStreamPage(), tr("QTextStream"));

        status = new QLabel(tr("Выберите действие."));
        status->setWordWrap(true);
        status->setTextFormat(Qt::PlainText);
        status->setTextInteractionFlags(Qt::TextSelectableByMouse);

        auto *layout = new QVBoxLayout(this);
        layout->addWidget(tabs);
        layout->addWidget(status);
    }

private:
    QWidget *makeTextPage()
    {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        auto *text = new QPlainTextEdit(tr("Hello world!\nВторая строка"));
        text->setAccessibleName(tr("Содержимое текстового файла"));
        layout->addWidget(text);

        auto *actions = new QHBoxLayout;
        auto *save = new QPushButton(tr("Записать…"));
        auto *open = new QPushButton(tr("Прочитать построчно…"));
        actions->addWidget(save);
        actions->addWidget(open);
        actions->addStretch();
        layout->addLayout(actions);

        connect(save, &QPushButton::clicked, this, [this, text] {
            const QString path = selectPath(true);
            if (!path.isEmpty())
                showResult(tr("Текст записан"), path, textfile::writeText(path, text->toPlainText()));
        });
        connect(open, &QPushButton::clicked, this, [this, text] {
            const QString path = selectPath(false);
            if (path.isEmpty())
                return;

            QString content;
            const QString error = textfile::readLines(path, content);
            if (error.isEmpty())
                text->setPlainText(content);
            showResult(tr("Текст прочитан построчно"), path, error);
        });
        return page;
    }

    QWidget *makeStreamPage()
    {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        auto *form = new QFormLayout;
        auto *firstWord = new QLineEdit(QStringLiteral("Hello"));
        auto *secondWord = new QLineEdit(QStringLiteral("world!"));
        auto *integer = new QLineEdit(QStringLiteral("12"));
        auto *real = new QLineEdit(QStringLiteral("63.5"));
        form->addRow(tr("Первое слово"), firstWord);
        form->addRow(tr("Второе слово"), secondWord);
        form->addRow(tr("Целое число"), integer);
        form->addRow(tr("Вещественное число"), real);
        layout->addLayout(form);
        layout->addStretch();

        auto *actions = new QHBoxLayout;
        auto *save = new QPushButton(tr("Записать…"));
        auto *open = new QPushButton(tr("Прочитать…"));
        actions->addWidget(save);
        actions->addWidget(open);
        actions->addStretch();
        layout->addLayout(actions);

        connect(save, &QPushButton::clicked, this, [this, firstWord, secondWord, integer, real] {
            bool validInteger;
            bool validReal;
            const int integerValue = integer->text().toInt(&validInteger);
            const double realValue = real->text().toDouble(&validReal);
            if (!validInteger || !validReal) {
                status->setText(tr("Ошибка. Введите целое и вещественное числа. "
                                   "Для десятичной дроби используйте точку."));
                return;
            }
            const QString path = selectPath(true);
            if (path.isEmpty())
                return;

            const textfile::Record record{firstWord->text(), secondWord->text(), integerValue, realValue};
            showResult(tr("Запись сохранена"), path, textfile::writeRecord(path, record));
        });
        connect(open, &QPushButton::clicked, this, [this, firstWord, secondWord, integer, real] {
            const QString path = selectPath(false);
            if (path.isEmpty())
                return;

            textfile::Record record{};
            const QString error = textfile::readRecord(path, record);
            if (error.isEmpty()) {
                firstWord->setText(record.firstWord);
                secondWord->setText(record.secondWord);
                integer->setText(QString::number(record.integer));
                real->setText(QLocale::c().toString(record.real, 'g', QLocale::FloatingPointShortest));
            }
            showResult(tr("Запись прочитана"), path, error);
        });
        return page;
    }

    QString selectPath(bool saving)
    {
        const QString filter = tr("Text (*.txt)");
        QString path;
        if (saving) {
            path = QFileDialog::getSaveFileName(this, tr("Сохранить файл"),
                                               QStringLiteral("file.txt"), filter);
        } else {
            path = QFileDialog::getOpenFileName(this, tr("Открыть файл"), QString(), filter);
        }

        if (path.isEmpty())
            status->setText(tr("Выбор файла отменён."));
        return path;
    }

    void showResult(const QString &success, const QString &path, const QString &error)
    {
        const QString displayPath = QDir::toNativeSeparators(path);
        if (error.isEmpty())
            status->setText(tr("%1. %2").arg(success, displayPath));
        else
            status->setText(tr("Ошибка. %1 (%2)").arg(error, displayPath));
    }

    QLabel *status;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    TextWindow window;
    window.show();
    return app.exec();
}
