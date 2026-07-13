#ifndef DEVICEDIALOG_H
#define DEVICEDIALOG_H

#include <QDialog>
#include "models/devicemodel.h"

namespace Ui { class DeviceDialog; }

class DeviceDialog : public QDialog
{
    Q_OBJECT
public:
    explicit DeviceDialog(QWidget *parent = nullptr);
    ~DeviceDialog();
    DeviceModel deviceModel() const;
    void setDeviceModel(const DeviceModel &m);

private:
    Ui::DeviceDialog *ui;
};

#endif // DEVICEDIALOG_H
