/****************************************************************************
** Meta object code from reading C++ file 'mqttminiclient.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../communication/mqttminiclient.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mqttminiclient.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MqttMiniClient_t {
    QByteArrayData data[14];
    char stringdata0[186];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MqttMiniClient_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MqttMiniClient_t qt_meta_stringdata_MqttMiniClient = {
    {
QT_MOC_LITERAL(0, 0, 14), // "MqttMiniClient"
QT_MOC_LITERAL(1, 15, 15), // "brokerConnected"
QT_MOC_LITERAL(2, 31, 0), // ""
QT_MOC_LITERAL(3, 32, 18), // "brokerDisconnected"
QT_MOC_LITERAL(4, 51, 15), // "messageReceived"
QT_MOC_LITERAL(5, 67, 5), // "topic"
QT_MOC_LITERAL(6, 73, 7), // "payload"
QT_MOC_LITERAL(7, 81, 13), // "errorOccurred"
QT_MOC_LITERAL(8, 95, 7), // "message"
QT_MOC_LITERAL(9, 103, 17), // "onSocketConnected"
QT_MOC_LITERAL(10, 121, 20), // "onSocketDisconnected"
QT_MOC_LITERAL(11, 142, 17), // "onSocketReadyRead"
QT_MOC_LITERAL(12, 160, 13), // "onSocketError"
QT_MOC_LITERAL(13, 174, 11) // "onPingTimer"

    },
    "MqttMiniClient\0brokerConnected\0\0"
    "brokerDisconnected\0messageReceived\0"
    "topic\0payload\0errorOccurred\0message\0"
    "onSocketConnected\0onSocketDisconnected\0"
    "onSocketReadyRead\0onSocketError\0"
    "onPingTimer"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MqttMiniClient[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   59,    2, 0x06 /* Public */,
       3,    0,   60,    2, 0x06 /* Public */,
       4,    2,   61,    2, 0x06 /* Public */,
       7,    1,   66,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       9,    0,   69,    2, 0x08 /* Private */,
      10,    0,   70,    2, 0x08 /* Private */,
      11,    0,   71,    2, 0x08 /* Private */,
      12,    0,   72,    2, 0x08 /* Private */,
      13,    0,   73,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QByteArray,    5,    6,
    QMetaType::Void, QMetaType::QString,    8,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void MqttMiniClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MqttMiniClient *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->brokerConnected(); break;
        case 1: _t->brokerDisconnected(); break;
        case 2: _t->messageReceived((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QByteArray(*)>(_a[2]))); break;
        case 3: _t->errorOccurred((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 4: _t->onSocketConnected(); break;
        case 5: _t->onSocketDisconnected(); break;
        case 6: _t->onSocketReadyRead(); break;
        case 7: _t->onSocketError(); break;
        case 8: _t->onPingTimer(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (MqttMiniClient::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MqttMiniClient::brokerConnected)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (MqttMiniClient::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MqttMiniClient::brokerDisconnected)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (MqttMiniClient::*)(const QString & , const QByteArray & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MqttMiniClient::messageReceived)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (MqttMiniClient::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&MqttMiniClient::errorOccurred)) {
                *result = 3;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject MqttMiniClient::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_MqttMiniClient.data,
    qt_meta_data_MqttMiniClient,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MqttMiniClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MqttMiniClient::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MqttMiniClient.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int MqttMiniClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void MqttMiniClient::brokerConnected()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void MqttMiniClient::brokerDisconnected()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void MqttMiniClient::messageReceived(const QString & _t1, const QByteArray & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void MqttMiniClient::errorOccurred(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
