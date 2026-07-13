#include "commconfigwidget.h"
#include "ui_commconfigwidget.h"
#include <QSizePolicy>
#include "communication/mqttminiclient.h"
#include "controllers/maincontroller.h"
#include "database/databasemanager.h"
#include "models/realtimedatacache.h"
#include "models/devicestatus.h"
#include "models/devicemodel.h"
#include "common/global.h"
#include <QMessageBox>
#include <QTimer>
#include <QDateTime>
#include <QPlainTextEdit>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QRegularExpression>
#include <QMessageAuthenticationCode>
#include <QCryptographicHash>
#include <QUrl>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrlQuery>
#include <QSpinBox>

namespace {
/**
 * 默认 HTTP authorization（与 MQTT 密码同格式）。
 * OneNET 要求 et 距当前时间不得超过 10 年；旧默认 et=2095207053（约 2036）会触发 10403。
 * 若过期请在控制台用 Token 工具重新生成并粘贴到界面。
 */
const char kDefaultOneNETHttpAuth[] =
    "version=2018-10-31&res=products%2FHTSU3K2Uw4%2Fdevices%2FDemo1&et=1900633472&method=md5&sign=wtdL07pIglW5doMLCpiIIA%3D%3D";
const char kDefaultOneNETMqttToken[] =
    "version=2018-10-31&res=products%2FHTSU3K2Uw4%2Fdevices%2FDemo1&et=1900633472&method=md5&sign=wtdL07pIglW5doMLCpiIIA%3D%3D";
}

CommConfigWidget::CommConfigWidget(QWidget *parent) : QWidget(parent), ui(new Ui::CommConfigWidget)
{
    ui->setupUi(this);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Ignored);
    m_log = findChild<QPlainTextEdit*>(QStringLiteral("plainTextLog"));
    connect(ui->pushButtonClearLog, &QPushButton::clicked, this, &CommConfigWidget::onClearLog);

    m_mqttClient = new MqttMiniClient(this);
    connect(m_mqttClient, &MqttMiniClient::brokerConnected, this, &CommConfigWidget::onMqttConnected);
    connect(m_mqttClient, &MqttMiniClient::brokerDisconnected, this, &CommConfigWidget::onMqttDisconnected);
    connect(m_mqttClient, &MqttMiniClient::messageReceived, this, &CommConfigWidget::onMqttMessage);
    connect(m_mqttClient, &MqttMiniClient::errorOccurred, this, &CommConfigWidget::onMqttError);

    m_httpManager = new QNetworkAccessManager(this);
    m_httpTimer = new QTimer(this);
    connect(m_httpTimer, &QTimer::timeout, this, &CommConfigWidget::onHttpPoll);

    // 默认展示“云通道可用”，实际启停由下面按钮动作更新
    g_connectionMethodText = tr("MQTT/HTTP 轮询");

    setupOneNETPanel();
}

CommConfigWidget::~CommConfigWidget() { delete ui; }

void CommConfigWidget::setMainController(MainController *controller)
{
    m_mainController = controller;
}

#include <QMessageAuthenticationCode>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>
#include <QNetworkRequest>
#include <QNetworkReply>

// 内部函数：为电脑端生成合法的 OneNET 产品级鉴权 Token
static QString generateOneNETToken(const QString &pid, const QString &dev, const QString &accessKey)
{
    // 1. 授权范围设为产品级，这样 clientId 就可以自定义，不会与设备互踢
    QString res = QString("products/%1").arg(pid);
    QString et = "1900633472"; // 过期时间 2030年
    QString method = "sha1";
    QString version = "2018-10-31";
    
    // 2. 构造签名字符串 (注意：res 在此处不进行 URL 编码)
    QString StringForSignature = QString("%1\n%2\n%3\n%4").arg(et, method, res, version);
    
    // 3. 计算 HMAC-SHA1
    QByteArray decodedKey = QByteArray::fromBase64(accessKey.toUtf8());
    QByteArray hmac = QMessageAuthenticationCode::hash(StringForSignature.toUtf8(), decodedKey, QCryptographicHash::Sha1);
    QString sign = hmac.toBase64();
    
    // 4. 组装最终 Token (注意：res 和 sign 在此处必须进行 URL 编码)
    return QString("version=%1&res=%2&et=%3&method=%4&sign=%5")
            .arg(version, QUrl::toPercentEncoding(res), et, method, QUrl::toPercentEncoding(sign));
}

void CommConfigWidget::sendWiFiCommand(const QString &cmd)
{
    // 终极方案：不再依赖 MQTT 连接，直接通过 OneNET 物模型属性设置 API 下发指令
    QString auth = m_editHttpAuthorization ? m_editHttpAuthorization->text().trimmed() : QString();
    const QString pid = m_editHttpProductId ? m_editHttpProductId->text().trimmed() : QString();
    const QString dev = m_editHttpDeviceName ? m_editHttpDeviceName->text().trimmed() : QString();

    if (auth.isEmpty() || pid.isEmpty() || dev.isEmpty()) {
        appendLogLine(tr("[WiFi-CMD] 错误：HTTP 配置不完整"));
        return;
    }

    // OneNET 物模型属性设置 API (Studio 平台)
    QUrl url(QStringLiteral("https://iot-api.heclouds.com/thingmodel/set-device-property"));
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("authorization", auth.toUtf8());
    req.setRawHeader("Accept", "application/json"); // 修复 406 错误的关键

    QJsonObject params;
    // 假设你在 OneNET 平台上定义了一个名为 BeepSwitch 的布尔属性或整型属性
    // 如果没有定义，发送 raw 字符串作为 content 也可以，但推荐使用物模型
    params.insert(QStringLiteral("BeepSwitch"), (cmd == "ALARM_ON" ? 1 : 0));

    QJsonObject body;
    body.insert(QStringLiteral("product_id"), pid);
    body.insert(QStringLiteral("device_name"), dev);
    body.insert(QStringLiteral("params"), params);

    // 关键修复：确保每次发送都包含 Accept 头，防止 406 错误
    QNetworkReply *reply = m_httpManager->post(req, QJsonDocument(body).toJson(QJsonDocument::Compact)); // 使用紧凑格式减少解析压力
    connect(reply, &QNetworkReply::finished, this, [this, reply, cmd]() {
        if (reply->error() == QNetworkReply::NoError) {
            appendLogLine(tr("[WiFi-CMD] 属性设置成功: %1").arg(cmd));
        } else {
            // 如果属性设置 API 不行，尝试之前的直连指令 API (加上 Accept 头)
            appendLogLine(tr("[WiFi-CMD] 属性设置失败(%1)，尝试直连指令...").arg(reply->errorString()));
            sendDirectCommandFallback(cmd);
        }
        reply->deleteLater();
    });
}

void CommConfigWidget::sendDirectCommandFallback(const QString &cmd)
{
    QString auth = m_editHttpAuthorization ? m_editHttpAuthorization->text().trimmed() : QString();
    const QString pid = m_editHttpProductId ? m_editHttpProductId->text().trimmed() : QString();
    const QString dev = m_editHttpDeviceName ? m_editHttpDeviceName->text().trimmed() : QString();

    QUrl url(QStringLiteral("https://iot-api.heclouds.com/basic/v1/direct-command"));
    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("authorization", auth.toUtf8());
    req.setRawHeader("Accept", "application/json");

    QJsonObject body;
    body.insert(QStringLiteral("product_id"), pid);
    body.insert(QStringLiteral("device_name"), dev);
    body.insert(QStringLiteral("content"), cmd);

    m_httpManager->post(req, QJsonDocument(body).toJson());
}

void CommConfigWidget::onClearLog()
{
    if (m_log) {
        m_log->clear();
    }
}

void CommConfigWidget::setupOneNETPanel()
{
    QVBoxLayout *mainLayout = qobject_cast<QVBoxLayout *>(layout());
    if (!mainLayout) {
        return;
    }

    QGroupBox *group = new QGroupBox(tr("OneNET MQTT"), this);
    group->setToolTip(
        tr("与下位机相同：Broker mqtts.heclouds.com:1883，用户名=产品ID，密码=设备 MQTT Token。\n"
           "注意：与下位机使用相同 clientId 时，同时在线会互踢，测试时可先断开下位机或改用独立测试设备。"));
    QFormLayout *form = new QFormLayout(group);
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setHorizontalSpacing(16);
    form->setVerticalSpacing(8);

    m_editOneNETBroker = new QLineEdit(group);
    m_editOneNETBroker->setText(QStringLiteral("mqtts.heclouds.com"));
    form->addRow(tr("Broker"), m_editOneNETBroker);

    m_editOneNETPort = new QLineEdit(group);
    m_editOneNETPort->setText(QStringLiteral("1883"));
    form->addRow(tr("端口"), m_editOneNETPort);

    m_editOneNETProductId = new QLineEdit(group);
    m_editOneNETProductId->setText(QStringLiteral("HTSU3K2Uw4"));
    form->addRow(tr("产品ID(用户名)"), m_editOneNETProductId);

    m_editOneNETDeviceName = new QLineEdit(group);
    m_editOneNETDeviceName->setText(QStringLiteral("Demo1"));
    form->addRow(tr("设备名(clientId)"), m_editOneNETDeviceName);

    m_editOneNETToken = new QLineEdit(group);
    m_editOneNETToken->setEchoMode(QLineEdit::Password);
    m_editOneNETToken->setText(QString::fromUtf8(kDefaultOneNETMqttToken));
    m_editOneNETToken->setPlaceholderText(tr("MQTT 密码 Token（与 AT+MQTTUSERCFG 一致，可留空）"));
    form->addRow(tr("MQTT Token"), m_editOneNETToken);

    m_editOneNETAccessKey = new QLineEdit(group);
    m_editOneNETAccessKey->setEchoMode(QLineEdit::Password);
    m_editOneNETAccessKey->setPlaceholderText(tr("产品 access_key（Token 为空时自动生成 MQTT 密码）"));
    form->addRow(tr("AccessKey"), m_editOneNETAccessKey);

    QWidget *ops = new QWidget(group);
    QHBoxLayout *opLayout = new QHBoxLayout(ops);
    opLayout->setContentsMargins(0, 0, 0, 0);
    opLayout->setSpacing(8);
    m_btnOneNETToggle = new QPushButton(tr("连接 MQTT"), ops);
    m_labelOneNETStatus = new QLabel(tr("未连接"), ops);
    m_labelOneNETStatus->setStyleSheet(QStringLiteral("color: #666;"));
    opLayout->addWidget(m_btnOneNETToggle);
    opLayout->addWidget(m_labelOneNETStatus);
    opLayout->addStretch();
    form->addRow(tr("操作"), ops);
    connect(m_btnOneNETToggle, &QPushButton::clicked, this, &CommConfigWidget::onOneNETToggle);

    const int insertIdx = mainLayout->indexOf(ui->widgetLogHeader);
    if (insertIdx < 0) {
        mainLayout->addWidget(group);
    } else {
        mainLayout->insertWidget(insertIdx, group);
    }

    QGroupBox *httpGroup = new QGroupBox(tr("OneNET HTTP 轮询"), this);
    httpGroup->setToolTip(tr("定时 GET query-device-property，与下位机 MQTT 上报不冲突；需本机 OpenSSL 支持 HTTPS。"));
    QFormLayout *httpForm = new QFormLayout(httpGroup);
    httpForm->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    httpForm->setHorizontalSpacing(16);
    httpForm->setVerticalSpacing(8);

    m_editHttpProductId = new QLineEdit(httpGroup);
    m_editHttpProductId->setText(QStringLiteral("HTSU3K2Uw4"));
    httpForm->addRow(tr("产品ID"), m_editHttpProductId);

    m_editHttpDeviceName = new QLineEdit(httpGroup);
    m_editHttpDeviceName->setText(QStringLiteral("Demo1"));
    httpForm->addRow(tr("设备名"), m_editHttpDeviceName);

    m_editHttpAuthorization = new QLineEdit(httpGroup);
    m_editHttpAuthorization->setEchoMode(QLineEdit::Password);
    m_editHttpAuthorization->setText(QString::fromUtf8(kDefaultOneNETHttpAuth));
    m_editHttpAuthorization->setPlaceholderText(tr("authorization 整串"));
    httpForm->addRow(tr("Token"), m_editHttpAuthorization);

    m_spinHttpInterval = new QSpinBox(httpGroup);
    m_spinHttpInterval->setRange(1, 60);
    m_spinHttpInterval->setValue(2);
    m_spinHttpInterval->setSuffix(tr(" 秒"));
    httpForm->addRow(tr("轮询周期"), m_spinHttpInterval);

    QWidget *httpOps = new QWidget(httpGroup);
    QHBoxLayout *httpOpLayout = new QHBoxLayout(httpOps);
    httpOpLayout->setContentsMargins(0, 0, 0, 0);
    httpOpLayout->setSpacing(8);
    m_btnHttpToggle = new QPushButton(tr("启动 HTTP 轮询"), httpOps);
    m_labelHttpStatus = new QLabel(tr("未启动"), httpOps);
    m_labelHttpStatus->setStyleSheet(QStringLiteral("color: #666;"));
    httpOpLayout->addWidget(m_btnHttpToggle);
    httpOpLayout->addWidget(m_labelHttpStatus);
    httpOpLayout->addStretch();
    httpForm->addRow(tr("操作"), httpOps);
    connect(m_btnHttpToggle, &QPushButton::clicked, this, &CommConfigWidget::onHttpToggle);

    const int insertIdx2 = mainLayout->indexOf(ui->widgetLogHeader);
    if (insertIdx2 < 0) {
        mainLayout->addWidget(httpGroup);
    } else {
        mainLayout->insertWidget(insertIdx2, httpGroup);
    }
}

void CommConfigWidget::appendLogLine(const QString &line)
{
    if (!m_log) {
        return;
    }
    m_log->appendPlainText(QDateTime::currentDateTime().toString(QStringLiteral("[HH:mm:ss] ")) + line);
}

void CommConfigWidget::onOneNETToggle()
{
    if (!m_mqttClient || !m_btnOneNETToggle || !m_labelOneNETStatus) {
        return;
    }

    if (m_oneNETRunning) {
        m_mqttClient->disconnectBroker();
        m_oneNETRunning = false;
        m_btnOneNETToggle->setText(tr("连接 MQTT"));
        m_labelOneNETStatus->setText(tr("已断开"));
        m_labelOneNETStatus->setStyleSheet(QStringLiteral("color: #999;"));
        appendLogLine(tr("[OneNET-MQTT] 已断开"));
        if (!m_httpPollingRunning) g_connectionMethodText = tr("MQTT/HTTP 轮询");
        return;
    }

    QString mqttPwd = m_editOneNETToken ? m_editOneNETToken->text() : QString();
    const QString rawPwd = mqttPwd;
    mqttPwd = mqttPwd.remove(QRegularExpression(QStringLiteral("\\s+")));
    QString accessKey = m_editOneNETAccessKey ? m_editOneNETAccessKey->text() : QString();
    accessKey = accessKey.remove(QRegularExpression(QStringLiteral("\\s+")));
    const QString pid = m_editOneNETProductId ? m_editOneNETProductId->text().trimmed() : QString();
    const QString dev = m_editOneNETDeviceName ? m_editOneNETDeviceName->text().trimmed() : QString();
    const QString host = m_editOneNETBroker ? m_editOneNETBroker->text().trimmed() : QString();
    const QString portStr = m_editOneNETPort ? m_editOneNETPort->text().trimmed() : QString();
    const quint16 port = static_cast<quint16>(portStr.isEmpty() ? 1883 : portStr.toUShort());

    if (pid.isEmpty() || dev.isEmpty() || host.isEmpty()) {
        QMessageBox::warning(this, tr("参数不完整"), tr("请填写 Broker、产品ID、设备名。"));
        return;
    }
    if (mqttPwd.isEmpty() && accessKey.isEmpty()) {
        QMessageBox::warning(this, tr("参数不完整"), tr("请填写 MQTT Token 或 AccessKey（二选一）。"));
        return;
    }
    if (rawPwd != mqttPwd && m_editOneNETToken) {
        appendLogLine(tr("[OneNET-MQTT] Token 中包含空白字符，已自动清理。"));
        m_editOneNETToken->setText(mqttPwd);
    }

    if (mqttPwd.isEmpty() && !accessKey.isEmpty()) {
        QString err;
        if (!buildMqttPasswordFromAccessKey(pid, dev, accessKey, &mqttPwd, &err)) {
            QMessageBox::warning(this, tr("签名失败"), err);
            return;
        }
    }

    m_oneNETRunning = true;
    m_btnOneNETToggle->setText(tr("断开 MQTT"));
    m_labelOneNETStatus->setText(tr("连接中…"));
    m_labelOneNETStatus->setStyleSheet(QStringLiteral("color: #666;"));
    
    // 终极修复：使用不同的 ClientID 避免互踢，并自动生成配套 Token
    const QString clientId = QStringLiteral("QtApp_%1").arg(dev);
    QString finalPwd = generateOneNETToken(pid, dev, accessKey); // 直接计算合法 Token

    appendLogLine(tr("[OneNET-MQTT] 正在连接 %1:%2 clientId=%3").arg(host).arg(port).arg(clientId));
    m_mqttClient->connectToBroker(host, port, clientId, pid, finalPwd, 60);
}

void CommConfigWidget::onMqttConnected()
{
    if (!m_mqttClient || !m_oneNETRunning) {
        return;
    }
    const QString pid = m_editOneNETProductId ? m_editOneNETProductId->text().trimmed() : QString();
    const QString dev = m_editOneNETDeviceName ? m_editOneNETDeviceName->text().trimmed() : QString();
    const QString base = QStringLiteral("$sys/%1/%2/thing").arg(pid, dev);

    const QStringList topics = {
        base + QStringLiteral("/property/post/reply"),
        base + QStringLiteral("/property/post"),
    };

    for (const QString &t : topics) {
        m_mqttClient->subscribe(t, 0);
        appendLogLine(tr("[OneNET-MQTT] 已订阅 %1").arg(t));
    }

    if (m_labelOneNETStatus) {
        m_labelOneNETStatus->setText(tr("已连接"));
        m_labelOneNETStatus->setStyleSheet(QStringLiteral("color: #0a7d00;"));
    }
    if (!m_httpPollingRunning) g_connectionMethodText = tr("MQTT");
    appendLogLine(tr("[OneNET-MQTT] 连接成功"));
}

void CommConfigWidget::onMqttDisconnected()
{
    if (m_oneNETRunning) {
        m_oneNETRunning = false;
        if (m_btnOneNETToggle) {
            m_btnOneNETToggle->setText(tr("连接 MQTT"));
        }
        if (m_labelOneNETStatus) {
            m_labelOneNETStatus->setText(tr("已断开"));
            m_labelOneNETStatus->setStyleSheet(QStringLiteral("color: #999;"));
        }
        if (!m_httpPollingRunning) g_connectionMethodText = tr("MQTT/HTTP 轮询");
        appendLogLine(tr("[OneNET-MQTT] 连接已关闭"));
    }
}

void CommConfigWidget::onMqttMessage(const QString &topic, const QByteArray &message)
{
    Q_UNUSED(topic);
    if (!m_oneNETRunning) {
        return;
    }
    processOneNETPropertyPayload(message, nullptr, QStringLiteral("[OneNET-MQTT]"));
}

void CommConfigWidget::onMqttError(const QString &message)
{
    appendLogLine(tr("[OneNET-MQTT] %1").arg(message));
    if (m_labelOneNETStatus) {
        m_labelOneNETStatus->setText(tr("错误"));
        m_labelOneNETStatus->setStyleSheet(QStringLiteral("color: #b00020;"));
    }
}

void CommConfigWidget::onHttpToggle()
{
    if (!m_httpTimer || !m_btnHttpToggle || !m_httpManager) {
        return;
    }
    if (m_httpPollingRunning) {
        m_httpTimer->stop();
        m_httpPollingRunning = false;
        m_btnHttpToggle->setText(tr("启动 HTTP 轮询"));
        if (m_labelHttpStatus) {
            m_labelHttpStatus->setText(tr("已停止"));
            m_labelHttpStatus->setStyleSheet(QStringLiteral("color: #999;"));
        }
        g_connectionMethodText = m_oneNETRunning ? tr("MQTT") : tr("MQTT/HTTP 轮询");
        appendLogLine(tr("[OneNET-HTTP] 轮询已停止"));
        return;
    }

    QString auth = m_editHttpAuthorization ? m_editHttpAuthorization->text() : QString();
    auth = auth.remove(QRegularExpression(QStringLiteral("\\s+")));
    const QString pid = m_editHttpProductId ? m_editHttpProductId->text().trimmed() : QString();
    const QString dev = m_editHttpDeviceName ? m_editHttpDeviceName->text().trimmed() : QString();
    if (auth.isEmpty() || pid.isEmpty() || dev.isEmpty()) {
        QMessageBox::warning(this, tr("参数不完整"), tr("请填写产品ID、设备名和 Token。"));
        return;
    }
    if (m_editHttpAuthorization) {
        m_editHttpAuthorization->setText(auth);
    }

    m_httpPollingRunning = true;
    m_btnHttpToggle->setText(tr("停止 HTTP 轮询"));
    if (m_labelHttpStatus) {
        m_labelHttpStatus->setText(tr("运行中"));
        m_labelHttpStatus->setStyleSheet(QStringLiteral("color: #0a7d00;"));
    }
    const int sec = m_spinHttpInterval ? m_spinHttpInterval->value() : 2;
    m_httpTimer->setInterval(sec * 1000);
    appendLogLine(tr("[OneNET-HTTP] 轮询已启动，周期 %1 秒").arg(sec));
    g_connectionMethodText = tr("HTTP 轮询");
    onHttpPoll();
    m_httpTimer->start();
}

void CommConfigWidget::onHttpPoll()
{
    if (!m_httpPollingRunning || !m_httpManager) {
        return;
    }
    QString auth = m_editHttpAuthorization ? m_editHttpAuthorization->text() : QString();
    auth = auth.remove(QRegularExpression(QStringLiteral("\\s+")));
    const QString pid = m_editHttpProductId ? m_editHttpProductId->text().trimmed() : QString();
    const QString dev = m_editHttpDeviceName ? m_editHttpDeviceName->text().trimmed() : QString();
    if (auth.isEmpty() || pid.isEmpty() || dev.isEmpty()) {
        return;
    }

    QUrl url(QStringLiteral("https://iot-api.heclouds.com/thingmodel/query-device-property"));
    QUrlQuery q;
    q.addQueryItem(QStringLiteral("product_id"), pid);
    q.addQueryItem(QStringLiteral("device_name"), dev);
    url.setQuery(q);

    QNetworkRequest req(url);
    req.setRawHeader("Accept", "application/json");
    req.setRawHeader("authorization", auth.toUtf8());

    QNetworkReply *reply = m_httpManager->get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        const QByteArray body = reply->readAll();
        const QNetworkReply::NetworkError err = reply->error();
        const QString errText = reply->errorString();
        reply->deleteLater();
        if (!m_httpPollingRunning) {
            return;
        }
        if (err != QNetworkReply::NoError) {
            appendLogLine(tr("[OneNET-HTTP] 请求失败：%1").arg(errText));
            if (m_labelHttpStatus) {
                m_labelHttpStatus->setText(tr("失败"));
                m_labelHttpStatus->setStyleSheet(QStringLiteral("color: #b00020;"));
            }
            return;
        }
        processOneNETPropertyPayload(body, m_labelHttpStatus, QStringLiteral("[OneNET-HTTP]"));
    });
}

void CommConfigWidget::processOneNETPropertyPayload(const QByteArray &body, QLabel *statusLabel, const QString &logPrefix)
{
    const QString tag = logPrefix.isEmpty() ? QStringLiteral("[OneNET]") : logPrefix;
    QLabel *label = statusLabel ? statusLabel : m_labelOneNETStatus;

    QJsonParseError pe;
    const QJsonDocument doc = QJsonDocument::fromJson(body, &pe);
    if (pe.error != QJsonParseError::NoError || !doc.isObject()) {
        const QString raw = QString::fromUtf8(body.left(300));
        appendLogLine(tr("%1 返回数据解析失败: %2").arg(tag).arg(pe.errorString()));
        if (!raw.isEmpty()) {
            appendLogLine(tr("%1 响应片段: %2").arg(tag).arg(raw));
        }
        return;
    }

    const QJsonObject root = doc.object();

    if (root.contains(QStringLiteral("params")) && root.value(QStringLiteral("params")).isObject()) {
        const QJsonObject paramsObj = root.value(QStringLiteral("params")).toObject();
        double temp1 = 0.0;
        double temp2 = 0.0;
        bool ok1 = false;
        bool ok2 = false;
        if (paramsObj.contains(QStringLiteral("Temp"))) {
            ok1 = tryExtractTempValue(paramsObj.value(QStringLiteral("Temp")), QStringLiteral("Temp"), &temp1);
        }
        if (paramsObj.contains(QStringLiteral("Temp2"))) {
            ok2 = tryExtractTempValue(paramsObj.value(QStringLiteral("Temp2")), QStringLiteral("Temp2"), &temp2);
        }
        if (ok1 || ok2) {
            if (ok1) {
                upsertCloudTemperature(QStringLiteral("000001"), temp1);
            }
            if (ok2) {
                upsertCloudTemperature(QStringLiteral("000002"), temp2);
            }
            if (label) {
                label->setText(tr("已更新"));
                label->setStyleSheet(QStringLiteral("color: #0a7d00;"));
            }
            appendLogLine(tr("%1 更新成功 Temp=%2 Temp2=%3")
                              .arg(tag)
                              .arg(ok1 ? QString::number(temp1, 'f', 1) : QStringLiteral("-"))
                              .arg(ok2 ? QString::number(temp2, 'f', 1) : QStringLiteral("-")));
            return;
        }
    }

    if (root.contains(QStringLiteral("code")) && root.value(QStringLiteral("code")).toInt() != 0) {
        const int code = root.value(QStringLiteral("code")).toInt();
        const QString msg = root.value(QStringLiteral("msg")).toString(
            root.value(QStringLiteral("message")).toString(
                root.value(QStringLiteral("error")).toString()));
        const QString reqId = root.value(QStringLiteral("request_id")).toString(
            root.value(QStringLiteral("requestId")).toString());
        appendLogLine(tr("%1 接口返回 code=%2 msg=%3 request_id=%4")
                          .arg(tag)
                          .arg(code)
                          .arg(msg.isEmpty() ? QStringLiteral("-") : msg)
                          .arg(reqId.isEmpty() ? QStringLiteral("-") : reqId));
        const QString raw = QString::fromUtf8(body.left(400));
        appendLogLine(tr("%1 原始响应: %2").arg(tag).arg(raw));
        return;
    }

    double temp1 = 0.0;
    double temp2 = 0.0;
    bool ok1 = false;
    bool ok2 = false;

    const QJsonValue dataVal = root.value(QStringLiteral("data"));
    if (dataVal.isObject()) {
        const QJsonObject dataObj = dataVal.toObject();
        const QJsonObject paramsObj = dataObj.value(QStringLiteral("params")).toObject();
        if (paramsObj.contains(QStringLiteral("Temp"))) {
            ok1 = tryExtractTempValue(paramsObj.value(QStringLiteral("Temp")), QStringLiteral("Temp"), &temp1);
        }
        if (paramsObj.contains(QStringLiteral("Temp2"))) {
            ok2 = tryExtractTempValue(paramsObj.value(QStringLiteral("Temp2")), QStringLiteral("Temp2"), &temp2);
        }

        if (!ok1 && dataObj.contains(QStringLiteral("Temp"))) {
            ok1 = tryExtractTempValue(dataObj.value(QStringLiteral("Temp")), QStringLiteral("Temp"), &temp1);
        }
        if (!ok2 && dataObj.contains(QStringLiteral("Temp2"))) {
            ok2 = tryExtractTempValue(dataObj.value(QStringLiteral("Temp2")), QStringLiteral("Temp2"), &temp2);
        }
    } else if (dataVal.isArray()) {
        const QJsonArray arr = dataVal.toArray();
        for (const QJsonValue &item : arr) {
            if (!item.isObject()) {
                continue;
            }
            const QJsonObject obj = item.toObject();
            const QString id = obj.value(QStringLiteral("identifier")).toString(
                obj.value(QStringLiteral("name")).toString(obj.value(QStringLiteral("id")).toString()));
            if (!ok1 && id.compare(QStringLiteral("Temp"), Qt::CaseInsensitive) == 0) {
                ok1 = tryExtractTempValue(item, QStringLiteral("Temp"), &temp1);
            } else if (!ok2 && id.compare(QStringLiteral("Temp2"), Qt::CaseInsensitive) == 0) {
                ok2 = tryExtractTempValue(item, QStringLiteral("Temp2"), &temp2);
            }
        }
    }

    if (!ok1 && !ok2) {
        appendLogLine(tr("%1 未找到 Temp/Temp2 字段").arg(tag));
        return;
    }

    if (ok1) {
        upsertCloudTemperature(QStringLiteral("000001"), temp1);
    }
    if (ok2) {
        upsertCloudTemperature(QStringLiteral("000002"), temp2);
    }

    if (label) {
        label->setText(tr("已更新"));
        label->setStyleSheet(QStringLiteral("color: #0a7d00;"));
    }
    appendLogLine(tr("%1 更新成功 Temp=%2 Temp2=%3")
                      .arg(tag)
                      .arg(ok1 ? QString::number(temp1, 'f', 1) : QStringLiteral("-"))
                      .arg(ok2 ? QString::number(temp2, 'f', 1) : QStringLiteral("-")));
}

void CommConfigWidget::upsertCloudTemperature(const QString &deviceId, double temperature)
{
    DeviceStatus status;
    status.deviceId = deviceId;
    status.temperature = temperature;
    status.timestamp = QDateTime::currentDateTime();
    status.alarmFlag = false;
    status.faultFlag = false;

    appendLogLine(tr("[Cloud] 接收到数据: 设备=%1, 温度=%2").arg(deviceId).arg(temperature));

    if (m_mainController) {
        m_mainController->processStatus(status);
        appendLogLine(tr("[DEBUG] 数据已由 MainController 处理 (含阈值报警检测)"));
    } else {
        // 兜底逻辑：若控制器未就绪，则仅更新缓存和数据库（无报警检测）
        if (g_realtimeCache) {
            g_realtimeCache->updateDeviceStatus(status);
        }
        DatabaseManager *db = DatabaseManager::instance();
        DeviceModel dev = db->getDeviceByCode(deviceId);
        if (dev.id == 0) {
            dev.deviceCode = deviceId;
            dev.thresholdHigh = 30.0;
            dev.thresholdLow = -10.0;
            db->addDevice(dev);
        }
        db->insertTemperature(deviceId, status.timestamp.toString("yyyy-MM-dd HH:mm:ss"), temperature, 0);
        appendLogLine(tr("[WARN] MainController 未就绪，数据已直接入库但未进行报警检测"));
    }
}

bool CommConfigWidget::tryExtractTempValue(const QJsonValue &v, const QString &key, double *outValue) const
{
    if (!outValue) {
        return false;
    }
    if (v.isDouble()) {
        *outValue = v.toDouble();
        return true;
    }
    if (v.isString()) {
        bool ok = false;
        const double d = v.toString().toDouble(&ok);
        if (ok) {
            *outValue = d;
            return true;
        }
        return false;
    }
    if (!v.isObject()) {
        return false;
    }
    const QJsonObject obj = v.toObject();
    if (obj.contains(QStringLiteral("value"))) {
        return tryExtractTempValue(obj.value(QStringLiteral("value")), key, outValue);
    }
    if (obj.contains(key)) {
        return tryExtractTempValue(obj.value(key), key, outValue);
    }
    return false;
}

bool CommConfigWidget::buildMqttPasswordFromAccessKey(const QString &productId,
                                                        const QString &deviceName,
                                                        const QString &accessKey,
                                                        QString *outPassword,
                                                        QString *outError) const
{
    if (!outPassword) {
        return false;
    }
    const QByteArray keyBytes = QByteArray::fromBase64(accessKey.toUtf8());
    if (keyBytes.isEmpty()) {
        if (outError) {
            *outError = tr("AccessKey 不是有效的 Base64 字符串");
        }
        return false;
    }

    const qint64 et = QDateTime::currentSecsSinceEpoch() + 30 * 24 * 3600;
    const QString version = QStringLiteral("2018-10-31");
    const QString method = QStringLiteral("md5");
    const QString res = QStringLiteral("products/%1/devices/%2").arg(productId, deviceName);
    const QString signContent = QStringLiteral("%1\n%2\n%3\n%4").arg(et).arg(method, res, version);

    const QByteArray digest = QMessageAuthenticationCode::hash(signContent.toUtf8(), keyBytes, QCryptographicHash::Md5);
    const QString signBase64 = QString::fromUtf8(digest.toBase64());

    *outPassword = QStringLiteral("version=%1&res=%2&et=%3&method=%4&sign=%5")
                       .arg(version,
                            QString::fromUtf8(QUrl::toPercentEncoding(res)),
                            QString::number(et),
                            method,
                            QString::fromUtf8(QUrl::toPercentEncoding(signBase64)));
    return true;
}
