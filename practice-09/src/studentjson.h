#pragma once

#include <QString>
#include <QStringList>

namespace studentjson {

struct Student
{
    QString name;
    QString group;
    int russian;
    int math;
    int informatics;
    QStringList phoneNumbers;
};

QString write(const QString &path, const Student &student);
QString read(const QString &path, Student &student);

} // namespace studentjson
