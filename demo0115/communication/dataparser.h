#ifndef DATAPARSER_H
#define DATAPARSER_H

#include "models/devicestatus.h"
#include <QByteArray>
#include <QList>

/** @file dataparser.h 解析下位机数据包，提取设备编号、温度、时间戳、报警/故障标志 */

class DataParser
{
public:
    /** 从缓冲区解析出完整帧，返回解析到的 DeviceStatus 列表（可能多帧） */
    static QList<DeviceStatus> parseBuffer(QByteArray &buffer);
};

#endif // DATAPARSER_H
