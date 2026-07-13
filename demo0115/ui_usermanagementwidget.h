/********************************************************************************
** Form generated from reading UI file 'usermanagementwidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_USERMANAGEMENTWIDGET_H
#define UI_USERMANAGEMENTWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_UserManagementWidget
{
public:
    QVBoxLayout *mainLayout;
    QHBoxLayout *toolbarLayout;
    QLabel *labelHint;
    QSpacerItem *spacerToolbar;
    QPushButton *pushButtonRefresh;
    QPushButton *pushButtonToggleBlacklist;
    QPushButton *pushButtonDelete;
    QTableWidget *tableUsers;

    void setupUi(QWidget *UserManagementWidget)
    {
        if (UserManagementWidget->objectName().isEmpty())
            UserManagementWidget->setObjectName(QString::fromUtf8("UserManagementWidget"));
        UserManagementWidget->resize(636, 286);
        mainLayout = new QVBoxLayout(UserManagementWidget);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(24, 20, 24, 20);
        toolbarLayout = new QHBoxLayout();
        toolbarLayout->setObjectName(QString::fromUtf8("toolbarLayout"));
        labelHint = new QLabel(UserManagementWidget);
        labelHint->setObjectName(QString::fromUtf8("labelHint"));
        labelHint->setStyleSheet(QString::fromUtf8("color: #666;"));

        toolbarLayout->addWidget(labelHint);

        spacerToolbar = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        toolbarLayout->addItem(spacerToolbar);

        pushButtonRefresh = new QPushButton(UserManagementWidget);
        pushButtonRefresh->setObjectName(QString::fromUtf8("pushButtonRefresh"));

        toolbarLayout->addWidget(pushButtonRefresh);

        pushButtonToggleBlacklist = new QPushButton(UserManagementWidget);
        pushButtonToggleBlacklist->setObjectName(QString::fromUtf8("pushButtonToggleBlacklist"));

        toolbarLayout->addWidget(pushButtonToggleBlacklist);

        pushButtonDelete = new QPushButton(UserManagementWidget);
        pushButtonDelete->setObjectName(QString::fromUtf8("pushButtonDelete"));

        toolbarLayout->addWidget(pushButtonDelete);


        mainLayout->addLayout(toolbarLayout);

        tableUsers = new QTableWidget(UserManagementWidget);
        if (tableUsers->columnCount() < 5)
            tableUsers->setColumnCount(5);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableUsers->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableUsers->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableUsers->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableUsers->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        tableUsers->setHorizontalHeaderItem(4, __qtablewidgetitem4);
        tableUsers->setObjectName(QString::fromUtf8("tableUsers"));
        tableUsers->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableUsers->setAlternatingRowColors(true);
        tableUsers->setSelectionMode(QAbstractItemView::SingleSelection);
        tableUsers->setSelectionBehavior(QAbstractItemView::SelectRows);
        tableUsers->setSortingEnabled(true);

        mainLayout->addWidget(tableUsers);


        retranslateUi(UserManagementWidget);

        QMetaObject::connectSlotsByName(UserManagementWidget);
    } // setupUi

    void retranslateUi(QWidget *UserManagementWidget)
    {
        labelHint->setText(QCoreApplication::translate("UserManagementWidget", "\346\217\220\347\244\272\357\274\232\345\257\206\347\240\201\344\270\272\345\257\206\346\226\207\357\274\210\344\270\215\345\217\257\351\200\206\357\274\211\357\274\214\346\213\211\351\273\221\345\220\216\345\260\206\347\246\201\346\255\242\347\231\273\345\275\225\343\200\202", nullptr));
        pushButtonRefresh->setText(QCoreApplication::translate("UserManagementWidget", "\345\210\267\346\226\260", nullptr));
        pushButtonToggleBlacklist->setText(QCoreApplication::translate("UserManagementWidget", "\346\213\211\351\273\221/\350\247\243\351\231\244\346\213\211\351\273\221", nullptr));
        pushButtonDelete->setText(QCoreApplication::translate("UserManagementWidget", "\345\210\240\351\231\244", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableUsers->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("UserManagementWidget", "ID", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableUsers->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("UserManagementWidget", "\350\264\246\345\217\267", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableUsers->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("UserManagementWidget", "\350\247\222\350\211\262", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableUsers->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("UserManagementWidget", "\345\257\206\347\240\201(\345\257\206\346\226\207)", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = tableUsers->horizontalHeaderItem(4);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("UserManagementWidget", "\347\212\266\346\200\201", nullptr));
        (void)UserManagementWidget;
    } // retranslateUi

};

namespace Ui {
    class UserManagementWidget: public Ui_UserManagementWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_USERMANAGEMENTWIDGET_H
