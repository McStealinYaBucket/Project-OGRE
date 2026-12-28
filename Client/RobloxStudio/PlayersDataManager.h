/* RobloxStudio/PlayersDataManager.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once

//this will make sure that we can use qt with boost (else moc compiler errors)
#ifndef QT_NO_KEYWORDS
#define QT_NO_KEYWORDS
#endif

#include <QObject>
#include <QList>
#include <QSharedPointer>
#include <QImage>
#include <QMap>
#include <QMetaType>

#include "rbx/signal.h"
#include "V8Tree/Instance.h"
//- #include "Util/HttpAsync.h"

namespace RBX {
	class DataModel;
	class BrickColor;
	namespace Network {
		class Player;
	}
}

typedef QMap<int, int>  PlayersColorCollection;
typedef QMap<int, QString> PlayersInfoCollection;
typedef boost::unordered_map<int, shared_ptr<const RBX::Instances> > PlayerSelectionMap;

class AvatarLoader;
























class PlayersDataManager;












































