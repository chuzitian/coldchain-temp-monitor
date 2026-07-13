#ifndef REALTIMEDATACACHE_H
#define REALTIMEDATACACHE_H

#include "models/devicestatus.h"
#include "common/constants.h"
#include <QHash>
#include <QMutex>
#include <QObject>

/** @file realtimedatacache.h 实时数据缓存单例，线程安全 */

class RealtimeDataCache : public QObject
{
    Q_OBJECT
public:
    static RealtimeDataCache *instance();

    /** 更新某设备的最近状态（解析线程调用） */
    void updateDeviceStatus(const DeviceStatus &status);

    /** 获取某设备当前状态，若不存在返回无效 */
    DeviceStatus getDeviceStatus(const QString &deviceId) const;

    /** 获取所有已存在设备的编号列表 */
    QList<QString> deviceIds() const;

    /** 根据最后数据时间判断是否离线（超过 OFFLINE_TIMEOUT_SECONDS） */
    bool isOffline(const QString &deviceId) const;

    /** 某设备是否处于报警状态（用于去重：连续超标只弹一次） */
    bool isInAlarmState(const QString &deviceId) const;
    /** 设置报警状态（触发报警时设为 true，恢复后设为 false） */
    void setAlarmState(const QString &deviceId, bool inAlarm);

signals:
    /** 某设备状态更新，供界面刷新 */
    void deviceStatusUpdated(const QString &deviceId);

private:
    explicit RealtimeDataCache(QObject *parent = nullptr);
    struct DeviceState {
        DeviceStatus status;
        bool inAlarmState = false;
    };
    mutable QMutex m_mutex;
    QHash<QString, DeviceState> m_states;
};

#endif // REALTIMEDATACACHE_H
