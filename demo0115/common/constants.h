#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <QString>

/** @file constants.h 全局常量定义 */

/** 帧头 */
const quint8 FRAME_HEAD = 0xAA;
/** 帧尾 */
const quint8 FRAME_TAIL = 0x55;
/** 默认心跳/离线判定超时（秒），超过则置为离线 */
const int OFFLINE_TIMEOUT_SECONDS = 60;

/** 报警类型枚举 */
enum class AlarmType {
    None = 0,       ///< 无报警
    OverTemp = 1,   ///< 温度超阈值 (通用/旧数据兼容)
    Offline = 2,    ///< 设备离线
    Fault = 3,      ///< 设备故障（传感器故障等）
    HighTemp = 4,   ///< 高温报警
    LowTemp = 5     ///< 低温报警
};

/** 用户角色 */
enum class UserRole {
    Normal = 0,     ///< 普通用户
    Admin = 1       ///< 管理员
};

#endif // CONSTANTS_H
