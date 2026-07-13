#ifndef TEMPERATURECHART_H
#define TEMPERATURECHART_H

#include <QWidget>
#include <QLabel>
#include "models/temperaturemodel.h"
#include <QList>

/** @file temperaturechart.h 温度-时间曲线，Qt Charts，支持拖拉阈值线 */

#include <QtCharts/QChartView>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>

class TemperatureChart : public QWidget
{
    Q_OBJECT
public:
    explicit TemperatureChart(QWidget *parent = nullptr);
    void setHistoryData(const QList<TemperatureModel> &list);
    /** 实时模式：初始化空曲线，可追加点，支持拖拉高/低温阈值线 */
    void initRealtimeChart();
    /** 实时模式：为指定设备追加一个点（devIndex=1/2） */
    void appendRealtimePointForDevice(int devIndex, qint64 timeMs, double temp);
    /** 设置阈值线位置（实时模式有效） */
    void setThresholdLines(double high, double low);
    /** 是否允许拖拉阈值线（普通用户只读） */
    void setThresholdDraggable(bool draggable);
    double thresholdHigh() const { return m_thresholdHigh; }
    double thresholdLow() const { return m_thresholdLow; }

protected:
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

signals:
    void thresholdChanged(double high, double low);

private:
    void updateThresholdSeries();
    void updateRealtimeAxisRange();
    void rebuildRealtimeSeries();
    void updateRealtimeWindow(qint64 newTimeMs);

    QtCharts::QChartView *m_chartView = nullptr;
    QtCharts::QLineSeries *m_dev1Series = nullptr;
    QtCharts::QLineSeries *m_dev2Series = nullptr;
    QtCharts::QLineSeries *m_dev1LabelSeries = nullptr; // 设备1标签（上方）
    QtCharts::QLineSeries *m_dev2LabelSeries = nullptr; // 设备2标签（下方）
    QtCharts::QLineSeries *m_highSeries = nullptr;
    QtCharts::QLineSeries *m_lowSeries = nullptr;
    QtCharts::QChart *m_realtimeChart = nullptr;
    QtCharts::QDateTimeAxis *m_axisXTime = nullptr; // X=时间
    QtCharts::QValueAxis *m_axisYTemp = nullptr;   // Y=温度
    qint64 m_axisStartMs = 0; // X 轴左边界（从首次采集时间开始）
    qint64 m_axisEndMs = 0;   // X 轴右边界
    static constexpr qint64 kWindowSpanMs = 600000; // 10 分钟显示窗口（单位：ms），配合 tick 使刻度约 1 分钟一格
    static constexpr int kTimeAxisTickCount = 11;   // 10 个间隔 ≈ 每格 1 分钟
    static constexpr int kMaxRealtimePoints = 1200; // 每个设备最多缓存多少点
    double m_thresholdHigh = 30.0;
    double m_thresholdLow = -10.0;
    int m_draggingLine = 0;  // 0 无 1 高温 2 低温
    bool m_thresholdDraggable = true;

    struct RTPoint {
        qint64 timeMs = 0;
        double temp = 0.0;
    };

    QList<RTPoint> m_dev1Points;
    QList<RTPoint> m_dev2Points;
    qint64 m_lastDev1TimeMs = 0;
    qint64 m_lastDev2TimeMs = 0;
};

#endif // TEMPERATURECHART_H
