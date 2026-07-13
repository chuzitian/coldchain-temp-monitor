#ifndef COMMCONFIGWIDGET_H
#define COMMCONFIGWIDGET_H

#include <QWidget>

class QTimer;
class QPlainTextEdit;
class QLineEdit;
class QPushButton;
class QLabel;
class QJsonValue;
class MqttMiniClient;
class QNetworkAccessManager;
class QSpinBox;
class MainController;

namespace Ui { class CommConfigWidget; }

/** @file commconfigwidget.h 通信配置：OneNET MQTT / HTTP */

class CommConfigWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CommConfigWidget(QWidget *parent = nullptr);
    ~CommConfigWidget();

    void setMainController(MainController *controller);

public slots:
    void sendWiFiCommand(const QString &cmd);
    void sendDirectCommandFallback(const QString &cmd);

private slots:
    void onClearLog();
    void onOneNETToggle();
    void onMqttConnected();
    void onMqttDisconnected();
    void onMqttMessage(const QString &topic, const QByteArray &message);
    void onMqttError(const QString &message);
    void onHttpToggle();
    void onHttpPoll();

private:
    void setupOneNETPanel();
    void appendLogLine(const QString &line);
    void processOneNETPropertyPayload(const QByteArray &body, QLabel *statusLabel = nullptr,
                                      const QString &logPrefix = QString());
    void upsertCloudTemperature(const QString &deviceId, double temperature);
    bool tryExtractTempValue(const QJsonValue &v, const QString &key, double *outValue) const;
    bool buildMqttPasswordFromAccessKey(const QString &productId,
                                        const QString &deviceName,
                                        const QString &accessKey,
                                        QString *outPassword,
                                        QString *outError) const;

    Ui::CommConfigWidget *ui;
    MainController *m_mainController = nullptr;
    QPlainTextEdit *m_log = nullptr;
    MqttMiniClient *m_mqttClient = nullptr;
    QLineEdit *m_editOneNETProductId = nullptr;
    QLineEdit *m_editOneNETDeviceName = nullptr;
    QLineEdit *m_editOneNETToken = nullptr;
    QLineEdit *m_editOneNETAccessKey = nullptr;
    QLineEdit *m_editOneNETBroker = nullptr;
    QLineEdit *m_editOneNETPort = nullptr;
    QPushButton *m_btnOneNETToggle = nullptr;
    QLabel *m_labelOneNETStatus = nullptr;
    bool m_oneNETRunning = false;

    QNetworkAccessManager *m_httpManager = nullptr;
    QTimer *m_httpTimer = nullptr;
    QLineEdit *m_editHttpAuthorization = nullptr;
    QLineEdit *m_editHttpProductId = nullptr;
    QLineEdit *m_editHttpDeviceName = nullptr;
    QSpinBox *m_spinHttpInterval = nullptr;
    QPushButton *m_btnHttpToggle = nullptr;
    QLabel *m_labelHttpStatus = nullptr;
    bool m_httpPollingRunning = false;
};

#endif // COMMCONFIGWIDGET_H
