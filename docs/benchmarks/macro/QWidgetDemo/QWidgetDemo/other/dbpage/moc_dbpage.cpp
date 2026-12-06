/****************************************************************************
** Meta object code from reading C++ file 'dbpage.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.8)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "dbpage.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dbpage.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.8. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_DbCountThread_t {
    QByteArrayData data[10];
    char stringdata0[78];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DbCountThread_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DbCountThread_t qt_meta_stringdata_DbCountThread = {
    {
QT_MOC_LITERAL(0, 0, 13), // "DbCountThread"
QT_MOC_LITERAL(1, 14, 12), // "receiveCount"
QT_MOC_LITERAL(2, 27, 0), // ""
QT_MOC_LITERAL(3, 28, 5), // "count"
QT_MOC_LITERAL(4, 34, 4), // "msec"
QT_MOC_LITERAL(5, 39, 11), // "setConnName"
QT_MOC_LITERAL(6, 51, 8), // "connName"
QT_MOC_LITERAL(7, 60, 6), // "setSql"
QT_MOC_LITERAL(8, 67, 3), // "sql"
QT_MOC_LITERAL(9, 71, 6) // "select"

    },
    "DbCountThread\0receiveCount\0\0count\0"
    "msec\0setConnName\0connName\0setSql\0sql\0"
    "select"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DbCountThread[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    2,   34,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    1,   39,    2, 0x0a /* Public */,
       7,    1,   42,    2, 0x0a /* Public */,
       9,    0,   45,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::UInt, QMetaType::Double,    3,    4,

 // slots: parameters
    QMetaType::Void, QMetaType::QString,    6,
    QMetaType::Void, QMetaType::QString,    8,
    QMetaType::Void,

       0        // eod
};

void DbCountThread::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DbCountThread *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->receiveCount((*reinterpret_cast< quint32(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 1: _t->setConnName((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->setSql((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 3: _t->select(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DbCountThread::*)(quint32 , double );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DbCountThread::receiveCount)) {
                *result = 0;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject DbCountThread::staticMetaObject = { {
    &QThread::staticMetaObject,
    qt_meta_stringdata_DbCountThread.data,
    qt_meta_data_DbCountThread,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *DbCountThread::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DbCountThread::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DbCountThread.stringdata0))
        return static_cast<void*>(this);
    return QThread::qt_metacast(_clname);
}

int DbCountThread::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QThread::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 4;
    }
    return _id;
}

// SIGNAL 0
void DbCountThread::receiveCount(quint32 _t1, double _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
struct qt_meta_stringdata_DbPage_t {
    QByteArrayData data[70];
    char stringdata0[848];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DbPage_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DbPage_t qt_meta_stringdata_DbPage = {
    {
QT_MOC_LITERAL(0, 0, 6), // "DbPage"
QT_MOC_LITERAL(1, 7, 11), // "receivePage"
QT_MOC_LITERAL(2, 19, 0), // ""
QT_MOC_LITERAL(3, 20, 11), // "pageCurrent"
QT_MOC_LITERAL(4, 32, 9), // "pageTotal"
QT_MOC_LITERAL(5, 42, 12), // "recordsTotal"
QT_MOC_LITERAL(6, 55, 14), // "recordsPerpage"
QT_MOC_LITERAL(7, 70, 12), // "receiveCount"
QT_MOC_LITERAL(8, 83, 5), // "count"
QT_MOC_LITERAL(9, 89, 4), // "msec"
QT_MOC_LITERAL(10, 94, 8), // "bindData"
QT_MOC_LITERAL(11, 103, 3), // "sql"
QT_MOC_LITERAL(12, 107, 10), // "getPageSql"
QT_MOC_LITERAL(13, 118, 17), // "slot_receiveCount"
QT_MOC_LITERAL(14, 136, 10), // "setControl"
QT_MOC_LITERAL(15, 147, 11), // "QTableView*"
QT_MOC_LITERAL(16, 159, 9), // "tableView"
QT_MOC_LITERAL(17, 169, 7), // "QLabel*"
QT_MOC_LITERAL(18, 177, 12), // "labPageTotal"
QT_MOC_LITERAL(19, 190, 14), // "labPageCurrent"
QT_MOC_LITERAL(20, 205, 15), // "labRecordsTotal"
QT_MOC_LITERAL(21, 221, 17), // "labRecordsPerpage"
QT_MOC_LITERAL(22, 239, 13), // "labSelectTime"
QT_MOC_LITERAL(23, 253, 13), // "labSelectInfo"
QT_MOC_LITERAL(24, 267, 16), // "QAbstractButton*"
QT_MOC_LITERAL(25, 284, 8), // "btnFirst"
QT_MOC_LITERAL(26, 293, 11), // "btnPrevious"
QT_MOC_LITERAL(27, 305, 7), // "btnNext"
QT_MOC_LITERAL(28, 313, 7), // "btnLast"
QT_MOC_LITERAL(29, 321, 9), // "countName"
QT_MOC_LITERAL(30, 331, 8), // "connName"
QT_MOC_LITERAL(31, 340, 11), // "setConnName"
QT_MOC_LITERAL(32, 352, 9), // "setDbType"
QT_MOC_LITERAL(33, 362, 6), // "DbType"
QT_MOC_LITERAL(34, 369, 6), // "dbType"
QT_MOC_LITERAL(35, 376, 12), // "setTableName"
QT_MOC_LITERAL(36, 389, 9), // "tableName"
QT_MOC_LITERAL(37, 399, 15), // "setSelectColumn"
QT_MOC_LITERAL(38, 415, 12), // "selectColumn"
QT_MOC_LITERAL(39, 428, 11), // "setOrderSql"
QT_MOC_LITERAL(40, 440, 8), // "orderSql"
QT_MOC_LITERAL(41, 449, 11), // "setWhereSql"
QT_MOC_LITERAL(42, 461, 8), // "whereSql"
QT_MOC_LITERAL(43, 470, 17), // "setRecordsPerpage"
QT_MOC_LITERAL(44, 488, 14), // "setColumnNames"
QT_MOC_LITERAL(45, 503, 14), // "QList<QString>"
QT_MOC_LITERAL(46, 518, 11), // "columnNames"
QT_MOC_LITERAL(47, 530, 15), // "setColumnWidths"
QT_MOC_LITERAL(48, 546, 10), // "QList<int>"
QT_MOC_LITERAL(49, 557, 12), // "columnWidths"
QT_MOC_LITERAL(50, 570, 12), // "setAllCenter"
QT_MOC_LITERAL(51, 583, 9), // "allCenter"
QT_MOC_LITERAL(52, 593, 20), // "setAlignCenterColumn"
QT_MOC_LITERAL(53, 614, 17), // "alignCenterColumn"
QT_MOC_LITERAL(54, 632, 19), // "setAlignRightColumn"
QT_MOC_LITERAL(55, 652, 16), // "alignRightColumn"
QT_MOC_LITERAL(56, 669, 20), // "setInsertColumnIndex"
QT_MOC_LITERAL(57, 690, 17), // "insertColumnIndex"
QT_MOC_LITERAL(58, 708, 19), // "setInsertColumnName"
QT_MOC_LITERAL(59, 728, 16), // "insertColumnName"
QT_MOC_LITERAL(60, 745, 20), // "setInsertColumnWidth"
QT_MOC_LITERAL(61, 766, 17), // "insertColumnWidth"
QT_MOC_LITERAL(62, 784, 15), // "changeBtnEnable"
QT_MOC_LITERAL(63, 800, 6), // "select"
QT_MOC_LITERAL(64, 807, 10), // "selectPage"
QT_MOC_LITERAL(65, 818, 4), // "page"
QT_MOC_LITERAL(66, 823, 5), // "first"
QT_MOC_LITERAL(67, 829, 8), // "previous"
QT_MOC_LITERAL(68, 838, 4), // "next"
QT_MOC_LITERAL(69, 843, 4) // "last"

    },
    "DbPage\0receivePage\0\0pageCurrent\0"
    "pageTotal\0recordsTotal\0recordsPerpage\0"
    "receiveCount\0count\0msec\0bindData\0sql\0"
    "getPageSql\0slot_receiveCount\0setControl\0"
    "QTableView*\0tableView\0QLabel*\0"
    "labPageTotal\0labPageCurrent\0labRecordsTotal\0"
    "labRecordsPerpage\0labSelectTime\0"
    "labSelectInfo\0QAbstractButton*\0btnFirst\0"
    "btnPrevious\0btnNext\0btnLast\0countName\0"
    "connName\0setConnName\0setDbType\0DbType\0"
    "dbType\0setTableName\0tableName\0"
    "setSelectColumn\0selectColumn\0setOrderSql\0"
    "orderSql\0setWhereSql\0whereSql\0"
    "setRecordsPerpage\0setColumnNames\0"
    "QList<QString>\0columnNames\0setColumnWidths\0"
    "QList<int>\0columnWidths\0setAllCenter\0"
    "allCenter\0setAlignCenterColumn\0"
    "alignCenterColumn\0setAlignRightColumn\0"
    "alignRightColumn\0setInsertColumnIndex\0"
    "insertColumnIndex\0setInsertColumnName\0"
    "insertColumnName\0setInsertColumnWidth\0"
    "insertColumnWidth\0changeBtnEnable\0"
    "select\0selectPage\0page\0first\0previous\0"
    "next\0last"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DbPage[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      35,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    4,  189,    2, 0x06 /* Public */,
       7,    2,  198,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
      10,    1,  203,    2, 0x08 /* Private */,
      12,    0,  206,    2, 0x08 /* Private */,
      13,    2,  207,    2, 0x08 /* Private */,
      14,   13,  212,    2, 0x0a /* Public */,
      14,   12,  239,    2, 0x2a /* Public | MethodCloned */,
      14,    9,  264,    2, 0x0a /* Public */,
      14,    8,  283,    2, 0x2a /* Public | MethodCloned */,
      14,    7,  300,    2, 0x0a /* Public */,
      14,    6,  315,    2, 0x2a /* Public | MethodCloned */,
      14,    3,  328,    2, 0x0a /* Public */,
      14,    2,  335,    2, 0x2a /* Public | MethodCloned */,
      31,    1,  340,    2, 0x0a /* Public */,
      32,    1,  343,    2, 0x0a /* Public */,
      35,    1,  346,    2, 0x0a /* Public */,
      37,    1,  349,    2, 0x0a /* Public */,
      39,    1,  352,    2, 0x0a /* Public */,
      41,    1,  355,    2, 0x0a /* Public */,
      43,    1,  358,    2, 0x0a /* Public */,
      44,    1,  361,    2, 0x0a /* Public */,
      47,    1,  364,    2, 0x0a /* Public */,
      50,    1,  367,    2, 0x0a /* Public */,
      52,    1,  370,    2, 0x0a /* Public */,
      54,    1,  373,    2, 0x0a /* Public */,
      56,    1,  376,    2, 0x0a /* Public */,
      58,    1,  379,    2, 0x0a /* Public */,
      60,    1,  382,    2, 0x0a /* Public */,
      62,    0,  385,    2, 0x0a /* Public */,
      63,    0,  386,    2, 0x0a /* Public */,
      64,    1,  387,    2, 0x0a /* Public */,
      66,    0,  390,    2, 0x0a /* Public */,
      67,    0,  391,    2, 0x0a /* Public */,
      68,    0,  392,    2, 0x0a /* Public */,
      69,    0,  393,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void, QMetaType::UInt, QMetaType::UInt, QMetaType::UInt, QMetaType::UInt,    3,    4,    5,    6,
    QMetaType::Void, QMetaType::UInt, QMetaType::Double,    8,    9,

 // slots: parameters
    QMetaType::Void, QMetaType::QString,   11,
    QMetaType::QString,
    QMetaType::Void, QMetaType::UInt, QMetaType::Double,    8,    9,
    QMetaType::Void, 0x80000000 | 15, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 24, 0x80000000 | 24, 0x80000000 | 24, 0x80000000 | 24, QMetaType::QString, QMetaType::QString,   16,   18,   19,   20,   21,   22,   23,   25,   26,   27,   28,   29,   30,
    QMetaType::Void, 0x80000000 | 15, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 24, 0x80000000 | 24, 0x80000000 | 24, 0x80000000 | 24, QMetaType::QString,   16,   18,   19,   20,   21,   22,   23,   25,   26,   27,   28,   29,
    QMetaType::Void, 0x80000000 | 15, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, QMetaType::QString, QMetaType::QString,   16,   18,   19,   20,   21,   22,   23,   29,   30,
    QMetaType::Void, 0x80000000 | 15, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, 0x80000000 | 17, QMetaType::QString,   16,   18,   19,   20,   21,   22,   23,   29,
    QMetaType::Void, 0x80000000 | 15, 0x80000000 | 24, 0x80000000 | 24, 0x80000000 | 24, 0x80000000 | 24, QMetaType::QString, QMetaType::QString,   16,   25,   26,   27,   28,   29,   30,
    QMetaType::Void, 0x80000000 | 15, 0x80000000 | 24, 0x80000000 | 24, 0x80000000 | 24, 0x80000000 | 24, QMetaType::QString,   16,   25,   26,   27,   28,   29,
    QMetaType::Void, 0x80000000 | 15, QMetaType::QString, QMetaType::QString,   16,   29,   30,
    QMetaType::Void, 0x80000000 | 15, QMetaType::QString,   16,   29,
    QMetaType::Void, QMetaType::QString,   30,
    QMetaType::Void, 0x80000000 | 33,   34,
    QMetaType::Void, QMetaType::QString,   36,
    QMetaType::Void, QMetaType::QString,   38,
    QMetaType::Void, QMetaType::QString,   40,
    QMetaType::Void, QMetaType::QString,   42,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, 0x80000000 | 45,   46,
    QMetaType::Void, 0x80000000 | 48,   49,
    QMetaType::Void, QMetaType::Bool,   51,
    QMetaType::Void, 0x80000000 | 48,   53,
    QMetaType::Void, 0x80000000 | 48,   55,
    QMetaType::Void, QMetaType::Int,   57,
    QMetaType::Void, QMetaType::QString,   59,
    QMetaType::Void, QMetaType::Int,   61,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   65,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void DbPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<DbPage *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->receivePage((*reinterpret_cast< quint32(*)>(_a[1])),(*reinterpret_cast< quint32(*)>(_a[2])),(*reinterpret_cast< quint32(*)>(_a[3])),(*reinterpret_cast< quint32(*)>(_a[4]))); break;
        case 1: _t->receiveCount((*reinterpret_cast< quint32(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 2: _t->bindData((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 3: { QString _r = _t->getPageSql();
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 4: _t->slot_receiveCount((*reinterpret_cast< quint32(*)>(_a[1])),(*reinterpret_cast< double(*)>(_a[2]))); break;
        case 5: _t->setControl((*reinterpret_cast< QTableView*(*)>(_a[1])),(*reinterpret_cast< QLabel*(*)>(_a[2])),(*reinterpret_cast< QLabel*(*)>(_a[3])),(*reinterpret_cast< QLabel*(*)>(_a[4])),(*reinterpret_cast< QLabel*(*)>(_a[5])),(*reinterpret_cast< QLabel*(*)>(_a[6])),(*reinterpret_cast< QLabel*(*)>(_a[7])),(*reinterpret_cast< QAbstractButton*(*)>(_a[8])),(*reinterpret_cast< QAbstractButton*(*)>(_a[9])),(*reinterpret_cast< QAbstractButton*(*)>(_a[10])),(*reinterpret_cast< QAbstractButton*(*)>(_a[11])),(*reinterpret_cast< const QString(*)>(_a[12])),(*reinterpret_cast< const QString(*)>(_a[13]))); break;
        case 6: _t->setControl((*reinterpret_cast< QTableView*(*)>(_a[1])),(*reinterpret_cast< QLabel*(*)>(_a[2])),(*reinterpret_cast< QLabel*(*)>(_a[3])),(*reinterpret_cast< QLabel*(*)>(_a[4])),(*reinterpret_cast< QLabel*(*)>(_a[5])),(*reinterpret_cast< QLabel*(*)>(_a[6])),(*reinterpret_cast< QLabel*(*)>(_a[7])),(*reinterpret_cast< QAbstractButton*(*)>(_a[8])),(*reinterpret_cast< QAbstractButton*(*)>(_a[9])),(*reinterpret_cast< QAbstractButton*(*)>(_a[10])),(*reinterpret_cast< QAbstractButton*(*)>(_a[11])),(*reinterpret_cast< const QString(*)>(_a[12]))); break;
        case 7: _t->setControl((*reinterpret_cast< QTableView*(*)>(_a[1])),(*reinterpret_cast< QLabel*(*)>(_a[2])),(*reinterpret_cast< QLabel*(*)>(_a[3])),(*reinterpret_cast< QLabel*(*)>(_a[4])),(*reinterpret_cast< QLabel*(*)>(_a[5])),(*reinterpret_cast< QLabel*(*)>(_a[6])),(*reinterpret_cast< QLabel*(*)>(_a[7])),(*reinterpret_cast< const QString(*)>(_a[8])),(*reinterpret_cast< const QString(*)>(_a[9]))); break;
        case 8: _t->setControl((*reinterpret_cast< QTableView*(*)>(_a[1])),(*reinterpret_cast< QLabel*(*)>(_a[2])),(*reinterpret_cast< QLabel*(*)>(_a[3])),(*reinterpret_cast< QLabel*(*)>(_a[4])),(*reinterpret_cast< QLabel*(*)>(_a[5])),(*reinterpret_cast< QLabel*(*)>(_a[6])),(*reinterpret_cast< QLabel*(*)>(_a[7])),(*reinterpret_cast< const QString(*)>(_a[8]))); break;
        case 9: _t->setControl((*reinterpret_cast< QTableView*(*)>(_a[1])),(*reinterpret_cast< QAbstractButton*(*)>(_a[2])),(*reinterpret_cast< QAbstractButton*(*)>(_a[3])),(*reinterpret_cast< QAbstractButton*(*)>(_a[4])),(*reinterpret_cast< QAbstractButton*(*)>(_a[5])),(*reinterpret_cast< const QString(*)>(_a[6])),(*reinterpret_cast< const QString(*)>(_a[7]))); break;
        case 10: _t->setControl((*reinterpret_cast< QTableView*(*)>(_a[1])),(*reinterpret_cast< QAbstractButton*(*)>(_a[2])),(*reinterpret_cast< QAbstractButton*(*)>(_a[3])),(*reinterpret_cast< QAbstractButton*(*)>(_a[4])),(*reinterpret_cast< QAbstractButton*(*)>(_a[5])),(*reinterpret_cast< const QString(*)>(_a[6]))); break;
        case 11: _t->setControl((*reinterpret_cast< QTableView*(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2])),(*reinterpret_cast< const QString(*)>(_a[3]))); break;
        case 12: _t->setControl((*reinterpret_cast< QTableView*(*)>(_a[1])),(*reinterpret_cast< const QString(*)>(_a[2]))); break;
        case 13: _t->setConnName((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 14: _t->setDbType((*reinterpret_cast< const DbType(*)>(_a[1]))); break;
        case 15: _t->setTableName((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 16: _t->setSelectColumn((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 17: _t->setOrderSql((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 18: _t->setWhereSql((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 19: _t->setRecordsPerpage((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 20: _t->setColumnNames((*reinterpret_cast< const QList<QString>(*)>(_a[1]))); break;
        case 21: _t->setColumnWidths((*reinterpret_cast< const QList<int>(*)>(_a[1]))); break;
        case 22: _t->setAllCenter((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 23: _t->setAlignCenterColumn((*reinterpret_cast< const QList<int>(*)>(_a[1]))); break;
        case 24: _t->setAlignRightColumn((*reinterpret_cast< const QList<int>(*)>(_a[1]))); break;
        case 25: _t->setInsertColumnIndex((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 26: _t->setInsertColumnName((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 27: _t->setInsertColumnWidth((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 28: _t->changeBtnEnable(); break;
        case 29: _t->select(); break;
        case 30: _t->selectPage((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 31: _t->first(); break;
        case 32: _t->previous(); break;
        case 33: _t->next(); break;
        case 34: _t->last(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 5:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 10:
            case 9:
            case 8:
            case 7:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QAbstractButton* >(); break;
            case 6:
            case 5:
            case 4:
            case 3:
            case 2:
            case 1:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QLabel* >(); break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QTableView* >(); break;
            }
            break;
        case 6:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 10:
            case 9:
            case 8:
            case 7:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QAbstractButton* >(); break;
            case 6:
            case 5:
            case 4:
            case 3:
            case 2:
            case 1:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QLabel* >(); break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QTableView* >(); break;
            }
            break;
        case 7:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 6:
            case 5:
            case 4:
            case 3:
            case 2:
            case 1:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QLabel* >(); break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QTableView* >(); break;
            }
            break;
        case 8:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 6:
            case 5:
            case 4:
            case 3:
            case 2:
            case 1:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QLabel* >(); break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QTableView* >(); break;
            }
            break;
        case 9:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 4:
            case 3:
            case 2:
            case 1:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QAbstractButton* >(); break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QTableView* >(); break;
            }
            break;
        case 10:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 4:
            case 3:
            case 2:
            case 1:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QAbstractButton* >(); break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QTableView* >(); break;
            }
            break;
        case 11:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QTableView* >(); break;
            }
            break;
        case 12:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QTableView* >(); break;
            }
            break;
        case 20:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<QString> >(); break;
            }
            break;
        case 21:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<int> >(); break;
            }
            break;
        case 23:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<int> >(); break;
            }
            break;
        case 24:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QList<int> >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (DbPage::*)(quint32 , quint32 , quint32 , quint32 );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DbPage::receivePage)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (DbPage::*)(quint32 , double );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&DbPage::receiveCount)) {
                *result = 1;
                return;
            }
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject DbPage::staticMetaObject = { {
    &QObject::staticMetaObject,
    qt_meta_stringdata_DbPage.data,
    qt_meta_data_DbPage,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *DbPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DbPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_DbPage.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int DbPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 35)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 35;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 35)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 35;
    }
    return _id;
}

// SIGNAL 0
void DbPage::receivePage(quint32 _t1, quint32 _t2, quint32 _t3, quint32 _t4)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)), const_cast<void*>(reinterpret_cast<const void*>(&_t3)), const_cast<void*>(reinterpret_cast<const void*>(&_t4)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void DbPage::receiveCount(quint32 _t1, double _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
