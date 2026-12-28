/* RobloxStudio/RobloxTabWidget.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxTabWidget.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

// Qt Headers
#include <QTabWidget>

class RobloxTabWidget : public QTabWidget
{
    public:

        RobloxTabWidget(QWidget* parent)
            : QTabWidget(parent)
        {
        }

        QTabBar& getTabBar() { return *tabBar(); }
};


