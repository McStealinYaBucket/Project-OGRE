/* Message.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Message.h"
#include "V8DataModel/ContentFilter.h"
#include "Gui/ProfanityFilter.h"
#include "Network/Player.h"
#include "Util/G3DCore.h"
#include "Util/Rect.h"
//- #include "AppDraw/DrawPrimitives.h"
#include "Gui/Adorn.h"


#include "Network/Player.h"
#include "Gui/ProfanityFilter.h"
#include "V8DataModel/ContentFilter.h"
#include "V8DataModel/Hint.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<Message, std::string> desc_Text("Text", "Appearance", &Message::getText, &Message::setText);
}



void (*gMessageSetTextCallback)(const RBX::Message*);
void (*gMessageGetTextCallback)(const std::string& text);
void (*gMessageDtorCallback)(const RBX::Message*);

namespace RBX {

// GLOBAL: STUDIO 0x00c4ce10
static size_t sMaxTextLength_unk0x00c4ce10 = 1024;

const char* const sMessage	= "Message";
const char* const sHint		= "Hint";


// STUB: PLAYER 0x007f38a0
// STUB: STUDIO 0x008ed3b0
Message::Message()
	:DescribedCreatable<Message, Instance, sMessage>("Message")
{
}

Message::~Message()
{
	if (gMessageDtorCallback)
	    gMessageDtorCallback(this);
}

// STUB: PLAYER 0x007f2fb0
// STUB: STUDIO 0x008ecac0
void Message::setText(const std::string& value)		{
	if (!ProfanityFilter::ContainsProfanity(value))
	{
		std::string safeText = value;
		if (safeText.size() > sMaxTextLength_unk0x00c4ce10)
			safeText = safeText.substr(0, sMaxTextLength_unk0x00c4ce10);

		if (text != safeText)
		{
			text = safeText;
			filterState = ContentFilter::Waiting;
			raisePropertyChanged(desc_Text);
		}
	}
}

const std::string& Message::getText() const {
	if (gMessageGetTextCallback)
	    gMessageGetTextCallback(this->text);
    return text;
}

// STUB: PLAYER 0x007f3090
// STUB: STUDIO 0x008ecba0
void Message::renderFullScreen(Adorn* adorn)
{
	STUB(0x7d00003a);
}

// STUB: STUDIO 0x008ecdb0
void Message::renderPersonalMsg(Adorn* adorn)
{
	STUB(0x8ecdb0);
}

// STUB: PLAYER 0x007f3970
// STUB: STUDIO 0x008ed480
void Message::render2d(Adorn* adorn)
{
	if (!text.empty())
	{
		if (filterState == ContentFilter::Waiting)
		{
			if (ContentFilter* filter = ServiceProvider::create<ContentFilter>(this))
				filterState = filter->getStringState(text);
		}

		if (filterState == ContentFilter::Succeeded)
		{
			if (Instance::fastDynamicCast<Network::Player>(getParent()))
				renderPersonalMsg(adorn);
			else
				renderFullScreen(adorn);
		}
	}
}

void Hint::render2d(Adorn* adorn)
{
	STUB(0x7d0000e3);
}	

} // namespace
