#include "historyquerywidget.h"
#include "ui_historyquerywidget.h"
#include "database/databasemanager.h"
#include "models/devicemodel.h"
#include "models/temperaturemodel.h"
#include <QHeaderView>
#include <QVBoxLayout>
#include <QMessageBox>

HistoryQueryWidget::HistoryQueryWidget(QWidget *parent) : QWidget(parent), ui(new Ui::HistoryQueryWidget)
{
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(3);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList() << tr("设备编号") << tr("测量温度") << tr("测量时间"));
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    if (QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(this->layout()))
        layout->setStretch(1, 1);
    ui->dateTimeEditStart->setDateTime(QDateTime::currentDateTime().addDays(-1));
    ui->dateTimeEditEnd->setDateTime(QDateTime::currentDateTime());
    QList<DeviceModel> devices = DatabaseManager::instance()->getAllDevices();
    ui->comboDevice->clear();
    ui->comboDevice->addItem(tr("全部"), QString());
    for (const DeviceModel &d : devices)
        ui->comboDevice->addItem(d.deviceCode, d.deviceCode);
    connect(ui->pushButtonQuery, &QPushButton::clicked, this, &HistoryQueryWidget::onQuery);
}

HistoryQueryWidget::~HistoryQueryWidget() { delete ui; }

void HistoryQueryWidget::onQuery()
{
    QString startTime = ui->dateTimeEditStart->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    QString endTime = ui->dateTimeEditEnd->dateTime().toString("yyyy-MM-dd HH:mm:ss");
    if (startTime > endTime) {
        QMessageBox::warning(this, tr("提示"), tr("开始时间不能大于结束时间"));
        return;
    }
    ui->tableWidget->setRowCount(0);
    QString deviceId = ui->comboDevice->currentData().toString();
    QList<DeviceModel> devices = DatabaseManager::instance()->getAllDevices();
    if (devices.isEmpty()) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(tr("—")));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(tr("—")));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(tr("请先在设备管理中添加设备")));
        return;
    }
    if (!deviceId.isEmpty()) {
        QList<TemperatureModel> list = DatabaseManager::instance()->queryTemperatures(deviceId, startTime, endTime);
        for (const TemperatureModel &m : list) {
            int row = ui->tableWidget->rowCount();
            ui->tableWidget->insertRow(row);
            ui->tableWidget->setItem(row, 0, new QTableWidgetItem(m.deviceId));
            ui->tableWidget->setItem(row, 1, new QTableWidgetItem(QString::number(m.temperature, 'f', 1) + " °C"));
            ui->tableWidget->setItem(row, 2, new QTableWidgetItem(m.time));
        }
    } else {
        for (const DeviceModel &d : devices) {
            QList<TemperatureModel> list = DatabaseManager::instance()->queryTemperatures(d.deviceCode, startTime, endTime);
            for (const TemperatureModel &m : list) {
                int row = ui->tableWidget->rowCount();
                ui->tableWidget->insertRow(row);
                ui->tableWidget->setItem(row, 0, new QTableWidgetItem(m.deviceId));
                ui->tableWidget->setItem(row, 1, new QTableWidgetItem(QString::number(m.temperature, 'f', 1) + " °C"));
                ui->tableWidget->setItem(row, 2, new QTableWidgetItem(m.time));
            }
        }
    }
    if (ui->tableWidget->rowCount() == 0) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(tr("—")));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(tr("—")));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(tr("暂无数据")));
    }
}
