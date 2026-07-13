#include "serialportmanager.h"
#include <QSerialPortInfo>

SerialPortManager::SerialPortManager(QObject *parent) : QObject(parent)
{
    m_serial = new QSerialPort(this);
    connect(m_serial, &QSerialPort::readyRead, this, &SerialPortManager::onReadyRead);
    connect(m_serial, &QSerialPort::errorOccurred, this, &SerialPortManager::onError);
}

SerialPortManager::~SerialPortManager()
{
    if (m_serial && m_serial->isOpen()) m_serial->close();
}

bool SerialPortManager::open(const QString &portName,
                             int baudRate,
                             QSerialPort::DataBits dataBits,
                             QSerialPort::Parity parity,
                             QSerialPort::StopBits stopBits)
{
    if (m_serial->isOpen()) m_serial->close();
    m_serial->setPortName(portName);
    m_serial->setBaudRate(baudRate);
    m_serial->setDataBits(dataBits);
    m_serial->setParity(parity);
    m_serial->setStopBits(stopBits);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);
    if (m_serial->open(QIODevice::ReadWrite)) {
        emit statusChanged(tr("串口已打开: %1").arg(portName));
        return true;
    }
    emit errorOccurred(m_serial->errorString());
    return false;
}

void SerialPortManager::close()
{
    if (m_serial->isOpen()) {
        m_serial->close();
        emit statusChanged(tr("串口已关闭"));
    }
}

bool SerialPortManager::isOpen() const
{
    return m_serial && m_serial->isOpen();
}

void SerialPortManager::sendData(const QByteArray &data)
{
    if (m_serial->isOpen()) m_serial->write(data);
}

QStringList SerialPortManager::availablePorts() const
{
    QStringList list;
    for (const QSerialPortInfo &info : QSerialPortInfo::availablePorts())
        list << info.portName();
    return list;
}

void SerialPortManager::onReadyRead()
{
    QByteArray data = m_serial->readAll();
    if (!data.isEmpty()) emit dataReceived(data);
}

void SerialPortManager::onError(QSerialPort::SerialPortError err)
{
    if (err == QSerialPort::NoError) return;
    // 打开失败时 open() 已 emit errorOccurred，此处不再重复，避免弹两次框
    if (!m_serial->isOpen()) return;
    emit errorOccurred(m_serial->errorString());
}
