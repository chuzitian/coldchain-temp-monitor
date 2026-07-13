#ifndef ALARMWIDGET_H
#define ALARMWIDGET_H

#include <QWidget>

namespace Ui { class AlarmWidget; }

/** @file alarmwidget.h 报警记录：超阈值、离线、故障 */

class AlarmWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AlarmWidget(QWidget *parent = nullptr);
    ~AlarmWidget();

private slots:
    void onQuery();

private:
    Ui::AlarmWidget *ui;
};

#endif // ALARMWIDGET_H
