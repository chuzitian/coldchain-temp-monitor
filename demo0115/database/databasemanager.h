#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include "models/devicemodel.h"
#include "models/temperaturemodel.h"
#include "models/usermodel.h"
#include "common/constants.h"
#include <QSqlDatabase>
#include <QString>
#include <QList>

/** @file databasemanager.h 数据库管理单例，SQLite 增删改查 */

class DatabaseManager
{
public:
    static DatabaseManager *instance();
    bool init();    ///< 初始化数据库、创建表

    /** 设备表 */
    bool addDevice(const DeviceModel &device);
    bool updateDevice(const DeviceModel &device);
    bool deleteDevice(int id);
    DeviceModel getDeviceById(int id);
    DeviceModel getDeviceByCode(const QString &code);
    QList<DeviceModel> getAllDevices();

    /** 温度表：插入一条记录 */
    bool insertTemperature(const QString &deviceId, const QString &time, double temperature, int alarmFlag);
    /** 按设备、时间范围查询 */
    QList<TemperatureModel> queryTemperatures(const QString &deviceId, const QString &startTime, const QString &endTime);
    /** 统计：平均、最高、最低、超标次数（需传入高温、低温阈值） */
    bool queryTemperatureStats(const QString &deviceId, const QString &startTime, const QString &endTime,
                               double thresholdHigh, double thresholdLow, double *avgTemp, double *maxTemp, double *minTemp, int *overCount);

    /** 用户表：按用户名查用户（用于登录） */
    UserModel getUserByUsername(const QString &username);
    /** 用户表：查询所有用户（用于用户管理） */
    QList<UserModel> getAllUsers();
    /** 注册新用户，密码传入已加密密文，角色默认普通用户；用户名已存在返回 false */
    bool addUser(const QString &username, const QString &passwordHash, UserRole role = UserRole::Normal);
    /** 删除用户 */
    bool deleteUser(int id);
    /** 拉黑/解除拉黑用户 */
    bool setUserBlacklisted(int id, bool blacklisted);

    /** 插入报警记录 */
    bool insertAlarm(const QString &deviceId, AlarmType type, const QString &time, const QString &message = QString());
    /** 查询报警记录（可选设备、时间范围） */
    struct AlarmRecord {
        QString deviceId;
        int type;
        QString time;
        QString message; // 增加 message 字段
    };
    QList<AlarmRecord> queryAlarms(const QString &deviceId, const QString &startTime, const QString &endTime);

private:
    DatabaseManager() = default;
    QSqlDatabase m_db;
};

#endif // DATABASEMANAGER_H
