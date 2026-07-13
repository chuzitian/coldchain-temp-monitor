#ifndef REPORTWIDGET_H
#define REPORTWIDGET_H

#include <QWidget>

namespace Ui { class ReportWidget; }

/** @file reportwidget.h 报表统计：指定时间段内设备温度均值、最大/最小值、超标次数、超标时长 */

class ReportWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ReportWidget(QWidget *parent = nullptr);
    ~ReportWidget();

private slots:
    void onQuery();
    void onExport();

private:
    Ui::ReportWidget *ui;
};

#endif // REPORTWIDGET_H
