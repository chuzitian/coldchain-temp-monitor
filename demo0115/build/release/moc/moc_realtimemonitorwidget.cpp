/****************************************************************************
** Meta object code from reading C++ file 'realtimemonitorwidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../widgets/realtimemonitorwidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'realtimemonitorwidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_RealtimeMonitorWidget_t {
    QByteArrayData data[12];
    char stringdata0[154];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_RealtimeMonitorWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_RealtimeMonitorWidget_t qt_meta_stringdata_RealtimeMonitorWidget = {
    {
QT_MOC_LITERAL(0, 0, 21), // "RealtimeMonitorWidget"
QT_MOC_LITERAL(1, 22, 9), // "onRefresh"
QT_MOC_LITERAL(2, 32, 0), // ""
QT_MOC_LITERAL(3, 33, 21), // "onDeviceStatusUpdated"
QT_MOC_LITERAL(4, 55, 8), // "deviceId"
QT_MOC_LITERAL(5, 64, 18), // "onThresholdChanged"
QT_MOC_LITERAL(6, 83, 4), // "high"
QT_MOC_LITERAL(7, 88, 3), // "low"
QT_MOC_LITERAL(8, 92, 25), // "onSpinBoxThresholdChanged"
QT_MOC_LITERAL(9, 118, 14), // "onWeatherReply"
QT_MOC_LITERAL(10, 133, 14), // "QNetworkReply*"
QT_MOC_LITERAL(11, 148, 5) // "reply"

    },
    "RealtimeMonitorWidget\0onRefresh\0\0"
    "onDeviceStatusUpdated\0deviceId\0"
    "onThresholdChanged\0high\0low\0"
    "onSpinBoxThresholdChanged\0onWeatherReply\0"
    "QNetworkReply*\0reply"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_RealtimeMonitorWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   39,    2, 0x08 /* Private */,
       3,    1,   40,    2, 0x08 /* Private */,
       5,    2,   43,    2, 0x08 /* Private */,
       8,    0,   48,    2, 0x08 /* Private */,
       9,    1,   49,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    4,
    QMetaType::Void, QMetaType::Double, QMetaType::Double,    6,    7,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 10,   11,

       0        // eod
};

void RealtimeMonitorWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<RealtimeMonitorWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->onRefresh(); break;
        case 1: _t->onDeviceStatusUpdated((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->onThresholdChanged((*reinterpret_cast< double(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 3: _t->onSpinBoxThresholdChanged(); break;
        case 4: _t->onWeatherReply((*reinterpret_cast< QNetworkReply*(*)>(_a[1]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject RealtimeMonitorWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_RealtimeMonitorWidget.data,
    qt_meta_data_RealtimeMonitorWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *RealtimeMonitorWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *RealtimeMonitorWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_RealtimeMonitorWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int RealtimeMonitorWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
