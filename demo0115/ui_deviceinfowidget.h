/********************************************************************************
** Form generated from reading UI file 'deviceinfowidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DEVICEINFOWIDGET_H
#define UI_DEVICEINFOWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DeviceInfoWidget
{
public:
    QVBoxLayout *vboxLayout;
    QHBoxLayout *hboxLayout;
    QPushButton *pushButtonAdd;
    QPushButton *pushButtonDelete;
    QTableWidget *tableWidget;

    void setupUi(QWidget *DeviceInfoWidget)
    {
        if (DeviceInfoWidget->objectName().isEmpty())
            DeviceInfoWidget->setObjectName(QString::fromUtf8("DeviceInfoWidget"));
        vboxLayout = new QVBoxLayout(DeviceInfoWidget);
        vboxLayout->setObjectName(QString::fromUtf8("vboxLayout"));
        hboxLayout = new QHBoxLayout();
        hboxLayout->setObjectName(QString::fromUtf8("hboxLayout"));
        pushButtonAdd = new QPushButton(DeviceInfoWidget);
        pushButtonAdd->setObjectName(QString::fromUtf8("pushButtonAdd"));

        hboxLayout->addWidget(pushButtonAdd);

        pushButtonDelete = new QPushButton(DeviceInfoWidget);
        pushButtonDelete->setObjectName(QString::fromUtf8("pushButtonDelete"));

        hboxLayout->addWidget(pushButtonDelete);


        vboxLayout->addLayout(hboxLayout);

        tableWidget = new QTableWidget(DeviceInfoWidget);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

        vboxLayout->addWidget(tableWidget);


        retranslateUi(DeviceInfoWidget);

        QMetaObject::connectSlotsByName(DeviceInfoWidget);
    } // setupUi

    void retranslateUi(QWidget *DeviceInfoWidget)
    {
        pushButtonAdd->setText(QCoreApplication::translate("DeviceInfoWidget", "\346\267\273\345\212\240\350\256\276\345\244\207", nullptr));
        pushButtonDelete->setText(QCoreApplication::translate("DeviceInfoWidget", "\345\210\240\351\231\244", nullptr));
        (void)DeviceInfoWidget;
    } // retranslateUi

};

namespace Ui {
    class DeviceInfoWidget: public Ui_DeviceInfoWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DEVICEINFOWIDGET_H
