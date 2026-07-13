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
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_DeviceDialog
{
public:
    QVBoxLayout *vboxLayout;
    QFormLayout *formLayout;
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
        DeviceDialog->setMinimumSize(QSize(400, 220));
        vboxLayout = new QVBoxLayout(DeviceDialog);
        vboxLayout->setObjectName(QString::fromUtf8("vboxLayout"));
        formLayout = new QFormLayout();
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        lineEditCode = new QLineEdit(DeviceDialog);
        lineEditCode->setObjectName(QString::fromUtf8("lineEditCode"));

        formLayout->setWidget(0, QFormLayout::LabelRole, lineEditCode);

        doubleSpinBoxThresholdHigh = new QDoubleSpinBox(DeviceDialog);
        doubleSpinBoxThresholdHigh->setObjectName(QString::fromUtf8("doubleSpinBoxThresholdHigh"));

        formLayout->setWidget(0, QFormLayout::LabelRole, doubleSpinBoxThresholdHigh);

        doubleSpinBoxThresholdLow = new QDoubleSpinBox(DeviceDialog);
        doubleSpinBoxThresholdLow->setObjectName(QString::fromUtf8("doubleSpinBoxThresholdLow"));

        formLayout->setWidget(0, QFormLayout::LabelRole, doubleSpinBoxThresholdLow);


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
        lineEditCode->setPlaceholderText(QCoreApplication::translate("DeviceDialog", "8\344\275\215\347\274\226\345\217\267", nullptr));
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
