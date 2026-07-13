#include "alarmwidget.h"
#include "ui_alarmwidget.h"
#include "database/databasemanager.h"
#include "models/devicemodel.h"
#include "common/global.h"
#include "models/realtimedatacache.h"
#include <QMessageBox>
#include <QDateTime>
#include <QHeaderView>
#include <QVBoxLayout>

AlarmWidget::AlarmWidget(QWidget *parent) : QWidget(parent), ui(new Ui::AlarmWidget)
{
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList() << tr("设备编号") << tr("报警类型") << tr("报警时间") << tr("报警内容"));
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    if (QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(this->layout()))
        layout->setStretch(1, 1);
    ui->dateTimeEditStart->setDateTime(QDateTime::currentDateTime().addDays(-7));
    ui->dateTimeEditEnd->setDateTime(QDateTime::currentDateTime());
    connect(ui->pushButtonQuery, &QPushButton::clicked, this, &AlarmWidget::onQuery);

    // 实时刷新：当有设备状态更新时，自动重新查询（这样报警一产生，表格就刷新）
    if (g_realtimeCache) {
        connect(g_realtimeCache, &RealtimeDataCache::deviceStatusUpdated, this, [this](const QString&){
            // 如果用户当前正在查看最新的记录（即结束时间接近当前时间），则自动刷新
            if (ui->dateTimeEditEnd->dateTime().secsTo(QDateTime::currentDateTime()) < 60) {
                ui->dateTimeEditEnd->setDateTime(QDateTime::currentDateTime());
                onQuery();
            }
        });
    }
}

AlarmWidget::~AlarmWidget() { delete ui; }

void AlarmWidget::onQuery()
{
    QString deviceId;  // 空表示查询全部记录（单传感器场景）
    QString startTime = ui->dateTimeEditStart->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    QString endTime = ui->dateTimeEditEnd->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    QList<DatabaseManager::AlarmRecord> list = DatabaseManager::instance()->queryAlarms(deviceId, startTime, endTime);
    ui->tableWidget->setRowCount(0);
    if (list.isEmpty()) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(tr("—")));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(tr("无")));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(tr("—")));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(tr("暂无报警记录")));
        return;
    }
    for (const DatabaseManager::AlarmRecord &r : list) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(r.deviceId));
        QString typeStr, contentStr;
        
        // 优先使用数据库中存入的详细报警内容
        if (!r.message.isEmpty()) {
            contentStr = r.message;
        }

        if (r.type == static_cast<int>(AlarmType::HighTemp)) {
            typeStr = tr("高温报警");
            if (contentStr.isEmpty()) contentStr = tr("温度超过高温阈值");
        } else if (r.type == static_cast<int>(AlarmType::LowTemp)) {
            typeStr = tr("低温报警");
            if (contentStr.isEmpty()) contentStr = tr("温度低于低温阈值");
        } else if (r.type == static_cast<int>(AlarmType::OverTemp)) {
            typeStr = tr("温度超标");
            if (contentStr.isEmpty()) contentStr = tr("温度超过设定阈值");
        } else if (r.type == static_cast<int>(AlarmType::Offline)) {
            typeStr = tr("离线");
            contentStr = tr("设备离线超时");
        } else if (r.type == static_cast<int>(AlarmType::Fault)) {
            typeStr = tr("故障");
            contentStr = tr("传感器故障");
        } else {
            typeStr = tr("其他");
            contentStr = tr("其他异常");
        }
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(typeStr));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(r.time));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(contentStr));
    }
}
