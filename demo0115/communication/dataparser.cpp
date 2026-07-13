#include "dataparser.h"
#include "protocol.h"
#include "common/constants.h"
#include "common/utils.h"
#include <QDateTime>
#include <cstring>

QList<DeviceStatus> DataParser::parseBuffer(QByteArray &buffer)
{
    QList<DeviceStatus> list;
    while (buffer.size() >= PROTOCOL_MIN_FRAME_LEN) {
        int headIdx = buffer.indexOf(static_cast<char>(FRAME_HEAD));
        if (headIdx < 0) {
            buffer.clear();
            break;
        }
        if (headIdx > 0) buffer.remove(0, headIdx);
        if (buffer.size() < PROTOCOL_MIN_FRAME_LEN) break;
        if (static_cast<quint8>(buffer.at(PROTOCOL_MIN_FRAME_LEN - 1)) != FRAME_TAIL) {
            buffer.remove(0, 1);
            continue;
        }
        QByteArray frame = buffer.left(PROTOCOL_MIN_FRAME_LEN);
        if (!verifyCrc(frame)) {
            buffer.remove(0, 1);
            continue;
        }
        DeviceStatus status;
        int pos = 1;
        status.deviceId = QString::fromUtf8(buffer.mid(pos, PROTOCOL_DEVICE_ID_LEN).trimmed());
        pos += PROTOCOL_DEVICE_ID_LEN;
        if (pos + 4 <= buffer.size()) {
            float temp;
            memcpy(&temp, buffer.constData() + pos, 4);
            status.temperature = static_cast<double>(temp);
        }
        pos += 4;
        QByteArray timeBcd = buffer.mid(pos, PROTOCOL_TIME_LEN);
        pos += PROTOCOL_TIME_LEN;
        auto b = [&timeBcd](int i) { return static_cast<unsigned char>(timeBcd.at(i)); };
        int year = (b(0) >> 4) * 10 + (b(0) & 0x0F);
        int month = (b(1) >> 4) * 10 + (b(1) & 0x0F);
        int day = (b(2) >> 4) * 10 + (b(2) & 0x0F);
        int hour = (b(3) >> 4) * 10 + (b(3) & 0x0F);
        int minute = (b(4) >> 4) * 10 + (b(4) & 0x0F);
        int second = (b(5) >> 4) * 10 + (b(5) & 0x0F);
        status.timestamp = QDateTime(QDate(2000 + year, month, day), QTime(hour, minute, second));
        if (!status.timestamp.isValid()) status.timestamp = QDateTime::currentDateTime();
        quint8 flag = static_cast<quint8>(buffer.at(pos));
        status.alarmFlag = (flag & 0x01) != 0;
        status.faultFlag = (flag & 0x02) != 0;
        list.append(status);
        buffer.remove(0, PROTOCOL_MIN_FRAME_LEN);
    }
    return list;
}
