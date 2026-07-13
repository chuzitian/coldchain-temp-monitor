#ifndef REALTIMEMONITORWIDGET_H
#define REALTIMEMONITORWIDGET_H

#include <QWidget>
#include <QTimer>

namespace Ui { class RealtimeMonitorWidget; }
class TemperatureChart;
class SerialPortManager;
class QNetworkAccessManager;
class QNetworkReply;

/** @file realtimemonitorwidget.h 实时监测：温度曲线、拖拉阈值线、自动保存并下发 */

class RealtimeMonitorWidget : public QWidget
{
    Q_OBJECT
public:
    explicit RealtimeMonitorWidget(QWidget *parent = nullptr);
    ~RealtimeMonitorWidget();
    void startRefresh();
    void stopRefresh();
    void setSerialManager(SerialPortManager *mgr);

private slots:
    void onRefresh();
    void onDeviceStatusUpdated(const QString &deviceId);
    void onThresholdChanged(double high, double low);
    void onSpinBoxThresholdChanged();
    void onWeatherReply(QNetworkReply *reply);

private:
    void refreshTable();
    void saveAndSendThreshold(double high, double low);
    void refreshWeather();

    Ui::RealtimeMonitorWidget *ui;
    QTimer *m_timer = nullptr;
    QTimer *m_weatherTimer = nullptr;
    TemperatureChart *m_chart = nullptr;
    SerialPortManager *m_serialManager = nullptr;
    QNetworkAccessManager *m_weatherManager = nullptr;
};

#endif // REALTIMEMONITORWIDGET_H
