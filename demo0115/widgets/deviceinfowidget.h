#ifndef DEVICEINFOWIDGET_H
#define DEVICEINFOWIDGET_H

#include <QWidget>
#include "models/devicemodel.h"

namespace Ui { class DeviceInfoWidget; }

/** @file deviceinfowidget.h 设备管理：增删改查，表格显示在线/离线/故障 */

class DeviceInfoWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DeviceInfoWidget(QWidget *parent = nullptr);
    ~DeviceInfoWidget();
    void refreshTable();
    /** 根据缓存更新表格中的在线/故障状态 */
    void refreshStatusColumns();

private slots:
    void onAddDevice();
    void onDeleteDevice();
    void onDeviceStatusUpdated(const QString &deviceId);

private:
    void loadDevicesToTable();
    int currentDeviceId() const;

    Ui::DeviceInfoWidget *ui;
};

#endif // DEVICEINFOWIDGET_H
