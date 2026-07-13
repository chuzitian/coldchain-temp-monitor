/********************************************************************************
** Form generated from reading UI file 'reportwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REPORTWIDGET_H
#define UI_REPORTWIDGET_H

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

class Ui_ReportWidget
{
public:
    QVBoxLayout *vboxLayout;
    QHBoxLayout *hboxLayout;
    QLabel *labelStart;
    QDateTimeEdit *dateTimeEditStart;
    QLabel *labelEnd;
    QDateTimeEdit *dateTimeEditEnd;
    QPushButton *pushButtonQuery;
    QPushButton *pushButtonExport;
    QTableWidget *tableStats;

    void setupUi(QWidget *ReportWidget)
    {
        if (ReportWidget->objectName().isEmpty())
            ReportWidget->setObjectName(QString::fromUtf8("ReportWidget"));
        vboxLayout = new QVBoxLayout(ReportWidget);
        vboxLayout->setObjectName(QString::fromUtf8("vboxLayout"));
        hboxLayout = new QHBoxLayout();
        hboxLayout->setObjectName(QString::fromUtf8("hboxLayout"));
        labelStart = new QLabel(ReportWidget);
        labelStart->setObjectName(QString::fromUtf8("labelStart"));

        hboxLayout->addWidget(labelStart);

        dateTimeEditStart = new QDateTimeEdit(ReportWidget);
        dateTimeEditStart->setObjectName(QString::fromUtf8("dateTimeEditStart"));

        hboxLayout->addWidget(dateTimeEditStart);

        labelEnd = new QLabel(ReportWidget);
        labelEnd->setObjectName(QString::fromUtf8("labelEnd"));

        hboxLayout->addWidget(labelEnd);

        dateTimeEditEnd = new QDateTimeEdit(ReportWidget);
        dateTimeEditEnd->setObjectName(QString::fromUtf8("dateTimeEditEnd"));

        hboxLayout->addWidget(dateTimeEditEnd);

        pushButtonQuery = new QPushButton(ReportWidget);
        pushButtonQuery->setObjectName(QString::fromUtf8("pushButtonQuery"));

        hboxLayout->addWidget(pushButtonQuery);

        pushButtonExport = new QPushButton(ReportWidget);
        pushButtonExport->setObjectName(QString::fromUtf8("pushButtonExport"));

        hboxLayout->addWidget(pushButtonExport);


        vboxLayout->addLayout(hboxLayout);

        tableStats = new QTableWidget(ReportWidget);
        tableStats->setObjectName(QString::fromUtf8("tableStats"));

        vboxLayout->addWidget(tableStats);


        retranslateUi(ReportWidget);

        QMetaObject::connectSlotsByName(ReportWidget);
    } // setupUi

    void retranslateUi(QWidget *ReportWidget)
    {
        labelStart->setText(QCoreApplication::translate("ReportWidget", "\345\274\200\345\247\213:", nullptr));
        labelEnd->setText(QCoreApplication::translate("ReportWidget", "\347\273\223\346\235\237:", nullptr));
        pushButtonQuery->setText(QCoreApplication::translate("ReportWidget", "\347\273\237\350\256\241", nullptr));
        pushButtonExport->setText(QCoreApplication::translate("ReportWidget", "\345\257\274\345\207\272", nullptr));
        (void)ReportWidget;
    } // retranslateUi

};

namespace Ui {
    class ReportWidget: public Ui_ReportWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REPORTWIDGET_H
