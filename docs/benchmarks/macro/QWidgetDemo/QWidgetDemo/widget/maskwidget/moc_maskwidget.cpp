/****************************************************************************
** Meta object code from reading C++ file 'maskwidget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "maskwidget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'maskwidget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MaskWidget_t {
    QByteArrayData data[11];
    char stringdata0[111];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MaskWidget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MaskWidget_t qt_meta_stringdata_MaskWidget = {
    {
QT_MOC_LITERAL(0, 0, 10), // "MaskWidget"
QT_MOC_LITERAL(1, 11, 13), // "setMainWidget"
QT_MOC_LITERAL(2, 25, 0), // ""
QT_MOC_LITERAL(3, 26, 8), // "QWidget*"
QT_MOC_LITERAL(4, 35, 10), // "mainWidget"
QT_MOC_LITERAL(5, 46, 14), // "setDialogNames"
QT_MOC_LITERAL(6, 61, 11), // "dialogNames"
QT_MOC_LITERAL(7, 73, 10), // "setBgColor"
QT_MOC_LITERAL(8, 84, 7), // "bgColor"
QT_MOC_LITERAL(9, 92, 10), // "setOpacity"
QT_MOC_LITERAL(10, 103, 7) // "opacity"

    },
    "MaskWidget\0setMainWidget\0\0QWidget*\0"
    "mainWidget\0setDialogNames\0dialogNames\0"
    "setBgColor\0bgColor\0setOpacity\0opacity"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MaskWidget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   34,    2, 0x0a /* Public */,
       5,    1,   37,    2, 0x0a /* Public */,
       7,    1,   40,    2, 0x0a /* Public */,
       9,    1,   43,    2, 0x0a /* Public */,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::QStringList,    6,
    QMetaType::Void, QMetaType::QColor,    8,
    QMetaType::Void, QMetaType::Double,   10,

       0        // eod
};

void MaskWidget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MaskWidget *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->setMainWidget((*reinterpret_cast< QWidget*(*)>(_a[1]))); break;
        case 1: _t->setDialogNames((*reinterpret_cast< const QStringList(*)>(_a[1]))); break;
        case 2: _t->setBgColor((*reinterpret_cast< const QColor(*)>(_a[1]))); break;
        case 3: _t->setOpacity((*reinterpret_cast< double(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QWidget* >(); break;
            }
            break;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject MaskWidget::staticMetaObject = { {
    &QWidget::staticMetaObject,
    qt_meta_stringdata_MaskWidget.data,
    qt_meta_data_MaskWidget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MaskWidget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MaskWidget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MaskWidget.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int MaskWidget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
