#include "temperaturechart.h"

#include <QtCharts/QChartView>
#include <QtCharts/QChart>
#include <QtCharts/QLineSeries>
#include <QtCharts/QSplineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QLegendMarker>

#include <QDateTime>
#include <QMouseEvent>
#include <QLabel>
#include <QResizeEvent>
#include <QVBoxLayout>
#include <QPen>
#include <algorithm>
#include <QSizePolicy>

TemperatureChart::TemperatureChart(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    m_chartView = new QtCharts::QChartView(this);
    m_chartView->setRubberBand(QtCharts::QChartView::NoRubberBand);
    m_chartView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_chartView->setMinimumHeight(320);
    layout->addWidget(m_chartView);
}

void TemperatureChart::initRealtimeChart()
{
    // 重置缓存，避免旧数据/乱序时间导致折线跨窗口“乱连”
    m_dev1Points.clear();
    m_dev2Points.clear();
    m_lastDev1TimeMs = 0;
    m_lastDev2TimeMs = 0;
    m_axisStartMs = 0;
    m_axisEndMs = 0;

    // 清理之前的图表和系列
    if (m_realtimeChart) {
        delete m_realtimeChart;
        m_realtimeChart = nullptr;
    }
    if (m_dev1Series) {
        delete m_dev1Series;
        m_dev1Series = nullptr;
    }
    if (m_dev2Series) {
        delete m_dev2Series;
        m_dev2Series = nullptr;
    }
    if (m_dev1LabelSeries) {
        delete m_dev1LabelSeries;
        m_dev1LabelSeries = nullptr;
    }
    if (m_dev2LabelSeries) {
        delete m_dev2LabelSeries;
        m_dev2LabelSeries = nullptr;
    }
    if (m_highSeries) {
        delete m_highSeries;
        m_highSeries = nullptr;
    }
    if (m_lowSeries) {
        delete m_lowSeries;
        m_lowSeries = nullptr;
    }
    if (m_axisXTime) {
        delete m_axisXTime;
        m_axisXTime = nullptr;
    }
    if (m_axisYTemp) {
        delete m_axisYTemp;
        m_axisYTemp = nullptr;
    }

    m_dev1Series = new QtCharts::QSplineSeries();
    m_dev1Series->setName(tr("设备1温度"));
    m_dev1Series->setColor(Qt::darkGreen);
    m_dev1Series->setPen(QPen(Qt::darkGreen, 2));
    m_dev1Series->setPointsVisible(false);
    m_dev1Series->setPointLabelsVisible(false);

    m_dev2Series = new QtCharts::QSplineSeries();
    m_dev2Series->setName(tr("设备2温度"));
    m_dev2Series->setColor(QColor(255, 165, 0));
    m_dev2Series->setPen(QPen(QColor(255, 165, 0), 2));
    m_dev2Series->setPointsVisible(false);
    m_dev2Series->setPointLabelsVisible(false);

    // 标签辅助序列：仅显示文本，不显示曲线
    m_dev1LabelSeries = new QtCharts::QLineSeries();
    m_dev1LabelSeries->setName(tr("设备1当前值"));
    m_dev1LabelSeries->setColor(Qt::darkGreen);
    m_dev1LabelSeries->setPen(QPen(Qt::transparent, 0));
    m_dev1LabelSeries->setPointsVisible(false);
    m_dev1LabelSeries->setPointLabelsVisible(true);
    m_dev1LabelSeries->setPointLabelsClipping(false);
    m_dev1LabelSeries->setPointLabelsFormat("@yPoint°C\n");

    m_dev2LabelSeries = new QtCharts::QLineSeries();
    m_dev2LabelSeries->setName(tr("设备2当前值"));
    m_dev2LabelSeries->setColor(QColor(255, 165, 0));
    m_dev2LabelSeries->setPen(QPen(Qt::transparent, 0));
    m_dev2LabelSeries->setPointsVisible(false);
    m_dev2LabelSeries->setPointLabelsVisible(true);
    m_dev2LabelSeries->setPointLabelsClipping(false);
    m_dev2LabelSeries->setPointLabelsFormat("\n@yPoint°C");

    m_realtimeChart = new QtCharts::QChart();
    m_realtimeChart->setTitle(tr("实时温度曲线"));

    m_axisXTime = new QtCharts::QDateTimeAxis();
    m_axisXTime->setTitleText(tr("时间"));
    // 让时间刻度更清晰，避免在小图上被遮挡/裁切
    m_axisXTime->setFormat("HH:mm:ss");
    m_axisXTime->setLabelsVisible(true);
    m_axisXTime->setTickCount(kTimeAxisTickCount); // 与 kWindowSpanMs 配合，刻度约 1 分钟一格
    // 旋转刻度标签，避免重叠被裁切
    m_axisXTime->setLabelsAngle(-30);
    m_realtimeChart->addAxis(m_axisXTime, Qt::AlignBottom);

    m_axisYTemp = new QtCharts::QValueAxis();
    m_axisYTemp->setTitleText(tr("温度(°C)"));
    m_axisYTemp->setLabelFormat("%.1f");
    m_axisYTemp->setTickCount(7);
    // 展示范围（阈值一般在 -40~100 之间）
    m_axisYTemp->setRange(-40, 100);
    m_realtimeChart->addAxis(m_axisYTemp, Qt::AlignLeft);

    m_realtimeChart->addSeries(m_dev1Series);
    m_realtimeChart->addSeries(m_dev2Series);
    m_realtimeChart->addSeries(m_dev1LabelSeries);
    m_realtimeChart->addSeries(m_dev2LabelSeries);

    // 兼容旧版本 Qt：隐藏标签序列在图例中的显示
    if (auto *legend = m_realtimeChart->legend()) {
        for (auto *marker : legend->markers(m_dev1LabelSeries)) marker->setVisible(false);
        for (auto *marker : legend->markers(m_dev2LabelSeries)) marker->setVisible(false);
    }
    m_dev1Series->attachAxis(m_axisXTime);
    m_dev1Series->attachAxis(m_axisYTemp);
    m_dev2Series->attachAxis(m_axisXTime);
    m_dev2Series->attachAxis(m_axisYTemp);
    m_dev1LabelSeries->attachAxis(m_axisXTime);
    m_dev1LabelSeries->attachAxis(m_axisYTemp);
    m_dev2LabelSeries->attachAxis(m_axisXTime);
    m_dev2LabelSeries->attachAxis(m_axisYTemp);

    m_highSeries = new QtCharts::QLineSeries();
    m_highSeries->setName(tr("高温阈值"));
    m_highSeries->setColor(Qt::red);
    m_highSeries->setPen(QPen(Qt::red, 2));
    m_highSeries->setPointsVisible(false);
    m_realtimeChart->addSeries(m_highSeries);

    m_lowSeries = new QtCharts::QLineSeries();
    m_lowSeries->setName(tr("低温阈值"));
    m_lowSeries->setColor(Qt::cyan);
    m_lowSeries->setPen(QPen(Qt::cyan, 2));
    m_lowSeries->setPointsVisible(false);
    m_realtimeChart->addSeries(m_lowSeries);

    m_highSeries->attachAxis(m_axisXTime);
    m_highSeries->attachAxis(m_axisYTemp);
    m_lowSeries->attachAxis(m_axisXTime);
    m_lowSeries->attachAxis(m_axisYTemp);

    updateRealtimeAxisRange();
    updateThresholdSeries();
    rebuildRealtimeSeries();
    // 尽量扩大绘图区，减少空白（原先 margins 过大导致图很小）
    m_realtimeChart->setMargins(QMargins(8, 6, 8, 24));

    m_chartView->setChart(m_realtimeChart);
    m_chartView->installEventFilter(this);
}


bool TemperatureChart::eventFilter(QObject *watched, QEvent *event)
{
    if (watched != m_chartView || !m_realtimeChart || !m_highSeries || !m_lowSeries) {
        return QWidget::eventFilter(watched, event);
    }

    QtCharts::QChart *chart = m_chartView->chart();
    if (!chart || chart != m_realtimeChart) {
        return QWidget::eventFilter(watched, event);
    }
    if (!m_thresholdDraggable) {
        return QWidget::eventFilter(watched, event);
    }

    if (event->type() == QEvent::MouseButtonPress) {
        auto *me = static_cast<QMouseEvent *>(event);
        QPointF scenePos = m_chartView->mapToScene(me->pos());
        QPointF chartPos = chart->mapToValue(chart->mapFromScene(scenePos));
        // 阈值线是水平线，所以用 y=温度 判断
        double y = chartPos.y();
        if (qAbs(y - m_thresholdHigh) < 1.5) { m_draggingLine = 1; return true; }
        if (qAbs(y - m_thresholdLow) < 1.5) { m_draggingLine = 2; return true; }
        m_draggingLine = 0;
    } else if (event->type() == QEvent::MouseMove && m_draggingLine) {
        auto *me = static_cast<QMouseEvent *>(event);
        QPointF scenePos = m_chartView->mapToScene(me->pos());
        QPointF chartPos = chart->mapToValue(chart->mapFromScene(scenePos));
        double y = chartPos.y();
        if (m_axisYTemp) {
            y = qBound(m_axisYTemp->min(), y, m_axisYTemp->max());
        }
        if (m_draggingLine == 1) {
            m_thresholdHigh = y;
            if (m_thresholdHigh < m_thresholdLow) m_thresholdLow = m_thresholdHigh - 1;
        } else if (m_draggingLine == 2) {
            m_thresholdLow = y;
            if (m_thresholdLow > m_thresholdHigh) m_thresholdHigh = m_thresholdLow + 1;
        }
        updateThresholdSeries();
        emit thresholdChanged(m_thresholdHigh, m_thresholdLow);
        return true;
    } else if (event->type() == QEvent::MouseButtonRelease) {
        m_draggingLine = 0;
    }

    return QWidget::eventFilter(watched, event);
}

void TemperatureChart::updateThresholdSeries()
{
    if (!m_highSeries || !m_lowSeries || !m_axisXTime) return;
    const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
    const qint64 xMinMs = (m_axisStartMs != 0) ? m_axisStartMs : nowMs;
    const qint64 xMaxMs = (m_axisEndMs != 0) ? m_axisEndMs : (xMinMs + kWindowSpanMs);
    const qreal xMin = static_cast<qreal>(xMinMs);
    const qreal xMax = static_cast<qreal>(xMaxMs);

    m_highSeries->clear();
    m_highSeries->append(xMin, m_thresholdHigh);
    m_highSeries->append(xMax, m_thresholdHigh);

    m_lowSeries->clear();
    m_lowSeries->append(xMin, m_thresholdLow);
    m_lowSeries->append(xMax, m_thresholdLow);
}

void TemperatureChart::updateRealtimeAxisRange()
{
    if (!m_axisXTime) return;
    const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
    const qint64 xMinMs = (m_axisStartMs != 0) ? m_axisStartMs : nowMs;
    const qint64 xMaxMs = (m_axisEndMs != 0) ? m_axisEndMs : (xMinMs + kWindowSpanMs);
    const QDateTime dtMin = QDateTime::fromMSecsSinceEpoch(xMinMs);
    const QDateTime dtMax = QDateTime::fromMSecsSinceEpoch(xMaxMs);
    m_axisXTime->setRange(dtMin, dtMax);
}

void TemperatureChart::updateRealtimeWindow(qint64 newTimeMs)
{
    if (newTimeMs <= 0) return;
    if (m_axisStartMs == 0 || m_axisEndMs == 0) {
        // 第一条数据：从最左侧开始显示
        m_axisStartMs = newTimeMs;
        m_axisEndMs = m_axisStartMs + kWindowSpanMs;
        return;
    }
    if (newTimeMs > m_axisEndMs) {
        const qint64 shift = newTimeMs - m_axisEndMs;
        m_axisStartMs += shift;
        m_axisEndMs += shift;
    }
}



void TemperatureChart::setThresholdLines(double high, double low)
{
    if (high < low) std::swap(high, low);
    m_thresholdHigh = high;
    m_thresholdLow = low;
    updateThresholdSeries();
    rebuildRealtimeSeries(); // 让 Y 轴立即包含最新阈值范围

    // 立刻刷新坐标轴/阈值线显示（尤其在无实时点时也要同步）
    updateRealtimeAxisRange();
    if (m_realtimeChart) m_realtimeChart->update();
    if (m_chartView) m_chartView->repaint();
}

void TemperatureChart::setThresholdDraggable(bool draggable)
{
    m_thresholdDraggable = draggable;
}

void TemperatureChart::appendRealtimePointForDevice(int devIndex, qint64 timeMs, double temp)
{
    if (devIndex != 1 && devIndex != 2) return;
    if (timeMs <= 0) return;

    // 某些下位机时间可能不更新/回退，导致所有点堆在同一 x 上显示成“一个点”
    // 这里做单设备时间单调修正，保证实时曲线能连成线。
    qint64 *lastTimeMs = (devIndex == 1) ? &m_lastDev1TimeMs : &m_lastDev2TimeMs;
    if (*lastTimeMs > 0 && timeMs <= *lastTimeMs) {
        timeMs = *lastTimeMs + 1000; // 至少前进 1 秒
    }
    *lastTimeMs = timeMs;

    // 维护“时间 -> 温度”的缓存（用于重建折线）
    QList<RTPoint> *points = (devIndex == 1) ? &m_dev1Points : &m_dev2Points;
    RTPoint p;
    p.timeMs = timeMs;
    p.temp = temp;
    points->append(p);

    // X 轴从首次采集时间开始，后续随新数据向右滚动
    updateRealtimeWindow(timeMs);

    // 重新排序，处理可能的乱序时间戳
    std::sort(points->begin(), points->end(), [](const RTPoint &a, const RTPoint &b) {
        return a.timeMs < b.timeMs;
    });

    // 剪裁：丢掉明显过旧的数据，限制内存与绘制成本
    const qint64 xMinKeep = (m_axisStartMs != 0) ? m_axisStartMs : timeMs;
    while (!points->isEmpty() && points->first().timeMs < xMinKeep) points->removeFirst();

    if (points->size() > kMaxRealtimePoints) {
        // 保留最后 kMaxRealtimePoints 个点
        const int dropCount = points->size() - kMaxRealtimePoints;
        for (int i = 0; i < dropCount; ++i) points->removeFirst();
    }

    // 由于中心点可能被另一台设备推动，这里也同步剪裁另一条曲线的缓存，避免内存增长/重建变慢
    QList<RTPoint> *otherPoints = (devIndex == 1) ? &m_dev2Points : &m_dev1Points;
    while (!otherPoints->isEmpty() && otherPoints->first().timeMs < xMinKeep) otherPoints->removeFirst();
    if (otherPoints->size() > kMaxRealtimePoints) {
        const int dropCount = otherPoints->size() - kMaxRealtimePoints;
        for (int i = 0; i < dropCount; ++i) otherPoints->removeFirst();
    }

    updateRealtimeAxisRange();
   updateThresholdSeries();
    rebuildRealtimeSeries();
    // syncEmptyHint(); // 移除

    if (m_realtimeChart) m_realtimeChart->update();
    if (m_chartView) m_chartView->repaint();
}

void TemperatureChart::rebuildRealtimeSeries()
{
    if (!m_dev1Series || !m_dev2Series || !m_dev1LabelSeries || !m_dev2LabelSeries || !m_axisXTime || !m_axisYTemp) return;

    const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
    const qint64 xMinMs = (m_axisStartMs != 0) ? m_axisStartMs : nowMs;
    const qint64 xMaxMs = (m_axisEndMs != 0) ? m_axisEndMs : (xMinMs + kWindowSpanMs);

    m_dev1Series->clear();
    m_dev2Series->clear();
    m_dev1LabelSeries->clear();
    m_dev2LabelSeries->clear();

    // 只绘制当前窗口内的数据，避免“乱序时间/跨窗口连接”造成的折线视觉错误
    for (const RTPoint &p : m_dev1Points) {
        if (p.timeMs < xMinMs) continue;
        if (p.timeMs > xMaxMs) break; // 列表按 timeMs 升序
        m_dev1Series->append(static_cast<qreal>(p.timeMs), p.temp);
    }
    for (const RTPoint &p : m_dev2Points) {
        if (p.timeMs < xMinMs) continue;
        if (p.timeMs > xMaxMs) break;
        m_dev2Series->append(static_cast<qreal>(p.timeMs), p.temp);
    }

    // 温度标签错位显示：设备1在曲线上方，设备2在曲线下方（仅显示最新点）
    if (!m_dev1Points.isEmpty()) {
        const RTPoint &last1 = m_dev1Points.last();
        if (last1.timeMs >= xMinMs && last1.timeMs <= xMaxMs) {
            m_dev1LabelSeries->append(static_cast<qreal>(last1.timeMs), last1.temp);
        }
    }
    if (!m_dev2Points.isEmpty()) {
        const RTPoint &last2 = m_dev2Points.last();
        if (last2.timeMs >= xMinMs && last2.timeMs <= xMaxMs) {
            m_dev2LabelSeries->append(static_cast<qreal>(last2.timeMs), last2.temp);
        }
    }

    // 温度轴固定：-10°C ~ 30°C，间隔 5°C
    m_axisYTemp->setRange(-10.0, 30.0);
    m_axisYTemp->setTickCount(9); // (-10..30) 共 8 个区间，每区间 5 度
    
    // 确保 X 轴范围正确设置
    m_axisXTime->setRange(QDateTime::fromMSecsSinceEpoch(xMinMs), QDateTime::fromMSecsSinceEpoch(xMaxMs));
}

void TemperatureChart::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
}

void TemperatureChart::setHistoryData(const QList<TemperatureModel> &list)
{
    // 历史模式：X=时间，Y=温度，并绘制两条设备曲线 + 高/低阈值水平线
    QString devId1;
    QString devId2;
    for (const TemperatureModel &m : list) {
        if (devId1.isEmpty()) {
            devId1 = m.deviceId;
        } else if (devId2.isEmpty() && m.deviceId != devId1) {
            devId2 = m.deviceId;
            break;
        }
    }
    if (devId1.isEmpty()) return;

    auto *s1 = new QtCharts::QLineSeries();
    s1->setName(tr("设备1温度"));
    s1->setColor(Qt::darkGreen);
    s1->setPen(QPen(Qt::darkGreen, 2));

    auto *s2 = new QtCharts::QLineSeries();
    s2->setName(tr("设备2温度"));
    s2->setColor(QColor(255, 165, 0));
    s2->setPen(QPen(QColor(255, 165, 0), 2));

    bool hasTime = false;
    qint64 minT = 0;
    qint64 maxT = 0;
    double minTemp = 1e18;
    double maxTemp = -1e18;

    for (const TemperatureModel &m : list) {
        QDateTime dt = QDateTime::fromString(m.time, Qt::ISODate);
        if (!dt.isValid()) continue;
        const qint64 x = dt.toMSecsSinceEpoch();
        if (!hasTime) {
            minT = maxT = x;
            hasTime = true;
        } else {
            minT = std::min(minT, x);
            maxT = std::max(maxT, x);
        }
        minTemp = std::min(minTemp, m.temperature);
        maxTemp = std::max(maxTemp, m.temperature);

        if (m.deviceId == devId1) s1->append(static_cast<qreal>(x), m.temperature);
        else if (!devId2.isEmpty() && m.deviceId == devId2) s2->append(static_cast<qreal>(x), m.temperature);
    }

    if (!hasTime) return;

    QtCharts::QChart *chart = new QtCharts::QChart();
    chart->setTitle(tr("历史温度曲线"));

    auto *axisXTime = new QtCharts::QDateTimeAxis();
    axisXTime->setTitleText(tr("时间"));
    axisXTime->setFormat("yyyy-MM-dd HH:mm:ss");
    axisXTime->setRange(QDateTime::fromMSecsSinceEpoch(minT), QDateTime::fromMSecsSinceEpoch(maxT));
    chart->addAxis(axisXTime, Qt::AlignBottom);

    auto *axisYTemp = new QtCharts::QValueAxis();
    axisYTemp->setTitleText(tr("温度(°C)"));
    const double margin = 2.0;
    double yMin = std::min(minTemp, m_thresholdLow) - margin;
    double yMax = std::max(maxTemp, m_thresholdHigh) + margin;
    if (yMin < -50) yMin = -50;
    if (yMax > 150) yMax = 150;
    axisYTemp->setRange(yMin, yMax);
    chart->addAxis(axisYTemp, Qt::AlignLeft);

    chart->addSeries(s1);
    s1->attachAxis(axisXTime);
    s1->attachAxis(axisYTemp);

    if (!devId2.isEmpty()) {
        chart->addSeries(s2);
        s2->attachAxis(axisXTime);
        s2->attachAxis(axisYTemp);
    }

    // 阈值水平线
    auto *highLine = new QtCharts::QLineSeries();
    highLine->setName(tr("高温阈值"));
    highLine->setColor(Qt::red);
    highLine->setPen(QPen(Qt::red, 2));
    highLine->setPointsVisible(false);
    highLine->append(static_cast<qreal>(minT), m_thresholdHigh);
    highLine->append(static_cast<qreal>(maxT), m_thresholdHigh);
    chart->addSeries(highLine);
    highLine->attachAxis(axisXTime);
    highLine->attachAxis(axisYTemp);

    auto *lowLine = new QtCharts::QLineSeries();
    lowLine->setName(tr("低温阈值"));
    lowLine->setColor(Qt::cyan);
    lowLine->setPen(QPen(Qt::cyan, 2));
    lowLine->setPointsVisible(false);
    lowLine->append(static_cast<qreal>(minT), m_thresholdLow);
    lowLine->append(static_cast<qreal>(maxT), m_thresholdLow);
    chart->addSeries(lowLine);
    lowLine->attachAxis(axisXTime);
    lowLine->attachAxis(axisYTemp);

    m_chartView->setChart(chart);
}
