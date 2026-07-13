#ifndef MAINCONTROLLER_H
#define MAINCONTROLLER_H

#include <QObject>
#include <QByteArray>
#include <QMap>
#include "models/devicestatus.h"

class SerialPortManager;

/** @file maincontroller.h 主控制器：串口数据→解析→缓存→数据库→报警检测与去重 */

class MainController : public QObject
{
    Q_OBJECT
public:
    explicit MainController(QObject *parent = nullptr);
    void setSerialManager(SerialPortManager *mgr);
    /** 供界面定时刷新：根据最后数据时间将超时设备置为离线显示 */
    void checkOfflineStates();
    /** 处理接收到的设备状态，包括数据库入库、缓存更新、报警检测 */
    void processStatus(const DeviceStatus &status);

signals:
    void alarmTriggered(const QString &deviceId, const QString &message);
    /** 发送 WiFi 指令的信号（如 MQTT 或 HTTP） */
    void sendWiFiCommand(const QString &cmd);

private slots:
    void onDataReceived(const QByteArray &data);

private:
    int alarmTypeToFlag(bool overTemp, bool fault) const;

    SerialPortManager *m_serialManager = nullptr;
    QByteArray m_recvBuffer;
    QMap<QString, int> m_lastAlarmType;
};

#endif // MAINCONTROLLER_H
