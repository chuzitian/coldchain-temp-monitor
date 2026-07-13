#ifndef SERIALPORTMANAGER_H
#define SERIALPORTMANAGER_H

#include <QObject>
#include <QSerialPort>
#include <QByteArray>

/** @file serialportmanager.h 串口管理：打开/关闭/收发，信号 dataReceived */

class SerialPortManager : public QObject
{
    Q_OBJECT
public:
    explicit SerialPortManager(QObject *parent = nullptr);
    ~SerialPortManager();
    bool open(const QString &portName,
              int baudRate = 115200,
              QSerialPort::DataBits dataBits = QSerialPort::Data8,
              QSerialPort::Parity parity = QSerialPort::NoParity,
              QSerialPort::StopBits stopBits = QSerialPort::OneStop);
    void close();
    bool isOpen() const;
    void sendData(const QByteArray &data);
    QStringList availablePorts() const;

signals:
    void dataReceived(const QByteArray &data);
    void statusChanged(const QString &msg);
    void errorOccurred(const QString &err);

private slots:
    void onReadyRead();
    void onError(QSerialPort::SerialPortError err);

private:
    QSerialPort *m_serial = nullptr;
};

#endif // SERIALPORTMANAGER_H
