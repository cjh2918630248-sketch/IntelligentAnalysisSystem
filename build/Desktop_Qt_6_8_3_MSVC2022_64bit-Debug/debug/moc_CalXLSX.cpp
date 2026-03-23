/****************************************************************************
** Meta object code from reading C++ file 'CalXLSX.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.8.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../CalXLSX.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CalXLSX.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.8.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN7CalXLSXE_t {};
} // unnamed namespace


#ifdef QT_MOC_HAS_STRINGDATA
static constexpr auto qt_meta_stringdata_ZN7CalXLSXE = QtMocHelpers::stringData(
    "CalXLSX",
    "onThermocoupleUpdated",
    "",
    "tcNum",
    "channelNum",
    "getRisenStartTmp",
    "MainWidget*",
    "mainWidget",
    "risenStartTempValue",
    "getRisenEndTmp",
    "risenEndTempValue",
    "getHoldStartTmp",
    "holdStartTempValue",
    "getHoldEndTmp",
    "holdEndTempValue",
    "getReduceStartTmp",
    "reduceStartTempValue",
    "getReduceEndTmp",
    "reduceEndTempValue",
    "getRisenMinRate",
    "getRisenMaxRate",
    "getReduceMinRate",
    "getReduceMaxRate"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA

Q_CONSTINIT static const uint qt_meta_data_ZN7CalXLSXE[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      11,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    2,   80,    2, 0x0a,    1 /* Public */,
       5,    2,   85,    2, 0x0a,    4 /* Public */,
       9,    2,   90,    2, 0x0a,    7 /* Public */,
      11,    2,   95,    2, 0x0a,   10 /* Public */,
      13,    2,  100,    2, 0x0a,   13 /* Public */,
      15,    2,  105,    2, 0x0a,   16 /* Public */,
      17,    2,  110,    2, 0x0a,   19 /* Public */,
      19,    0,  115,    2, 0x0a,   22 /* Public */,
      20,    0,  116,    2, 0x0a,   23 /* Public */,
      21,    0,  117,    2, 0x0a,   24 /* Public */,
      22,    0,  118,    2, 0x0a,   25 /* Public */,

 // slots: parameters
    QMetaType::Void, QMetaType::Int, QMetaType::QString,    3,    4,
    QMetaType::Double, 0x80000000 | 6, QMetaType::Double,    7,    8,
    QMetaType::Double, 0x80000000 | 6, QMetaType::Double,    7,   10,
    QMetaType::Double, 0x80000000 | 6, QMetaType::Double,    7,   12,
    QMetaType::Double, 0x80000000 | 6, QMetaType::Double,    7,   14,
    QMetaType::Double, 0x80000000 | 6, QMetaType::Double,    7,   16,
    QMetaType::Double, 0x80000000 | 6, QMetaType::Double,    7,   18,
    QMetaType::Double,
    QMetaType::Double,
    QMetaType::Double,
    QMetaType::Double,

       0        // eod
};

Q_CONSTINIT const QMetaObject CalXLSX::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_ZN7CalXLSXE.offsetsAndSizes,
    qt_meta_data_ZN7CalXLSXE,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_tag_ZN7CalXLSXE_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<CalXLSX, std::true_type>,
        // method 'onThermocoupleUpdated'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'getRisenStartTmp'
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        QtPrivate::TypeAndForceComplete<MainWidget *, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'getRisenEndTmp'
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        QtPrivate::TypeAndForceComplete<MainWidget *, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'getHoldStartTmp'
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        QtPrivate::TypeAndForceComplete<MainWidget *, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'getHoldEndTmp'
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        QtPrivate::TypeAndForceComplete<MainWidget *, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'getReduceStartTmp'
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        QtPrivate::TypeAndForceComplete<MainWidget *, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'getReduceEndTmp'
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        QtPrivate::TypeAndForceComplete<MainWidget *, std::false_type>,
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'getRisenMinRate'
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'getRisenMaxRate'
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'getReduceMinRate'
        QtPrivate::TypeAndForceComplete<double, std::false_type>,
        // method 'getReduceMaxRate'
        QtPrivate::TypeAndForceComplete<double, std::false_type>
    >,
    nullptr
} };

void CalXLSX::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<CalXLSX *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->onThermocoupleUpdated((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 1: { double _r = _t->getRisenStartTmp((*reinterpret_cast< std::add_pointer_t<MainWidget*>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 2: { double _r = _t->getRisenEndTmp((*reinterpret_cast< std::add_pointer_t<MainWidget*>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 3: { double _r = _t->getHoldStartTmp((*reinterpret_cast< std::add_pointer_t<MainWidget*>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 4: { double _r = _t->getHoldEndTmp((*reinterpret_cast< std::add_pointer_t<MainWidget*>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 5: { double _r = _t->getReduceStartTmp((*reinterpret_cast< std::add_pointer_t<MainWidget*>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 6: { double _r = _t->getReduceEndTmp((*reinterpret_cast< std::add_pointer_t<MainWidget*>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<double>>(_a[2])));
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 7: { double _r = _t->getRisenMinRate();
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 8: { double _r = _t->getRisenMaxRate();
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 9: { double _r = _t->getReduceMinRate();
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        case 10: { double _r = _t->getReduceMaxRate();
            if (_a[0]) *reinterpret_cast< double*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< MainWidget* >(); break;
            }
            break;
        case 2:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< MainWidget* >(); break;
            }
            break;
        case 3:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< MainWidget* >(); break;
            }
            break;
        case 4:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< MainWidget* >(); break;
            }
            break;
        case 5:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< MainWidget* >(); break;
            }
            break;
        case 6:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< MainWidget* >(); break;
            }
            break;
        }
    }
}

const QMetaObject *CalXLSX::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *CalXLSX::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ZN7CalXLSXE.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int CalXLSX::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    return _id;
}
QT_WARNING_POP
