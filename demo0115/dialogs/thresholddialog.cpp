#include "thresholddialog.h"
#include "ui_thresholddialog.h"
#include <QPushButton>

ThresholdDialog::ThresholdDialog(QWidget *parent) : QDialog(parent), ui(new Ui::ThresholdDialog)
{
    ui->setupUi(this);
    connect(ui->pushButtonOk, &QPushButton::clicked, this, &QDialog::accept);
    connect(ui->pushButtonCancel, &QPushButton::clicked, this, &QDialog::reject);
}

ThresholdDialog::~ThresholdDialog() { delete ui; }

void ThresholdDialog::setDevice(const DeviceModel &dev)
{
    ui->labelDevice->setText(dev.deviceCode);
    ui->doubleSpinBoxThreshold->setValue(dev.thresholdHigh);
}

double ThresholdDialog::threshold() const
{
    return ui->doubleSpinBoxThreshold->value();
}
