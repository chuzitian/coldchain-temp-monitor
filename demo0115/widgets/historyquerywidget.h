#ifndef HISTORYQUERYWIDGET_H
#define HISTORYQUERYWIDGET_H

#include <QWidget>

namespace Ui { class HistoryQueryWidget; }

/** @file historyquerywidget.h 历史数据：设备+时间范围查询，温度-时间曲线 */

class HistoryQueryWidget : public QWidget
{
    Q_OBJECT
public:
    explicit HistoryQueryWidget(QWidget *parent = nullptr);
    ~HistoryQueryWidget();

private slots:
    void onQuery();

private:
    Ui::HistoryQueryWidget *ui;
};

#endif // HISTORYQUERYWIDGET_H
