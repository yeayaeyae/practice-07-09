#pragma once

#include <QString>

namespace binaryfile {

struct Record
{
    QString message;
    qint32 integer;
    double real;
};

QString write(const QString &path, const Record &record);
QString read(const QString &path, Record &record);

} // namespace binaryfile
