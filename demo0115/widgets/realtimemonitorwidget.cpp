#include "realtimemonitorwidget.h"
#include "ui_realtimemonitorwidget.h"
#include "communication/serialportmanager.h"
#include "database/databasemanager.h"
#include "models/realtimedatacache.h"
#include "models/devicemodel.h"
#include "models/devicestatus.h"
#include "common/global.h"
#include "common/utils.h"
#include "controllers/permissioncontroller.h"
#include "charts/temperaturechart.h"
#include <QTimer>
#include <QColor>
#include <QVBoxLayout>
#include <QFont>
#include <limits>
#include <cmath>
#include <algorithm>
#include <QDebug>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMap>

namespace {
QString weatherTextToChinese(const QString &text)
{
    const QString t = text.trimmed().toLower();
    static const QMap<QString, QString> kMap = {
        {"sunny", QObject::tr("晴")},
        {"clear", QObject::tr("晴")},
        {"partly cloudy", QObject::tr("多云")},
        {"cloudy", QObject::tr("阴")},
        {"overcast", QObject::tr("阴")},
        {"mist", QObject::tr("薄雾")},
        {"fog", QObject::tr("雾")},
        {"light rain", QObject::tr("小雨")},
        {"moderate rain", QObject::tr("中雨")},
        {"heavy rain", QObject::tr("大雨")},
        {"rain", QObject::tr("雨")},
        {"light snow", QObject::tr("小雪")},
        {"moderate snow", QObject::tr("中雪")},
        {"heavy snow", QObject::tr("大雪")},
        {"snow", QObject::tr("雪")},
        {"thunderstorm", QObject::tr("雷暴")},
        {"patchy rain nearby", QObject::tr("局部阵雨")},
        {"patchy snow nearby", QObject::tr("局部阵雪")}
    };
    if (kMap.contains(t)) return kMap.value(t);
    return text;
}
}

RealtimeMonitorWidget::RealtimeMonitorWidget(QWidget *parent) : QWidget(parent), ui(new Ui::RealtimeMonitorWidget)
{
    ui->setupUi(this);
    // 顶部信息卡：系统状态 + 实时天气
    ui->groupBoxCurrentTemperature->setTitle(tr("系统状态"));
    ui->groupBoxCurrentWeather->setTitle(tr("实时天气"));
    ui->tableWidget->setColumnCount(5);
    ui->tableWidget->setHorizontalHeaderLabels(
        QStringList() << tr("设备编号") << tr("当前温度(°C)") << tr("最后更新时间") << tr("状态") << tr("报警"));
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->doubleSpinBoxThresholdHigh->setRange(-40, 100);
    ui->doubleSpinBoxThresholdLow->setRange(-40, 100);
    // 系统状态 / 天气显示字体
    QFont infoFont = font();
    infoFont.setPointSize(infoFont.pointSize() + 2);
    ui->labelCurrentTemperatureValue->setFont(infoFont);
    ui->labelCurrentWeatherValue->setFont(infoFont);
    ui->labelCurrentTemperatureValue->setText(tr("在线设备：0\n最后上报：--\n连接方式：MQTT/HTTP 轮询"));
    ui->labelCurrentWeatherValue->setText(tr("获取中..."));

    QVBoxLayout *chartLayout = new QVBoxLayout(ui->widgetChart);
    m_chart = new TemperatureChart(ui->widgetChart);
    m_chart->initRealtimeChart();
    chartLayout->addWidget(m_chart);
    QList<DeviceModel> devs = DatabaseManager::instance()->getAllDevices();
    if (!devs.isEmpty()) {
        ui->doubleSpinBoxThresholdHigh->blockSignals(true);
        ui->doubleSpinBoxThresholdLow->blockSignals(true);
        ui->doubleSpinBoxThresholdHigh->setValue(devs.first().thresholdHigh);
        ui->doubleSpinBoxThresholdLow->setValue(devs.first().thresholdLow);
        ui->doubleSpinBoxThresholdHigh->blockSignals(false);
        ui->doubleSpinBoxThresholdLow->blockSignals(false);
        m_chart->setThresholdLines(devs.first().thresholdHigh, devs.first().thresholdLow);
    }
    bool canEdit = PermissionController::canEditThreshold();
    ui->widgetThreshold->setVisible(canEdit);
    m_chart->setThresholdDraggable(canEdit);
    if (canEdit) {
        connect(m_chart, &TemperatureChart::thresholdChanged, this, &RealtimeMonitorWidget::onThresholdChanged);
        connect(ui->doubleSpinBoxThresholdHigh, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &RealtimeMonitorWidget::onSpinBoxThresholdChanged);
        connect(ui->doubleSpinBoxThresholdLow, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &RealtimeMonitorWidget::onSpinBoxThresholdChanged);
    }
    if (g_realtimeCache)
        connect(g_realtimeCache, &RealtimeDataCache::deviceStatusUpdated, this, &RealtimeMonitorWidget::onDeviceStatusUpdated);
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &RealtimeMonitorWidget::onRefresh);

    m_weatherManager = new QNetworkAccessManager(this);
    connect(m_weatherManager, &QNetworkAccessManager::finished, this, &RealtimeMonitorWidget::onWeatherReply);
    m_weatherTimer = new QTimer(this);
    connect(m_weatherTimer, &QTimer::timeout, this, &RealtimeMonitorWidget::refreshWeather);
    refreshWeather();
    m_weatherTimer->start(10 * 60 * 1000); // 每 10 分钟更新一次天气
}

RealtimeMonitorWidget::~RealtimeMonitorWidget() { delete ui; }

void RealtimeMonitorWidget::startRefresh()
{
    onRefresh();
    m_timer->start(2000);
}

void RealtimeMonitorWidget::stopRefresh()
{
    m_timer->stop();
}

void RealtimeMonitorWidget::onRefresh()
{
    refreshTable();
}

void RealtimeMonitorWidget::onDeviceStatusUpdated(const QString &deviceId)
{
    Q_UNUSED(deviceId);
    refreshTable();
}

void RealtimeMonitorWidget::refreshTable()
{
    ui->tableWidget->setRowCount(0);
    QList<DeviceModel> devices = DatabaseManager::instance()->getAllDevices();
    // 按设备编号排序，确保“第一个/第二个温度”稳定对应不同传感器设备
    std::sort(devices.begin(), devices.end(), [](const DeviceModel &a, const DeviceModel &b) {
        return a.deviceCode < b.deviceCode;
    });

    QDateTime latestReportTime;
    int onlineCount = 0;
    for (const DeviceModel &dev : devices) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        DeviceStatus status;
        if (g_realtimeCache) status = g_realtimeCache->getDeviceStatus(dev.deviceCode);
        bool offline = g_realtimeCache ? g_realtimeCache->isOffline(dev.deviceCode) : true;
        bool inAlarm = g_realtimeCache ? g_realtimeCache->isInAlarmState(dev.deviceCode) : false;
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(dev.deviceCode));
        QTableWidgetItem *tempItem = new QTableWidgetItem(offline ? tr("—") : QString::number(status.temperature, 'f', 1));
        if (inAlarm) tempItem->setForeground(QColor(200, 0, 0));
        ui->tableWidget->setItem(row, 1, tempItem);
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(
            status.timestamp.isValid() ? status.timestamp.toString("yyyy-MM-dd HH:mm:ss") : tr("—")));
        QTableWidgetItem *statusItem = new QTableWidgetItem(offline ? tr("离线") : tr("在线"));
        statusItem->setForeground(offline ? QColor(200, 0, 0) : QColor(0, 150, 0));
        ui->tableWidget->setItem(row, 3, statusItem);
        
        QString alarmText = tr("无");
        if (inAlarm) {
            DeviceModel devInfo = DatabaseManager::instance()->getDeviceByCode(dev.deviceCode);
            if (status.temperature > devInfo.thresholdHigh) alarmText = tr("高温报警");
            else if (status.temperature < devInfo.thresholdLow) alarmText = tr("低温报警");
            else alarmText = tr("报警");
        }
        ui->tableWidget->setItem(row, 4, new QTableWidgetItem(alarmText));
        const bool onlineValid = !offline && status.timestamp.isValid();
        if (onlineValid) {
            const qint64 t = status.timestamp.toMSecsSinceEpoch();
            const double temp = status.temperature;
            if (onlineCount == 0) {
                m_chart->appendRealtimePointForDevice(1, t, temp);
            } else if (onlineCount == 1) {
                m_chart->appendRealtimePointForDevice(2, t, temp);
            }
            if (!latestReportTime.isValid() || status.timestamp > latestReportTime) {
                latestReportTime = status.timestamp;
            }
            ++onlineCount;
        }
    }

    const QString lastReport = latestReportTime.isValid()
        ? latestReportTime.toString("yyyy-MM-dd HH:mm:ss")
        : tr("--");
    const QString connText = g_connectionMethodText.isEmpty()
        ? tr("MQTT/HTTP 轮询")
        : g_connectionMethodText;
    ui->labelCurrentTemperatureValue->setText(
        tr("在线设备：%1\n最后上报：%2\n连接方式：%3")
            .arg(onlineCount)
            .arg(lastReport)
            .arg(connText));

}

void RealtimeMonitorWidget::refreshWeather()
{
    if (!m_weatherManager) return;
    // 免 key 天气接口（简洁 JSON）；lang=zh-cn 便于中文显示
    const QUrl url("https://wttr.in/?format=j1&lang=zh-cn");
    QNetworkRequest req(url);
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    m_weatherManager->get(req);
}

void RealtimeMonitorWidget::onWeatherReply(QNetworkReply *reply)
{
    if (!reply) return;
    const auto cleanup = [reply]() { reply->deleteLater(); };
    if (reply->error() != QNetworkReply::NoError) {
        ui->labelCurrentWeatherValue->setText(tr("天气获取失败"));
        cleanup();
        return;
    }

    const QByteArray data = reply->readAll();
    const QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        ui->labelCurrentWeatherValue->setText(tr("天气数据异常"));
        cleanup();
        return;
    }
    const QJsonObject obj = doc.object();
    const QJsonArray curr = obj.value("current_condition").toArray();
    if (curr.isEmpty() || !curr.first().isObject()) {
        ui->labelCurrentWeatherValue->setText(tr("暂无天气"));
        cleanup();
        return;
    }

    const QJsonObject c0 = curr.first().toObject();
    const QString tempC = c0.value("temp_C").toString();
    QString weatherText;
    const QJsonArray descArr = c0.value("lang_zh").toArray();
    if (!descArr.isEmpty() && descArr.first().isObject()) {
        weatherText = descArr.first().toObject().value("value").toString();
    }
    if (weatherText.isEmpty()) {
        const QJsonArray descEn = c0.value("weatherDesc").toArray();
        if (!descEn.isEmpty() && descEn.first().isObject()) {
            weatherText = descEn.first().toObject().value("value").toString();
        }
    }

    weatherText = weatherTextToChinese(weatherText);
    const QString feelsLikeC = c0.value("FeelsLikeC").toString();
    const QString humidity = c0.value("humidity").toString();
    const QString windKmph = c0.value("windspeedKmph").toString();
    const QString updateTime = QDateTime::currentDateTime().toString("HH:mm");

    QString line1;
    if (!weatherText.isEmpty() && !tempC.isEmpty()) line1 = tr("%1  %2°C").arg(weatherText, tempC);
    else if (!tempC.isEmpty()) line1 = tr("%1°C").arg(tempC);
    else line1 = tr("暂无天气");

    QStringList details;
    if (!feelsLikeC.isEmpty()) details << tr("体感 %1°C").arg(feelsLikeC);
    if (!humidity.isEmpty()) details << tr("湿度 %1%").arg(humidity);
    if (!windKmph.isEmpty()) details << tr("风速 %1km/h").arg(windKmph);
    details << tr("更新 %1").arg(updateTime);

    ui->labelCurrentWeatherValue->setText(line1 + "\n" + details.join(" | "));
    cleanup();
}

void RealtimeMonitorWidget::setSerialManager(SerialPortManager *mgr)
{
    m_serialManager = mgr;
}

void RealtimeMonitorWidget::onThresholdChanged(double high, double low)
{
    ui->doubleSpinBoxThresholdHigh->blockSignals(true);
    ui->doubleSpinBoxThresholdLow->blockSignals(true);
    ui->doubleSpinBoxThresholdHigh->setValue(high);
    ui->doubleSpinBoxThresholdLow->setValue(low);
    ui->doubleSpinBoxThresholdHigh->blockSignals(false);
    ui->doubleSpinBoxThresholdLow->blockSignals(false);
    saveAndSendThreshold(high, low);
}

void RealtimeMonitorWidget::onSpinBoxThresholdChanged()
{
    double high = ui->doubleSpinBoxThresholdHigh->value();
    double low = ui->doubleSpinBoxThresholdLow->value();
    if (low > high) { ui->doubleSpinBoxThresholdLow->setValue(high - 1); low = high - 1; }
    m_chart->setThresholdLines(high, low);
    saveAndSendThreshold(high, low);
}

void RealtimeMonitorWidget::saveAndSendThreshold(double high, double low)
{
    if (!PermissionController::canEditThreshold()) return;
    QList<DeviceModel> devs = DatabaseManager::instance()->getAllDevices();
    if (devs.isEmpty()) return;
    bool ok = true;
    const bool canSendSerial = (m_serialManager && m_serialManager->isOpen());

    // 统一把阈值作用到所有设备，避免“界面改了阈值，但报警设备仍用旧阈值”导致不报警
    for (DeviceModel &d : devs) {
        d.thresholdHigh = high;
        d.thresholdLow = low;
        const bool thisOk = DatabaseManager::instance()->updateDevice(d);
        ok = thisOk && ok;
        qDebug() << "[ThresholdSave]" << d.deviceCode << "high=" << d.thresholdHigh << "low=" << d.thresholdLow << "ok=" << thisOk;
        if (canSendSerial) {
            QByteArray frame = buildThresholdCommandFrame(d.deviceCode, high, low);
            m_serialManager->sendData(frame);
        }
    }
    if (!ok) return;
}
