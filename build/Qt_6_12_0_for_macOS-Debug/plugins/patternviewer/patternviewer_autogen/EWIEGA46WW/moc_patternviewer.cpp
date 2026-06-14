/****************************************************************************
** Meta object code from reading C++ file 'patternviewer.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../../../plugins/patternviewer/patternviewer.h"
#include <QtCore/qmetatype.h>
#include <QtCore/qplugin.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'patternviewer.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.0. It"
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
struct qt_meta_tag_ZN13PatternViewerE_t {};
} // unnamed namespace

template <> constexpr inline auto PatternViewer::qt_create_metaobjectdata<qt_meta_tag_ZN13PatternViewerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "PatternViewer",
        "setupImageUi",
        "",
        "clear",
        "zoomIn",
        "zoomOut",
        "resetZoom"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'setupImageUi'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'clear'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'zoomIn'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'zoomOut'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'resetZoom'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<PatternViewer, qt_meta_tag_ZN13PatternViewerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject PatternViewer::staticMetaObject = { {
    QMetaObject::SuperData::link<ViewerInterface::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13PatternViewerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13PatternViewerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN13PatternViewerE_t>.metaTypes,
    nullptr
} };

void PatternViewer::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<PatternViewer *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->setupImageUi(); break;
        case 1: _t->clear(); break;
        case 2: _t->zoomIn(); break;
        case 3: _t->zoomOut(); break;
        case 4: _t->resetZoom(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *PatternViewer::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PatternViewer::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13PatternViewerE_t>.strings))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "org.qt-project.Qt.Examples.DocumentViewer.ViewerInterface/1.0"))
        return static_cast< ViewerInterface*>(this);
    return ViewerInterface::qt_metacast(_clname);
}

int PatternViewer::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ViewerInterface::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 5;
    }
    return _id;
}

#ifdef QT_MOC_EXPORT_PLUGIN_V2
static constexpr unsigned char qt_pluginMetaDataV2_PatternViewer[] = {
    0xbf, 
    // "IID"
    0x02,  0x78,  0x19,  'c',  'o',  'm',  '.',  'm', 
    'i',  'r',  '.',  'q',  'u',  'i',  'l',  't', 
    'b',  'o',  'p',  '.',  'Q',  'u',  'i',  'l', 
    't',  'B',  'o',  'p', 
    // "className"
    0x03,  0x6d,  'P',  'a',  't',  't',  'e',  'r', 
    'n',  'V',  'i',  'e',  'w',  'e',  'r', 
    // "MetaData"
    0x04,  0xa1,  0x64,  'K',  'e',  'y',  's',  0x81, 
    0x6d,  'p',  'a',  't',  't',  'e',  'r',  'n', 
    'v',  'i',  'e',  'w',  'e',  'r', 
    0xff, 
};
QT_MOC_EXPORT_PLUGIN_V2(PatternViewer, PatternViewer, qt_pluginMetaDataV2_PatternViewer)
#else
QT_PLUGIN_METADATA_SECTION
Q_CONSTINIT static constexpr unsigned char qt_pluginMetaData_PatternViewer[] = {
    'Q', 'T', 'M', 'E', 'T', 'A', 'D', 'A', 'T', 'A', ' ', '!',
    // metadata version, Qt version, architectural requirements
    0, QT_VERSION_MAJOR, QT_VERSION_MINOR, qPluginArchRequirements(),
    0xbf, 
    // "IID"
    0x02,  0x78,  0x19,  'c',  'o',  'm',  '.',  'm', 
    'i',  'r',  '.',  'q',  'u',  'i',  'l',  't', 
    'b',  'o',  'p',  '.',  'Q',  'u',  'i',  'l', 
    't',  'B',  'o',  'p', 
    // "className"
    0x03,  0x6d,  'P',  'a',  't',  't',  'e',  'r', 
    'n',  'V',  'i',  'e',  'w',  'e',  'r', 
    // "MetaData"
    0x04,  0xa1,  0x64,  'K',  'e',  'y',  's',  0x81, 
    0x6d,  'p',  'a',  't',  't',  'e',  'r',  'n', 
    'v',  'i',  'e',  'w',  'e',  'r', 
    0xff, 
};
QT_MOC_EXPORT_PLUGIN(PatternViewer, PatternViewer)
#endif  // QT_MOC_EXPORT_PLUGIN_V2

QT_WARNING_POP
