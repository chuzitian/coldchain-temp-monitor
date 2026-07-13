#include "widget.h"
#include "ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    serialport=new QSerialPort(this);
    loadSerialPort();
    initSerialPort();
    connect(serialport,&QSerialPort::readyRead,this,&Widget::handleReadyRead);
}

Widget::~Widget()
{
    delete ui;
}

void Widget::loadSerialPort(){
    for (QSerialPortInfo portInfo : QSerialPortInfo::availablePorts()) {
        ui->comboBox->addItem(portInfo.portName()+"-"+portInfo.description()
                              ,portInfo.portName());
    }

}
void Widget::initSerialPort(){
    this->serialport->setBaudRate(QSerialPort::Baud115200);
    this->serialport->setDataBits(QSerialPort::Data8);
    this->serialport->setParity(QSerialPort::NoParity);
    this->serialport->setStopBits(QSerialPort::OneStop);
    this->serialport->setFlowControl(QSerialPort::NoFlowControl);
}
void Widget::on_pushButton_clicked()
{
    if(this->serialport->isOpen()){
        serialport->close();
        ui->pushButton->setText("打开串口");
        QMessageBox::information(this,"提示","串口关闭成功");
        return;
    }
    if(ui->comboBox->currentIndex()==-1){
        QMessageBox::warning(this,"警告","请先选中一个串口");
        return;
    }
    QString portname=ui->comboBox->currentText().split("-")[0];
    serialport->setPortName(portname);
    bool isopensuccess=serialport->open(QIODevice::ReadWrite);
    if(isopensuccess){
    ui->pushButton->setText("关闭串口");
    QMessageBox::information(this,"提示","串口打开成功");
    }else {
     QMessageBox::critical(this,"错误","串口打开失败："+ serialport->errorString());
}

}

void Widget::sendData(QString info){
    if(!serialport->isOpen()){
        QMessageBox::warning(this,"警告","请先打开串口");
        return;
    }
    int res=serialport->write(info.toUtf8());
    if(res==-1){
        info+="【写入失败】";
    }

    QString time=QDateTime::currentDateTime().toString("HH:mm:ss");
    ui->plainTextEdit->appendPlainText("["+time+"] 发送:"+info);
}

void Widget::handleReadyRead(){
    if(!serialport->isOpen()) return;
        QByteArray recvBytes = serialport->readAll();
        if(recvBytes.isEmpty()) return;
        QString recvStr = QString::fromUtf8(recvBytes);
        QString time = QDateTime::currentDateTime().toString("HH:mm:ss");
        ui->plainTextEdit->appendPlainText("[" + time + "] 接收：" + recvStr);
}

void Widget::on_pushButton_2_clicked()
{
    QString sendContent=ui->lineEdit->text();
    if(sendContent.isEmpty()){
        QMessageBox::warning(this,"提示","请先输入要发送的内容");
        return;
    }
    QString time=QDateTime::currentDateTime().toString("HH:mm:ss");
    QString logContent="[" + time + "] 发送: " + sendContent;
    ui->plainTextEdit->appendPlainText(logContent);
    ui->plainTextEdit_2->appendPlainText(logContent);
    sendData(sendContent);
}
