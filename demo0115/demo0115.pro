QT       += core gui widgets serialport sql charts network

CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

# 固定产物与中间文件目录，避免 Qt Creator 显示 Release 但 release 目录为空
CONFIG(debug, debug|release) {
    DESTDIR = $$PWD/bin/debug
    OBJECTS_DIR = $$PWD/build/debug/obj
    MOC_DIR = $$PWD/build/debug/moc
    RCC_DIR = $$PWD/build/debug/rcc
    UI_DIR = $$PWD/build/debug/ui
}
CONFIG(release, debug|release) {
    DESTDIR = $$PWD/bin/release
    OBJECTS_DIR = $$PWD/build/release/obj
    MOC_DIR = $$PWD/build/release/moc
    RCC_DIR = $$PWD/build/release/rcc
    UI_DIR = $$PWD/build/release/ui
}

SOURCES += \
    main.cpp \
    common/utils.cpp \
    common/global.cpp \
    database/databasemanager.cpp \
    communication/dataparser.cpp \
    communication/serialportmanager.cpp \
    communication/mqttminiclient.cpp \
    models/realtimedatacache.cpp \
    controllers/maincontroller.cpp \
    controllers/permissioncontroller.cpp \
    widgets/loginwidget.cpp \
    widgets/deviceinfowidget.cpp \
    widgets/realtimemonitorwidget.cpp \
    widgets/historyquerywidget.cpp \
    widgets/alarmwidget.cpp \
    widgets/reportwidget.cpp \
    widgets/commconfigwidget.cpp \
    widgets/usermanagementwidget.cpp \
    dialogs/devicedialog.cpp \
    dialogs/thresholddialog.cpp \
    dialogs/registerdialog.cpp \
    charts/temperaturechart.cpp \
    mainwindow.cpp

HEADERS += \
    common/constants.h \
    common/global.h \
    common/utils.h \
    database/databasemanager.h \
    communication/protocol.h \
    communication/dataparser.h \
    communication/serialportmanager.h \
    communication/mqttminiclient.h \
    models/devicestatus.h \
    models/devicemodel.h \
    models/temperaturemodel.h \
    models/usermodel.h \
    models/realtimedatacache.h \
    controllers/maincontroller.h \
    controllers/permissioncontroller.h \
    widgets/loginwidget.h \
    widgets/deviceinfowidget.h \
    widgets/realtimemonitorwidget.h \
    widgets/historyquerywidget.h \
    widgets/alarmwidget.h \
    widgets/reportwidget.h \
    widgets/commconfigwidget.h \
    widgets/usermanagementwidget.h \
    dialogs/devicedialog.h \
    dialogs/thresholddialog.h \
    dialogs/registerdialog.h \
    charts/temperaturechart.h \
    mainwindow.h

RESOURCES += \
    resources/resources.qrc

FORMS += \
    widgets/loginwidget.ui \
    widgets/deviceinfowidget.ui \
    widgets/realtimemonitorwidget.ui \
    widgets/historyquerywidget.ui \
    widgets/alarmwidget.ui \
    widgets/reportwidget.ui \
    widgets/commconfigwidget.ui \
    widgets/usermanagementwidget.ui \
    dialogs/devicedialog.ui \
    dialogs/thresholddialog.ui \
    dialogs/registerdialog.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
