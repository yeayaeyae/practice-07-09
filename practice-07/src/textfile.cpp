#include "textfile.h"

#include <QFile>
#include <QRegularExpression>
#include <QStringConverter>
#include <QTextStream>

namespace textfile {

QString writeText(const QString &path, const QString &text)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return file.errorString();

    const QByteArray bytes = text.toUtf8();
    if (file.write(bytes) != bytes.size() || !file.flush())
        return file.errorString();

    return {};
}

QString readLines(const QString &path, QString &text)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return file.errorString();

    QByteArray bytes;
    while (!file.atEnd()) {
        const QByteArray line = file.readLine();
        if (line.isEmpty() && file.error() != QFileDevice::NoError)
            return file.errorString();
        bytes += line;
    }

    // Переводы строк сохраняются, а QIODevice::Text нормализует CRLF при чтении.
    if (!bytes.isValidUtf8())
        return QStringLiteral("Файл содержит некорректный текст UTF-8.");

    text = QString::fromUtf8(bytes);
    return {};
}

QString writeRecord(const QString &path, const Record &record)
{
    const QRegularExpression word(QStringLiteral("\\A\\S+\\z"),
                                  QRegularExpression::UseUnicodePropertiesOption);
    if (!word.match(record.firstWord).hasMatch() || !word.match(record.secondWord).hasMatch())
        return QStringLiteral("Введите два непустых слова без пробелов.");

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return file.errorString();

    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);
    stream.setRealNumberPrecision(17);
    stream << record.firstWord << ' ' << record.secondWord << ' '
           << record.integer << ' ' << record.real << '\n';
    stream.flush();
    if (stream.status() != QTextStream::Ok)
        return QStringLiteral("Не удалось записать данные в текстовый поток.");
    if (!file.flush())
        return file.errorString();

    return {};
}

QString readRecord(const QString &path, Record &record)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return file.errorString();

    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);
    Record parsed{};
    stream >> parsed.firstWord >> parsed.secondWord >> parsed.integer >> parsed.real;
    if (stream.status() != QTextStream::Ok)
        return QStringLiteral("Ожидаются два слова, целое и вещественное число.");

    stream.skipWhiteSpace();
    if (!stream.atEnd())
        return QStringLiteral("После вещественного числа обнаружены лишние данные.");
    if (file.error() != QFileDevice::NoError)
        return file.errorString();

    record = parsed;
    return {};
}

} // namespace textfile
