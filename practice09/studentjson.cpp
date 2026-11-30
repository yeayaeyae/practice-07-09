#include "studentjson.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <limits>

namespace studentjson {

QString write(const QString &path, const Student &student)
{
    const QJsonObject exams{
        {QStringLiteral("русский язык"), student.russian},
        {QStringLiteral("математика"), student.math},
        {QStringLiteral("информатика"), student.informatics}
    };
    const QJsonObject root{
        {QStringLiteral("name"), student.name},
        {QStringLiteral("group"), student.group},
        {QStringLiteral("exams"), exams},
        {QStringLiteral("phoneNumbers"), QJsonArray::fromStringList(student.phoneNumbers)}
    };
    const QByteArray bytes = QJsonDocument(root).toJson();

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
        return file.errorString();
    if (file.write(bytes) != bytes.size() || !file.flush())
        return file.errorString();

    return {};
}

static bool isInteger(const QJsonValue &value)
{
    constexpr qint64 invalid = std::numeric_limits<qint64>::min();
    const qint64 number = value.toInteger(invalid);
    return number >= std::numeric_limits<int>::min()
        && number <= std::numeric_limits<int>::max();
}

QString read(const QString &path, Student &student)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return file.errorString();

    const QByteArray bytes = file.readAll();
    if (file.error() != QFileDevice::NoError)
        return file.errorString();

    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(bytes, &parseError);
    if (document.isEmpty())
        return QStringLiteral("Ошибка разбора JSON: %1").arg(parseError.errorString());
    if (!document.isObject())
        return QStringLiteral("Корневое значение JSON должно быть объектом.");

    const QJsonObject root = document.object();
    const QJsonValue name = root.value(QStringLiteral("name"));
    const QJsonValue group = root.value(QStringLiteral("group"));
    const QJsonValue exams = root.value(QStringLiteral("exams"));
    const QJsonValue phones = root.value(QStringLiteral("phoneNumbers"));
    if (!name.isString() || !group.isString() || !exams.isObject() || !phones.isArray())
        return QStringLiteral("Проверьте поля name, group, exams и phoneNumbers.");

    const QJsonObject examObject = exams.toObject();
    const QJsonValue russian = examObject.value(QStringLiteral("русский язык"));
    const QJsonValue math = examObject.value(QStringLiteral("математика"));
    const QJsonValue informatics = examObject.value(QStringLiteral("информатика"));
    if (!isInteger(russian) || !isInteger(math) || !isInteger(informatics))
        return QStringLiteral("Оценки по экзаменам должны быть целыми числами.");

    QStringList phoneNumbers;
    const QJsonArray phoneArray = phones.toArray();
    for (const QJsonValue &phone : phoneArray) {
        if (!phone.isString())
            return QStringLiteral("Все элементы phoneNumbers должны быть строками.");
        phoneNumbers.append(phone.toString());
    }

    student = {name.toString(), group.toString(), russian.toInt(),
               math.toInt(), informatics.toInt(), phoneNumbers};
    return {};
}

} // namespace studentjson
