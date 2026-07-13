/********************************************************************************
** Form generated from reading UI file 'thresholddialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_THRESHOLDDIALOG_H
#define UI_THRESHOLDDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_ThresholdDialog
{
public:
    QVBoxLayout *vboxLayout;
    QLabel *labelDevice;
    QFormLayout *formLayout;
    QDoubleSpinBox *doubleSpinBoxThreshold;
    QHBoxLayout *hboxLayout;
    QPushButton *pushButtonOk;
    QPushButton *pushButtonCancel;

    void setupUi(QDialog *ThresholdDialog)
    {
        if (ThresholdDialog->objectName().isEmpty())
            ThresholdDialog->setObjectName(QString::fromUtf8("ThresholdDialog"));
        ThresholdDialog->resize(320, 140);
        vboxLayout = new QVBoxLayout(ThresholdDialog);
        vboxLayout->setObjectName(QString::fromUtf8("vboxLayout"));
        labelDevice = new QLabel(ThresholdDialog);
        labelDevice->setObjectName(QString::fromUtf8("labelDevice"));

        vboxLayout->addWidget(labelDevice);

        formLayout = new QFormLayout();
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        doubleSpinBoxThreshold = new QDoubleSpinBox(ThresholdDialog);
        doubleSpinBoxThreshold->setObjectName(QString::fromUtf8("doubleSpinBoxThreshold"));

        formLayout->setWidget(0, QFormLayout::LabelRole, doubleSpinBoxThreshold);


        vboxLayout->addLayout(formLayout);

        hboxLayout = new QHBoxLayout();
        hboxLayout->setObjectName(QString::fromUtf8("hboxLayout"));
        pushButtonOk = new QPushButton(ThresholdDialog);
        pushButtonOk->setObjectName(QString::fromUtf8("pushButtonOk"));

        hboxLayout->addWidget(pushButtonOk);

        pushButtonCancel = new QPushButton(ThresholdDialog);
        pushButtonCancel->setObjectName(QString::fromUtf8("pushButtonCancel"));

        hboxLayout->addWidget(pushButtonCancel);


        vboxLayout->addLayout(hboxLayout);


        retranslateUi(ThresholdDialog);

        QMetaObject::connectSlotsByName(ThresholdDialog);
    } // setupUi

    void retranslateUi(QDialog *ThresholdDialog)
    {
        labelDevice->setText(QCoreApplication::translate("ThresholdDialog", "\350\256\276\345\244\207", nullptr));
        pushButtonOk->setText(QCoreApplication::translate("ThresholdDialog", "\347\241\256\345\256\232", nullptr));
        pushButtonCancel->setText(QCoreApplication::translate("ThresholdDialog", "\345\217\226\346\266\210", nullptr));
        (void)ThresholdDialog;
    } // retranslateUi

};

namespace Ui {
    class ThresholdDialog: public Ui_ThresholdDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_THRESHOLDDIALOG_H
