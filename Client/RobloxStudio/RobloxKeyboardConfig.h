/* RobloxStudio/RobloxKeyboardConfig.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxKeyboardConfig.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

#include <QAbstractTableModel>
#include <QKeySequence>
#include <QMap>
#include <QString>
#include <QStyledItemDelegate>
#include <QWidget>

#include "rbx/BaldPtr.h"

class RobloxMainWindow;
class QAbstractButton;
class QAction;
class QDialogButtonBox;
class QEvent;
class QFocusEvent;
class QKeyEvent;
class QLineEdit;
class QPushButton;
class QTreeView;


//
// ShorcutData is used by the model to track actions and their shortcut
// overrides set by the editor.
//
class ShortcutData
{
public:
    ShortcutData()
        : m_action(0)
        , m_hasOverride(false)
    {}
    
    ShortcutData(QAction* actionIn)
        : m_action(actionIn)
        , m_hasOverride(false)
    {}
    
    bool hasOverride() const { return m_hasOverride; }
    const QKeySequence& shortcutOverride() const { return m_shortcutOverride; }
    
    void setShortcutOverride(const QKeySequence& keySequence)
    {
        m_shortcutOverride = keySequence;
        m_hasOverride = true;
    }
    
    void removeShortcutOverride()
    {
        m_shortcutOverride = QKeySequence();
        m_hasOverride = false;
    }

    QAction* action() { return m_action; }
    const QAction* action() const { return m_action; }

    QString toString(int column) const;

private:
    QAction*          m_action;
    bool              m_hasOverride;
    QKeySequence      m_shortcutOverride;
};

class KeySequenceEdit;










































class ShortcutDelegate;


























class ShortcutsModel;


































//
// A singleton object for storing and handling keyboard configuration changes.
// QActions store the actual configuration state. This class could be
// extended to do a query for a specific action to key mapping.
//
class RobloxKeyboardConfig
{
public:
    RobloxKeyboardConfig();
    
    static RobloxKeyboardConfig& singleton();

    void storeDefaults(RobloxMainWindow& mainWindow);
    void loadKeyboardConfig(RobloxMainWindow& mainWindow);
    void saveKeyboardConfig(RobloxMainWindow& mainWindow);
    
    const QMap<QString, QKeySequence>& defaultShortcuts() const
        { return m_defaultShortcuts; }
    
private:
    QMap<QString, QKeySequence>     m_defaultShortcuts;
    QMap<QString, QKeySequence>     m_reservedClientKeys;
};


class RobloxKeyboardConfigWidget;






























