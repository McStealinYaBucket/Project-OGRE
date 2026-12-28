/* RobloxStudio/RobloxChatWidget.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxChatWidget.h
 * Copyright (c) 2015 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

//this will make sure that we can use qt with boost (else moc compiler errors)
#ifndef QT_NO_KEYWORDS
#define QT_NO_KEYWORDS
#endif

#include <QListWidget>
#include <QItemDelegate>
#include <QLineEdit>
#include <QPair>
#include <QQueue>

#include "rbx/signal.h"
//- #include "Util/HttpAsync.h"

namespace RBX {
	class DataModel;
	namespace Network {
		class ChatMessage;
	}
}

class RobloxChatWidget;
class PlayersDataManager;

namespace StudioChat {
	enum ChatType
	{
		All,
		Whisper,
		Game
	};

	struct ChatMessageData 
	{
		ChatType                         chatType;
		QString                          message;
		QString                          playerName;
		int                              playerId;
		bool                             isLocalPlayer;

		ChatMessageData()
		{;}

		ChatMessageData(ChatType chatType_, QString message_)
		: chatType(chatType_), message(message_), playerId(-1), isLocalPlayer(false)
		{;}
	};
}

class ChatMessageItem;















class ChatMessageDelegate;
















class ChatMessageListWidget;
















class ChatMessageLineEdit;





















class RobloxChatWidget;

































