#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QDialog>
#include <QPixmap>
#include "models/usermodel.h"

namespace Ui { class LoginWidget; }

/** @file loginwidget.h 登录对话框：账号密码验证，获取用户角色 */

class LoginWidget : public QDialog
{
    Q_OBJECT
public:
    explicit LoginWidget(QWidget *parent = nullptr);
    ~LoginWidget();
    UserModel loggedUser() const { return m_user; }
    QString enteredPassword() const { return m_plainPassword; }

protected:
    void showEvent(QShowEvent *e) override;
    void paintEvent(QPaintEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;

private slots:
    void onLoginClicked();
    void onRegisterClicked();
    void updateRoleButtonStyle();
    void applyRoleSelection(bool isAdmin);
    void loadLoginSettings();
    void saveLoginSettings(const UserModel &user);

private:
    void updateTitleFonts();

    Ui::LoginWidget *ui;
    UserModel m_user;
    bool m_isAdminSelected = true;
    QPixmap m_backgroundPixmap;
    QString m_plainPassword;
};

#endif // LOGINWIDGET_H
