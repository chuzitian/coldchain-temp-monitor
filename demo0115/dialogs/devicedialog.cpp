#include "devicedialog.h"
#include "ui_devicedialog.h"
#include <QPushButton>

DeviceDialog::DeviceDialog(QWidget *parent) : QDialog(parent), ui(new Ui::DeviceDialog)
{
    ui->setupUi(this);
    connect(ui->pushButtonOk, &QPushButton::clicked, this, &QDialog::accept);
    connect(ui->pushButtonCancel, &QPushButton::clicked, this, &QDialog::reject);
}

DeviceDialog::~DeviceDialog() { delete ui; }

DeviceModel DeviceDialog::deviceModel() const
{
    DeviceModel m;
    m.deviceCode = ui->lineEditCode->text().trimmed();
    m.thresholdHigh = ui->doubleSpinBoxThresholdHigh->value();
    m.thresholdLow = ui->doubleSpinBoxThresholdLow->value();
    return m;
}

void DeviceDialog::setDeviceModel(const DeviceModel &m)
{
    ui->lineEditCode->setText(m.deviceCode);
    ui->doubleSpinBoxThresholdHigh->setValue(m.thresholdHigh);
    ui->doubleSpinBoxThresholdLow->setValue(m.thresholdLow);
}
