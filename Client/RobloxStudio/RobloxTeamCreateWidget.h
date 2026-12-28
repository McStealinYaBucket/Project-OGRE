/* RobloxStudio/RobloxTeamCreateWidget.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxTeamCreateWidget.h
 * Copyright (c) 2015 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

//this will make sure that we can use qt with boost (else moc compiler errors)
#ifndef QT_NO_KEYWORDS
#define QT_NO_KEYWORDS
#endif

#include <QTreeWidget>
//- #include "ui_TeamCreate.h"

#include "rbx/signal.h"
//- #include "Util/HttpAsync.h"

#include "PlayersDataManager.h"

namespace RBX {
	class Instance;
	class DataModel;
}
namespace QtUtilities {
	class StackedWidgetAnimator;
}
class PlayersDataManager;
class RobloxTeamCreateWidget;

typedef QMap<int, bool> CreatorsCollection;

enum eTeamType
{
	TEAM_USERS = 0,
	TEAM_GROUP
};

struct PlaceCreatorDetails
{
	QString ownerName;
	int ownerId;
	eTeamType teamType;

	PlaceCreatorDetails()
	: ownerId(-1), teamType(TEAM_USERS)
	{

	}
};

class GroupItem;














class CreatorItem;



















class CreatorsListLoader;
























class FriendsInfoLoader;






















class CreatorsListWidget;






































class UserPlaceCreatorsListWidget;






















class GroupPlaceCreatorsListWidget;














class RobloxTeamCreateWidget;

































































































