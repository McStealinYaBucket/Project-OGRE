/* RobloxStudio/RobloxRibbonMainWindow.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RibbonMainWindow.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

#include <QToolbar>
#include <QSize>

// since for mixing of Qt and boost we need to define QT_NO_KEYWORDS,
// compliation of Qtitan related files require manual definition of signals and slots
#define signals protected
#define slots 
//- #include <QtitanRibbon.h>
//- #include <QtnRibbonStyle.h>
//- #include <QtnRibbonQuickAccessBar.h>
//- #include <QtnRibbonGallery.h>
#undef signals
#undef slots

#include "ui_RBXMainWindow.h"

class RobloxMainWindow;
class QDomElement;
class QRadioButton;
class QCheckBox;
class QComboBox;
class QuickAccessConfigDialog;

class RobloxRibbonMainWindow;






























































































































class ToolButtonProxyMenu;






















