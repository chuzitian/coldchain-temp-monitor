/********************************************************************************
** Form generated from reading UI file 'realtimemonitorwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REALTIMEMONITORWIDGET_H
#define UI_REALTIMEMONITORWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_RealtimeMonitorWidget
{
public:
    QVBoxLayout *vboxLayout;
    QLabel *labelTitle;
    QWidget *widgetThreshold;
    QHBoxLayout *hboxLayout;
    QLabel *labelThresholdHigh;
    QDoubleSpinBox *doubleSpinBoxThresholdHigh;
    QLabel *labelThresholdLow;
    QDoubleSpinBox *doubleSpinBoxThresholdLow;
    QWidget *widgetCurrentInfo;
    QHBoxLayout *horizontalLayoutCurrentInfo;
    QGroupBox *groupBoxCurrentTemperature;
    QVBoxLayout *verticalLayoutCurrentTemperature;
    QLabel *labelCurrentTemperatureValue;
    QGroupBox *groupBoxCurrentWeather;
    QVBoxLayout *verticalLayoutCurrentWeather;
    QLabel *labelCurrentWeatherValue;
    QWidget *widgetChart;
    QTableWidget *tableWidget;

    void setupUi(QWidget *RealtimeMonitorWidget)
    {
        if (RealtimeMonitorWidget->objectName().isEmpty())
            RealtimeMonitorWidget->setObjectName(QString::fromUtf8("RealtimeMonitorWidget"));
        vboxLayout = new QVBoxLayout(RealtimeMonitorWidget);
        vboxLayout->setObjectName(QString::fromUtf8("vboxLayout"));
        labelTitle = new QLabel(RealtimeMonitorWidget);
        labelTitle->setObjectName(QString::fromUtf8("labelTitle"));

        vboxLayout->addWidget(labelTitle);

        widgetThreshold = new QWidget(RealtimeMonitorWidget);
        widgetThreshold->setObjectName(QString::fromUtf8("widgetThreshold"));
        hboxLayout = new QHBoxLayout(widgetThreshold);
        hboxLayout->setObjectName(QString::fromUtf8("hboxLayout"));
        labelThresholdHigh = new QLabel(widgetThreshold);
        labelThresholdHigh->setObjectName(QString::fromUtf8("labelThresholdHigh"));

        hboxLayout->addWidget(labelThresholdHigh);

        doubleSpinBoxThresholdHigh = new QDoubleSpinBox(widgetThreshold);
        doubleSpinBoxThresholdHigh->setObjectName(QString::fromUtf8("doubleSpinBoxThresholdHigh"));
        doubleSpinBoxThresholdHigh->setMinimum(-40);
        doubleSpinBoxThresholdHigh->setMaximum(100);
        doubleSpinBoxThresholdHigh->setValue(30.000000000000000);
        doubleSpinBoxThresholdHigh->setDecimals(1);

        hboxLayout->addWidget(doubleSpinBoxThresholdHigh);

        labelThresholdLow = new QLabel(widgetThreshold);
        labelThresholdLow->setObjectName(QString::fromUtf8("labelThresholdLow"));

        hboxLayout->addWidget(labelThresholdLow);

        doubleSpinBoxThresholdLow = new QDoubleSpinBox(widgetThreshold);
        doubleSpinBoxThresholdLow->setObjectName(QString::fromUtf8("doubleSpinBoxThresholdLow"));
        doubleSpinBoxThresholdLow->setMinimum(-40);
        doubleSpinBoxThresholdLow->setMaximum(100);
        doubleSpinBoxThresholdLow->setValue(-10.000000000000000);
        doubleSpinBoxThresholdLow->setDecimals(1);

        hboxLayout->addWidget(doubleSpinBoxThresholdLow);


        vboxLayout->addWidget(widgetThreshold);

        widgetCurrentInfo = new QWidget(RealtimeMonitorWidget);
        widgetCurrentInfo->setObjectName(QString::fromUtf8("widgetCurrentInfo"));
        horizontalLayoutCurrentInfo = new QHBoxLayout(widgetCurrentInfo);
        horizontalLayoutCurrentInfo->setObjectName(QString::fromUtf8("horizontalLayoutCurrentInfo"));
        groupBoxCurrentTemperature = new QGroupBox(widgetCurrentInfo);
        groupBoxCurrentTemperature->setObjectName(QString::fromUtf8("groupBoxCurrentTemperature"));
        verticalLayoutCurrentTemperature = new QVBoxLayout(groupBoxCurrentTemperature);
        verticalLayoutCurrentTemperature->setObjectName(QString::fromUtf8("verticalLayoutCurrentTemperature"));
        labelCurrentTemperatureValue = new QLabel(groupBoxCurrentTemperature);
        labelCurrentTemperatureValue->setObjectName(QString::fromUtf8("labelCurrentTemperatureValue"));
        labelCurrentTemperatureValue->setAlignment(Qt::AlignCenter);

        verticalLayoutCurrentTemperature->addWidget(labelCurrentTemperatureValue);


        horizontalLayoutCurrentInfo->addWidget(groupBoxCurrentTemperature);

        groupBoxCurrentWeather = new QGroupBox(widgetCurrentInfo);
        groupBoxCurrentWeather->setObjectName(QString::fromUtf8("groupBoxCurrentWeather"));
        verticalLayoutCurrentWeather = new QVBoxLayout(groupBoxCurrentWeather);
        verticalLayoutCurrentWeather->setObjectName(QString::fromUtf8("verticalLayoutCurrentWeather"));
        labelCurrentWeatherValue = new QLabel(groupBoxCurrentWeather);
        labelCurrentWeatherValue->setObjectName(QString::fromUtf8("labelCurrentWeatherValue"));
        labelCurrentWeatherValue->setAlignment(Qt::AlignCenter);

        verticalLayoutCurrentWeather->addWidget(labelCurrentWeatherValue);


        horizontalLayoutCurrentInfo->addWidget(groupBoxCurrentWeather);


        vboxLayout->addWidget(widgetCurrentInfo);

        widgetChart = new QWidget(RealtimeMonitorWidget);
        widgetChart->setObjectName(QString::fromUtf8("widgetChart"));

        vboxLayout->addWidget(widgetChart);

        tableWidget = new QTableWidget(RealtimeMonitorWidget);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

        vboxLayout->addWidget(tableWidget);


        retranslateUi(RealtimeMonitorWidget);

        QMetaObject::connectSlotsByName(RealtimeMonitorWidget);
    } // setupUi

    void retranslateUi(QWidget *RealtimeMonitorWidget)
    {
        labelTitle->setText(QCoreApplication::translate("RealtimeMonitorWidget", "\345\256\236\346\227\266\347\233\221\346\265\213 - \346\270\251\345\272\246\346\233\262\347\272\277\344\270\216\351\230\210\345\200\274", nullptr));
        labelThresholdHigh->setText(QCoreApplication::translate("RealtimeMonitorWidget", "\351\253\230\346\270\251\351\230\210\345\200\274(\302\260C):", nullptr));
        labelThresholdLow->setText(QCoreApplication::translate("RealtimeMonitorWidget", "\344\275\216\346\270\251\351\230\210\345\200\274(\302\260C):", nullptr));
        groupBoxCurrentTemperature->setTitle(QCoreApplication::translate("RealtimeMonitorWidget", "\345\256\236\346\227\266\346\270\251\345\272\246", nullptr));
        labelCurrentTemperatureValue->setText(QCoreApplication::translate("RealtimeMonitorWidget", "-- \302\260C", nullptr));
        groupBoxCurrentWeather->setTitle(QCoreApplication::translate("RealtimeMonitorWidget", "\344\273\212\346\227\245\345\244\251\346\260\224", nullptr));
        labelCurrentWeatherValue->setText(QCoreApplication::translate("RealtimeMonitorWidget", "--", nullptr));
        (void)RealtimeMonitorWidget;
    } // retranslateUi

};

namespace Ui {
    class RealtimeMonitorWidget: public Ui_RealtimeMonitorWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REALTIMEMONITORWIDGET_H
