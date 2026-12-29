/* App/v8datamodel/OverlayDataModel.cpp -- October 2013 (shell +
   registrar; body queued with the overlay era). */

#include "stdafx.h"

#include "V8DataModel/OverlayDataModel.h"

namespace RBX {
	const char* const sOverlayDataModel = "OverlayDataModel";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
RBX_REGISTER_CLASS(RBX::OverlayDataModel);
}

// Registered right after OverlayDataModel's ConnectToGame flags (initializer PLAYER 0x00a6a1f4).
FASTFLAGVARIABLE(OverlayDataModelEnabled, false)	// PLAYER 0x00de98d0

#include "decomp.h"

DECOMP_SIZE_ASSERT(RBX::OverlayDataModel::DualLegacyLock, 0xc);

namespace RBX {

	// Not written yet (weak_ptr store at +0xe58). STUB body so callers pair.
	// FUNCTION: PLAYER 0x00652f00
	// FUNCTION: STUDIO 0x007cba50
	void OverlayDataModel::FUN_00652f00(weak_ptr<DataModel> dataModel)
	{
		gameDataModel = dataModel;
}

	// FUNCTION: PLAYER 0x0068c1f0
	// FUNCTION: STUDIO 0x0084b050
	OverlayDataModel::DualLegacyLock::DualLegacyLock(shared_ptr<OverlayDataModel> overlay, shared_ptr<DataModel> dataModel, DataModelJob::TaskType taskType)
		: legacyLock(dataModel, taskType)
		, writeRequest(taskType == DataModelJob::Write ? overlay.get() : NULL)
		, readRequest(taskType == DataModelJob::Read ? overlay.get() : NULL)
	{
	}

	// Not written yet (FASTLOG, Creatable::create<OverlayDataModel>, doDataModelSetup). STUB body so
	// callers pair.
	// STUB: PLAYER 0x00693310
	// STUB: STUDIO 0x00850680
	shared_ptr<OverlayDataModel> OverlayDataModel::createOverlayDataModel(bool flag, Verb* lockVerb)
	{
		STUB(0x00693310);
		return shared_ptr<OverlayDataModel>();
	}

} // namespace RBX

// Fast variables 2013 registers from this object (initializers from PLAYER 0x00a6a190, STUDIO 0x00b28e80).
#include "FastLog.h"
DYNAMIC_FASTINTVARIABLE(MaxNumConnectToGameRetries, 3)
DYNAMIC_FASTINTVARIABLE(WaitTimeSecondsForGameConnect, 2)
DYNAMIC_FASTINTVARIABLE(MaxConnectToGameWaitTimeSecs, 15)

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<OverlayDataModel, int> prop_Id("Id", "Data", &OverlayDataModel::getId, NULL);
static Reflection::BoundFuncDesc<OverlayDataModel, void(int)> func_SetAppId(&OverlayDataModel::setAppId, "SetAppId", "newId", Security::LocalUser);
static Reflection::BoundYieldFuncDesc<OverlayDataModel, void(int, std::string)> func_ConnectToGame(&OverlayDataModel::connectToGame, "ConnectToGame", "placeId", "actionName", std::string(""), Security::None);
static Reflection::BoundYieldFuncDesc<OverlayDataModel, void(int)> func_FollowUser(&OverlayDataModel::followUser, "FollowUser", "userId", Security::None);
static Reflection::BoundYieldFuncDesc<OverlayDataModel, void()> func_UnloadGame(&OverlayDataModel::unloadGame, "UnloadGame", Security::None);
static Reflection::BoundYieldFuncDesc<OverlayDataModel, int(std::string, std::string, int)> func_CreatePlace(&OverlayDataModel::createPlace, "CreatePlace", "placeName", "actionName", "templatePlaceID", Security::None);

// FUNCTION: PLAYER 0x0068be20
// FUNCTION: STUDIO 0x0084ae10
int OverlayDataModel::getId() const
{
	return appId;
}

// FUNCTION: PLAYER 0x0068be30
// FUNCTION: STUDIO 0x0084ae30
void OverlayDataModel::setAppId(int arg1)
{
	if (arg1 != appId)
	{
		appId = arg1;
		raisePropertyChanged(prop_Id);
	}
}

// STUB: PLAYER 0x00690020
// STUB: STUDIO 0x0084db20
void OverlayDataModel::connectToGame(int arg1, std::string arg2, boost::function<void()> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x84db20);
}

// STUB: PLAYER 0x0068fdf0
// STUB: STUDIO 0x0084d8f0
void OverlayDataModel::followUser(int arg1, boost::function<void()> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x84d8f0);
}

// STUB: PLAYER 0x0068f630
// STUB: STUDIO 0x0084d660
void OverlayDataModel::unloadGame(boost::function<void()> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x84d660);
}

// STUB: PLAYER 0x006914d0
// STUB: STUDIO 0x0084e6f0
void OverlayDataModel::createPlace(std::string arg1, std::string arg2, int arg3, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x84e6f0);
}
}
