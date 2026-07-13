/****************************************************************************
** Meta object code from reading C++ file 'commconfigwidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../widgets/commconfigwidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'commconfigwidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_CommConfigWidget_t {
    QByteArrayData data[15];
    char stringdata0[189];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_CommConfigWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_CommConfigWidget_t qt_meta_stringdata_CommConfigWidget = {
    {
QT_MOC_LITERAL(0, 0, 16), // "CommConfigWidget"
QT_MOC_LITERAL(1, 17, 15), // "sendWiFiCommand"
QT_MOC_LITERAL(2, 33, 0), // ""
QT_MOC_LITERAL(3, 34, 3), // "cmd"
QT_MOC_LITERAL(4, 38, 25), // "sendDirectCommandFallback"
QT_MOC_LITERAL(5, 64, 10), // "onClearLog"
QT_MOC_LITERAL(6, 75, 14), // "onOneNETToggle"
QT_MOC_LITERAL(7, 90, 15), // "onMqttConnected"
QT_MOC_LITERAL(8, 106, 18), // "onMqttDisconnected"
QT_MOC_LITERAL(9, 125, 13), // "onMqttMessage"
QT_MOC_LITERAL(10, 139, 5), // "topic"
QT_MOC_LITERAL(11, 145, 7), // "message"
QT_MOC_LITERAL(12, 153, 11), // "onMqttError"
QT_MOC_LITERAL(13, 165, 12), // "onHttpToggle"
QT_MOC_LITERAL(14, 178, 10) // "onHttpPoll"

    },
    "CommConfigWidget\0sendWiFiCommand\0\0cmd\0"
    "sendDirectCommandFallback\0onClearLog\0"
    "onOneNETToggle\0onMqttConnected\0"
    "onMqttDisconnected\0onMqttMessage\0topic\0"
    "message\0onMqttError\0onHttpToggle\0"
    "onHttpPoll"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_CommConfigWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   64,    2, 0x0a /* Public */,
       4,    1,   67,    2, 0x0a /* Public */,
       5,    0,   70,    2, 0x08 /* Private */,
       6,    0,   71,    2, 0x08 /* Private */,
       7,    0,   72,    2, 0x08 /* Private */,
       8,    0,   73,    2, 0x08 /* Private */,
       9,    2,   74,    2, 0x08 /* Private */,
      12,    1,   79,    2, 0x08 /* Private */,
      13,    0,   82,    2, 0x08 /* Private */,
      14,    0,   83,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QByteArray,   10,   11,
    QMetaType::Void, QMetaType::QString,   11,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void CommConfigWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<CommConfigWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->sendWiFiCommand((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 1: _t->sendDirectCommandFallback((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->onClearLog(); break;
        case 3: _t->onOneNETToggle(); break;
        case 4: _t->onMqttConnected(); break;
        case 5: _t->onMqttDisconnected(); break;
        case 6: _t->onMqttMessage((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QByteArray(*)>(_a[2]))); break;
        case 7: _t->onMqttError((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 8: _t->onHttpToggle(); break;
        case 9: _t->onHttpPoll(); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject CommConfigWidget::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CommConfigWidget.data,
    qt_meta_data_CommConfigWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *CommConfigWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CommConfigWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CommConfigWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int CommConfigWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 10;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
