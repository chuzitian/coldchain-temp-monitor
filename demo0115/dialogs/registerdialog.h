#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

#include <QDialog>

namespace Ui { class RegisterDialog; }

/** @file registerdialog.h 用户注册对话框 */

class RegisterDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RegisterDialog(bool allowAdminRole, QWidget *parent = nullptr);
    ~RegisterDialog();

private slots:
    void onRegisterClicked();

private:
    Ui::RegisterDialog *ui;
};

#endif // REGISTERDIALOG_H
