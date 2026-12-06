/****************************************************************************
** Meta object code from reading C++ file 'frmnavbutton.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "frmnavbutton.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'frmnavbutton.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_frmNavButton_t {
    QByteArrayData data[17];
    char stringdata0[177];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_frmNavButton_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_frmNavButton_t qt_meta_stringdata_frmNavButton = {
    {
QT_MOC_LITERAL(0, 0, 12), // "frmNavButton"
QT_MOC_LITERAL(1, 13, 8), // "initForm"
QT_MOC_LITERAL(2, 22, 0), // ""
QT_MOC_LITERAL(3, 23, 8), // "initBtn1"
QT_MOC_LITERAL(4, 32, 8), // "initBtn2"
QT_MOC_LITERAL(5, 41, 8), // "initBtn3"
QT_MOC_LITERAL(6, 50, 8), // "initBtn4"
QT_MOC_LITERAL(7, 59, 8), // "initBtn5"
QT_MOC_LITERAL(8, 68, 8), // "initBtn6"
QT_MOC_LITERAL(9, 77, 8), // "initBtn7"
QT_MOC_LITERAL(10, 86, 12), // "buttonClick1"
QT_MOC_LITERAL(11, 99, 12), // "buttonClick2"
QT_MOC_LITERAL(12, 112, 12), // "buttonClick3"
QT_MOC_LITERAL(13, 125, 12), // "buttonClick4"
QT_MOC_LITERAL(14, 138, 12), // "buttonClick5"
QT_MOC_LITERAL(15, 151, 12), // "buttonClick6"
QT_MOC_LITERAL(16, 164, 12) // "buttonClick7"

    },
    "frmNavButton\0initForm\0\0initBtn1\0"
    "initBtn2\0initBtn3\0initBtn4\0initBtn5\0"
    "initBtn6\0initBtn7\0buttonClick1\0"
    "buttonClick2\0buttonClick3\0buttonClick4\0"
    "buttonClick5\0buttonClick6\0buttonClick7"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_frmNavButton[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      15,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   89,    2, 0x08 /* Private */,
       3,    0,   90,    2, 0x08 /* Private */,
       4,    0,   91,    2, 0x08 /* Private */,
       5,    0,   92,    2, 0x08 /* Private */,
       6,    0,   93,    2, 0x08 /* Private */,
       7,    0,   94,    2, 0x08 /* Private */,
       8,    0,   95,    2, 0x08 /* Private */,
       9,    0,   96,    2, 0x08 /* Private */,
      10,    0,   97,    2, 0x08 /* Private */,
      11,    0,   98,    2, 0x08 /* Private */,
      12,    0,   99,    2, 0x08 /* Private */,
      13,    0,  100,    2, 0x08 /* Private */,
      14,    0,  101,    2, 0x08 /* Private */,
      15,    0,  102,    2, 0x08 /* Private */,
      16,    0,  103,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void frmNavButton::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<frmNavButton *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->initForm(); break;
        case 1: _t->initBtn1(); break;
        case 2: _t->initBtn2(); break;
        case 3: _t->initBtn3(); break;
        case 4: _t->initBtn4(); break;
        case 5: _t->initBtn5(); break;
        case 6: _t->initBtn6(); break;
        case 7: _t->initBtn7(); break;
        case 8: _t->buttonClick1(); break;
        case 9: _t->buttonClick2(); break;
        case 10: _t->buttonClick3(); break;
        case 11: _t->buttonClick4(); break;
        case 12: _t->buttonClick5(); break;
        case 13: _t->buttonClick6(); break;
        case 14: _t->buttonClick7(); break;
        default: ;
        }
    }
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject frmNavButton::staticMetaObject = { {
    &QWidget::staticMetaObject,
    qt_meta_stringdata_frmNavButton.data,
    qt_meta_data_frmNavButton,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *frmNavButton::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *frmNavButton::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_frmNavButton.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int frmNavButton::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 15)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 15;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 15)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 15;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
