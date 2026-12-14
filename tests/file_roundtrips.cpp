#include "practice-07/src/textfile.h"
#include "practice-08/src/binaryfile.h"
#include "practice-09/src/studentjson.h"

#include <QCoreApplication>
#include <QDebug>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>

class Checks
{
public:
    void expect(bool condition, const char *description)
    {
        if (!condition) {
            ++failures;
            qCritical().noquote() << "FAIL:" << description;
        }
    }

    int failures = 0;
};

static QByteArray readBytes(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return {};
    return file.readAll();
}

static bool writeBytes(const QString &path, const QByteArray &bytes)
{
    QFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size() && file.flush();
}

static void checkTextFiles(Checks &checks, const QTemporaryDir &dir)
{
    const QString path = dir.filePath(QStringLiteral("текст.txt"));
    const QString source = QStringLiteral("Первая строка\n\nВторая строка\n");
    QString content;
    checks.expect(textfile::writeText(path, source).isEmpty(), "QFile writes Cyrillic text");
    checks.expect(textfile::readLines(path, content).isEmpty() && content == source,
                  "QFile preserves text, blank lines and trailing newline");
    checks.expect(textfile::writeText(path, QString()).isEmpty(), "QFile can write an empty file");
    checks.expect(textfile::readLines(path, content).isEmpty() && content.isEmpty(),
                  "QFile can read an empty file");

    const textfile::Record sample{QStringLiteral("Hello"), QStringLiteral("world!"), 12, 63.5};
    checks.expect(textfile::writeRecord(path, sample).isEmpty(), "QTextStream writes the example");
    const QByteArray sampleBytes = readBytes(path).trimmed();
    checks.expect(sampleBytes == "Hello world! 12 63.5", "QTextStream matches the example format");

    const textfile::Record sourceRecord{QStringLiteral("Привет"), QStringLiteral("мир!"), -12, 0.125};
    textfile::Record result{};
    checks.expect(textfile::writeRecord(path, sourceRecord).isEmpty(), "QTextStream writes Cyrillic tokens");
    checks.expect(textfile::readRecord(path, result).isEmpty()
                      && result.firstWord == sourceRecord.firstWord
                      && result.secondWord == sourceRecord.secondWord
                      && result.integer == sourceRecord.integer
                      && result.real == sourceRecord.real,
                  "QTextStream reads two QString values, an int and a double");

    checks.expect(writeBytes(path, "Hello world! 12"), "create incomplete typed text fixture");
    checks.expect(!textfile::readRecord(path, result).isEmpty() && result.firstWord == sourceRecord.firstWord,
                  "QTextStream rejects a missing double and preserves the old record");
    checks.expect(writeBytes(path, QByteArray::fromHex("d0")), "create incomplete UTF-8 fixture");
    checks.expect(!textfile::readLines(path, content).isEmpty(), "QFile reports invalid UTF-8");
    checks.expect(!textfile::readLines(dir.filePath(QStringLiteral("missing.txt")), content).isEmpty(),
                  "QFile reports an open failure");
}

static void checkBinaryFiles(Checks &checks, const QTemporaryDir &dir)
{
    const QString path = dir.filePath(QStringLiteral("data.bin"));
    const binaryfile::Record sample{QStringLiteral("Hello World!"), 25, 17.2};
    const QByteArray expected = QByteArray::fromHex(
        "0000001800480065006c006c006f00200057006f0072006c00640021000000194031333333333333");
    checks.expect(binaryfile::write(path, sample).isEmpty(), "QDataStream writes the example");
    checks.expect(readBytes(path) == expected, "binary payload is QString, qint32, double in order");

    const binaryfile::Record source{QStringLiteral("Привет, мир!"), -25, -17.2};
    binaryfile::Record result{};
    checks.expect(binaryfile::write(path, source).isEmpty(), "QDataStream writes Cyrillic");
    checks.expect(binaryfile::read(path, result).isEmpty() && result.message == source.message
                      && result.integer == source.integer && result.real == source.real,
                  "QDataStream round-trips all fields");

    checks.expect(writeBytes(path, expected.chopped(1)), "create a truncated binary fixture");
    checks.expect(!binaryfile::read(path, result).isEmpty() && result.message == source.message,
                  "QDataStream rejects a truncated file and preserves the old record");
    checks.expect(!binaryfile::read(dir.filePath(QStringLiteral("missing.bin")), result).isEmpty(),
                  "binary read reports an open failure");
}

static void checkJsonFiles(Checks &checks, const QTemporaryDir &dir)
{
    const QString path = dir.filePath(QStringLiteral("data.json"));
    const studentjson::Student sample{
        QStringLiteral("Иван"), QStringLiteral("ЭФБО-01-22"), 90, 95, 93,
        {QStringLiteral("88121231234"), QStringLiteral("89161234567")}
    };
    checks.expect(studentjson::write(path, sample).isEmpty(), "write the example JSON object");
    const QJsonObject root = QJsonDocument::fromJson(readBytes(path)).object();
    const QJsonObject exams = root.value(QStringLiteral("exams")).toObject();
    const QJsonArray phones = root.value(QStringLiteral("phoneNumbers")).toArray();
    checks.expect(root.value(QStringLiteral("name")).toString() == sample.name
                      && root.value(QStringLiteral("group")).toString() == sample.group
                      && exams.value(QStringLiteral("русский язык")).toInt() == 90
                      && exams.value(QStringLiteral("математика")).toInt() == 95
                      && exams.value(QStringLiteral("информатика")).toInt() == 93
                      && phones == QJsonArray::fromStringList(sample.phoneNumbers),
                  "JSON matches the example structure and values");

    studentjson::Student result{};
    checks.expect(studentjson::read(path, result).isEmpty() && result.name == sample.name
                      && result.group == sample.group && result.russian == sample.russian
                      && result.math == sample.math && result.informatics == sample.informatics
                      && result.phoneNumbers == sample.phoneNumbers,
                  "JSON round-trips all fields");

    auto withoutPhones = sample;
    withoutPhones.phoneNumbers.clear();
    withoutPhones.russian = 0;
    checks.expect(studentjson::write(path, withoutPhones).isEmpty()
                      && studentjson::read(path, result).isEmpty()
                      && result.phoneNumbers.isEmpty() && result.russian == 0,
                  "empty phone list and zero score survive JSON round-trip");

    checks.expect(writeBytes(path, "{broken"), "create malformed JSON fixture");
    checks.expect(!studentjson::read(path, result).isEmpty() && result.name == sample.name,
                  "malformed JSON produces an error and preserves the old record");
    checks.expect(!studentjson::read(dir.filePath(QStringLiteral("missing.json")), result).isEmpty(),
                  "JSON read reports an open failure");
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    QTemporaryDir dir;
    if (!dir.isValid()) {
        qCritical() << dir.errorString();
        return 1;
    }

    Checks checks;
    checkTextFiles(checks, dir);
    checkBinaryFiles(checks, dir);
    checkJsonFiles(checks, dir);
    return checks.failures == 0 ? 0 : 1;
}
