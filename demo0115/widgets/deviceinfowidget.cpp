#include "deviceinfowidget.h"
#include "ui_deviceinfowidget.h"
#include "database/databasemanager.h"
#include "models/realtimedatacache.h"
#include "models/devicestatus.h"
#include <QColor>
#include "common/global.h"
#include "controllers/permissioncontroller.h"
#include "dialogs/devicedialog.h"
#include <QMessageBox>
#include <QHeaderView>

DeviceInfoWidget::DeviceInfoWidget(QWidget *parent) : QWidget(parent), ui(new Ui::DeviceInfoWidget)
{
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setHorizontalHeaderLabels(
        QStringList() << tr("设备编号") << tr("温度阈值(°C)") << tr("状态") << tr("故障"));
    ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    connect(ui->pushButtonAdd, &QPushButton::clicked, this, &DeviceInfoWidget::onAddDevice);
    connect(ui->pushButtonDelete, &QPushButton::clicked, this, &DeviceInfoWidget::onDeleteDevice);
    bool canManage = PermissionController::canManageDevices();
    ui->pushButtonAdd->setVisible(canManage);
    ui->pushButtonDelete->setVisible(canManage);
    if (g_realtimeCache)
        connect(g_realtimeCache, &RealtimeDataCache::deviceStatusUpdated, this, &DeviceInfoWidget::onDeviceStatusUpdated);
    refreshTable();
}

DeviceInfoWidget::~DeviceInfoWidget() { delete ui; }

void DeviceInfoWidget::refreshTable()
{
    loadDevicesToTable();
}

void DeviceInfoWidget::refreshStatusColumns()
{
    if (!g_realtimeCache) return;
    for (int row = 0; row < ui->tableWidget->rowCount(); ++row) {
        QTableWidgetItem *codeItem = ui->tableWidget->item(row, 0);
        if (!codeItem) continue;
        QString deviceId = codeItem->text();
        bool offline = g_realtimeCache->isOffline(deviceId);
        DeviceStatus status = g_realtimeCache->getDeviceStatus(deviceId);
        bool inAlarm = g_realtimeCache->isInAlarmState(deviceId);
        QTableWidgetItem *statusItem = ui->tableWidget->item(row, 2);
        if (!statusItem) { statusItem = new QTableWidgetItem(); ui->tableWidget->setItem(row, 2, statusItem); }
        statusItem->setText(offline ? tr("离线") : tr("在线"));
        statusItem->setForeground(offline ? QColor(200, 0, 0) : QColor(0, 150, 0));
        QTableWidgetItem *faultItem = ui->tableWidget->item(row, 3);
        if (!faultItem) { faultItem = new QTableWidgetItem(); ui->tableWidget->setItem(row, 3, faultItem); }
        if (status.faultFlag) {
            faultItem->setText(tr("传感器故障"));
            faultItem->setForeground(QColor(200, 0, 0));
        } else if (inAlarm) {
            // 根据实时温度和阈值判断是高温还是低温
            DeviceModel dev = DatabaseManager::instance()->getDeviceByCode(deviceId);
            if (status.temperature > dev.thresholdHigh) {
                faultItem->setText(tr("高温超标"));
            } else if (status.temperature < dev.thresholdLow) {
                faultItem->setText(tr("低温超标"));
            } else {
                faultItem->setText(tr("温度超标"));
            }
            faultItem->setForeground(QColor(200, 0, 0));
        } else {
            faultItem->setText(tr("无"));
            faultItem->setData(Qt::ForegroundRole, QVariant());
        }
    }
}

void DeviceInfoWidget::onDeviceStatusUpdated(const QString &deviceId)
{
    Q_UNUSED(deviceId);
    refreshStatusColumns();
}

void DeviceInfoWidget::loadDevicesToTable()
{
    ui->tableWidget->setRowCount(0);
    QList<DeviceModel> list = DatabaseManager::instance()->getAllDevices();
    for (const DeviceModel &d : list) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(d.deviceCode));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(QString("%1~%2").arg(d.thresholdLow).arg(d.thresholdHigh)));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(tr("—")));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(tr("—")));
    }
    refreshStatusColumns();
}

int DeviceInfoWidget::currentDeviceId() const
{
    int row = ui->tableWidget->currentRow();
    if (row < 0) return -1;
    QTableWidgetItem *codeItem = ui->tableWidget->item(row, 0);
    if (!codeItem) return -1;
    DeviceModel d = DatabaseManager::instance()->getDeviceByCode(codeItem->text());
    return d.id;
}

void DeviceInfoWidget::onAddDevice()
{
    if (!PermissionController::canManageDevices()) {
        QMessageBox::warning(this, tr("权限不足"), tr("仅管理员可添加设备"));
        return;
    }
    DeviceDialog dlg(this);
    dlg.setWindowTitle(tr("添加温度采集终端"));
    if (dlg.exec() != QDialog::Accepted) return;
    DeviceModel m = dlg.deviceModel();
    if (!DatabaseManager::instance()->addDevice(m)) {
        QMessageBox::warning(this, tr("错误"), tr("添加失败，可能设备编号重复"));
        return;
    }
    refreshTable();
}

void DeviceInfoWidget::onDeleteDevice()
{
    if (!PermissionController::canManageDevices()) {
        QMessageBox::warning(this, tr("权限不足"), tr("仅管理员可删除设备"));
        return;
    }
    int id = currentDeviceId();
    if (id <= 0) { QMessageBox::information(this, tr("提示"), tr("请先选择一行")); return; }
    if (QMessageBox::question(this, tr("确认"), tr("确定删除该设备？")) != QMessageBox::Yes) return;
    if (!DatabaseManager::instance()->deleteDevice(id)) {
        QMessageBox::warning(this, tr("错误"), tr("删除失败"));
        return;
    }
    refreshTable();
}
