#ifndef USERMANAGEMENTWIDGET_H
#define USERMANAGEMENTWIDGET_H

#include <QWidget>

namespace Ui { class UserManagementWidget; }

class UserManagementWidget : public QWidget
{
    Q_OBJECT
public:
    explicit UserManagementWidget(QWidget *parent = nullptr);
    ~UserManagementWidget();

public slots:
    void refreshTable();

private slots:
    void onDeleteClicked();
    void onToggleBlacklistClicked();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    int currentSelectedUserId() const;
    void updateActionButtonsEnabled();
    void updateFonts();

    Ui::UserManagementWidget *ui;
};

#endif // USERMANAGEMENTWIDGET_H

