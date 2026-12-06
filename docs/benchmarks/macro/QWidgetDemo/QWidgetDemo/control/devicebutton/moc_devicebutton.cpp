/****************************************************************************
** Meta object code from reading C++ file 'devicebutton.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "devicebutton.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'devicebutton.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DeviceButton_t {
    QByteArrayData data[26];
    char stringdata0[365];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DeviceButton_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DeviceButton_t qt_meta_stringdata_DeviceButton = {
    {
QT_MOC_LITERAL(0, 0, 12), // "DeviceButton"
QT_MOC_LITERAL(1, 13, 7), // "clicked"
QT_MOC_LITERAL(2, 21, 0), // ""
QT_MOC_LITERAL(3, 22, 13), // "doubleClicked"
QT_MOC_LITERAL(4, 36, 10), // "checkAlarm"
QT_MOC_LITERAL(5, 47, 7), // "canMove"
QT_MOC_LITERAL(6, 55, 4), // "text"
QT_MOC_LITERAL(7, 60, 11), // "colorNormal"
QT_MOC_LITERAL(8, 72, 10), // "colorAlarm"
QT_MOC_LITERAL(9, 83, 11), // "buttonStyle"
QT_MOC_LITERAL(10, 95, 11), // "ButtonStyle"
QT_MOC_LITERAL(11, 107, 11), // "buttonColor"
QT_MOC_LITERAL(12, 119, 11), // "ButtonColor"
QT_MOC_LITERAL(13, 131, 18), // "ButtonStyle_Circle"
QT_MOC_LITERAL(14, 150, 18), // "ButtonStyle_Police"
QT_MOC_LITERAL(15, 169, 18), // "ButtonStyle_Bubble"
QT_MOC_LITERAL(16, 188, 19), // "ButtonStyle_Bubble2"
QT_MOC_LITERAL(17, 208, 15), // "ButtonStyle_Msg"
QT_MOC_LITERAL(18, 224, 16), // "ButtonStyle_Msg2"
QT_MOC_LITERAL(19, 241, 17), // "ButtonColor_Green"
QT_MOC_LITERAL(20, 259, 16), // "ButtonColor_Blue"
QT_MOC_LITERAL(21, 276, 15), // "ButtonColor_Red"
QT_MOC_LITERAL(22, 292, 16), // "ButtonColor_Gray"
QT_MOC_LITERAL(23, 309, 17), // "ButtonColor_Black"
QT_MOC_LITERAL(24, 327, 18), // "ButtonColor_Purple"
QT_MOC_LITERAL(25, 346, 18) // "ButtonColor_Yellow"

    },
    "DeviceButton\0clicked\0\0doubleClicked\0"
    "checkAlarm\0canMove\0text\0colorNormal\0"
    "colorAlarm\0buttonStyle\0ButtonStyle\0"
    "buttonColor\0ButtonColor\0ButtonStyle_Circle\0"
    "ButtonStyle_Police\0ButtonStyle_Bubble\0"
    "ButtonStyle_Bubble2\0ButtonStyle_Msg\0"
    "ButtonStyle_Msg2\0ButtonColor_Green\0"
    "ButtonColor_Blue\0ButtonColor_Red\0"
    "ButtonColor_Gray\0ButtonColor_Black\0"
    "ButtonColor_Purple\0ButtonColor_Yellow"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DeviceButton[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       6,   32, // properties
       2,   50, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   29,    2, 0x06 /* Public */,
       3,    0,   30,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       4,    0,   31,    2, 0x08 /* Private */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,

 // properties: name, type, flags
       5, QMetaType::Bool, 0x00095103,
       6, QMetaType::QString, 0x00095103,
       7, QMetaType::QString, 0x00095103,
       8, QMetaType::QString, 0x00095103,
       9, 0x80000000 | 10, 0x0009510b,
      11, 0x80000000 | 12, 0x0009510b,

 // enums: name, alias, flags, count, data
      10,   10, 0x0,    6,   60,
      12,   12, 0x0,    7,   72,

 // enum data: key, value
      13, uint(DeviceButton::ButtonStyle_Circle),
      14, uint(DeviceButton::ButtonStyle_Police),
      15, uint(DeviceButton::ButtonStyle_Bubble),
      16, uint(DeviceButton::ButtonStyle_Bubble2),
      17, uint(DeviceButton::ButtonStyle_Msg),
      18, uint(DeviceButton::ButtonStyle_Msg2),
      19, uint(DeviceButton::ButtonColor_Green),
      20, uint(DeviceButton::ButtonColor_Blue),
      21, uint(DeviceButton::ButtonColor_Red),
      22, uint(DeviceButton::ButtonColor_Gray),
      23, uint(DeviceButton::ButtonColor_Black),
      24, uint(DeviceButton::ButtonColor_Purple),
      25, uint(DeviceButton::ButtonColor_Yellow),

       0        // eod
};

void DeviceButton::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DeviceButton *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->clicked(); break;
        case 1: _t->doubleClicked(); break;
        case 2: _t->checkAlarm(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DeviceButton::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeviceButton::clicked)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (DeviceButton::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeviceButton::doubleClicked)) {
                *result = 1;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<DeviceButton *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< bool*>(_v) = _t->getCanMove(); break;
        case 1: *reinterpret_cast< QString*>(_v) = _t->getText(); break;
        case 2: *reinterpret_cast< QString*>(_v) = _t->getColorNormal(); break;
        case 3: *reinterpret_cast< QString*>(_v) = _t->getColorAlarm(); break;
        case 4: *reinterpret_cast< ButtonStyle*>(_v) = _t->getButtonStyle(); break;
        case 5: *reinterpret_cast< ButtonColor*>(_v) = _t->getButtonColor(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<DeviceButton *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setCanMove(*reinterpret_cast< bool*>(_v)); break;
        case 1: _t->setText(*reinterpret_cast< QString*>(_v)); break;
        case 2: _t->setColorNormal(*reinterpret_cast< QString*>(_v)); break;
        case 3: _t->setColorAlarm(*reinterpret_cast< QString*>(_v)); break;
        case 4: _t->setButtonStyle(*reinterpret_cast< ButtonStyle*>(_v)); break;
        case 5: _t->setButtonColor(*reinterpret_cast< ButtonColor*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject DeviceButton::staticMetaObject = { {
    &QWidget::staticMetaObject,
    qt_meta_stringdata_DeviceButton.data,
    qt_meta_data_DeviceButton,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *DeviceButton::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DeviceButton::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DeviceButton.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int DeviceButton::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 3;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 6;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void DeviceButton::clicked()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void DeviceButton::doubleClicked()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
