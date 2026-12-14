#include "binaryfile.h"

#include <QDataStream>
#include <QFile>

namespace binaryfile {

QString write(const QString &path, const Record &record)
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return file.errorString();

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_0);
    stream << record.message << record.integer << record.real;
    if (stream.status() != QDataStream::Ok)
        return QStringLiteral("Не удалось записать двоичные данные.");
    if (!file.flush())
        return file.errorString();

    file.close();
    return {};
}

QString read(const QString &path, Record &record)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return file.errorString();

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_0);
    Record parsed{};
    stream >> parsed.message >> parsed.integer >> parsed.real;
    if (stream.status() != QDataStream::Ok || !stream.atEnd())
        return QStringLiteral("Ожидается двоичная запись QString, qint32 и double.");

    file.close();
    record = parsed;
    return {};
}

} // namespace binaryfile
