/********************************************************************************
** Form generated from reading UI file 'commconfigwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_COMMCONFIGWIDGET_H
#define UI_COMMCONFIGWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSizePolicy>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CommConfigWidget
{
public:
    QVBoxLayout *mainLayout;
    QLabel *labelMqttTitle;
    QWidget *widgetLogHeader;
    QHBoxLayout *horizontalLayoutLogHeader;
    QLabel *labelLogTitle;
    QSpacerItem *horizontalSpacerLog;
    QPushButton *pushButtonClearLog;
    QPlainTextEdit *plainTextLog;

    void setupUi(QWidget *CommConfigWidget)
    {
        if (CommConfigWidget->objectName().isEmpty())
            CommConfigWidget->setObjectName(QString::fromUtf8("CommConfigWidget"));
        CommConfigWidget->resize(583, 598);
        mainLayout = new QVBoxLayout(CommConfigWidget);
        mainLayout->setSpacing(12);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(24, 20, 24, 20);
        labelMqttTitle = new QLabel(CommConfigWidget);
        labelMqttTitle->setObjectName(QString::fromUtf8("labelMqttTitle"));
        labelMqttTitle->setStyleSheet(QString::fromUtf8("font-size: 20px; font-weight: bold;"));

        mainLayout->addWidget(labelMqttTitle);

        widgetLogHeader = new QWidget(CommConfigWidget);
        widgetLogHeader->setObjectName(QString::fromUtf8("widgetLogHeader"));
        horizontalLayoutLogHeader = new QHBoxLayout(widgetLogHeader);
        horizontalLayoutLogHeader->setSpacing(8);
        horizontalLayoutLogHeader->setObjectName(QString::fromUtf8("horizontalLayoutLogHeader"));
        horizontalLayoutLogHeader->setContentsMargins(0, 0, 0, 0);
        labelLogTitle = new QLabel(widgetLogHeader);
        labelLogTitle->setObjectName(QString::fromUtf8("labelLogTitle"));
        labelLogTitle->setStyleSheet(QString::fromUtf8("font-size: 13px; font-weight: bold; color: #34495e; margin-top: 4px;"));

        horizontalLayoutLogHeader->addWidget(labelLogTitle);

        horizontalSpacerLog = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayoutLogHeader->addItem(horizontalSpacerLog);

        pushButtonClearLog = new QPushButton(widgetLogHeader);
        pushButtonClearLog->setObjectName(QString::fromUtf8("pushButtonClearLog"));

        horizontalLayoutLogHeader->addWidget(pushButtonClearLog);


        mainLayout->addWidget(widgetLogHeader);

        plainTextLog = new QPlainTextEdit(CommConfigWidget);
        plainTextLog->setObjectName(QString::fromUtf8("plainTextLog"));
        plainTextLog->setStyleSheet(QString::fromUtf8("QPlainTextEdit#plainTextLog {\n"
"    background: #f0f3f7;\n"
"    border: 1px solid #c0c6d0;\n"
"    border-radius: 4px;\n"
"    font-size: 12px;\n"
"}"));
        plainTextLog->setReadOnly(true);

        mainLayout->addWidget(plainTextLog);


        retranslateUi(CommConfigWidget);

        QMetaObject::connectSlotsByName(CommConfigWidget);
    } // setupUi

    void retranslateUi(QWidget *CommConfigWidget)
    {
        labelMqttTitle->setText(QCoreApplication::translate("CommConfigWidget", "MQTT \xe9\x80\x9a\xe4\xbf\xa1\xe9\x85\x8d\xe7\xbd\xae", nullptr));
        labelLogTitle->setText(QCoreApplication::translate("CommConfigWidget", "\xe8\xbf\x9e\xe6\x8e\xa5\xe6\x97\xa5\xe5\xbf\x97", nullptr));
        pushButtonClearLog->setText(QCoreApplication::translate("CommConfigWidget", "\xe6\xb8\x85\xe7\xa9\xba", nullptr));
        plainTextLog->setPlainText(QCoreApplication::translate("CommConfigWidget", "\xe8\xbf\x9e\xe6\x8e\xa5\xe6\x97\xa5\xe5\xbf\x97\xef\xbc\x9aMQTT / HTTP \xe8\xbf\x9e\xe6\x8e\xa5\xe8\xbf\x87\xe7\xa8\x8b\xe4\xb8\x8e\xe9\x94\x99\xe8\xaf\xaf\xe4\xbf\xa1\xe6\x81\xaf\xe3\x80\x82", nullptr));
        (void)CommConfigWidget;
    } // retranslateUi

};

namespace Ui {
    class CommConfigWidget: public Ui_CommConfigWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_COMMCONFIGWIDGET_H
