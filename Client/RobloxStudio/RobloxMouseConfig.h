/* RobloxStudio/RobloxMouseConfig.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxMouseConfig.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

#include <QWidget>
#include "Util/UIEvent.h"

class UserInput;
class QComboBox;

//

class RobloxMouseConfig
{
public:
    RobloxMouseConfig();
    
    static RobloxMouseConfig& singleton();

    void loadMouseConfig();
    void saveMouseConfig();

    enum MouseButtonsAndModifiers
    {
        MOUSEBUTTON_LEFT =      1ul << 0,
        MOUSEBUTTON_MIDDLE =    1ul << 1,
        MOUSEBUTTON_RIGHT =     1ul << 2,
        MOUSEMODIFIER_SHIFT =   1ul << 3,
        MOUSEMODIFIER_ALT =     1ul << 4,
        MOUSEMODIFIER_CONTROL = 1ul << 5
    };

    unsigned int contextMenuConfig() const
        { return m_contextMenuConfig; }
        
    void setContextMenuConfig(int config)
        { m_contextMenuConfig = config; }

    //- bool canOpenContextMenu(RBX::InputObject::UserInputType inputType,
//- RBX::InputObject::UserInputState inputState);

private:
    unsigned int m_contextMenuConfig;
};


class RobloxMouseConfigWidget;
























