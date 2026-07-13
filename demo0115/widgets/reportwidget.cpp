#include "reportwidget.h"
#include "ui_reportwidget.h"
#include "database/databasemanager.h"
#include "models/devicemodel.h"
#include "models/temperaturemodel.h"
#include <QMessageBox>
#include <QDateTime>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>

/** 根据温度列表与阈值计算超标总时长（秒），列表需按时间排序 */
static double computeOverDurationSeconds(const QList<TemperatureModel> &list, double thresholdHigh, double thresholdLow)
{
    if (list.size() < 2) return 0;
    double totalSec = 0;
    for (int i = 0; i < list.size() - 1; ++i) {
        bool outOfRange = list[i].temperature > thresholdHigh || list[i].temperature < thresholdLow;
        if (!outOfRange) continue;
        QDateTime t1 = QDateTime::fromString(list[i].time, "yyyy-MM-dd HH:mm:ss");
        if (!t1.isValid()) t1 = QDateTime::fromString(list[i].time, Qt::ISODate);
        QDateTime t2 = QDateTime::fromString(list[i + 1].time, "yyyy-MM-dd HH:mm:ss");
        if (!t2.isValid()) t2 = QDateTime::fromString(list[i + 1].time, Qt::ISODate);
        if (t1.isValid() && t2.isValid()) {
            qint64 diff = t1.secsTo(t2);
            if (diff > 0 && diff < 3600) { // 过滤掉异常大的间隔或负值
                totalSec += diff;
            }
        }
    }
    return totalSec;
}

struct RangeStats {
    int sampleCount = 0;
    int highCount = 0;
    int lowCount = 0;
    int overCount = 0;
    double totalSec = 0;
    double highSec = 0;
    double lowSec = 0;
    double overSec = 0;
};

static RangeStats computeRangeStats(const QList<TemperatureModel> &list, double thresholdHigh, double thresholdLow)
{
    RangeStats s;
    s.sampleCount = list.size();
    if (list.size() < 2) {
        for (const auto &m : list) {
            if (m.temperature > thresholdHigh) s.highCount++;
            else if (m.temperature < thresholdLow) s.lowCount++;
        }
        s.overCount = s.highCount + s.lowCount;
        return s;
    }

    for (int i = 0; i < list.size() - 1; ++i) {
        const double v = list[i].temperature;
        const bool isHigh = v > thresholdHigh;
        const bool isLow = v < thresholdLow;
        if (isHigh) s.highCount++;
        else if (isLow) s.lowCount++;

        QDateTime t1 = QDateTime::fromString(list[i].time, "yyyy-MM-dd HH:mm:ss");
        if (!t1.isValid()) t1 = QDateTime::fromString(list[i].time, Qt::ISODate);
        QDateTime t2 = QDateTime::fromString(list[i + 1].time, "yyyy-MM-dd HH:mm:ss");
        if (!t2.isValid()) t2 = QDateTime::fromString(list[i + 1].time, Qt::ISODate);
        if (!t1.isValid() || !t2.isValid()) continue;

        const qint64 diff = t1.secsTo(t2);
        if (diff <= 0 || diff >= 3600) continue;
        s.totalSec += diff;

        if (isHigh) s.highSec += diff;
        else if (isLow) s.lowSec += diff;
    }

    const double lastV = list.last().temperature;
    if (lastV > thresholdHigh) s.highCount++;
    else if (lastV < thresholdLow) s.lowCount++;

    s.overCount = s.highCount + s.lowCount;
    s.overSec = s.highSec + s.lowSec;
    return s;
}

static QString formatDuration(double seconds)
{
    if (seconds < 60)
        return QObject::tr("%1 秒").arg(qRound(seconds));
    int m = qRound(seconds / 60);
    if (m < 60)
        return QObject::tr("%1 分钟").arg(m);
    int h = m / 60;
    m = m % 60;
    if (m == 0)
        return QObject::tr("%1 小时").arg(h);
    return QObject::tr("%1 小时 %2 分钟").arg(h).arg(m);
}

ReportWidget::ReportWidget(QWidget *parent) : QWidget(parent), ui(new Ui::ReportWidget)
{
    ui->setupUi(this);
    ui->tableStats->setColumnCount(10);
    ui->tableStats->setHorizontalHeaderLabels(QStringList()
        << tr("设备编号")
        << tr("温度均值(°C)")
        << tr("最大值(°C)")
        << tr("最小值(°C)")
        << tr("样本数")
        << tr("高温次数")
        << tr("低温次数")
        << tr("超标次数")
        << tr("超标时长")
        << tr("超标占比"));
    ui->tableStats->horizontalHeader()->setStretchLastSection(true);
    if (QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(this->layout()))
        layout->setStretch(1, 1);
    ui->dateTimeEditStart->setDateTime(QDateTime::currentDateTime().addDays(-7));
    ui->dateTimeEditEnd->setDateTime(QDateTime::currentDateTime());
    connect(ui->pushButtonQuery, &QPushButton::clicked, this, &ReportWidget::onQuery);
    QPushButton *exportBtn = findChild<QPushButton*>(QStringLiteral("pushButtonExport"));
    if (!exportBtn) {
        exportBtn = new QPushButton(tr("导出"), this);
        exportBtn->setObjectName(QStringLiteral("pushButtonExport"));
        if (QHBoxLayout *hbox = findChild<QHBoxLayout*>(QStringLiteral("hboxLayout"))) {
            hbox->addWidget(exportBtn);
        }
    }
    connect(exportBtn, &QPushButton::clicked, this, &ReportWidget::onExport);
}

ReportWidget::~ReportWidget() { delete ui; }

void ReportWidget::onQuery()
{
    QString startTime = ui->dateTimeEditStart->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    QString endTime = ui->dateTimeEditEnd->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    if (startTime > endTime) {
        QMessageBox::warning(this, tr("提示"), tr("开始时间不能大于结束时间"));
        return;
    }
    QList<DeviceModel> devices = DatabaseManager::instance()->getAllDevices();
    ui->tableStats->setRowCount(0);
    if (devices.isEmpty()) {
        int row = ui->tableStats->rowCount();
        ui->tableStats->insertRow(row);
        for (int c = 0; c < ui->tableStats->columnCount() - 1; ++c)
            ui->tableStats->setItem(row, c, new QTableWidgetItem(tr("—")));
        ui->tableStats->setItem(row, ui->tableStats->columnCount() - 1, new QTableWidgetItem(tr("请先在设备管理中添加设备")));
        return;
    }
    for (const DeviceModel &dev : devices) {
        double avgTemp = 0, maxTemp = 0, minTemp = 0;
        int overCount = 0;
        bool ok = DatabaseManager::instance()->queryTemperatureStats(dev.deviceCode, startTime, endTime,
            dev.thresholdHigh, dev.thresholdLow, &avgTemp, &maxTemp, &minTemp, &overCount);
        if (!ok) continue;
        QList<TemperatureModel> list = DatabaseManager::instance()->queryTemperatures(dev.deviceCode, startTime, endTime);
        RangeStats rs = computeRangeStats(list, dev.thresholdHigh, dev.thresholdLow);
        double overSec = rs.overSec > 0 ? rs.overSec : computeOverDurationSeconds(list, dev.thresholdHigh, dev.thresholdLow);
        QString overRate = rs.totalSec > 0 ? QString::number((overSec / rs.totalSec) * 100.0, 'f', 1) + "%" : tr("—");
        int row = ui->tableStats->rowCount();
        ui->tableStats->insertRow(row);
        ui->tableStats->setItem(row, 0, new QTableWidgetItem(dev.deviceCode));
        ui->tableStats->setItem(row, 1, new QTableWidgetItem(QString::number(avgTemp, 'f', 1)));
        ui->tableStats->setItem(row, 2, new QTableWidgetItem(QString::number(maxTemp, 'f', 1)));
        ui->tableStats->setItem(row, 3, new QTableWidgetItem(QString::number(minTemp, 'f', 1)));
        ui->tableStats->setItem(row, 4, new QTableWidgetItem(QString::number(rs.sampleCount)));
        ui->tableStats->setItem(row, 5, new QTableWidgetItem(QString::number(rs.highCount)));
        ui->tableStats->setItem(row, 6, new QTableWidgetItem(QString::number(rs.lowCount)));
        ui->tableStats->setItem(row, 7, new QTableWidgetItem(QString::number(overCount)));
        ui->tableStats->setItem(row, 8, new QTableWidgetItem(formatDuration(overSec)));
        ui->tableStats->setItem(row, 9, new QTableWidgetItem(overRate));
    }
    if (ui->tableStats->rowCount() == 0) {
        int row = ui->tableStats->rowCount();
        ui->tableStats->insertRow(row);
        for (int c = 0; c < ui->tableStats->columnCount() - 1; ++c)
            ui->tableStats->setItem(row, c, new QTableWidgetItem(tr("—")));
        ui->tableStats->setItem(row, ui->tableStats->columnCount() - 1, new QTableWidgetItem(tr("该时间段无数据")));
    }
}

static QString csvEscape(const QString &s)
{
    QString v = s;
    v.replace("\"", "\"\"");
    return "\"" + v + "\"";
}

void ReportWidget::onExport()
{
    if (ui->tableStats->rowCount() == 0) {
        QMessageBox::warning(this, tr("提示"), tr("请先统计生成报表"));
        return;
    }

    const QString startTime = ui->dateTimeEditStart->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    const QString endTime = ui->dateTimeEditEnd->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    QString safeStart = startTime;
    QString safeEnd = endTime;
    safeStart.replace(":", "-");
    safeEnd.replace(":", "-");

    const QString defaultName = tr("报表统计_%1_%2").arg(safeStart, safeEnd);
    const QString filePath = QFileDialog::getSaveFileName(
        this,
        tr("导出报表"),
        defaultName,
        tr("Word 文档(兼容)(*.doc);;CSV 文件(*.csv);;HTML 文件(*.html)"));
    if (filePath.isEmpty()) return;

    if (filePath.endsWith(".csv", Qt::CaseInsensitive)) {
        QFile f(filePath);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
            QMessageBox::warning(this, tr("提示"), tr("导出失败：无法写入文件"));
            return;
        }
        QTextStream out(&f);
        out.setCodec("UTF-8");
        QStringList headers;
        for (int c = 0; c < ui->tableStats->columnCount(); ++c)
            headers << csvEscape(ui->tableStats->horizontalHeaderItem(c)->text());
        out << headers.join(",") << "\n";
        for (int r = 0; r < ui->tableStats->rowCount(); ++r) {
            QStringList row;
            for (int c = 0; c < ui->tableStats->columnCount(); ++c) {
                QTableWidgetItem *it = ui->tableStats->item(r, c);
                row << csvEscape(it ? it->text() : QString());
            }
            out << row.join(",") << "\n";
        }
        f.close();
        QMessageBox::information(this, tr("提示"), tr("导出成功"));
        return;
    }

    QString html;
    html += "<html><head><meta charset=\"utf-8\"></head><body>";
    html += "<h2>" + tr("报表统计") + "</h2>";
    html += "<div>" + tr("时间范围：%1 ~ %2").arg(startTime, endTime) + "</div>";
    html += "<div>" + tr("导出时间：%1").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")) + "</div>";
    html += "<table border=\"1\" cellspacing=\"0\" cellpadding=\"6\" style=\"margin-top:10px;border-collapse:collapse;\">";
    html += "<tr>";
    for (int c = 0; c < ui->tableStats->columnCount(); ++c) {
        html += "<th>" + ui->tableStats->horizontalHeaderItem(c)->text().toHtmlEscaped() + "</th>";
    }
    html += "</tr>";
    for (int r = 0; r < ui->tableStats->rowCount(); ++r) {
        html += "<tr>";
        for (int c = 0; c < ui->tableStats->columnCount(); ++c) {
            QTableWidgetItem *it = ui->tableStats->item(r, c);
            html += "<td>" + (it ? it->text().toHtmlEscaped() : QString()) + "</td>";
        }
        html += "</tr>";
    }
    html += "</table></body></html>";

    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
        QMessageBox::warning(this, tr("提示"), tr("导出失败：无法写入文件"));
        return;
    }
    QTextStream out(&f);
    out.setCodec("UTF-8");
    out << html;
    f.close();
    QMessageBox::information(this, tr("提示"), tr("导出成功"));
}
