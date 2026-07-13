/********************************************************************************
** Form generated from reading UI file 'devicedialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DEVICEDIALOG_H
#define UI_DEVICEDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_DeviceDialog
{
public:
    QVBoxLayout *vboxLayout;
    QFormLayout *formLayout;
    QLabel *labelCode;
    QLabel *labelThresholdHigh;
    QLabel *labelThresholdLow;
    QLineEdit *lineEditCode;
    QDoubleSpinBox *doubleSpinBoxThresholdHigh;
    QDoubleSpinBox *doubleSpinBoxThresholdLow;
    QHBoxLayout *hboxLayout;
    QPushButton *pushButtonOk;
    QPushButton *pushButtonCancel;

    void setupUi(QDialog *DeviceDialog)
    {
        if (DeviceDialog->objectName().isEmpty())
            DeviceDialog->setObjectName(QString::fromUtf8("DeviceDialog"));
        DeviceDialog->resize(400, 220);
        vboxLayout = new QVBoxLayout(DeviceDialog);
        vboxLayout->setObjectName(QString::fromUtf8("vboxLayout"));
        formLayout = new QFormLayout();
        formLayout->setObjectName(QString::fromUtf8("formLayout"));

        labelCode = new QLabel(DeviceDialog);
        labelCode->setObjectName(QString::fromUtf8("labelCode"));
        lineEditCode = new QLineEdit(DeviceDialog);
        lineEditCode->setObjectName(QString::fromUtf8("lineEditCode"));
        lineEditCode->setPlaceholderText(QString::fromUtf8("8位编号"));
        formLayout->setWidget(0, QFormLayout::LabelRole, labelCode);
        formLayout->setWidget(0, QFormLayout::FieldRole, lineEditCode);

        labelThresholdHigh = new QLabel(DeviceDialog);
        labelThresholdHigh->setObjectName(QString::fromUtf8("labelThresholdHigh"));
        doubleSpinBoxThresholdHigh = new QDoubleSpinBox(DeviceDialog);
        doubleSpinBoxThresholdHigh->setObjectName(QString::fromUtf8("doubleSpinBoxThresholdHigh"));
        doubleSpinBoxThresholdHigh->setMinimum(-40.0);
        doubleSpinBoxThresholdHigh->setMaximum(100.0);
        doubleSpinBoxThresholdHigh->setDecimals(1);
        formLayout->setWidget(1, QFormLayout::LabelRole, labelThresholdHigh);
        formLayout->setWidget(1, QFormLayout::FieldRole, doubleSpinBoxThresholdHigh);

        labelThresholdLow = new QLabel(DeviceDialog);
        labelThresholdLow->setObjectName(QString::fromUtf8("labelThresholdLow"));
        doubleSpinBoxThresholdLow = new QDoubleSpinBox(DeviceDialog);
        doubleSpinBoxThresholdLow->setObjectName(QString::fromUtf8("doubleSpinBoxThresholdLow"));
        doubleSpinBoxThresholdLow->setMinimum(-40.0);
        doubleSpinBoxThresholdLow->setMaximum(100.0);
        doubleSpinBoxThresholdLow->setDecimals(1);
        formLayout->setWidget(2, QFormLayout::LabelRole, labelThresholdLow);
        formLayout->setWidget(2, QFormLayout::FieldRole, doubleSpinBoxThresholdLow);

        vboxLayout->addLayout(formLayout);

        hboxLayout = new QHBoxLayout();
        hboxLayout->setObjectName(QString::fromUtf8("hboxLayout"));
        pushButtonOk = new QPushButton(DeviceDialog);
        pushButtonOk->setObjectName(QString::fromUtf8("pushButtonOk"));

        hboxLayout->addWidget(pushButtonOk);

        pushButtonCancel = new QPushButton(DeviceDialog);
        pushButtonCancel->setObjectName(QString::fromUtf8("pushButtonCancel"));

        hboxLayout->addWidget(pushButtonCancel);

        vboxLayout->addLayout(hboxLayout);


        retranslateUi(DeviceDialog);

        QMetaObject::connectSlotsByName(DeviceDialog);
    } // setupUi

    void retranslateUi(QDialog *DeviceDialog)
    {
        DeviceDialog->setWindowTitle(QCoreApplication::translate("DeviceDialog", "\u6dfb\u52a0\u6e29\u5ea6\u91c7\u96c6\u7ec8\u7aef", nullptr));
        labelCode->setText(QCoreApplication::translate("DeviceDialog", "\u8bbe\u5907\u7f16\u53f7:", nullptr));
        lineEditCode->setPlaceholderText(QCoreApplication::translate("DeviceDialog", "8\u4f4d\u7f16\u53f7", nullptr));
        labelThresholdHigh->setText(QCoreApplication::translate("DeviceDialog", "\u9ad8\u6e29\u9608\u503c(\u00b0C):", nullptr));
        labelThresholdLow->setText(QCoreApplication::translate("DeviceDialog", "\u4f4e\u6e29\u9608\u503c(\u00b0C):", nullptr));
        pushButtonOk->setText(QCoreApplication::translate("DeviceDialog", "\347\241\256\345\256\232", nullptr));
        pushButtonCancel->setText(QCoreApplication::translate("DeviceDialog", "\345\217\226\346\266\210", nullptr));
        (void)DeviceDialog;
    } // retranslateUi

};

namespace Ui {
    class DeviceDialog: public Ui_DeviceDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DEVICEDIALOG_H
