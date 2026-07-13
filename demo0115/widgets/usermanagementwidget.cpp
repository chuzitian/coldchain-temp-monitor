#include "usermanagementwidget.h"
#include "ui_usermanagementwidget.h"
#include "database/databasemanager.h"
#include "controllers/permissioncontroller.h"
#include "common/global.h"
#include "models/usermodel.h"
#include <QMessageBox>
#include <QResizeEvent>
#include <QHeaderView>
#include <QVBoxLayout>

static QString abbreviateMiddle(const QString &s, int head = 10, int tail = 6)
{
    if (s.size() <= head + tail + 3)
        return s;
    return s.left(head) + "..." + s.right(tail);
}

UserManagementWidget::UserManagementWidget(QWidget *parent)
    : QWidget(parent), ui(new Ui::UserManagementWidget)
{
    ui->setupUi(this);
    ui->tableUsers->setSortingEnabled(false);
    ui->tableUsers->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->tableUsers->horizontalHeader()->setStretchLastSection(true);
    if (QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(this->layout()))
        layout->setStretch(1, 1);

    connect(ui->pushButtonRefresh, &QPushButton::clicked, this, &UserManagementWidget::refreshTable);
    connect(ui->pushButtonDelete, &QPushButton::clicked, this, &UserManagementWidget::onDeleteClicked);
    connect(ui->pushButtonToggleBlacklist, &QPushButton::clicked, this, &UserManagementWidget::onToggleBlacklistClicked);
    connect(ui->tableUsers, &QTableWidget::itemSelectionChanged, this, &UserManagementWidget::updateActionButtonsEnabled);
    connect(ui->tableUsers, &QTableWidget::cellClicked, this, [this](int row, int col) {
        // 单击“密码(密文)”列：展开/收起内容（列宽始终占满剩余空间）
        if (!ui->tableUsers || col != 3)
            return;
        QTableWidgetItem *item = ui->tableUsers->item(row, col);
        if (!item)
            return;

        const QString full = item->data(Qt::UserRole + 1).toString();
        if (full.isEmpty())
            return;

        const bool expanded = item->data(Qt::UserRole + 2).toBool();
        item->setData(Qt::UserRole + 2, !expanded);
        item->setText(!expanded ? full : abbreviateMiddle(full));
        item->setToolTip(full);
    });

    updateFonts();
    refreshTable();
}

UserManagementWidget::~UserManagementWidget()
{
    delete ui;
}

void UserManagementWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    updateFonts();
}

void UserManagementWidget::refreshTable()
{
    if (!PermissionController::isAdmin()) {
        ui->tableUsers->setRowCount(0);
        ui->labelHint->setText(tr("仅管理员可使用用户管理功能。"));
        updateActionButtonsEnabled();
        return;
    }

    ui->labelHint->setText(tr("提示：密码为密文（不可逆），拉黑后将禁止登录。"));
    const QList<UserModel> users = DatabaseManager::instance()->getAllUsers();

    ui->tableUsers->clearContents();
    ui->tableUsers->setRowCount(users.size());
    for (int r = 0; r < users.size(); ++r) {
        const UserModel &u = users[r];
        auto *itemId = new QTableWidgetItem(QString::number(u.id));
        itemId->setData(Qt::UserRole, u.id);
        itemId->setFlags(itemId->flags() & ~Qt::ItemIsEditable);

        auto *itemName = new QTableWidgetItem(u.username);
        itemName->setFlags(itemName->flags() & ~Qt::ItemIsEditable);

        auto *itemRole = new QTableWidgetItem(u.role == UserRole::Admin ? tr("管理员") : tr("用户"));
        itemRole->setFlags(itemRole->flags() & ~Qt::ItemIsEditable);

        QString pwdText = u.passwordHash;
        if (g_currentUser && u.id == g_currentUser->id && !g_currentUserPlainPassword.isEmpty()) {
            pwdText = g_currentUserPlainPassword;
        }
        const QString fullPwd = pwdText;
        auto *itemPwd = new QTableWidgetItem(abbreviateMiddle(fullPwd));
        itemPwd->setFlags(itemPwd->flags() & ~Qt::ItemIsEditable);
        itemPwd->setData(Qt::UserRole + 1, fullPwd);
        itemPwd->setData(Qt::UserRole + 2, false);
        itemPwd->setToolTip(fullPwd);

        auto *itemStatus = new QTableWidgetItem(u.blacklisted ? tr("拉黑") : tr("正常"));
        itemStatus->setFlags(itemStatus->flags() & ~Qt::ItemIsEditable);

        ui->tableUsers->setItem(r, 0, itemId);
        ui->tableUsers->setItem(r, 1, itemName);
        ui->tableUsers->setItem(r, 2, itemRole);
        ui->tableUsers->setItem(r, 3, itemPwd);
        ui->tableUsers->setItem(r, 4, itemStatus);
    }

    // 列宽：ID/账号/角色/状态按内容，密码列占满剩余宽度（整行不留空）
    if (auto *header = ui->tableUsers->horizontalHeader()) {
        header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
        header->setSectionResizeMode(1, QHeaderView::ResizeToContents);
        header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
        header->setSectionResizeMode(4, QHeaderView::ResizeToContents);
        header->setSectionResizeMode(3, QHeaderView::Stretch);
    }
    updateActionButtonsEnabled();
}

int UserManagementWidget::currentSelectedUserId() const
{
    const auto ranges = ui->tableUsers->selectedRanges();
    if (ranges.isEmpty())
        return 0;
    int row = ranges.first().topRow();
    QTableWidgetItem *item = ui->tableUsers->item(row, 0);
    if (!item)
        return 0;
    return item->data(Qt::UserRole).toInt();
}

void UserManagementWidget::updateActionButtonsEnabled()
{
    const bool admin = PermissionController::isAdmin();
    const int id = currentSelectedUserId();
    const bool hasSelection = (id > 0);
    const bool isSelf = (g_currentUser && id > 0 && g_currentUser->id == id);
    ui->pushButtonDelete->setEnabled(admin && hasSelection && !isSelf);
    ui->pushButtonToggleBlacklist->setEnabled(admin && hasSelection && !isSelf);
}

void UserManagementWidget::onDeleteClicked()
{
    if (!PermissionController::isAdmin()) {
        QMessageBox::warning(this, tr("无权限"), tr("仅管理员可删除用户。"));
        return;
    }
    const int id = currentSelectedUserId();
    if (id <= 0)
        return;
    if (g_currentUser && g_currentUser->id == id) {
        QMessageBox::information(this, tr("提示"), tr("不能删除当前登录账号。"));
        return;
    }

    if (QMessageBox::question(this, tr("确认删除"), tr("确定要删除该用户吗？"),
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) {
        return;
    }
    if (!DatabaseManager::instance()->deleteUser(id)) {
        QMessageBox::warning(this, tr("失败"), tr("删除失败，请重试。"));
        return;
    }
    refreshTable();
}

void UserManagementWidget::onToggleBlacklistClicked()
{
    if (!PermissionController::isAdmin()) {
        QMessageBox::warning(this, tr("无权限"), tr("仅管理员可拉黑/解除拉黑用户。"));
        return;
    }
    const int id = currentSelectedUserId();
    if (id <= 0)
        return;
    if (g_currentUser && g_currentUser->id == id) {
        QMessageBox::information(this, tr("提示"), tr("不能拉黑当前登录账号。"));
        return;
    }

    // 通过当前表格内容判断状态（避免再查一次 DB）
    int row = ui->tableUsers->selectedRanges().first().topRow();
    const QString status = ui->tableUsers->item(row, 4) ? ui->tableUsers->item(row, 4)->text() : QString();
    const bool isBlacklisted = (status == tr("拉黑"));
    const bool next = !isBlacklisted;

    const QString tip = next ? tr("确定要拉黑该用户吗？拉黑后将禁止登录。")
                             : tr("确定要解除拉黑该用户吗？");
    if (QMessageBox::question(this, tr("确认"), tip,
                              QMessageBox::Yes | QMessageBox::No, QMessageBox::No) != QMessageBox::Yes) {
        return;
    }

    if (!DatabaseManager::instance()->setUserBlacklisted(id, next)) {
        QMessageBox::warning(this, tr("失败"), tr("操作失败，请重试。"));
        return;
    }
    refreshTable();
}

void UserManagementWidget::updateFonts()
{
    // 以主窗口基准尺寸 1200x750 为参考进行缩放
    const QSize base(1200, 750);
    const QSize cur = size();
    qreal sx = base.width() > 0 ? (qreal)cur.width() / (qreal)base.width() : 1.0;
    qreal sy = base.height() > 0 ? (qreal)cur.height() / (qreal)base.height() : 1.0;
    qreal scale = qMin(sx, sy);
    scale = qBound<qreal>(0.85, scale, 1.6);

    auto setLabelFont = [scale](QLabel *label, qreal basePt, bool bold) {
        if (!label) return;
        QFont f = label->font();
        f.setBold(bold);
        f.setPointSizeF(basePt * scale);
        label->setFont(f);
    };

    setLabelFont(ui->labelHint, 12.0, false);

    // 表格字体缩放
    if (ui->tableUsers) {
        QFont f = ui->tableUsers->font();
        f.setPointSizeF(11.0 * scale);
        ui->tableUsers->setFont(f);
        if (auto *header = ui->tableUsers->horizontalHeader()) {
            QFont hf = header->font();
            hf.setPointSizeF(11.0 * scale);
            header->setFont(hf);
            // 列宽策略：状态按内容，密码占满剩余（无需手动调宽度）
            header->setSectionResizeMode(0, QHeaderView::ResizeToContents);
            header->setSectionResizeMode(1, QHeaderView::ResizeToContents);
            header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
            header->setSectionResizeMode(4, QHeaderView::ResizeToContents);
            header->setSectionResizeMode(3, QHeaderView::Stretch);
        }
    }
}

