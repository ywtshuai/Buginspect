/****************************************************************************
** Meta object code from reading C++ file 'devicesizetable.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "devicesizetable.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'devicesizetable.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DeviceSizeTable_t {
    QByteArrayData data[23];
    char stringdata0[210];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DeviceSizeTable_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DeviceSizeTable_t qt_meta_stringdata_DeviceSizeTable = {
    {
QT_MOC_LITERAL(0, 0, 15), // "DeviceSizeTable"
QT_MOC_LITERAL(1, 16, 13), // "sdcardReceive"
QT_MOC_LITERAL(2, 30, 0), // ""
QT_MOC_LITERAL(3, 31, 10), // "sdcardName"
QT_MOC_LITERAL(4, 42, 12), // "udiskReceive"
QT_MOC_LITERAL(5, 55, 9), // "udiskName"
QT_MOC_LITERAL(6, 65, 8), // "readData"
QT_MOC_LITERAL(7, 74, 9), // "checkSize"
QT_MOC_LITERAL(8, 84, 6), // "result"
QT_MOC_LITERAL(9, 91, 4), // "name"
QT_MOC_LITERAL(10, 96, 10), // "insertSize"
QT_MOC_LITERAL(11, 107, 3), // "use"
QT_MOC_LITERAL(12, 111, 4), // "free"
QT_MOC_LITERAL(13, 116, 3), // "all"
QT_MOC_LITERAL(14, 120, 7), // "percent"
QT_MOC_LITERAL(15, 128, 4), // "load"
QT_MOC_LITERAL(16, 133, 7), // "bgColor"
QT_MOC_LITERAL(17, 141, 11), // "chunkColor1"
QT_MOC_LITERAL(18, 153, 11), // "chunkColor2"
QT_MOC_LITERAL(19, 165, 11), // "chunkColor3"
QT_MOC_LITERAL(20, 177, 10), // "textColor1"
QT_MOC_LITERAL(21, 188, 10), // "textColor2"
QT_MOC_LITERAL(22, 199, 10) // "textColor3"

    },
    "DeviceSizeTable\0sdcardReceive\0\0"
    "sdcardName\0udiskReceive\0udiskName\0"
    "readData\0checkSize\0result\0name\0"
    "insertSize\0use\0free\0all\0percent\0load\0"
    "bgColor\0chunkColor1\0chunkColor2\0"
    "chunkColor3\0textColor1\0textColor2\0"
    "textColor3"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DeviceSizeTable[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       7,   68, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    1,   44,    2, 0x06 /* Public */,
       4,    1,   47,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       6,    0,   50,    2, 0x08 /* Private */,
       7,    2,   51,    2, 0x08 /* Private */,
      10,    5,   56,    2, 0x08 /* Private */,
      15,    0,   67,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::QString,    3,
    QMetaType::Void, QMetaType::QString,    5,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,    8,    9,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::Int,    9,   11,   12,   13,   14,
    QMetaType::Void,

 // properties: name, type, flags
      16, QMetaType::QColor, 0x00095103,
      17, QMetaType::QColor, 0x00095103,
      18, QMetaType::QColor, 0x00095103,
      19, QMetaType::QColor, 0x00095103,
      20, QMetaType::QColor, 0x00095103,
      21, QMetaType::QColor, 0x00095103,
      22, QMetaType::QColor, 0x00095103,

       0        // eod
};

void DeviceSizeTable::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DeviceSizeTable *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->sdcardReceive((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 1: _t->udiskReceive((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->readData(); break;
        case 3: _t->checkSize((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 4: _t->insertSize((*reinterpret_cast< const QString(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3])),(*reinterpret_cast< const QString(*)>(_a[4])),(*reinterpret_cast< int(*)>(_a[5]))); break;
        case 5: _t->load(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DeviceSizeTable::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeviceSizeTable::sdcardReceive)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (DeviceSizeTable::*)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DeviceSizeTable::udiskReceive)) {
                *result = 1;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<DeviceSizeTable *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QColor*>(_v) = _t->getBgColor(); break;
        case 1: *reinterpret_cast< QColor*>(_v) = _t->getChunkColor1(); break;
        case 2: *reinterpret_cast< QColor*>(_v) = _t->getChunkColor2(); break;
        case 3: *reinterpret_cast< QColor*>(_v) = _t->getChunkColor3(); break;
        case 4: *reinterpret_cast< QColor*>(_v) = _t->getTextColor1(); break;
        case 5: *reinterpret_cast< QColor*>(_v) = _t->getTextColor2(); break;
        case 6: *reinterpret_cast< QColor*>(_v) = _t->getTextColor3(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<DeviceSizeTable *>(_o);
        Q_UNUSED(_t)
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setBgColor(*reinterpret_cast< QColor*>(_v)); break;
        case 1: _t->setChunkColor1(*reinterpret_cast< QColor*>(_v)); break;
        case 2: _t->setChunkColor2(*reinterpret_cast< QColor*>(_v)); break;
        case 3: _t->setChunkColor3(*reinterpret_cast< QColor*>(_v)); break;
        case 4: _t->setTextColor1(*reinterpret_cast< QColor*>(_v)); break;
        case 5: _t->setTextColor2(*reinterpret_cast< QColor*>(_v)); break;
        case 6: _t->setTextColor3(*reinterpret_cast< QColor*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject DeviceSizeTable::staticMetaObject = { {
    &QTableWidget::staticMetaObject,
    qt_meta_stringdata_DeviceSizeTable.data,
    qt_meta_data_DeviceSizeTable,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *DeviceSizeTable::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DeviceSizeTable::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DeviceSizeTable.stringdata0))
        return static_cast<void*>(this);
    return QTableWidget::qt_metacast(_clname);
}

int DeviceSizeTable::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QTableWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 6;
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 7;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void DeviceSizeTable::sdcardReceive(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void DeviceSizeTable::udiskReceive(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
