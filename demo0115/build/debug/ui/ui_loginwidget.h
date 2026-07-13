/********************************************************************************
** Form generated from reading UI file 'loginwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINWIDGET_H
#define UI_LOGINWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LoginWidget
{
public:
    QHBoxLayout *mainLayout;
    QWidget *leftPanel;
    QVBoxLayout *leftPanelLayout;
    QSpacerItem *leftTopSpacer;
    QLabel *labelTitleCn;
    QLabel *labelTitleEn;
    QSpacerItem *leftBottomSpacer;
    QFrame *frameLogin;
    QVBoxLayout *formLayout;
    QLabel *labelWelcome;
    QSpacerItem *spacer1;
    QHBoxLayout *roleLayout;
    QPushButton *pushButtonAdmin;
    QPushButton *pushButtonUser;
    QLabel *labelRoleHint;
    QHBoxLayout *rowAccount;
    QLabel *iconAccount;
    QLineEdit *lineEditUsername;
    QHBoxLayout *rowPassword;
    QLabel *iconPassword;
    QHBoxLayout *passwordLayout;
    QLineEdit *lineEditPassword;
    QPushButton *pushButtonShowPassword;
    QCheckBox *checkBoxAutoLogin;
    QPushButton *pushButtonLogin;
    QHBoxLayout *registerLayout;
    QLabel *labelNoAccount;
    QPushButton *pushButtonRegister;
    QSpacerItem *rightSpacer;

    void setupUi(QDialog *LoginWidget)
    {
        if (LoginWidget->objectName().isEmpty())
            LoginWidget->setObjectName(QString::fromUtf8("LoginWidget"));
        LoginWidget->resize(1024, 640);
        mainLayout = new QHBoxLayout(LoginWidget);
        mainLayout->setSpacing(0);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(0, 0, 0, 0);
        leftPanel = new QWidget(LoginWidget);
        leftPanel->setObjectName(QString::fromUtf8("leftPanel"));
        leftPanelLayout = new QVBoxLayout(leftPanel);
        leftPanelLayout->setObjectName(QString::fromUtf8("leftPanelLayout"));
        leftPanelLayout->setContentsMargins(60, 40, 40, 40);
        leftTopSpacer = new QSpacerItem(20, 10, QSizePolicy::Minimum, QSizePolicy::Expanding);

        leftPanelLayout->addItem(leftTopSpacer);

        labelTitleCn = new QLabel(leftPanel);
        labelTitleCn->setObjectName(QString::fromUtf8("labelTitleCn"));

        leftPanelLayout->addWidget(labelTitleCn);

        labelTitleEn = new QLabel(leftPanel);
        labelTitleEn->setObjectName(QString::fromUtf8("labelTitleEn"));

        leftPanelLayout->addWidget(labelTitleEn);

        leftBottomSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        leftPanelLayout->addItem(leftBottomSpacer);


        mainLayout->addWidget(leftPanel);

        frameLogin = new QFrame(LoginWidget);
        frameLogin->setObjectName(QString::fromUtf8("frameLogin"));
        frameLogin->setMinimumSize(QSize(340, 0));
        frameLogin->setMaximumSize(QSize(420, 16777215));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(frameLogin->sizePolicy().hasHeightForWidth());
        frameLogin->setSizePolicy(sizePolicy);
        frameLogin->setFrameShape(QFrame::NoFrame);
        formLayout = new QVBoxLayout(frameLogin);
        formLayout->setSpacing(0);
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        labelWelcome = new QLabel(frameLogin);
        labelWelcome->setObjectName(QString::fromUtf8("labelWelcome"));

        formLayout->addWidget(labelWelcome);

        spacer1 = new QSpacerItem(20, 16, QSizePolicy::Expanding, QSizePolicy::Minimum);

        formLayout->addItem(spacer1);

        roleLayout = new QHBoxLayout();
        roleLayout->setSpacing(0);
        roleLayout->setObjectName(QString::fromUtf8("roleLayout"));
        pushButtonAdmin = new QPushButton(frameLogin);
        pushButtonAdmin->setObjectName(QString::fromUtf8("pushButtonAdmin"));

        roleLayout->addWidget(pushButtonAdmin);

        pushButtonUser = new QPushButton(frameLogin);
        pushButtonUser->setObjectName(QString::fromUtf8("pushButtonUser"));

        roleLayout->addWidget(pushButtonUser);


        formLayout->addLayout(roleLayout);

        labelRoleHint = new QLabel(frameLogin);
        labelRoleHint->setObjectName(QString::fromUtf8("labelRoleHint"));

        formLayout->addWidget(labelRoleHint);

        rowAccount = new QHBoxLayout();
        rowAccount->setSpacing(0);
        rowAccount->setObjectName(QString::fromUtf8("rowAccount"));
        iconAccount = new QLabel(frameLogin);
        iconAccount->setObjectName(QString::fromUtf8("iconAccount"));
        iconAccount->setMinimumSize(QSize(44, 44));
        iconAccount->setMaximumSize(QSize(44, 44));

        rowAccount->addWidget(iconAccount);

        lineEditUsername = new QLineEdit(frameLogin);
        lineEditUsername->setObjectName(QString::fromUtf8("lineEditUsername"));

        rowAccount->addWidget(lineEditUsername);


        formLayout->addLayout(rowAccount);

        rowPassword = new QHBoxLayout();
        rowPassword->setSpacing(0);
        rowPassword->setObjectName(QString::fromUtf8("rowPassword"));
        iconPassword = new QLabel(frameLogin);
        iconPassword->setObjectName(QString::fromUtf8("iconPassword"));
        iconPassword->setMinimumSize(QSize(44, 44));
        iconPassword->setMaximumSize(QSize(44, 44));

        rowPassword->addWidget(iconPassword);

        passwordLayout = new QHBoxLayout();
        passwordLayout->setObjectName(QString::fromUtf8("passwordLayout"));
        lineEditPassword = new QLineEdit(frameLogin);
        lineEditPassword->setObjectName(QString::fromUtf8("lineEditPassword"));

        passwordLayout->addWidget(lineEditPassword);

        pushButtonShowPassword = new QPushButton(frameLogin);
        pushButtonShowPassword->setObjectName(QString::fromUtf8("pushButtonShowPassword"));
        pushButtonShowPassword->setMinimumSize(QSize(44, 44));
        pushButtonShowPassword->setMaximumSize(QSize(44, 44));

        passwordLayout->addWidget(pushButtonShowPassword);


        rowPassword->addLayout(passwordLayout);


        formLayout->addLayout(rowPassword);

        checkBoxAutoLogin = new QCheckBox(frameLogin);
        checkBoxAutoLogin->setObjectName(QString::fromUtf8("checkBoxAutoLogin"));

        formLayout->addWidget(checkBoxAutoLogin);

        pushButtonLogin = new QPushButton(frameLogin);
        pushButtonLogin->setObjectName(QString::fromUtf8("pushButtonLogin"));

        formLayout->addWidget(pushButtonLogin);

        registerLayout = new QHBoxLayout();
        registerLayout->setSpacing(0);
        registerLayout->setObjectName(QString::fromUtf8("registerLayout"));
        labelNoAccount = new QLabel(frameLogin);
        labelNoAccount->setObjectName(QString::fromUtf8("labelNoAccount"));

        registerLayout->addWidget(labelNoAccount);

        pushButtonRegister = new QPushButton(frameLogin);
        pushButtonRegister->setObjectName(QString::fromUtf8("pushButtonRegister"));

        registerLayout->addWidget(pushButtonRegister);


        formLayout->addLayout(registerLayout);


        mainLayout->addWidget(frameLogin);

        rightSpacer = new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        mainLayout->addItem(rightSpacer);


        retranslateUi(LoginWidget);

        QMetaObject::connectSlotsByName(LoginWidget);
    } // setupUi

    void retranslateUi(QDialog *LoginWidget)
    {
        LoginWidget->setWindowTitle(QCoreApplication::translate("LoginWidget", "\347\231\273\345\275\225", nullptr));
        LoginWidget->setStyleSheet(QCoreApplication::translate("LoginWidget", "QDialog#LoginWidget { background: transparent; }", nullptr));
        leftPanel->setStyleSheet(QCoreApplication::translate("LoginWidget", "QWidget#leftPanel { background: transparent; }", nullptr));
        labelTitleCn->setText(QCoreApplication::translate("LoginWidget", "\345\206\267\351\223\276\346\270\251\346\216\247\346\243\200\346\265\213\347\263\273\347\273\237", nullptr));
        labelTitleCn->setStyleSheet(QCoreApplication::translate("LoginWidget", "QLabel#labelTitleCn { font-weight: bold; color: #000000; }", nullptr));
        labelTitleEn->setText(QCoreApplication::translate("LoginWidget", "Cold Chain Temperature Monitoring System", nullptr));
        labelTitleEn->setStyleSheet(QCoreApplication::translate("LoginWidget", "QLabel#labelTitleEn { color: #000000; }", nullptr));
        frameLogin->setStyleSheet(QCoreApplication::translate("LoginWidget", "QFrame#frameLogin { background: transparent; padding: 24px 20px; }", nullptr));
        labelWelcome->setText(QCoreApplication::translate("LoginWidget", "\346\254\242\350\277\216\347\231\273\345\275\225", nullptr));
        labelWelcome->setStyleSheet(QCoreApplication::translate("LoginWidget", "font-size: 24px; font-weight: bold; color: #333;", nullptr));
        pushButtonAdmin->setText(QCoreApplication::translate("LoginWidget", "\347\256\241\347\220\206\345\221\230", nullptr));
        pushButtonUser->setText(QCoreApplication::translate("LoginWidget", "\347\224\250\346\210\267", nullptr));
        labelRoleHint->setText(QCoreApplication::translate("LoginWidget", "\345\275\223\345\211\215\347\231\273\345\275\225\346\250\241\345\274\217\357\274\232\347\256\241\347\220\206\345\221\230\357\274\210\346\211\200\346\234\211\346\235\203\351\231\220\357\274\211", nullptr));
        labelRoleHint->setStyleSheet(QCoreApplication::translate("LoginWidget", "font-size: 12px; color: #888;", nullptr));
        iconAccount->setStyleSheet(QCoreApplication::translate("LoginWidget", "background-color: #f0f4f8; border-radius: 6px; font-size: 22px;", nullptr));
        iconAccount->setText(QCoreApplication::translate("LoginWidget", "\360\237\221\244", nullptr));
        lineEditUsername->setPlaceholderText(QCoreApplication::translate("LoginWidget", "\350\257\267\350\276\223\345\205\245\350\264\246\346\210\267", nullptr));
        lineEditUsername->setStyleSheet(QCoreApplication::translate("LoginWidget", "padding: 8px 12px; font-size: 14px; border: 1px solid #e0e0e0; border-radius: 6px;", nullptr));
        iconPassword->setStyleSheet(QCoreApplication::translate("LoginWidget", "background-color: #f0f4f8; border-radius: 6px; font-size: 22px;", nullptr));
        iconPassword->setText(QCoreApplication::translate("LoginWidget", "\360\237\224\221", nullptr));
        lineEditPassword->setPlaceholderText(QCoreApplication::translate("LoginWidget", "\350\257\267\350\276\223\345\205\245\345\257\206\347\240\201", nullptr));
        lineEditPassword->setStyleSheet(QCoreApplication::translate("LoginWidget", "padding: 8px 12px; font-size: 14px; border: 1px solid #e0e0e0; border-radius: 6px;", nullptr));
        pushButtonShowPassword->setText(QCoreApplication::translate("LoginWidget", "\360\237\221\201", nullptr));
#if QT_CONFIG(tooltip)
        pushButtonShowPassword->setToolTip(QCoreApplication::translate("LoginWidget", "\347\202\271\345\207\273\346\230\276\347\244\272/\351\232\220\350\227\217\345\257\206\347\240\201", nullptr));
#endif // QT_CONFIG(tooltip)
        pushButtonShowPassword->setStyleSheet(QCoreApplication::translate("LoginWidget", "QPushButton { background: #f0f4f8; border: 1px solid #e0e0e0; border-radius: 6px; font-size: 18px; } QPushButton:hover { background: #e0e8f0; } QPushButton:checked { background: #d0d8e0; }", nullptr));
        checkBoxAutoLogin->setText(QCoreApplication::translate("LoginWidget", "\350\207\252\345\212\250\347\231\273\345\275\225", nullptr));
        pushButtonLogin->setText(QCoreApplication::translate("LoginWidget", "\347\231\273\345\275\225", nullptr));
        pushButtonLogin->setStyleSheet(QCoreApplication::translate("LoginWidget", "QPushButton { background-color: #4a90d9; color: white; font-size: 16px; font-weight: bold; border-radius: 6px; } QPushButton:hover { background-color: #357abd; } QPushButton:pressed { background-color: #2a6a9d; }", nullptr));
        labelNoAccount->setText(QCoreApplication::translate("LoginWidget", "\346\262\241\346\234\211\350\264\246\345\217\267\357\274\237", nullptr));
        pushButtonRegister->setText(QCoreApplication::translate("LoginWidget", "\347\253\213\345\215\263\346\263\250\345\206\214", nullptr));
        pushButtonRegister->setStyleSheet(QCoreApplication::translate("LoginWidget", "QPushButton { color: #4a90d9; font-size: 13px; } QPushButton:hover { color: #357abd; text-decoration: underline; }", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginWidget: public Ui_LoginWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINWIDGET_H
