#include "mqttminiclient.h"
#include <QTcpSocket>
#include <QAbstractSocket>
#include <QTimer>

static const quint8 kCmdConnect = 0x10;
static const quint8 kCmdConnAck = 0x20;
static const quint8 kCmdPublish = 0x30;
static const quint8 kCmdSubAck = 0x90;
static const quint8 kCmdPingResp = 0xD0;
static const quint8 kCmdSubScribe = 0x82;
static const quint8 kCmdPingReq = 0xC0;

QByteArray MqttMiniClient::encodeRemainingLength(int length)
{
    QByteArray out;
    do {
        quint8 digit = static_cast<quint8>(length % 128);
        length /= 128;
        if (length > 0) {
            digit |= static_cast<quint8>(0x80);
        }
        out.append(static_cast<char>(digit));
    } while (length > 0);
    return out;
}

int MqttMiniClient::decodeRemainingLength(const QByteArray &data, int start, int *bytesUsed)
{
    int multiplier = 1;
    int value = 0;
    int pos = start;
    quint8 encodedByte = 0;
    do {
        if (pos >= data.size()) {
            return -1;
        }
        encodedByte = static_cast<quint8>(data.at(pos++));
        value += static_cast<int>(encodedByte & 127) * multiplier;
        if (multiplier > 128 * 128 * 128) {
            return -1;
        }
        multiplier *= 128;
    } while ((encodedByte & 128) != 0);
    if (bytesUsed) {
        *bytesUsed = pos - start;
    }
    return value;
}

QByteArray MqttMiniClient::encodeUtf8String(const QString &s)
{
    const QByteArray u = s.toUtf8();
    QByteArray out;
    const quint16 len = static_cast<quint16>(u.size());
    out.append(static_cast<char>((len >> 8) & 0xFF));
    out.append(static_cast<char>(len & 0xFF));
    out.append(u);
    return out;
}

MqttMiniClient::MqttMiniClient(QObject *parent) : QObject(parent)
{
    m_socket = new QTcpSocket(this);
    connect(m_socket, &QTcpSocket::connected, this, &MqttMiniClient::onSocketConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &MqttMiniClient::onSocketDisconnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &MqttMiniClient::onSocketReadyRead);
#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    connect(m_socket, &QTcpSocket::errorOccurred, this, &MqttMiniClient::onSocketError);
#else
    connect(m_socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::error), this,
            &MqttMiniClient::onSocketError);
#endif

    m_pingTimer = new QTimer(this);
    m_pingTimer->setInterval(30000);
    connect(m_pingTimer, &QTimer::timeout, this, &MqttMiniClient::onPingTimer);
}

MqttMiniClient::~MqttMiniClient() = default;

bool MqttMiniClient::isConnected() const
{
    return m_socket && m_socket->state() == QAbstractSocket::ConnectedState && m_gotConnAck;
}

void MqttMiniClient::connectToBroker(const QString &host, quint16 port, const QString &clientId,
                                     const QString &username, const QString &password, quint16 keepAliveSec)
{
    m_host = host;
    m_port = port;
    m_clientId = clientId;
    m_username = username;
    m_password = password;
    m_keepAlive = keepAliveSec;
    m_gotConnAck = false;
    m_rxBuffer.clear();

    if (m_socket->state() != QAbstractSocket::UnconnectedState) {
        m_socket->abort();
    }
    m_socket->connectToHost(host, port);
}

void MqttMiniClient::disconnectBroker()
{
    m_pingTimer->stop();
    m_gotConnAck = false;
    if (m_socket->state() != QAbstractSocket::UnconnectedState) {
        m_socket->disconnectFromHost();
    }
}

void MqttMiniClient::onSocketConnected()
{
    sendConnect();
}

void MqttMiniClient::sendConnect()
{
    QByteArray vh;
    vh.append(static_cast<char>(0x00));
    vh.append(static_cast<char>(0x04));
    vh.append("MQTT", 4);
    vh.append(static_cast<char>(0x04));
    vh.append(static_cast<char>(0xC2));
    vh.append(static_cast<char>((m_keepAlive >> 8) & 0xFF));
    vh.append(static_cast<char>(m_keepAlive & 0xFF));

    QByteArray payload;
    payload += encodeUtf8String(m_clientId);
    payload += encodeUtf8String(m_username);
    payload += encodeUtf8String(m_password);

    const QByteArray rem = encodeRemainingLength(vh.size() + payload.size());
    QByteArray pkt;
    pkt.append(static_cast<char>(kCmdConnect));
    pkt += rem;
    pkt += vh;
    pkt += payload;
    m_socket->write(pkt);
}

void MqttMiniClient::subscribe(const QString &topic, quint8 qos)
{
    sendSubscribe(topic, qos);
}

void MqttMiniClient::publish(const QString &topic, const QByteArray &payload, quint8 qos)
{
    if (!m_socket || m_socket->state() != QAbstractSocket::ConnectedState) {
        return;
    }

    QByteArray vh = encodeUtf8String(topic);
    if (qos > 0) {
        vh.append(static_cast<char>((m_packetId >> 8) & 0xFF));
        vh.append(static_cast<char>(m_packetId & 0xFF));
        m_packetId++;
        if (m_packetId == 0) m_packetId = 1;
    }

    const QByteArray rem = encodeRemainingLength(vh.size() + payload.size());
    QByteArray pkt;
    quint8 header = kCmdPublish;
    if (qos > 0) header |= (qos << 1);
    pkt.append(static_cast<char>(header));
    pkt += rem;
    pkt += vh;
    pkt += payload;
    m_socket->write(pkt);
}

void MqttMiniClient::sendSubscribe(const QString &topic, quint8 qos)
{
    const quint16 pid = m_packetId++;
    if (m_packetId == 0) {
        m_packetId = 1;
    }

    QByteArray payload;
    payload += encodeUtf8String(topic);
    payload.append(static_cast<char>(qos & 0x03));

    QByteArray vh;
    vh.append(static_cast<char>((pid >> 8) & 0xFF));
    vh.append(static_cast<char>(pid & 0xFF));
    vh += payload;

    const QByteArray rem = encodeRemainingLength(vh.size());
    QByteArray pkt;
    pkt.append(static_cast<char>(kCmdSubScribe));
    pkt += rem;
    pkt += vh;
    m_socket->write(pkt);
}

void MqttMiniClient::sendPingReq()
{
    const char ping[] = {static_cast<char>(kCmdPingReq), 0x00};
    m_socket->write(ping, 2);
}

void MqttMiniClient::onPingTimer()
{
    if (isConnected()) {
        sendPingReq();
    }
}

void MqttMiniClient::onSocketDisconnected()
{
    m_pingTimer->stop();
    m_gotConnAck = false;
    emit brokerDisconnected();
}

void MqttMiniClient::onSocketError()
{
    emit errorOccurred(m_socket->errorString());
}

void MqttMiniClient::onSocketReadyRead()
{
    m_rxBuffer += m_socket->readAll();
    processBuffer();
}

void MqttMiniClient::processBuffer()
{
    while (m_rxBuffer.size() >= 2) {
        const quint8 type = static_cast<quint8>(m_rxBuffer.at(0));
        int remLenBytes = 0;
        const int remLen = decodeRemainingLength(m_rxBuffer, 1, &remLenBytes);
        if (remLen < 0) {
            return;
        }
        const int total = 1 + remLenBytes + remLen;
        if (m_rxBuffer.size() < total) {
            return;
        }

        const QByteArray body = m_rxBuffer.mid(1 + remLenBytes, remLen);
        m_rxBuffer.remove(0, total);

        if (type == kCmdConnAck) {
            if (body.size() >= 2) {
                const quint8 rc = static_cast<quint8>(body.at(1));
                if (rc == 0) {
                    m_gotConnAck = true;
                    m_pingTimer->start();
                    emit brokerConnected();
                } else {
                    emit errorOccurred(tr("MQTT CONNACK 拒绝，返回码=%1").arg(rc));
                }
            }
            continue;
        }

        if (type == kCmdSubAck) {
            continue;
        }

        if (type == kCmdPingResp) {
            continue;
        }

        if ((type & 0xF0) == kCmdPublish) {
            if (body.size() < 2) {
                continue;
            }
            const quint16 tlen = static_cast<quint16>((static_cast<quint8>(body.at(0)) << 8) |
                                                      static_cast<quint8>(body.at(1)));
            if (body.size() < 2 + tlen) {
                continue;
            }
            const QString topic = QString::fromUtf8(body.mid(2, tlen));
            int pos = 2 + tlen;
            const quint8 qos = static_cast<quint8>((type >> 1) & 0x03);
            if (qos > 0 && body.size() >= pos + 2) {
                pos += 2;
            }
            const QByteArray pl = body.mid(pos);
            emit messageReceived(topic, pl);
            continue;
        }
    }
}
