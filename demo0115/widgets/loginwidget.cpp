#include "loginwidget.h"
#include "ui_loginwidget.h"
#include "dialogs/registerdialog.h"
#include "database/databasemanager.h"
#include "common/utils.h"
#include "common/constants.h"
#include <QMessageBox>
#include <QPushButton>
#include <QShowEvent>
#include <QPixmap>
#include <QFile>
#include <QCoreApplication>
#include <QDir>
#include <QImage>
#include <QPainter>
#include <QSizePolicy>
#include <QSettings>
#include <QResizeEvent>

LoginWidget::LoginWidget(QWidget *parent) : QDialog(parent), ui(new Ui::LoginWidget)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

    auto loadPix = [](const QString &res, const QStringList &filePaths) -> QPixmap {
        QPixmap p;
        QImage imgRes(res);
        if (!imgRes.isNull())
            p = QPixmap::fromImage(imgRes);
        else
            p = QPixmap(res);
        if (p.isNull()) {
            for (const QString &path : filePaths) {
                if (QFile::exists(path)) {
                    QImage img(path);
                    if (!img.isNull()) {
                        p = QPixmap::fromImage(img);
                        break;
                    }
                    p.load(path);
                    if (!p.isNull())
                        break;
                }
            }
        }
        return p;
    };
    QString appDir = QCoreApplication::applicationDirPath();
    QString curDir = QDir::currentPath();
    QString base0 = appDir + "/images";
    QString base1 = QDir::cleanPath(appDir + "/../resources/images");
    QString base2 = QDir::cleanPath(appDir + "/../../resources/images");
    QString base3 = QDir::cleanPath(curDir + "/resources/images");
    QStringList userPaths = {
        base0 + "/PixPin_2026-03-08_21-12-38.png",
        base1 + "/PixPin_2026-03-08_21-12-38.png",
        base2 + "/PixPin_2026-03-08_21-12-38.png",
        base3 + "/PixPin_2026-03-08_21-12-38.png",
        "D:/QtProjects/demo0115/resources/images/PixPin_2026-03-08_21-12-38.png"
    };
    QStringList keyPaths = {
        base0 + "/PixPin_2026-03-08_21-11-09.png",
        base1 + "/PixPin_2026-03-08_21-11-09.png",
        base2 + "/PixPin_2026-03-08_21-11-09.png",
        base3 + "/PixPin_2026-03-08_21-11-09.png",
        "D:/QtProjects/demo0115/resources/images/PixPin_2026-03-08_21-11-09.png"
    };

    // 加载登录背景图（整张大图）
    QStringList bgPaths = {
        ":/images/63036c462375ad17866f216d.png",
        base0 + "/63036c462375ad17866f216d.png",
        base1 + "/63036c462375ad17866f216d.png",
        base2 + "/63036c462375ad17866f216d.png",
        base3 + "/63036c462375ad17866f216d.png",
        "D:/QtProjects/demo0115/resources/images/63036c462375ad17866f216d.png"
    };
    for (const QString &p : bgPaths) {
        QPixmap tmp = loadPix(p, {});
        if (!tmp.isNull()) {
            m_backgroundPixmap = tmp;
            break;
        }
    }

    const int iconSize = 44;
    ui->iconAccount->setFixedSize(iconSize, iconSize);
    ui->iconAccount->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->iconPassword->setFixedSize(iconSize, iconSize);
    ui->iconPassword->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    ui->rowAccount->setStretch(0, 0);
    ui->rowAccount->setStretch(1, 1);
    ui->rowPassword->setStretch(0, 0);
    ui->rowPassword->setStretch(1, 1);
    ui->passwordLayout->setStretch(0, 1);
    ui->passwordLayout->setStretch(1, 0);
    ui->passwordLayout->setSpacing(4);
    QString baseStyle = "background-color: #f0f4f8; border-radius: 6px;";
    QString userRes = ":/images/PixPin_2026-03-08_21-12-38.png";
    QString keyRes = ":/images/PixPin_2026-03-08_21-11-09.png";
    auto makeIconPixmap = [iconSize](const QPixmap &src) -> QPixmap {
        if (src.isNull()) return QPixmap();
        QPixmap scaled = src.scaled(iconSize, iconSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        int x = qMax(0, (scaled.width() - iconSize) / 2);
        int y = qMax(0, (scaled.height() - iconSize) / 2);
        return scaled.copy(x, y, iconSize, iconSize);
    };
    QPixmap userPix = loadPix(userRes, userPaths);
    QPixmap keyPix = loadPix(keyRes, keyPaths);
    if (!userPix.isNull()) {
        ui->iconAccount->setText("");
        ui->iconAccount->setPixmap(makeIconPixmap(userPix));
        ui->iconAccount->setAlignment(Qt::AlignCenter);
        ui->iconAccount->setStyleSheet(baseStyle);
    } else if (QFile::exists(userRes)) {
        ui->iconAccount->setText("");
        ui->iconAccount->setStyleSheet(baseStyle + " background-image: url(" + userRes + "); background-repeat: no-repeat; background-position: center; background-size: 44px 44px;");
    } else {
        ui->iconAccount->setText("👤");
        ui->iconAccount->setStyleSheet(baseStyle + " font-size: 22px;");
    }
    if (!keyPix.isNull()) {
        ui->iconPassword->setText("");
        ui->iconPassword->setPixmap(makeIconPixmap(keyPix));
        ui->iconPassword->setAlignment(Qt::AlignCenter);
        ui->iconPassword->setStyleSheet(baseStyle);
    } else if (QFile::exists(keyRes)) {
        ui->iconPassword->setText("");
        ui->iconPassword->setStyleSheet(baseStyle + " background-image: url(" + keyRes + "); background-repeat: no-repeat; background-position: center; background-size: 44px 44px;");
    } else {
        ui->iconPassword->setText("🔑");
        ui->iconPassword->setStyleSheet(baseStyle + " font-size: 22px;");
    }
    ui->formLayout->setContentsMargins(36, 28, 36, 28);
    ui->formLayout->setSpacing(16);
    ui->mainLayout->setContentsMargins(0, 0, 0, 0);
    ui->mainLayout->setSpacing(0);
    // 左侧标题区域占 8 份，中间登录区域占 4 份，右侧留 2 份，
    // 让登录控件整体更靠右一些，避免挡住卡车，同时左侧显示中文/英文标题
    ui->mainLayout->setStretch(0, 8); // leftPanel
    ui->mainLayout->setStretch(1, 4); // frameLogin
    ui->mainLayout->setStretch(2, 2); // rightSpacer
    // 登录窗口最小尺寸与背景图一致，保证无需放大就能完整显示整张图片
    setMinimumSize(1024, 640);
    setWindowTitle(tr("冷链温控监测系统 - 登录"));

    updateTitleFonts();
    loadLoginSettings();
    connect(ui->pushButtonAdmin, &QPushButton::clicked, this, [this]() {
        applyRoleSelection(true);
    });
    connect(ui->pushButtonUser, &QPushButton::clicked, this, [this]() {
        applyRoleSelection(false);
    });
    ui->roleLayout->setStretch(0, 1);
    ui->roleLayout->setStretch(1, 1);

    updateRoleButtonStyle();

    ui->lineEditPassword->setEchoMode(QLineEdit::Password);
    connect(ui->pushButtonLogin, &QPushButton::clicked, this, &LoginWidget::onLoginClicked);
    connect(ui->pushButtonRegister, &QPushButton::clicked, this, &LoginWidget::onRegisterClicked);
    connect(ui->pushButtonShowPassword, &QPushButton::clicked, this, [this]() {
        bool willShow = (ui->lineEditPassword->echoMode() == QLineEdit::Password);
        ui->lineEditPassword->setEchoMode(willShow ? QLineEdit::Normal : QLineEdit::Password);
        ui->pushButtonShowPassword->setText(willShow ? "🙈" : "👁");
        ui->pushButtonShowPassword->setChecked(willShow);
    });
}

LoginWidget::~LoginWidget() { delete ui; }

void LoginWidget::showEvent(QShowEvent *e)
{
    QDialog::showEvent(e);
    applyRoleSelection(m_isAdminSelected);
    updateRoleButtonStyle();
}

void LoginWidget::paintEvent(QPaintEvent *e)
{
    if (!m_backgroundPixmap.isNull()) {
        QPainter painter(this);
        painter.setRenderHint(QPainter::SmoothPixmapTransform, true);

        QSize targetSize = size();
        // 按原始比例缩放整张图片，保证不会被左右“压瘪”
        QPixmap scaled = m_backgroundPixmap.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QPoint topLeft((targetSize.width() - scaled.width()) / 2,
                       (targetSize.height() - scaled.height()) / 2);
        painter.drawPixmap(topLeft, scaled);
    }

    // 再让基类绘制子控件，叠加在背景图之上
    QDialog::paintEvent(e);
}

void LoginWidget::resizeEvent(QResizeEvent *e)
{
    QDialog::resizeEvent(e);
    updateTitleFonts();
}

void LoginWidget::updateTitleFonts()
{
    // 以设计稿尺寸(1024x640)为基准进行同比缩放，避免只拉宽/只拉高导致字号失衡
    const QSize base(1024, 640);
    const QSize cur = size();
    const qreal sx = base.width() > 0 ? (qreal)cur.width() / (qreal)base.width() : 1.0;
    const qreal sy = base.height() > 0 ? (qreal)cur.height() / (qreal)base.height() : 1.0;
    qreal scale = qMin(sx, sy);
    // 防止极端缩放下字号过小/过大
    scale = qBound<qreal>(0.75, scale, 2.50);

    auto setLabelFont = [scale](QLabel *label, qreal basePt, bool bold) {
        if (!label) return;
        QFont f = label->font();
        f.setBold(bold);
        f.setPointSizeF(basePt * scale);
        label->setFont(f);
    };

    // 中文主标题 / 英文副标题
    setLabelFont(ui->labelTitleCn, 20.0, true);
    setLabelFont(ui->labelTitleEn, 10.5, false);
}

void LoginWidget::onLoginClicked()
{
    QString username = ui->lineEditUsername->text().trimmed();
    QString password = ui->lineEditPassword->text();
    m_plainPassword = password;
    bool isAdmin = m_isAdminSelected;
    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, tr("提示"), tr("请输入账户和密码"));
        return;
    }
    UserModel user = DatabaseManager::instance()->getUserByUsername(username);
    if (user.id == 0 || !verifyPassword(password, user.passwordHash)) {
        QMessageBox::warning(this, tr("登录失败"), tr("账户或密码错误"));
        return;
    }
    if (user.blacklisted) {
        QMessageBox::warning(this, tr("登录失败"), tr("该账号已被拉黑"));
        return;
    }
    if (isAdmin && user.role != UserRole::Admin) {
        applyRoleSelection(false);
    }
    if (!isAdmin && user.role != UserRole::Normal) {
        applyRoleSelection(true);
    }
    m_user = user;
    saveLoginSettings(user);
    accept();
}

void LoginWidget::onRegisterClicked()
{
    RegisterDialog dlg(m_isAdminSelected, this);
    dlg.exec();
}

void LoginWidget::updateRoleButtonStyle()
{
    const char *styleSelected = "QPushButton { background: #333; color: white; font-weight: bold; border: none; border-radius: 4px; font-size: 14px; } "
        "QPushButton:hover { background: #333; color: white; } QPushButton:pressed { background: #333; color: white; }";
    const char *styleUnselected = "QPushButton { background: #e0e0e0; color: #757575; border: none; border-radius: 4px; font-size: 14px; } "
        "QPushButton:hover { background: #d0d0d0; color: #555; } QPushButton:pressed { background: #bdbdbd; }";
    ui->pushButtonAdmin->setStyleSheet(m_isAdminSelected ? styleSelected : styleUnselected);
    ui->pushButtonUser->setStyleSheet(m_isAdminSelected ? styleUnselected : styleSelected);
    if (m_isAdminSelected) {
        ui->labelRoleHint->setText(tr("当前登录模式：管理员（所有权限）"));
    } else {
        ui->labelRoleHint->setText(tr("当前登录模式：普通用户（仅查看监控数据）"));
    }
}

void LoginWidget::applyRoleSelection(bool isAdmin)
{
    m_isAdminSelected = isAdmin;
    ui->pushButtonAdmin->setChecked(isAdmin);
    ui->pushButtonUser->setChecked(!isAdmin);
    updateRoleButtonStyle();
}

void LoginWidget::loadLoginSettings()
{
    QSettings settings("ColdChainMonitor", "ColdChainMonitor");
    ui->lineEditUsername->setText(settings.value("login/username").toString());
    ui->checkBoxAutoLogin->setChecked(settings.value("login/autoLogin", false).toBool());
    ui->lineEditPassword->setText(settings.value("login/passwordPlain").toString());
    applyRoleSelection(settings.value("login/roleAdminMode", true).toBool());
}

void LoginWidget::saveLoginSettings(const UserModel &user)
{
    QSettings settings("ColdChainMonitor", "ColdChainMonitor");
    settings.setValue("login/username", user.username);
    settings.setValue("login/roleAdminMode", m_isAdminSelected);
    if (ui->checkBoxAutoLogin->isChecked()) {
        settings.setValue("login/autoLogin", true);
        settings.setValue("login/passwordPlain", ui->lineEditPassword->text());
    } else {
        settings.setValue("login/autoLogin", false);
        settings.remove("login/passwordPlain");
    }
}
