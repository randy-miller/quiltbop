/****************************************************************************
** Meta object code from reading C++ file 'hoverwatcher.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../../../plugins/pdfviewer/hoverwatcher.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'hoverwatcher.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN12HoverWatcherE_t {};
} // unnamed namespace

template <> constexpr inline auto HoverWatcher::qt_create_metaobjectdata<qt_meta_tag_ZN12HoverWatcherE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "HoverWatcher",
        "entered",
        "",
        "mousePressed",
        "mouseReleased",
        "left",
        "hoverAction",
        "HoverAction",
        "action",
        "setCursorShape",
        "type",
        "Qt::CursorShape",
        "shape",
        "unSetCursorShape",
        "setMouseButtons",
        "Qt::MouseButtons",
        "buttons",
        "setMouseButton",
        "Qt::MouseButton",
        "button",
        "enable",
        "handleScrollerStateChange",
        "QScroller::State",
        "state",
        "Entered",
        "MousePress",
        "MouseRelease",
        "Left",
        "Ignore"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'entered'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'mousePressed'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'mouseReleased'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'left'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'hoverAction'
        QtMocHelpers::SignalData<void(enum HoverAction)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 7, 8 },
        }}),
        // Slot 'setCursorShape'
        QtMocHelpers::SlotData<void(enum HoverAction, Qt::CursorShape)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 7, 10 }, { 0x80000000 | 11, 12 },
        }}),
        // Slot 'unSetCursorShape'
        QtMocHelpers::SlotData<void(enum HoverAction)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 7, 10 },
        }}),
        // Slot 'setMouseButtons'
        QtMocHelpers::SlotData<void(Qt::MouseButtons)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 15, 16 },
        }}),
        // Slot 'setMouseButton'
        QtMocHelpers::SlotData<void(Qt::MouseButton, bool)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 18, 19 }, { QMetaType::Bool, 20 },
        }}),
        // Slot 'handleScrollerStateChange'
        QtMocHelpers::SlotData<void(QScroller::State)>(21, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 22, 23 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
        // enum 'HoverAction'
        QtMocHelpers::EnumData<enum HoverAction>(7, 7, QMC::EnumFlags{}).add({
            {   24, HoverAction::Entered },
            {   25, HoverAction::MousePress },
            {   26, HoverAction::MouseRelease },
            {   27, HoverAction::Left },
            {   28, HoverAction::Ignore },
        }),
    };
    return QtMocHelpers::metaObjectData<HoverWatcher, qt_meta_tag_ZN12HoverWatcherE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject HoverWatcher::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12HoverWatcherE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12HoverWatcherE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN12HoverWatcherE_t>.metaTypes,
    nullptr
} };

void HoverWatcher::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<HoverWatcher *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->entered(); break;
        case 1: _t->mousePressed(); break;
        case 2: _t->mouseReleased(); break;
        case 3: _t->left(); break;
        case 4: _t->hoverAction((*reinterpret_cast<std::add_pointer_t<enum HoverAction>>(_a[1]))); break;
        case 5: _t->setCursorShape((*reinterpret_cast<std::add_pointer_t<enum HoverAction>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Qt::CursorShape>>(_a[2]))); break;
        case 6: _t->unSetCursorShape((*reinterpret_cast<std::add_pointer_t<enum HoverAction>>(_a[1]))); break;
        case 7: _t->setMouseButtons((*reinterpret_cast<std::add_pointer_t<Qt::MouseButtons>>(_a[1]))); break;
        case 8: _t->setMouseButton((*reinterpret_cast<std::add_pointer_t<Qt::MouseButton>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 9: _t->handleScrollerStateChange((*reinterpret_cast<std::add_pointer_t<QScroller::State>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (HoverWatcher::*)()>(_a, &HoverWatcher::entered, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (HoverWatcher::*)()>(_a, &HoverWatcher::mousePressed, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (HoverWatcher::*)()>(_a, &HoverWatcher::mouseReleased, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (HoverWatcher::*)()>(_a, &HoverWatcher::left, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (HoverWatcher::*)(HoverAction )>(_a, &HoverWatcher::hoverAction, 4))
            return;
    }
}

const QMetaObject *HoverWatcher::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *HoverWatcher::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12HoverWatcherE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int HoverWatcher::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void HoverWatcher::entered()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void HoverWatcher::mousePressed()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void HoverWatcher::mouseReleased()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void HoverWatcher::left()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void HoverWatcher::hoverAction(HoverAction _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}
QT_WARNING_POP
