#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QCloseEvent>

namespace Ui { class MainWindow; }

class SerialPortManager;
class MainController;
class QTimer;
class QStatusBar;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void logoutRequested();
    void closed();

private slots:
    void onThemeToggled(bool checked);
    void onMenuCommConfig();
    void onMenuDeviceManage();
    void onMenuRealtime();
    void onMenuHistory();
    void onMenuAlarm();
    void onMenuReport();
    void onMenuUserManage();
    void onAlarmTriggered(const QString &deviceId, const QString &msg);
    void onLogoutClicked();
    void updateDateTime();

protected:
    void closeEvent(QCloseEvent *event) override;
    bool event(QEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void applyTheme(bool darkMode);
    void setupStackedPages();
    void setupSidebar();
    void applyPermission();
    void updateUserInfo();

    Ui::MainWindow *ui;
    SerialPortManager *m_serialManager = nullptr;
    MainController *m_mainController = nullptr;
    QTimer *m_clockTimer = nullptr;
    QStatusBar *m_statusBar = nullptr;
    QPushButton *m_btnUserManage = nullptr;
    bool m_darkMode = false;
};

#endif // MAINWINDOW_H
