#ifndef THRESHOLDDIALOG_H
#define THRESHOLDDIALOG_H

#include <QDialog>
#include "models/devicemodel.h"

namespace Ui { class ThresholdDialog; }

/** @file thresholddialog.h 温度阈值设置（管理员） */

class ThresholdDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ThresholdDialog(QWidget *parent = nullptr);
    ~ThresholdDialog();
    void setDevice(const DeviceModel &dev);
    double threshold() const;

private:
    Ui::ThresholdDialog *ui;
};

#endif // THRESHOLDDIALOG_H
