#ifndef DEVICEMODEL_H
#define DEVICEMODEL_H

#include <QString>

/** @file devicemodel.h 设备数据模型（映射 database device 表） */

struct DeviceModel {
    int id = 0;                 ///< 主键
    QString deviceCode;         ///< 设备编号
    double thresholdHigh = 30.0;  ///< 高温阈值（超此值报警）
    double thresholdLow = -10.0;  ///< 低温阈值（低于此值报警）
    /** 兼容旧代码：返回 thresholdHigh */
    double threshold() const { return thresholdHigh; }
};

#endif // DEVICEMODEL_H
