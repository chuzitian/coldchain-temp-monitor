#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QSerialPort>      // 核心串口类
#include <QSerialPortInfo>
#include <QMessageBox>
#include <QDebug>
#include <QDateTime>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    void handleReadyRead();
    void loadSerialPort();
    void initSerialPort();
    void sendData(QString info);

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::Widget *ui;
    QSerialPort *serialport;
};
#endif // WIDGET_H
