#include "realtimedatacache.h"
#include "common/constants.h"
#include <QDateTime>

RealtimeDataCache *RealtimeDataCache::instance()
{
    static RealtimeDataCache s_instance;
    return &s_instance;
}

RealtimeDataCache::RealtimeDataCache(QObject *parent) : QObject(parent) {}

void RealtimeDataCache::updateDeviceStatus(const DeviceStatus &status)
{
    QMutexLocker lock(&m_mutex);
    DeviceState &state = m_states[status.deviceId];
    state.status = status;
    lock.unlock();
    emit deviceStatusUpdated(status.deviceId);
}

DeviceStatus RealtimeDataCache::getDeviceStatus(const QString &deviceId) const
{
    QMutexLocker lock(&m_mutex);
    auto it = m_states.find(deviceId);
    if (it == m_states.end()) return DeviceStatus();
    return it->status;
}

QList<QString> RealtimeDataCache::deviceIds() const
{
    QMutexLocker lock(&m_mutex);
    return m_states.keys();
}

bool RealtimeDataCache::isOffline(const QString &deviceId) const
{
    QMutexLocker lock(&m_mutex);
    auto it = m_states.find(deviceId);
    if (it == m_states.end()) return true;
    qint64 elapsed = it->status.timestamp.secsTo(QDateTime::currentDateTime());
    return elapsed > OFFLINE_TIMEOUT_SECONDS;
}

bool RealtimeDataCache::isInAlarmState(const QString &deviceId) const
{
    QMutexLocker lock(&m_mutex);
    auto it = m_states.find(deviceId);
    if (it == m_states.end()) return false;
    return it->inAlarmState;
}

void RealtimeDataCache::setAlarmState(const QString &deviceId, bool inAlarm)
{
    QMutexLocker lock(&m_mutex);
    m_states[deviceId].inAlarmState = inAlarm;
}
