#ifndef MQTTMINICLIENT_H
#define MQTTMINICLIENT_H

#include <QObject>
#include <QByteArray>
#include <QString>

class QTcpSocket;
class QTimer;

/** MQTT 3.1.1 最小客户端（仅 CONNECT / SUBSCRIBE / 解析 PUBLISH），不依赖 QtMqtt 模块。 */
class MqttMiniClient : public QObject
{
    Q_OBJECT
public:
    explicit MqttMiniClient(QObject *parent = nullptr);
    ~MqttMiniClient() override;

    void connectToBroker(const QString &host, quint16 port, const QString &clientId, const QString &username,
                         const QString &password, quint16 keepAliveSec = 60);
    void disconnectBroker();
    void subscribe(const QString &topic, quint8 qos = 0);
    void publish(const QString &topic, const QByteArray &payload, quint8 qos = 0);

    bool isConnected() const;

signals:
    void brokerConnected();
    void brokerDisconnected();
    void messageReceived(const QString &topic, const QByteArray &payload);
    void errorOccurred(const QString &message);

private slots:
    void onSocketConnected();
    void onSocketDisconnected();
    void onSocketReadyRead();
    void onSocketError();
    void onPingTimer();

private:
    static QByteArray encodeRemainingLength(int length);
    static int decodeRemainingLength(const QByteArray &data, int start, int *bytesUsed);
    static QByteArray encodeUtf8String(const QString &s);

    void sendConnect();
    void sendSubscribe(const QString &topic, quint8 qos);
    void sendPingReq();
    void processBuffer();

    QTcpSocket *m_socket = nullptr;
    QTimer *m_pingTimer = nullptr;
    QByteArray m_rxBuffer;
    QString m_host;
    quint16 m_port = 1883;
    QString m_clientId;
    QString m_username;
    QString m_password;
    quint16 m_keepAlive = 60;
    quint16 m_packetId = 1;
    bool m_gotConnAck = false;
};

#endif // MQTTMINICLIENT_H
