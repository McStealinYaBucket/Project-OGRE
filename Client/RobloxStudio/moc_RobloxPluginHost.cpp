/****************************************************************************
** Meta object code from reading C++ file 'RobloxPluginHost.h'
**
** Created by: The Qt Meta Object Compiler version 63 (Qt 4.8.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "RobloxPluginHost.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'RobloxPluginHost.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 63
#error "This file was generated using the moc from 4.8.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_RobloxPluginHost[] = {

 // content:
       6,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: signature, parameters, type, tag, flags
      18,   17,   17,   17, 0x08,
      54,   39,   17,   17, 0x08,
     124,   83,   17,   17, 0x08,
     187,  172,   17,   17, 0x08,

       0        // eod
};

static const char qt_meta_stringdata_RobloxPluginHost[] = {
    "RobloxPluginHost\0\0handlePluginAction()\0"
    "toolbarID,name\0onCreateToolbar(int,QString)\0"
    "toolbarID,actionID,text,tooltip,iconName\0"
    "onCreateButton(int,int,QString,QString,QString)\0"
    "toolbarID,show\0onShowToolbar(int,bool)\0"
};

void RobloxPluginHost::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Q_ASSERT(staticMetaObject.cast(_o));
        RobloxPluginHost *_t = static_cast<RobloxPluginHost *>(_o);
        switch (_id) {
        case 0: _t->handlePluginAction(); break;
        case 1: _t->onCreateToolbar((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 2: _t->onCreateButton((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3])),(*reinterpret_cast< QString(*)>(_a[4])),(*reinterpret_cast< QString(*)>(_a[5]))); break;
        case 3: _t->onShowToolbar((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< bool(*)>(_a[2]))); break;
        default: ;
        }
    }
}

const QMetaObjectExtraData RobloxPluginHost::staticMetaObjectExtraData = {
    0,  qt_static_metacall 
};

const QMetaObject RobloxPluginHost::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_RobloxPluginHost,
      qt_meta_data_RobloxPluginHost, &staticMetaObjectExtraData }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &RobloxPluginHost::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *RobloxPluginHost::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *RobloxPluginHost::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_RobloxPluginHost))
        return static_cast<void*>(const_cast< RobloxPluginHost*>(this));
    return QObject::qt_metacast(_clname);
}

int RobloxPluginHost::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    return _id;
}
QT_END_MOC_NAMESPACE
