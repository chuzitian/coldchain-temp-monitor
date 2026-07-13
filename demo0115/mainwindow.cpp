#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "communication/serialportmanager.h"
#include "controllers/maincontroller.h"
#include "widgets/commconfigwidget.h"
#include "widgets/deviceinfowidget.h"
#include "widgets/realtimemonitorwidget.h"
#include "widgets/historyquerywidget.h"
#include "widgets/alarmwidget.h"
#include "widgets/reportwidget.h"
#include "widgets/usermanagementwidget.h"
#include "controllers/permissioncontroller.h"
#include "common/global.h"
#include "models/usermodel.h"
#include <QStackedWidget>
#include <QMessageBox>
#include <QMenuBar>
#include <QStatusBar>
#include <QTimer>
#include <QDateTime>
#include <QButtonGroup>
#include <QPushButton>
#include <QEvent>
#include <QHBoxLayout>

namespace {
const char *kLightThemeQss =
    "QMainWindow { background-color: #f5f6fa; color: #2c3e50; }"
    "QWidget#headerWidget { background-color: #ffffff; border-bottom: 1px solid #e0e0e0; }"
    "QWidget#sidebarWidget { background-color: #2c3e50; min-width: 200px; max-width: 320px; }"
    "QPushButton#btnComm, #btnDevice, #btnRealtime, #btnHistory, #btnAlarm, #btnReport, #btnUserManage {"
    "  text-align: left; padding: 14px 18px; font-size: 16px; color: #ecf0f1;"
    "  background: transparent; border: none; border-left: 3px solid transparent;"
    "}"
    "QPushButton#btnComm:hover, #btnDevice:hover, #btnRealtime:hover, #btnHistory:hover, #btnAlarm:hover, #btnReport:hover, #btnUserManage:hover {"
    "  background-color: #34495e; color: white;"
    "}"
    "QPushButton#btnComm:checked, #btnDevice:checked, #btnRealtime:checked, #btnHistory:checked, #btnAlarm:checked, #btnReport:checked, #btnUserManage:checked {"
    "  background-color: #3498db; border-left-color: white;"
    "}"
    "QPushButton#pushButtonTheme { padding: 4px 12px; border: 1px solid #d0d7de; border-radius: 6px; background: #ffffff; color: #2c3e50; }"
    "QPushButton#btnLogout { background-color: #e74c3c; color: white; padding: 6px 16px; border-radius: 4px; }"
    "QPushButton#btnLogout:hover { background-color: #c0392b; }"
    "QLabel#labelSystemName, QLabel#labelUserName { color: #2c3e50; }"
    "QLabel#labelDateTime { color: #7f8c8d; }"
    "QStackedWidget { background-color: #ffffff; border-radius: 4px; margin: 8px; }";

const char *kDarkThemeQss =
    "QMainWindow { background-color: #000000; color: #f3f4f6; }"
    "QWidget#headerWidget { background-color: #0a0a0a; border-bottom: 1px solid #333333; }"
    "QWidget#sidebarWidget { background-color: #000000; min-width: 200px; max-width: 320px; border-right: 1px solid #222222; }"
    "QPushButton#btnComm, #btnDevice, #btnRealtime, #btnHistory, #btnAlarm, #btnReport, #btnUserManage {"
    "  text-align: left; padding: 14px 18px; font-size: 16px; color: #dbe5f1;"
    "  background: transparent; border: none; border-left: 3px solid transparent;"
    "}"
    "QPushButton#btnComm:hover, #btnDevice:hover, #btnRealtime:hover, #btnHistory:hover, #btnAlarm:hover, #btnReport:hover, #btnUserManage:hover {"
    "  background-color: #1f2b3a; color: #ffffff;"
    "}"
    "QPushButton#btnComm:checked, #btnDevice:checked, #btnRealtime:checked, #btnHistory:checked, #btnAlarm:checked, #btnReport:checked, #btnUserManage:checked {"
    "  background-color: #2563eb; border-left-color: #ffffff;"
    "}"
    "QPushButton#pushButtonTheme { padding: 4px 12px; border: 1px solid #3a475a; border-radius: 6px; background: #151b24; color: #f3f4f6; }"
    "QPushButton#btnLogout { background-color: #dc2626; color: #ffffff; padding: 6px 16px; border-radius: 4px; }"
    "QPushButton#btnLogout:hover { background-color: #b91c1c; }"
    "QLabel#labelSystemName, QLabel#labelUserName, QLabel#labelDateTime, QLabel#labelAvatar { color: #f3f4f6; }"
    "QStackedWidget { background-color: #000000; border-radius: 4px; margin: 8px; }";
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    menuBar()->hide();
    // 彻底禁用底部状态栏（避免在窗口底部显示任何提示/文本）
    m_statusBar = statusBar();
    if (m_statusBar) {
        m_statusBar->installEventFilter(this);
        connect(m_statusBar, &QStatusBar::messageChanged, this, [this](const QString &) {
            if (!m_statusBar) return;
            m_statusBar->clearMessage();
            m_statusBar->setSizeGripEnabled(false);
            m_statusBar->setMinimumHeight(0);
            m_statusBar->setMaximumHeight(0);
            m_statusBar->hide();
        });
        m_statusBar->clearMessage();
        m_statusBar->setSizeGripEnabled(false);
        m_statusBar->setMinimumHeight(0);
        m_statusBar->setMaximumHeight(0);
        m_statusBar->hide();
    }

    ui->contentLayout->setStretch(0, 1);
    ui->contentLayout->setStretch(1, 4);
    ui->stackedWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // 兼容：Qt Designer 中该按钮的 objectName 为 btnUserManage（uic 会在 retranslateUi 里设置）
    // 同时兼容旧名称 pushButtonUserManage
    m_btnUserManage = findChild<QPushButton*>("btnUserManage");
    if (!m_btnUserManage) {
        m_btnUserManage = findChild<QPushButton*>("pushButtonUserManage");
    }

    m_serialManager = new SerialPortManager(this);

    m_mainController = new MainController(this);
    m_mainController->setSerialManager(m_serialManager);
    connect(m_mainController, &MainController::alarmTriggered, this, &MainWindow::onAlarmTriggered);

    setupStackedPages();
    setupSidebar();
    applyPermission();
    updateUserInfo();

    m_clockTimer = new QTimer(this);
    connect(m_clockTimer, &QTimer::timeout, this, &MainWindow::updateDateTime);
    updateDateTime();
    m_clockTimer->start(1000);

    connect(ui->pushButtonLogout, &QPushButton::clicked, this, &MainWindow::onLogoutClicked);

    // 兼容旧 ui：若 Designer 中没有 pushButtonTheme，则运行时动态创建并放到头像前
    QPushButton *themeBtn = findChild<QPushButton *>("pushButtonTheme");
    if (!themeBtn) {
        themeBtn = new QPushButton(tr("暗夜模式"), ui->headerWidget);
        themeBtn->setObjectName("pushButtonTheme");
        themeBtn->setCheckable(true);
        if (auto *layout = qobject_cast<QHBoxLayout *>(ui->headerWidget->layout())) {
            int avatarIndex = -1;
            for (int i = 0; i < layout->count(); ++i) {
                QWidget *w = layout->itemAt(i)->widget();
                if (w && w->objectName() == "labelAvatar") {
                    avatarIndex = i;
                    break;
                }
            }
            layout->insertWidget(avatarIndex >= 0 ? avatarIndex : layout->count() - 1, themeBtn);
        }
    }
    themeBtn->setVisible(true);
    themeBtn->setText(tr("暗夜模式"));
    themeBtn->setChecked(false);
    themeBtn->setMinimumWidth(92);
    themeBtn->setMinimumHeight(30);
    connect(themeBtn, &QPushButton::toggled, this, &MainWindow::onThemeToggled);
    applyTheme(false);
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::event(QEvent *event)
{
    // 禁止 QMainWindow 处理 StatusTip（否则会把控件的 statusTip 显示到底部状态栏）
    if (event && event->type() == QEvent::StatusTip) {
        if (m_statusBar) {
            m_statusBar->clearMessage();
            m_statusBar->hide();
        }
        return true;
    }
    return QMainWindow::event(event);
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_statusBar && m_statusBar && event) {
        switch (event->type()) {
        case QEvent::Show:
        case QEvent::Polish:
        case QEvent::LayoutRequest:
        case QEvent::Resize:
        case QEvent::StatusTip:
        case QEvent::ToolTip:
            m_statusBar->clearMessage();
            m_statusBar->setMinimumHeight(0);
            m_statusBar->setMaximumHeight(0);
            m_statusBar->hide();
            return true; // 吃掉事件，防止再次显示
        default:
            break;
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    emit closed();
    QMainWindow::closeEvent(event);
}

void MainWindow::setupStackedPages()
{
    QStackedWidget *stack = ui->stackedWidget;
    CommConfigWidget *commWidget = new CommConfigWidget(this);
    commWidget->setMainController(m_mainController);
    
    // 连接 WiFi 指令发送逻辑
    connect(m_mainController, &MainController::sendWiFiCommand, commWidget, &CommConfigWidget::sendWiFiCommand);
    
    stack->addWidget(commWidget);
    stack->addWidget(new DeviceInfoWidget(this));
    RealtimeMonitorWidget *realtimeWidget = new RealtimeMonitorWidget(this);
    realtimeWidget->setSerialManager(m_serialManager);
    stack->addWidget(realtimeWidget);
    stack->addWidget(new HistoryQueryWidget(this));
    stack->addWidget(new AlarmWidget(this));
    stack->addWidget(new ReportWidget(this));
    stack->addWidget(new UserManagementWidget(this));
    connect(this, &MainWindow::destroyed, [realtimeWidget]() { realtimeWidget->stopRefresh(); });
}

void MainWindow::setupSidebar()
{
    // 所有侧栏按钮设为可勾选，点击哪项哪项变蓝
    ui->pushButtonComm->setCheckable(true);
    ui->pushButtonDevice->setCheckable(true);
    ui->pushButtonRealtime->setCheckable(true);
    ui->pushButtonHistory->setCheckable(true);
    ui->pushButtonAlarm->setCheckable(true);
    ui->pushButtonReport->setCheckable(true);
    if (m_btnUserManage) m_btnUserManage->setCheckable(true);

    QButtonGroup *group = new QButtonGroup(this);
    group->setExclusive(true);
    group->addButton(ui->pushButtonComm);
    group->addButton(ui->pushButtonDevice);
    group->addButton(ui->pushButtonRealtime);
    group->addButton(ui->pushButtonHistory);
    group->addButton(ui->pushButtonAlarm);
    group->addButton(ui->pushButtonReport);
    if (m_btnUserManage) group->addButton(m_btnUserManage);

    connect(ui->pushButtonComm, &QPushButton::clicked, this, &MainWindow::onMenuCommConfig);
    connect(ui->pushButtonDevice, &QPushButton::clicked, this, &MainWindow::onMenuDeviceManage);
    connect(ui->pushButtonRealtime, &QPushButton::clicked, this, &MainWindow::onMenuRealtime);
    connect(ui->pushButtonHistory, &QPushButton::clicked, this, &MainWindow::onMenuHistory);
    connect(ui->pushButtonAlarm, &QPushButton::clicked, this, &MainWindow::onMenuAlarm);
    connect(ui->pushButtonReport, &QPushButton::clicked, this, &MainWindow::onMenuReport);
    if (m_btnUserManage) {
        connect(m_btnUserManage, &QPushButton::clicked, this, &MainWindow::onMenuUserManage);
    }
}

void MainWindow::applyPermission()
{
    bool admin = PermissionController::isAdmin();
    ui->pushButtonComm->setVisible(admin);
    ui->pushButtonDevice->setVisible(admin);
    if (m_btnUserManage) m_btnUserManage->setVisible(admin);
    if (!admin) {
        ui->stackedWidget->setCurrentIndex(2);
        ui->pushButtonRealtime->setChecked(true);
        ui->pushButtonComm->setChecked(false);
        ui->pushButtonDevice->setChecked(false);
    } else {
        ui->stackedWidget->setCurrentIndex(0);
        ui->pushButtonComm->setChecked(true);
    }
}

void MainWindow::updateUserInfo()
{
    if (g_currentUser) {
        ui->labelUserName->setText(g_currentUser->username);
        QString first = g_currentUser->username.left(1).toUpper();
        ui->labelAvatar->setText(first.isEmpty() ? "?" : first);
    }
}

void MainWindow::updateDateTime()
{
    QDateTime now = QDateTime::currentDateTime();
    QString weekDay = now.toString("dddd"); // 系统当前语言环境的星期
    ui->labelDateTime->setText(now.toString("yyyy-MM-dd HH:mm:ss ") + weekDay);
}

void MainWindow::onLogoutClicked()
{
    if (QMessageBox::question(this, tr("确认"), tr("确定要退出登录吗？"),
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes) {
        emit logoutRequested();
    }
}

void MainWindow::onThemeToggled(bool checked)
{
    applyTheme(checked);
}

void MainWindow::applyTheme(bool darkMode)
{
    m_darkMode = darkMode;
    QPushButton *themeBtn = findChild<QPushButton *>("pushButtonTheme");
    if (m_darkMode) {
        setStyleSheet(QString::fromUtf8(kDarkThemeQss));
        if (ui && ui->stackedWidget) {
            ui->stackedWidget->setStyleSheet(
                QStringLiteral("QStackedWidget { background-color: #000000; border-radius: 4px; margin: 8px; }"));
            for (int i = 0; i < ui->stackedWidget->count(); ++i) {
                if (QWidget *page = ui->stackedWidget->widget(i)) {
                    page->setStyleSheet(QStringLiteral(
                        "QWidget { background-color: #000000; color: #e5e7eb; }"
                        "QLabel { color: #e5e7eb; }"
                        "QLabel#labelHint { color: #9ca3af; }"
                        "QGroupBox { border: 1px solid #333333; margin-top: 10px; padding-top: 10px; }"
                        "QGroupBox::title { color: #d1d5db; subcontrol-origin: margin; left: 8px; }"
                        "QLineEdit, QPlainTextEdit, QTextEdit, QComboBox, QSpinBox, QDateEdit, QTimeEdit, QDateTimeEdit {"
                        "  background-color: #0a0a0a; color: #f3f4f6; border: 1px solid #404040; border-radius: 4px; }"
                        "QTableView, QTableWidget {"
                        "  background-color: #000000;"
                        "  alternate-background-color: #141414;"
                        "  color: #f3f4f6;"
                        "  gridline-color: #333333;"
                        "  selection-background-color: #2563eb;"
                        "  selection-color: #ffffff; }"
                        "QTableView::item, QTableWidget::item {"
                        "  background-color: #000000; color: #f3f4f6; padding: 4px; }"
                        "QTableView::item:alternate, QTableWidget::item:alternate {"
                        "  background-color: #141414; color: #f3f4f6; }"
                        "QTableView::item:selected, QTableWidget::item:selected {"
                        "  background-color: #2563eb; color: #ffffff; }"
                        "QHeaderView::section {"
                        "  background-color: #1a1a1a; color: #f3f4f6; border: 1px solid #333333; padding: 4px; }"
                        "QTableCornerButton::section {"
                        "  background-color: #1a1a1a; border: 1px solid #333333; }"
                        "QPushButton { background-color: #1f2937; color: #f3f4f6; border: 1px solid #404040; border-radius: 4px; padding: 4px 10px; }"
                        "QPushButton:hover { background-color: #374151; }"));
                }
            }
        }
        if (themeBtn) themeBtn->setText(tr("白天模式"));
    } else {
        setStyleSheet(QString::fromUtf8(kLightThemeQss));
        if (ui && ui->stackedWidget) {
            ui->stackedWidget->setStyleSheet(
                QStringLiteral("QStackedWidget { background-color: #ffffff; border-radius: 4px; margin: 8px; }"));
            for (int i = 0; i < ui->stackedWidget->count(); ++i) {
                if (QWidget *page = ui->stackedWidget->widget(i)) {
                    page->setStyleSheet(QString());
                }
            }
        }
        if (themeBtn) themeBtn->setText(tr("暗夜模式"));
    }
}

void MainWindow::onMenuCommConfig()
{
    ui->stackedWidget->setCurrentIndex(0);
    ui->pushButtonComm->setChecked(true);
}

void MainWindow::onMenuDeviceManage()
{
    ui->stackedWidget->setCurrentIndex(1);
    ui->pushButtonDevice->setChecked(true);
    qobject_cast<DeviceInfoWidget*>(ui->stackedWidget->widget(1))->refreshTable();
}

void MainWindow::onMenuRealtime()
{
    ui->stackedWidget->setCurrentIndex(2);
    ui->pushButtonRealtime->setChecked(true);
    qobject_cast<RealtimeMonitorWidget*>(ui->stackedWidget->currentWidget())->startRefresh();
}

void MainWindow::onMenuHistory()
{
    ui->stackedWidget->setCurrentIndex(3);
    ui->pushButtonHistory->setChecked(true);
}

void MainWindow::onMenuAlarm()
{
    ui->stackedWidget->setCurrentIndex(4);
    ui->pushButtonAlarm->setChecked(true);
}

void MainWindow::onMenuReport()
{
    ui->stackedWidget->setCurrentIndex(5);
    ui->pushButtonReport->setChecked(true);
}

void MainWindow::onMenuUserManage()
{
    if (!PermissionController::isAdmin()) {
        QMessageBox::warning(this, tr("无权限"), tr("仅管理员可使用用户管理功能。"));
        return;
    }
    ui->stackedWidget->setCurrentIndex(6);
    if (m_btnUserManage) m_btnUserManage->setChecked(true);
    if (auto *w = qobject_cast<UserManagementWidget*>(ui->stackedWidget->widget(6))) {
        w->refreshTable();
    }
}

void MainWindow::onAlarmTriggered(const QString &deviceId, const QString &msg)
{
    QMessageBox::warning(this, tr("报警"), tr("设备 %1: %2").arg(deviceId, msg));
}
