/********************************************************************************
** Form generated from reading UI file 'historyquerywidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HISTORYQUERYWIDGET_H
#define UI_HISTORYQUERYWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_HistoryQueryWidget
{
public:
    QVBoxLayout *vboxLayout;
    QHBoxLayout *hboxLayout;
    QLabel *labelStart;
    QDateTimeEdit *dateTimeEditStart;
    QLabel *labelEnd;
    QDateTimeEdit *dateTimeEditEnd;
    QLabel *labelDevice;
    QComboBox *comboDevice;
    QPushButton *pushButtonQuery;
    QTableWidget *tableWidget;

    void setupUi(QWidget *HistoryQueryWidget)
    {
        if (HistoryQueryWidget->objectName().isEmpty())
            HistoryQueryWidget->setObjectName(QString::fromUtf8("HistoryQueryWidget"));
        vboxLayout = new QVBoxLayout(HistoryQueryWidget);
        vboxLayout->setObjectName(QString::fromUtf8("vboxLayout"));
        hboxLayout = new QHBoxLayout();
        hboxLayout->setObjectName(QString::fromUtf8("hboxLayout"));
        labelStart = new QLabel(HistoryQueryWidget);
        labelStart->setObjectName(QString::fromUtf8("labelStart"));

        hboxLayout->addWidget(labelStart);

        dateTimeEditStart = new QDateTimeEdit(HistoryQueryWidget);
        dateTimeEditStart->setObjectName(QString::fromUtf8("dateTimeEditStart"));

        hboxLayout->addWidget(dateTimeEditStart);

        labelEnd = new QLabel(HistoryQueryWidget);
        labelEnd->setObjectName(QString::fromUtf8("labelEnd"));

        hboxLayout->addWidget(labelEnd);

        dateTimeEditEnd = new QDateTimeEdit(HistoryQueryWidget);
        dateTimeEditEnd->setObjectName(QString::fromUtf8("dateTimeEditEnd"));

        hboxLayout->addWidget(dateTimeEditEnd);

        labelDevice = new QLabel(HistoryQueryWidget);
        labelDevice->setObjectName(QString::fromUtf8("labelDevice"));

        hboxLayout->addWidget(labelDevice);

        comboDevice = new QComboBox(HistoryQueryWidget);
        comboDevice->setObjectName(QString::fromUtf8("comboDevice"));

        hboxLayout->addWidget(comboDevice);

        pushButtonQuery = new QPushButton(HistoryQueryWidget);
        pushButtonQuery->setObjectName(QString::fromUtf8("pushButtonQuery"));

        hboxLayout->addWidget(pushButtonQuery);


        vboxLayout->addLayout(hboxLayout);

        tableWidget = new QTableWidget(HistoryQueryWidget);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

        vboxLayout->addWidget(tableWidget);


        retranslateUi(HistoryQueryWidget);

        QMetaObject::connectSlotsByName(HistoryQueryWidget);
    } // setupUi

    void retranslateUi(QWidget *HistoryQueryWidget)
    {
        labelStart->setText(QCoreApplication::translate("HistoryQueryWidget", "\345\274\200\345\247\213:", nullptr));
        labelEnd->setText(QCoreApplication::translate("HistoryQueryWidget", "\347\273\223\346\235\237:", nullptr));
        labelDevice->setText(QCoreApplication::translate("HistoryQueryWidget", "\350\256\276\345\244\207:", nullptr));
        pushButtonQuery->setText(QCoreApplication::translate("HistoryQueryWidget", "\346\237\245\350\257\242", nullptr));
        (void)HistoryQueryWidget;
    } // retranslateUi

};

namespace Ui {
    class HistoryQueryWidget: public Ui_HistoryQueryWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HISTORYQUERYWIDGET_H
