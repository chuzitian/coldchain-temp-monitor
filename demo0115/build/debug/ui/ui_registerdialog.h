/********************************************************************************
** Form generated from reading UI file 'registerdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REGISTERDIALOG_H
#define UI_REGISTERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_RegisterDialog
{
public:
    QVBoxLayout *vboxLayout;
    QFormLayout *formLayout;
    QLabel *labelUser;
    QLineEdit *lineEditUsername;
    QLabel *labelRole;
    QComboBox *comboBoxRole;
    QLabel *labelPwd;
    QLineEdit *lineEditPassword;
    QLabel *labelConfirm;
    QLineEdit *lineEditConfirm;
    QHBoxLayout *hboxLayout;
    QPushButton *pushButtonRegister;
    QPushButton *pushButtonCancel;

    void setupUi(QDialog *RegisterDialog)
    {
        if (RegisterDialog->objectName().isEmpty())
            RegisterDialog->setObjectName(QString::fromUtf8("RegisterDialog"));
        RegisterDialog->resize(380, 260);
        RegisterDialog->setMinimumSize(QSize(380, 260));
        vboxLayout = new QVBoxLayout(RegisterDialog);
        vboxLayout->setObjectName(QString::fromUtf8("vboxLayout"));
        formLayout = new QFormLayout();
        formLayout->setObjectName(QString::fromUtf8("formLayout"));
        labelUser = new QLabel(RegisterDialog);
        labelUser->setObjectName(QString::fromUtf8("labelUser"));

        formLayout->setWidget(0, QFormLayout::LabelRole, labelUser);

        lineEditUsername = new QLineEdit(RegisterDialog);
        lineEditUsername->setObjectName(QString::fromUtf8("lineEditUsername"));

        formLayout->setWidget(0, QFormLayout::FieldRole, lineEditUsername);

        labelRole = new QLabel(RegisterDialog);
        labelRole->setObjectName(QString::fromUtf8("labelRole"));

        formLayout->setWidget(1, QFormLayout::LabelRole, labelRole);

        comboBoxRole = new QComboBox(RegisterDialog);
        comboBoxRole->setObjectName(QString::fromUtf8("comboBoxRole"));

        formLayout->setWidget(1, QFormLayout::FieldRole, comboBoxRole);

        labelPwd = new QLabel(RegisterDialog);
        labelPwd->setObjectName(QString::fromUtf8("labelPwd"));

        formLayout->setWidget(2, QFormLayout::LabelRole, labelPwd);

        lineEditPassword = new QLineEdit(RegisterDialog);
        lineEditPassword->setObjectName(QString::fromUtf8("lineEditPassword"));

        formLayout->setWidget(2, QFormLayout::FieldRole, lineEditPassword);

        labelConfirm = new QLabel(RegisterDialog);
        labelConfirm->setObjectName(QString::fromUtf8("labelConfirm"));

        formLayout->setWidget(3, QFormLayout::LabelRole, labelConfirm);

        lineEditConfirm = new QLineEdit(RegisterDialog);
        lineEditConfirm->setObjectName(QString::fromUtf8("lineEditConfirm"));

        formLayout->setWidget(3, QFormLayout::FieldRole, lineEditConfirm);


        vboxLayout->addLayout(formLayout);

        hboxLayout = new QHBoxLayout();
        hboxLayout->setObjectName(QString::fromUtf8("hboxLayout"));
        pushButtonRegister = new QPushButton(RegisterDialog);
        pushButtonRegister->setObjectName(QString::fromUtf8("pushButtonRegister"));

        hboxLayout->addWidget(pushButtonRegister);

        pushButtonCancel = new QPushButton(RegisterDialog);
        pushButtonCancel->setObjectName(QString::fromUtf8("pushButtonCancel"));

        hboxLayout->addWidget(pushButtonCancel);


        vboxLayout->addLayout(hboxLayout);


        retranslateUi(RegisterDialog);

        QMetaObject::connectSlotsByName(RegisterDialog);
    } // setupUi

    void retranslateUi(QDialog *RegisterDialog)
    {
        RegisterDialog->setWindowTitle(QCoreApplication::translate("RegisterDialog", "\347\224\250\346\210\267\346\263\250\345\206\214", nullptr));
        labelUser->setText(QCoreApplication::translate("RegisterDialog", "\347\224\250\346\210\267\345\220\215:", nullptr));
        lineEditUsername->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "\350\257\267\350\276\223\345\205\245\347\224\250\346\210\267\345\220\215", nullptr));
        labelRole->setText(QCoreApplication::translate("RegisterDialog", "\350\247\222\350\211\262:", nullptr));
        labelPwd->setText(QCoreApplication::translate("RegisterDialog", "\345\257\206\347\240\201:", nullptr));
        lineEditPassword->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "\344\270\215\345\260\221\344\272\2166\344\275\215", nullptr));
        labelConfirm->setText(QCoreApplication::translate("RegisterDialog", "\347\241\256\350\256\244\345\257\206\347\240\201:", nullptr));
        lineEditConfirm->setPlaceholderText(QCoreApplication::translate("RegisterDialog", "\345\206\215\346\254\241\350\276\223\345\205\245\345\257\206\347\240\201", nullptr));
        pushButtonRegister->setText(QCoreApplication::translate("RegisterDialog", "\346\263\250\345\206\214", nullptr));
        pushButtonCancel->setText(QCoreApplication::translate("RegisterDialog", "\345\217\226\346\266\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RegisterDialog: public Ui_RegisterDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REGISTERDIALOG_H
