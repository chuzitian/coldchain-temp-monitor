#include "registerdialog.h"
#include "ui_registerdialog.h"
#include "database/databasemanager.h"
#include "common/utils.h"
#include "common/constants.h"
#include <QMessageBox>
#include <QPushButton>

RegisterDialog::RegisterDialog(bool allowAdminRole, QWidget *parent) : QDialog(parent), ui(new Ui::RegisterDialog)
{
    ui->setupUi(this);
    setWindowTitle(tr("用户注册"));
    ui->comboBoxRole->addItem(tr("普通用户"), static_cast<int>(UserRole::Normal));
    ui->comboBoxRole->addItem(tr("管理员"), static_cast<int>(UserRole::Admin));
    if (!allowAdminRole) {
        ui->comboBoxRole->setCurrentIndex(0);
        ui->comboBoxRole->setEnabled(false);
        ui->comboBoxRole->setToolTip(tr("仅管理员模式下可注册管理员账号"));
    }
    ui->lineEditUsername->setPlaceholderText(tr("请输入用户名"));
    ui->lineEditPassword->setPlaceholderText(tr("不少于6位"));
    ui->lineEditConfirm->setPlaceholderText(tr("再次输入密码"));
    connect(ui->pushButtonRegister, &QPushButton::clicked, this, &RegisterDialog::onRegisterClicked);
    connect(ui->pushButtonCancel, &QPushButton::clicked, this, &QDialog::reject);
}

RegisterDialog::~RegisterDialog() { delete ui; }

void RegisterDialog::onRegisterClicked()
{
    QString username = ui->lineEditUsername->text().trimmed();
    QString password = ui->lineEditPassword->text();
    QString confirm = ui->lineEditConfirm->text();
    if (username.isEmpty()) {
        QMessageBox::warning(this, tr("提示"), tr("请输入用户名"));
        return;
    }
    if (password.isEmpty()) {
        QMessageBox::warning(this, tr("提示"), tr("请输入密码"));
        return;
    }
    if (password != confirm) {
        QMessageBox::warning(this, tr("提示"), tr("两次输入的密码不一致"));
        return;
    }
    if (password.length() < 6) {
        QMessageBox::warning(this, tr("提示"), tr("密码长度不能少于6位"));
        return;
    }
    UserRole role = static_cast<UserRole>(ui->comboBoxRole->currentData().toInt());
    QString passwordHash = hashPassword(password);
    if (!DatabaseManager::instance()->addUser(username, passwordHash, role)) {
        QMessageBox::warning(this, tr("注册失败"), tr("该用户名已被使用，请换一个"));
        return;
    }
    QMessageBox::information(this, tr("注册成功"), tr("注册成功，请使用新账号登录。"));
    accept();
}
