/****************************************************************************
** Meta object code from reading C++ file 'RobloxMainWindow.h'
**
** Created by: The Qt Meta Object Compiler version 63 (Qt 4.8.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "RobloxMainWindow.h"
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'RobloxMainWindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 63
#error "This file was generated using the moc from 4.8.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
static const uint qt_meta_data_RobloxMainWindow[] = {

 // content:
       6,       // revision
       0,       // classname
       0,    0, // classinfo
      39,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: signature, parameters, type, tag, flags
      28,   23,   18,   17, 0x0a,
      50,   17,   18,   17, 0x0a,
      61,   17,   17,   17, 0x08,
      82,   17,   17,   17, 0x08,
     110,  100,   17,   17, 0x08,
     136,  127,   17,   17, 0x08,
     159,   17,   17,   17, 0x08,
     169,   17,   17,   17, 0x08,
     180,   17,   17,   17, 0x08,
     192,   23,   18,   17, 0x08,
     216,   17,   18,   17, 0x08,
     229,   17,   18,   17, 0x08,
     253,   17,   18,   17, 0x08,
     279,  270,   18,   17, 0x08,
     311,  303,   17,   17, 0x08,
     331,   17,   17,   17, 0x08,
     357,   17,   17,   17, 0x08,
     372,   17,   17,   17, 0x08,
     393,   17,   17,   17, 0x08,
     413,   17,   17,   17, 0x08,
     421,   17,   17,   17, 0x08,
     434,   17,   17,   17, 0x08,
     449,   17,   17,   17, 0x08,
     469,   17,   17,   17, 0x08,
     490,  483,   17,   17, 0x08,
     513,   17,   17,   17, 0x08,
     542,   17,   17,   17, 0x08,
     562,   17,   17,   17, 0x08,
     588,  575,   17,   17, 0x08,
     623,  616,   17,   17, 0x08,
     653,   17,   17,   17, 0x08,
     669,   17,   17,   17, 0x08,
     692,   17,   17,   17, 0x08,
     719,  710,   17,   17, 0x08,
     757,  616,   17,   17, 0x08,

 // methods: signature, parameters, type, tag, flags
     789,   17,   17,   17, 0x02,
     804,   17,   17,   17, 0x02,
     819,   17,   17,   17, 0x02,
     836,  832,   18,   17, 0x02,

       0        // eod
};

static const char qt_meta_stringdata_RobloxMainWindow[] = {
    "RobloxMainWindow\0\0bool\0pDoc\0"
    "fileSave(IRobloxDoc*)\0fileSave()\0"
    "logIntervalCounter()\0sendOffCounters()\0"
    "isChecked\0commonSlot(bool)\0pClosure\0"
    "processAppEvent(void*)\0fileNew()\0"
    "fileOpen()\0fileClose()\0fileSaveAs(IRobloxDoc*)\0"
    "fileSaveAs()\0filePublishedProjects()\0"
    "openRecentFile()\0fileName\0"
    "openRecentFile(QString)\0checked\0"
    "openStartPage(bool)\0showInsertServiceDialog()\0"
    "instanceDump()\0openSettingsDialog()\0"
    "openPluginsFolder()\0about()\0onlineHelp()\0"
    "shortcutHelp()\0openObjectBrowser()\0"
    "fastLogDump()\0change\0toggleFullScreen(bool)\0"
    "onScriptInputReturnPressed()\0"
    "executeScriptFile()\0causeCrash()\0"
    "selectedItem\0onCustomToolButton(QString)\0"
    "action\0onMenuActionHovered(QAction*)\0"
    "onMinuteTimer()\0onDeleteSplashScreen()\0"
    "toggleBuildMode()\0topLevel\0"
    "onCommandToolBarTopLevelChanged(bool)\0"
    "sendActionCounterEvent(QString)\0"
    "closePlayDoc()\0saveAndClose()\0"
    "forceClose()\0doc\0requestDocClose(IRobloxDoc*)\0"
};

void RobloxMainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Q_ASSERT(staticMetaObject.cast(_o));
        RobloxMainWindow *_t = static_cast<RobloxMainWindow *>(_o);
        switch (_id) {
        case 0: { bool _r = _t->fileSave((*reinterpret_cast< IRobloxDoc*(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 1: { bool _r = _t->fileSave();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 2: _t->logIntervalCounter(); break;
        case 3: _t->sendOffCounters(); break;
        case 4: _t->commonSlot((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 5: _t->processAppEvent((*reinterpret_cast< void*(*)>(_a[1]))); break;
        case 6: _t->fileNew(); break;
        case 7: _t->fileOpen(); break;
        case 8: _t->fileClose(); break;
        case 9: { bool _r = _t->fileSaveAs((*reinterpret_cast< IRobloxDoc*(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 10: { bool _r = _t->fileSaveAs();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 11: { bool _r = _t->filePublishedProjects();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 12: { bool _r = _t->openRecentFile();
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 13: { bool _r = _t->openRecentFile((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        case 14: _t->openStartPage((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 15: _t->showInsertServiceDialog(); break;
        case 16: _t->instanceDump(); break;
        case 17: _t->openSettingsDialog(); break;
        case 18: _t->openPluginsFolder(); break;
        case 19: _t->about(); break;
        case 20: _t->onlineHelp(); break;
        case 21: _t->shortcutHelp(); break;
        case 22: _t->openObjectBrowser(); break;
        case 23: _t->fastLogDump(); break;
        case 24: _t->toggleFullScreen((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 25: _t->onScriptInputReturnPressed(); break;
        case 26: _t->executeScriptFile(); break;
        case 27: _t->causeCrash(); break;
        case 28: _t->onCustomToolButton((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 29: _t->onMenuActionHovered((*reinterpret_cast< QAction*(*)>(_a[1]))); break;
        case 30: _t->onMinuteTimer(); break;
        case 31: _t->onDeleteSplashScreen(); break;
        case 32: _t->toggleBuildMode(); break;
        case 33: _t->onCommandToolBarTopLevelChanged((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 34: _t->sendActionCounterEvent((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 35: _t->closePlayDoc(); break;
        case 36: _t->saveAndClose(); break;
        case 37: _t->forceClose(); break;
        case 38: { bool _r = _t->requestDocClose((*reinterpret_cast< IRobloxDoc*(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        default: ;
        }
    }
}

const QMetaObjectExtraData RobloxMainWindow::staticMetaObjectExtraData = {
    0,  qt_static_metacall 
};

const QMetaObject RobloxMainWindow::staticMetaObject = {
    { &QMainWindow::staticMetaObject, qt_meta_stringdata_RobloxMainWindow,
      qt_meta_data_RobloxMainWindow, &staticMetaObjectExtraData }
};

#ifdef Q_NO_DATA_RELOCATION
const QMetaObject &RobloxMainWindow::getStaticMetaObject() { return staticMetaObject; }
#endif //Q_NO_DATA_RELOCATION

const QMetaObject *RobloxMainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

void *RobloxMainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_RobloxMainWindow))
        return static_cast<void*>(const_cast< RobloxMainWindow*>(this));
    return QMainWindow::qt_metacast(_clname);
}

int RobloxMainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 39)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 39;
    }
    return _id;
}
QT_END_MOC_NAMESPACE
