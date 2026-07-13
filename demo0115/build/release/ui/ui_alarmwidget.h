/********************************************************************************
** Form generated from reading UI file 'alarmwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ALARMWIDGET_H
#define UI_ALARMWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AlarmWidget
{
public:
    QVBoxLayout *vboxLayout;
    QHBoxLayout *hboxLayout;
    QLabel *labelStart;
    QDateTimeEdit *dateTimeEditStart;
    QLabel *labelEnd;
    QDateTimeEdit *dateTimeEditEnd;
    QPushButton *pushButtonQuery;
    QTableWidget *tableWidget;

    void setupUi(QWidget *AlarmWidget)
    {
        if (AlarmWidget->objectName().isEmpty())
            AlarmWidget->setObjectName(QString::fromUtf8("AlarmWidget"));
        vboxLayout = new QVBoxLayout(AlarmWidget);
        vboxLayout->setObjectName(QString::fromUtf8("vboxLayout"));
        hboxLayout = new QHBoxLayout();
        hboxLayout->setObjectName(QString::fromUtf8("hboxLayout"));
        labelStart = new QLabel(AlarmWidget);
        labelStart->setObjectName(QString::fromUtf8("labelStart"));

        hboxLayout->addWidget(labelStart);

        dateTimeEditStart = new QDateTimeEdit(AlarmWidget);
        dateTimeEditStart->setObjectName(QString::fromUtf8("dateTimeEditStart"));

        hboxLayout->addWidget(dateTimeEditStart);

        labelEnd = new QLabel(AlarmWidget);
        labelEnd->setObjectName(QString::fromUtf8("labelEnd"));

        hboxLayout->addWidget(labelEnd);

        dateTimeEditEnd = new QDateTimeEdit(AlarmWidget);
        dateTimeEditEnd->setObjectName(QString::fromUtf8("dateTimeEditEnd"));

        hboxLayout->addWidget(dateTimeEditEnd);

        pushButtonQuery = new QPushButton(AlarmWidget);
        pushButtonQuery->setObjectName(QString::fromUtf8("pushButtonQuery"));

        hboxLayout->addWidget(pushButtonQuery);


        vboxLayout->addLayout(hboxLayout);

        tableWidget = new QTableWidget(AlarmWidget);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

        vboxLayout->addWidget(tableWidget);


        retranslateUi(AlarmWidget);

        QMetaObject::connectSlotsByName(AlarmWidget);
    } // setupUi

    void retranslateUi(QWidget *AlarmWidget)
    {
        labelStart->setText(QCoreApplication::translate("AlarmWidget", "\345\274\200\345\247\213:", nullptr));
        labelEnd->setText(QCoreApplication::translate("AlarmWidget", "\347\273\223\346\235\237:", nullptr));
        pushButtonQuery->setText(QCoreApplication::translate("AlarmWidget", "\346\237\245\350\257\242", nullptr));
        (void)AlarmWidget;
    } // retranslateUi

};

namespace Ui {
    class AlarmWidget: public Ui_AlarmWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ALARMWIDGET_H
