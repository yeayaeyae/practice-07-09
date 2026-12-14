#pragma once

#include <QString>

namespace textfile {

struct Record
{
    QString firstWord;
    QString secondWord;
    int integer;
    double real;
};

QString writeText(const QString &path, const QString &text);
QString readLines(const QString &path, QString &text);
QString writeRecord(const QString &path, const Record &record);
QString readRecord(const QString &path, Record &record);

} // namespace textfile
