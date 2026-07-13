#ifndef TEMPERATUREMODEL_H
#define TEMPERATUREMODEL_H

#include <QString>

/** @file temperaturemodel.h 温度数据模型（映射 database temperature 表） */

struct TemperatureModel {
    int id = 0;
    QString deviceId;           ///< 设备编号/ID
    QString time;               ///< 时间（ISO 或存储格式）
    double temperature = 0.0;
    int alarmFlag = 0;          ///< 报警标志 0 无 1 超温 2 离线 3 故障
};

#endif // TEMPERATUREMODEL_H
