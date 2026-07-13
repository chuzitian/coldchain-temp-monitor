#ifndef DEVICESTATUS_H
#define DEVICESTATUS_H

#include "common/constants.h"
#include <QString>
#include <QDateTime>

/** @file devicestatus.h 设备状态结构体（解析后的一帧数据） */

struct DeviceStatus {
    QString deviceId;           ///< 设备编号
    double temperature = 0.0;   ///< 温度值
    QDateTime timestamp;        ///< 时间戳
    bool alarmFlag = false;     ///< 下位机上报的报警标志
    bool faultFlag = false;     ///< 下位机上报的故障标志（如传感器故障）
};

#endif // DEVICESTATUS_H
