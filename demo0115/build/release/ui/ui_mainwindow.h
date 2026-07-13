/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *mainLayout;
    QWidget *headerWidget;
    QHBoxLayout *headerLayout;
    QLabel *labelSystemName;
    QSpacerItem *headerSpacer;
    QLabel *labelDateTime;
    QPushButton *pushButtonTheme;
    QSpacerItem *headerSpacer2;
    QLabel *labelAvatar;
    QLabel *labelUserName;
    QPushButton *pushButtonLogout;
    QWidget *contentWidget;
    QHBoxLayout *contentLayout;
    QWidget *sidebarWidget;
    QVBoxLayout *sidebarLayout;
    QPushButton *pushButtonComm;
    QPushButton *pushButtonDevice;
    QPushButton *pushButtonRealtime;
    QPushButton *pushButtonHistory;
    QPushButton *pushButtonAlarm;
    QPushButton *pushButtonReport;
    QPushButton *pushButtonUserManage;
    QSpacerItem *sidebarSpacer;
    QStackedWidget *stackedWidget;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1200, 750);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        mainLayout = new QVBoxLayout(centralwidget);
        mainLayout->setSpacing(0);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        headerWidget = new QWidget(centralwidget);
        headerWidget->setObjectName(QString::fromUtf8("headerWidget"));
        headerLayout = new QHBoxLayout(headerWidget);
        headerLayout->setObjectName(QString::fromUtf8("headerLayout"));
        labelSystemName = new QLabel(headerWidget);
        labelSystemName->setObjectName(QString::fromUtf8("labelSystemName"));

        headerLayout->addWidget(labelSystemName);

        headerSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        headerLayout->addItem(headerSpacer);

        labelDateTime = new QLabel(headerWidget);
        labelDateTime->setObjectName(QString::fromUtf8("labelDateTime"));

        headerLayout->addWidget(labelDateTime);

        pushButtonTheme = new QPushButton(headerWidget);
        pushButtonTheme->setObjectName(QString::fromUtf8("pushButtonTheme"));
        pushButtonTheme->setCheckable(true);
        pushButtonTheme->setMinimumHeight(30);

        headerLayout->addWidget(pushButtonTheme);

        headerSpacer2 = new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        headerLayout->addItem(headerSpacer2);

        labelAvatar = new QLabel(headerWidget);
        labelAvatar->setObjectName(QString::fromUtf8("labelAvatar"));
        labelAvatar->setMinimumSize(QSize(32, 32));
        labelAvatar->setMaximumSize(QSize(32, 32));

        headerLayout->addWidget(labelAvatar);

        labelUserName = new QLabel(headerWidget);
        labelUserName->setObjectName(QString::fromUtf8("labelUserName"));

        headerLayout->addWidget(labelUserName);

        pushButtonLogout = new QPushButton(headerWidget);
        pushButtonLogout->setObjectName(QString::fromUtf8("pushButtonLogout"));

        headerLayout->addWidget(pushButtonLogout);


        mainLayout->addWidget(headerWidget);

        contentWidget = new QWidget(centralwidget);
        contentWidget->setObjectName(QString::fromUtf8("contentWidget"));
        contentLayout = new QHBoxLayout(contentWidget);
        contentLayout->setSpacing(0);
        contentLayout->setObjectName(QString::fromUtf8("contentLayout"));
        sidebarWidget = new QWidget(contentWidget);
        sidebarWidget->setObjectName(QString::fromUtf8("sidebarWidget"));
        sidebarLayout = new QVBoxLayout(sidebarWidget);
        sidebarLayout->setSpacing(0);
        sidebarLayout->setObjectName(QString::fromUtf8("sidebarLayout"));
        pushButtonComm = new QPushButton(sidebarWidget);
        pushButtonComm->setObjectName(QString::fromUtf8("pushButtonComm"));

        sidebarLayout->addWidget(pushButtonComm);

        pushButtonDevice = new QPushButton(sidebarWidget);
        pushButtonDevice->setObjectName(QString::fromUtf8("pushButtonDevice"));

        sidebarLayout->addWidget(pushButtonDevice);

        pushButtonRealtime = new QPushButton(sidebarWidget);
        pushButtonRealtime->setObjectName(QString::fromUtf8("pushButtonRealtime"));

        sidebarLayout->addWidget(pushButtonRealtime);

        pushButtonHistory = new QPushButton(sidebarWidget);
        pushButtonHistory->setObjectName(QString::fromUtf8("pushButtonHistory"));

        sidebarLayout->addWidget(pushButtonHistory);

        pushButtonAlarm = new QPushButton(sidebarWidget);
        pushButtonAlarm->setObjectName(QString::fromUtf8("pushButtonAlarm"));

        sidebarLayout->addWidget(pushButtonAlarm);

        pushButtonReport = new QPushButton(sidebarWidget);
        pushButtonReport->setObjectName(QString::fromUtf8("pushButtonReport"));

        sidebarLayout->addWidget(pushButtonReport);

        pushButtonUserManage = new QPushButton(sidebarWidget);
        pushButtonUserManage->setObjectName(QString::fromUtf8("pushButtonUserManage"));
        pushButtonUserManage->setCheckable(true);

        sidebarLayout->addWidget(pushButtonUserManage);

        sidebarSpacer = new QSpacerItem(20, 40, QSizePolicy::Expanding, QSizePolicy::Minimum);

        sidebarLayout->addItem(sidebarSpacer);


        contentLayout->addWidget(sidebarWidget);

        stackedWidget = new QStackedWidget(contentWidget);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));

        contentLayout->addWidget(stackedWidget);


        mainLayout->addWidget(contentWidget);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\345\206\267\351\223\276\346\270\251\346\216\247\347\233\221\346\265\213\347\263\273\347\273\237", nullptr));
        MainWindow->setStyleSheet(QCoreApplication::translate("MainWindow", "QMainWindow { background-color: #f5f6fa; }\n"
"QWidget#headerWidget { background-color: white; border-bottom: 1px solid #e0e0e0; }\n"
"QWidget#sidebarWidget { background-color: #2c3e50; min-width: 200px; max-width: 320px; }\n"
"QPushButton#btnComm, #btnDevice, #btnRealtime, #btnHistory, #btnAlarm, #btnReport, #btnUserManage {\n"
"    text-align: left; padding: 14px 18px; font-size: 16px; color: #ecf0f1;\n"
"    background: transparent; border: none; border-left: 3px solid transparent;\n"
"}\n"
"QPushButton#btnComm:hover, #btnDevice:hover, #btnRealtime:hover, #btnHistory:hover, #btnAlarm:hover, #btnReport:hover, #btnUserManage:hover {\n"
"    background-color: #34495e; color: white;\n"
"}\n"
"QPushButton#btnComm:checked, #btnDevice:checked, #btnRealtime:checked, #btnHistory:checked, #btnAlarm:checked, #btnReport:checked, #btnUserManage:checked {\n"
"    background-color: #3498db; border-left-color: white;\n"
"}\n"
"QPushButton#btnLogout { background-color: #e74c3c; color: white; padding: 6px 16px; border-radius"
                        ": 4px; }\n"
"QPushButton#btnLogout:hover { background-color: #c0392b; }\n"
"", nullptr));
        labelSystemName->setText(QCoreApplication::translate("MainWindow", "\345\206\267\351\223\276\346\270\251\346\216\247\347\233\221\346\265\213\347\263\273\347\273\237", nullptr));
        labelSystemName->setStyleSheet(QCoreApplication::translate("MainWindow", "font-size: 18px; font-weight: bold; color: #2c3e50;", nullptr));
        labelDateTime->setText(QCoreApplication::translate("MainWindow", "2025-03-07 16:00:00", nullptr));
        labelDateTime->setStyleSheet(QCoreApplication::translate("MainWindow", "font-size: 14px; color: #7f8c8d;", nullptr));
        pushButtonTheme->setText(QCoreApplication::translate("MainWindow", "\346\232\227\345\244\234\346\250\241\345\274\217", nullptr));
        pushButtonTheme->setStyleSheet(QCoreApplication::translate("MainWindow", "padding: 4px 12px; border: 1px solid #d0d7de; border-radius: 6px; background: #ffffff; color: #2c3e50;", nullptr));
        labelAvatar->setStyleSheet(QCoreApplication::translate("MainWindow", "background-color: #3498db; border-radius: 16px; color: white; font-weight: bold;", nullptr));
        labelAvatar->setText(QCoreApplication::translate("MainWindow", "A", nullptr));
        labelUserName->setText(QCoreApplication::translate("MainWindow", "Admin", nullptr));
        labelUserName->setStyleSheet(QCoreApplication::translate("MainWindow", "font-size: 14px; color: #2c3e50;", nullptr));
        pushButtonLogout->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272\347\231\273\345\275\225", nullptr));
        pushButtonLogout->setObjectName(QCoreApplication::translate("MainWindow", "btnLogout", nullptr));
        pushButtonComm->setText(QCoreApplication::translate("MainWindow", "\351\200\232\344\277\241\351\205\215\347\275\256", nullptr));
        pushButtonComm->setObjectName(QCoreApplication::translate("MainWindow", "btnComm", nullptr));
        pushButtonDevice->setText(QCoreApplication::translate("MainWindow", "\350\256\276\345\244\207\347\256\241\347\220\206", nullptr));
        pushButtonDevice->setObjectName(QCoreApplication::translate("MainWindow", "btnDevice", nullptr));
        pushButtonRealtime->setText(QCoreApplication::translate("MainWindow", "\345\256\236\346\227\266\347\233\221\346\216\247", nullptr));
        pushButtonRealtime->setObjectName(QCoreApplication::translate("MainWindow", "btnRealtime", nullptr));
        pushButtonHistory->setText(QCoreApplication::translate("MainWindow", "\345\216\206\345\217\262\346\237\245\350\257\242", nullptr));
        pushButtonHistory->setObjectName(QCoreApplication::translate("MainWindow", "btnHistory", nullptr));
        pushButtonAlarm->setText(QCoreApplication::translate("MainWindow", "\346\212\245\350\255\246\350\256\260\345\275\225", nullptr));
        pushButtonAlarm->setObjectName(QCoreApplication::translate("MainWindow", "btnAlarm", nullptr));
        pushButtonReport->setText(QCoreApplication::translate("MainWindow", "\346\212\245\350\241\250\347\273\237\350\256\241", nullptr));
        pushButtonReport->setObjectName(QCoreApplication::translate("MainWindow", "btnReport", nullptr));
        pushButtonUserManage->setText(QCoreApplication::translate("MainWindow", "\347\224\250\346\210\267\347\256\241\347\220\206", nullptr));
        pushButtonUserManage->setObjectName(QCoreApplication::translate("MainWindow", "btnUserManage", nullptr));
        stackedWidget->setStyleSheet(QCoreApplication::translate("MainWindow", "QStackedWidget { background-color: white; border-radius: 4px; margin: 8px; }", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
