#pragma once

#include <QString>
#include <QVector>

namespace ShadowGram {
namespace Scan {

struct ScanResult {
    QString md5;
    QString sha256;
    QVector<QString> foundPermissions; // For APKs
    bool isPeExecutable = false; // For EXEs
    int peSectionsCount = 0;
    QString fileType;
};

class Engine {
public:
    static ScanResult AnalyzeFile(const QString &filePath);

private:
    static void ParseApk(const QString &filePath, ScanResult &result);
    static void ParseExe(const QString &filePath, ScanResult &result);
};

} // namespace Scan
} // namespace ShadowGram
