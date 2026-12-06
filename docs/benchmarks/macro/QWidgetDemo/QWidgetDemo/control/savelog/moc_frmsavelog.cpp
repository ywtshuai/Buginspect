/****************************************************************************
** Meta object code from reading C++ file 'frmsavelog.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "frmsavelog.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'frmsavelog.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_frmSaveLog_t {
    QByteArrayData data[16];
    char stringdata0[240];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_frmSaveLog_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_frmSaveLog_t qt_meta_stringdata_frmSaveLog = {
    {
QT_MOC_LITERAL(0, 0, 10), // "frmSaveLog"
QT_MOC_LITERAL(1, 11, 8), // "initForm"
QT_MOC_LITERAL(2, 20, 0), // ""
QT_MOC_LITERAL(3, 21, 6), // "append"
QT_MOC_LITERAL(4, 28, 4), // "flag"
QT_MOC_LITERAL(5, 33, 17), // "on_btnLog_clicked"
QT_MOC_LITERAL(6, 51, 23), // "on_ckTimer_stateChanged"
QT_MOC_LITERAL(7, 75, 4), // "arg1"
QT_MOC_LITERAL(8, 80, 21), // "on_ckNet_stateChanged"
QT_MOC_LITERAL(9, 102, 22), // "on_ckSave_stateChanged"
QT_MOC_LITERAL(10, 125, 31), // "on_cboxSize_currentIndexChanged"
QT_MOC_LITERAL(11, 157, 5), // "index"
QT_MOC_LITERAL(12, 163, 30), // "on_cboxRow_currentIndexChanged"
QT_MOC_LITERAL(13, 194, 23), // "on_listType_itemPressed"
QT_MOC_LITERAL(14, 218, 16), // "QListWidgetItem*"
QT_MOC_LITERAL(15, 235, 4) // "item"

    },
    "frmSaveLog\0initForm\0\0append\0flag\0"
    "on_btnLog_clicked\0on_ckTimer_stateChanged\0"
    "arg1\0on_ckNet_stateChanged\0"
    "on_ckSave_stateChanged\0"
    "on_cboxSize_currentIndexChanged\0index\0"
    "on_cboxRow_currentIndexChanged\0"
    "on_listType_itemPressed\0QListWidgetItem*\0"
    "item"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_frmSaveLog[] = {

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
       1,    0,   64,    2, 0x08 /* Private */,
       3,    1,   65,    2, 0x08 /* Private */,
       3,    0,   68,    2, 0x28 /* Private | MethodCloned */,
       5,    0,   69,    2, 0x08 /* Private */,
       6,    1,   70,    2, 0x08 /* Private */,
       8,    1,   73,    2, 0x08 /* Private */,
       9,    1,   76,    2, 0x08 /* Private */,
      10,    1,   79,    2, 0x08 /* Private */,
      12,    1,   82,    2, 0x08 /* Private */,
      13,    1,   85,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    4,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void, QMetaType::Int,    7,
    QMetaType::Void, QMetaType::Int,   11,
    QMetaType::Void, QMetaType::Int,   11,
    QMetaType::Void, 0x80000000 | 14,   15,

       0        // eod
};

void frmSaveLog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<frmSaveLog *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->initForm(); break;
        case 1: _t->append((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->append(); break;
        case 3: _t->on_btnLog_clicked(); break;
        case 4: _t->on_ckTimer_stateChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 5: _t->on_ckNet_stateChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 6: _t->on_ckSave_stateChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 7: _t->on_cboxSize_currentIndexChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 8: _t->on_cboxRow_currentIndexChanged((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 9: _t->on_listType_itemPressed((*reinterpret_cast< QListWidgetItem*(*)>(_a[1]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject frmSaveLog::staticMetaObject = { {
    &QWidget::staticMetaObject,
    qt_meta_stringdata_frmSaveLog.data,
    qt_meta_data_frmSaveLog,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *frmSaveLog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *frmSaveLog::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_frmSaveLog.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int frmSaveLog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
