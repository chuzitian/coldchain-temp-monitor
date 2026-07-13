#include "maincontroller.h"
#include "communication/serialportmanager.h"
#include "communication/dataparser.h"
#include "models/devicestatus.h"
#include "models/realtimedatacache.h"
#include "database/databasemanager.h"
#include "models/devicemodel.h"
#include "common/constants.h"
#include "common/global.h"
#include <QMessageBox>
#include <QDateTime>
#include <QApplication>
#include <QDebug>

MainController::MainController(QObject *parent) : QObject(parent) {}

void MainController::setSerialManager(SerialPortManager *mgr)
{
    if (m_serialManager) {
        disconnect(m_serialManager, &SerialPortManager::dataReceived, this, &MainController::onDataReceived);
    }
    m_serialManager = mgr;
    if (m_serialManager) {
        connect(m_serialManager, &SerialPortManager::dataReceived, this, &MainController::onDataReceived);
    }
}

void MainController::onDataReceived(const QByteArray &data)
{
    m_recvBuffer.append(data);
    QList<DeviceStatus> list = DataParser::parseBuffer(m_recvBuffer);
    for (const DeviceStatus &status : list)
        processStatus(status);
}

int MainController::alarmTypeToFlag(bool overTemp, bool fault) const
{
    if (fault) return static_cast<int>(AlarmType::Fault);
    if (overTemp) return static_cast<int>(AlarmType::OverTemp);
    return static_cast<int>(AlarmType::None);
}

void MainController::processStatus(const DeviceStatus &status)
{
    QString deviceId = status.deviceId.trimmed();
    if (deviceId.isEmpty()) return;
    RealtimeDataCache *cache = g_realtimeCache;
    DatabaseManager *db = DatabaseManager::instance();
    QString timeStr = status.timestamp.toString("yyyy-MM-dd HH:mm:ss");
    
    DeviceModel dev = db->getDeviceByCode(deviceId);
    if (dev.id == 0) {
        dev.deviceCode = deviceId;
        dev.thresholdHigh = 30.0;
        dev.thresholdLow = -10.0;
        db->addDevice(dev);
        dev = db->getDeviceByCode(deviceId);
    }

    bool isHigh = status.temperature > dev.thresholdHigh;
    bool isLow = status.temperature < dev.thresholdLow;
    bool overTemp = isHigh || isLow;
    bool fault = status.faultFlag;
    
    int alarmFlag = 0;
    if (fault) alarmFlag = static_cast<int>(AlarmType::Fault);
    else if (isHigh) alarmFlag = static_cast<int>(AlarmType::HighTemp);
    else if (isLow) alarmFlag = static_cast<int>(AlarmType::LowTemp);
    else if (overTemp) alarmFlag = static_cast<int>(AlarmType::OverTemp);

    DeviceStatus statusTrimmed = status;
    statusTrimmed.deviceId = deviceId;
    cache->updateDeviceStatus(statusTrimmed);
    db->insertTemperature(deviceId, timeStr, status.temperature, alarmFlag);

    int currentTypeInt = alarmFlag;
    int lastTypeInt = m_lastAlarmType.value(deviceId, static_cast<int>(AlarmType::None));

    if (currentTypeInt != static_cast<int>(AlarmType::None)) {
        cache->setAlarmState(deviceId, true);

        // 只有在报警类型发生变化时（例如：正常->高温，或者 高温->低温），才发送弹窗信号并记录
        if (currentTypeInt != lastTypeInt) {
            QString alarmMsg;
            AlarmType type = static_cast<AlarmType>(currentTypeInt);
            if (type == AlarmType::Fault) {
                alarmMsg = tr("设备故障(传感器异常)");
            } else if (type == AlarmType::HighTemp) {
                alarmMsg = tr("高温报警 当前:%1°C (阈值:>%2°C)").arg(status.temperature).arg(dev.thresholdHigh);
            } else if (type == AlarmType::LowTemp) {
                alarmMsg = tr("低温报警 当前:%1°C (阈值:<%2°C)").arg(status.temperature).arg(dev.thresholdLow);
            } else {
                alarmMsg = tr("温度超标 当前:%1°C (范围:%2~%3°C)").arg(status.temperature).arg(dev.thresholdLow).arg(dev.thresholdHigh);
            }

            // 存入报警数据库，包含详细描述
            db->insertAlarm(deviceId, type, timeStr, alarmMsg);

            // 发送弹窗信号
            emit alarmTriggered(deviceId, tr("%1 时间:%2").arg(alarmMsg, timeStr));
        }
    } else {
        // 恢复正常
        cache->setAlarmState(deviceId, false);
    }

    m_lastAlarmType[deviceId] = currentTypeInt;

    // 终极逻辑：全局报警状态检查
     bool anyDeviceInAlarm = false;
     if (cache) {
         for (const QString &id : cache->deviceIds()) {
             if (cache->isInAlarmState(id)) {
                 anyDeviceInAlarm = true;
                 break;
             }
         }
     }

    static bool s_lastGlobalAlarm = false;
    if (anyDeviceInAlarm) {
        // 只要有报警，就发送 ON 指令（即使之前发过，也再次发送以防丢包）
        emit sendWiFiCommand(QStringLiteral("ALARM_ON"));
        if (!s_lastGlobalAlarm) {
            qDebug() << "[System] 发现报警设备:" << deviceId << ", 发送 ALARM_ON";
        }
        s_lastGlobalAlarm = true;
    } else {
        // 只有当所有设备都正常了，才发送 OFF 指令
        if (s_lastGlobalAlarm) {
            emit sendWiFiCommand(QStringLiteral("ALARM_OFF"));
            qDebug() << "[System] 所有设备恢复正常，发送 ALARM_OFF";
        }
        s_lastGlobalAlarm = false;
    }

    // 本地提示音
    if (anyDeviceInAlarm) {
        QApplication::beep();
    }
}

void MainController::checkOfflineStates()
{
    if (!g_realtimeCache) return;
    for (const QString &deviceId : g_realtimeCache->deviceIds()) {
        if (g_realtimeCache->isOffline(deviceId)) {
            // 可选：写入离线报警一条（去重可由业务决定）
        }
        g_realtimeCache->deviceStatusUpdated(deviceId);
    }
}
