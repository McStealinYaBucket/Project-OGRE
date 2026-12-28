/****************************************************************************
** Meta object code from reading C++ file 'RbxWorkspace.h'
**
** Created by: The Qt Meta Object Compiler version 63 (Qt 4.8.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "RbxWorkspace.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'RbxWorkspace.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 63
#error "This file was generated using the moc from 4.8.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_RbxWorkspace[] = {

 // content:
       6,       // revision
       0,       // classname
       0,    0, // classinfo
      18,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: signature, parameters, type, tag, flags
      27,   14,   13,   13, 0x05,
      51,   13,   13,   13, 0x05,
      64,   13,   13,   13, 0x05,
      76,   13,   13,   13, 0x05,

 // slots: signature, parameters, type, tag, flags
     101,   93,   88,   13, 0x0a,
     118,   13,   88,   13, 0x0a,
     125,   13,   13,   13, 0x0a,
     181,  163,   88,   13, 0x0a,
     231,  216,   88,   13, 0x0a,
     264,   13,  255,   13, 0x0a,
     285,  281,   88,   13, 0x0a,
     310,  301,   88,   13, 0x0a,
     333,  281,   88,   13, 0x0a,
     352,   13,   88,   13, 0x0a,
     403,  368,   13,   13, 0x0a,
     439,   13,   88,   13, 0x0a,
     488,  457,   13,   13, 0x0a,

 // methods: signature, parameters, type, tag, flags
     535,  526,   13,   13, 0x02,

       0        // eod
};

static const char qt_meta_stringdata_RbxWorkspace[] = {
    "RbxWorkspace\0\0width,height\0"
    "thumbnailTaken(int,int)\0closeEvent()\0"
    "hideEvent()\0showEvent()\0bool\0saveUrl\0"
    "SaveUrl(QString)\0Save()\0"
    "handleTakeThumbnail(QAbstractButton*)\0"
    "ticket,url,script\0StartGame(QString,QString,QString)\0"
    "recentFileName\0OpenRecentFile(QString)\0"
    "QObject*\0WriteSelection()\0url\0"
    "Insert(QString)\0selector\0"
    "TakeThumbnail(QString)\0StartDrag(QString)\0"
    "OpenPicFolder()\0doPost,postSetting,fileName,seoStr\0"
    "PostImage(bool,int,QString,QString)\0"
    "OpenVideoFolder()\0token,doPost,postSetting,title\0"
    "UploadVideo(QString,bool,int,QString)\0"
    "fileName\0onScreenShotFinished_MT(QString)\0"
};

void RbxWorkspace::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Q_ASSERT(staticMetaObject.cast(_o));
        RbxWorkspace *_t = static_cast<RbxWorkspace *>(_o);
        switch (_id) {
        case 0: _t->thumbnailTaken((*reinterpret_cast< int(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 1: _t->closeEvent(); break;
        case 2: _t->hideEvent(); break;
        case 3: _t->showEvent(); break;
        case 4: { bool _r = _t->SaveUrl((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 5: { bool _r = _t->Save();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 6: _t->handleTakeThumbnail((*reinterpret_cast< QAbstractButton*(*)>(_a[1]))); break;
        case 7: { bool _r = _t->StartGame((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 8: { bool _r = _t->OpenRecentFile((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 9: { QObject* _r = _t->WriteSelection();
            if (_a[0]) *reinterpret_cast< QObject**>(_a[0]) = _r; }  break;
        case 10: { bool _r = _t->Insert((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 11: { bool _r = _t->TakeThumbnail((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 12: { bool _r = _t->StartDrag((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 13: { bool _r = _t->OpenPicFolder();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 14: _t->PostImage((*reinterpret_cast< bool(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3])),(*reinterpret_cast< QString(*)>(_a[4]))); break;
        case 15: { bool _r = _t->OpenVideoFolder();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 16: _t->UploadVideo((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< bool(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3])),(*reinterpret_cast< QString(*)>(_a[4]))); break;
        case 17: _t->onScreenShotFinished_MT((*reinterpret_cast< QString(*)>(_a[1]))); break;
        default: ;
        }
    }
}

const QMetaObjectExtraData RbxWorkspace::staticMetaObjectExtraData = {
    0,  qt_static_metacall 
};

const QMetaObject RbxWorkspace::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_RbxWorkspace,
      qt_meta_data_RbxWorkspace, &staticMetaObjectExtraData }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &RbxWorkspace::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *RbxWorkspace::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *RbxWorkspace::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_RbxWorkspace))
        return static_cast<void*>(const_cast< RbxWorkspace*>(this));
    return QObject::qt_metacast(_clname);
}

int RbxWorkspace::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 18)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    }
    return _id;
}

// SIGNAL 0
void RbxWorkspace::thumbnailTaken(int _t1, int _t2)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void RbxWorkspace::closeEvent()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// SIGNAL 2
void RbxWorkspace::hideEvent()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// SIGNAL 3
void RbxWorkspace::showEvent()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}
QT_END_MOC_NAMESPACE
