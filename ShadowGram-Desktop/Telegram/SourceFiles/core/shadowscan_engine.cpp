#include "core/shadowscan_engine.h"

#include <QFile>
#include <QCryptographicHash>
#include <QFileInfo>
#include <QRegularExpression>

namespace ShadowGram {
namespace Scan {

ScanResult Engine::AnalyzeFile(const QString &filePath) {
    ScanResult result;
    QFileInfo fileInfo(filePath);
    result.fileType = fileInfo.suffix().toLower();

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return result;
    }

    // Calculate hashes
    QCryptographicHash md5Hash(QCryptographicHash::Md5);
    QCryptographicHash sha256Hash(QCryptographicHash::Sha256);
    
    const qint64 bufferSize = 8192;
    char buffer[bufferSize];
    while (!file.atEnd()) {
        qint64 bytesRead = file.read(buffer, bufferSize);
        md5Hash.addData(buffer, bytesRead);
        sha256Hash.addData(buffer, bytesRead);
    }
    
    result.md5 = QString(md5Hash.result().toHex());
    result.sha256 = QString(sha256Hash.result().toHex());

    if (result.fileType == "apk") {
        ParseApk(filePath, result);
    } else if (result.fileType == "exe" || result.fileType == "dll") {
        ParseExe(filePath, result);
    }

    return result;
}

void Engine::ParseApk(const QString &filePath, ScanResult &result) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }

    // Lightweight binary string scanner for Android permissions
    // We load data and regex scan it.
    QByteArray data = file.readAll(); 
    
    QRegularExpression re("android\\.permission\\.[A-Z_]+");
    QRegularExpressionMatchIterator i = re.globalMatch(QString::fromLatin1(data));
    while (i.hasNext()) {
        QRegularExpressionMatch match = i.next();
        QString perm = match.captured(0);
        if (!result.foundPermissions.contains(perm)) {
            result.foundPermissions.append(perm);
        }
    }
}

void Engine::ParseExe(const QString &filePath, ScanResult &result) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }

    // Read DOS Header
    QByteArray dosHeader = file.read(64);
    if (dosHeader.size() < 64 || dosHeader.left(2) != "MZ") {
        result.isPeExecutable = false;
        return;
    }

    // Get PE Header offset from DOS header (at offset 0x3C)
    qint32 peOffset = 0;
    memcpy(&peOffset, dosHeader.constData() + 0x3C, sizeof(peOffset));

    if (peOffset <= 0 || !file.seek(peOffset)) {
        result.isPeExecutable = false;
        return;
    }

    // Read PE Signature
    QByteArray peSignature = file.read(4);
    if (peSignature != QByteArray("PE\0\0", 4)) {
        result.isPeExecutable = false;
        return;
    }

    result.isPeExecutable = true;

    // Read COFF Header (20 bytes)
    QByteArray coffHeader = file.read(20);
    if (coffHeader.size() < 20) {
        return;
    }

    // Number of sections is at offset 2 in COFF header (2 bytes)
    quint16 numberOfSections = 0;
    memcpy(&numberOfSections, coffHeader.constData() + 2, sizeof(numberOfSections));
    
    result.peSectionsCount = numberOfSections;
}

} // namespace Scan
} // namespace ShadowGram
