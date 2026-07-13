#include "utils.h"
#include "communication/protocol.h"
#include "common/constants.h"
#include <QDateTime>
#include <QCryptographicHash>
#include <cstring>

quint8 calcCrc(const QByteArray &data)
{
    quint8 crc = 0;
    for (int i = 0; i < data.size(); ++i)
        crc ^= static_cast<quint8>(data.at(i));
    return crc;
}

bool verifyCrc(const QByteArray &frame)
{
    if (frame.size() < 2) return false;
    quint8 recvCrc = static_cast<quint8>(frame.at(frame.size() - 2));
    QByteArray body = frame.left(frame.size() - 2);
    return recvCrc == calcCrc(body);
}

QString formatDateTime(const QString &isoTime)
{
    QDateTime dt = QDateTime::fromString(isoTime, Qt::ISODate);
    if (!dt.isValid()) return isoTime;
    return dt.toString("yyyy-MM-dd HH:mm:ss");
}

QString hashPassword(const QString &plain)
{
    return QString::fromUtf8(
        QCryptographicHash::hash(plain.toUtf8(), QCryptographicHash::Sha256).toHex());
}

bool verifyPassword(const QString &plain, const QString &hashed)
{
    return hashPassword(plain) == hashed;
}

QByteArray buildThresholdCommandFrame(const QString &deviceId, double tempHigh, double tempLow)
{
    QByteArray id = deviceId.leftJustified(PROTOCOL_DEVICE_ID_LEN, ' ').left(PROTOCOL_DEVICE_ID_LEN).toUtf8();
    QByteArray frame;
    frame.append(static_cast<char>(PROTOCOL_CMD_SET_THRESHOLD));
    frame.append(id);
    float fHigh = static_cast<float>(tempHigh);
    float fLow = static_cast<float>(tempLow);
    frame.append(reinterpret_cast<const char*>(&fHigh), 4);
    frame.append(reinterpret_cast<const char*>(&fLow), 4);
    frame.append(static_cast<char>(calcCrc(frame)));
    frame.append(static_cast<char>(FRAME_TAIL));
    return frame;
}
