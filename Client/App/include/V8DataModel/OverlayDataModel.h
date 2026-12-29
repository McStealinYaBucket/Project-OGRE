/* V8DataModel/OverlayDataModel.h -- October 2013 (DataModel overlay shell).
   Evidence: Described<OverlayDataModel, sOverlayDataModel,
     NonFactoryProduct<DataModel, sOverlayDataModel>, Functionality 27
     (= PERSISTENT: 0x1+0x2+0x8+0x10), Permissions 0 (= None) -- openState
     0x18BB89 game-globals gate reads it (batches 632/668/671).
   TODO: s-string VALUE unconfirmed (symbol sOverlayDataModel exists;
     content carries the C++-name convention, flagged per unverifiable-
     literal policy -- no test pins it); full decompile queued.
   Original file: Client/App/v8datamodel/OverlayDataModel.h */

#pragma once

#include "V8DataModel/DataModel.h"

namespace RBX {

	extern const char* const sOverlayDataModel;

	class OverlayDataModel
		: public DescribedNonCreatable<OverlayDataModel, DataModel, sOverlayDataModel>
	{
	private:
		// Offsets from STUDIO 0x0084ae30 (setAppId) and 0x007cba50; our DataModel ends at 0xe10.
		char unk_e10[0x20];
		int appId;								// 0xe30
		char unk_e34[0x24];
		weak_ptr<DataModel> gameDataModel;		// 0xe58

	public:
		// No default ctor (mirrors DataModel(Verb*, DataModel*); binary
		// has no DataModelC1Ev either -- NonFactoryProduct default arm
		// never instantiates).
		OverlayDataModel(Verb* lockVerb, DataModel* parentDM)
			: DescribedNonCreatable<OverlayDataModel, DataModel, sOverlayDataModel>(lockVerb, parentDM) {}

		// iOS name and arguments (PLAYER 0x00693310, called by Game::Game).
		static shared_ptr<OverlayDataModel> createOverlayDataModel(bool flag, Verb* lockVerb);

		// Unnamed (inline in 2013; its copy sits in Game.obj): stores the game DataModel (a weak_ptr
		// argument, released at the end) at +0xe58. Game::Game calls it right after createDataModel.
		void FUN_00652f00(weak_ptr<DataModel> dataModel);

		// iOS 10-29 name (there it takes raw pointers). Windows 2013 takes both shared_ptrs by value
		// (ctor PLAYER 0x0068c1f0). The dtor is implicit: the shell's /GS copy 0x0041d550 destroys
		// +8 (~scoped_read_request 0x0062db70), +4 (~scoped_write_request 0x0062daf0), +0 (~LegacyLock).
		// SIZE 0xc
		class DualLegacyLock
		{
			DataModel::LegacyLock legacyLock;					// 0x0  LegacyLock(dataModel, taskType) 0x006421c0
			DataModel::scoped_write_request writeRequest;		// 0x4  overlay when taskType == Write (0x00643100)
			DataModel::scoped_read_request readRequest;		// 0x8  overlay when taskType == Read (0x006431d0)
		public:
			DualLegacyLock(shared_ptr<OverlayDataModel> overlay, shared_ptr<DataModel> dataModel, DataModelJob::TaskType taskType);
		};

	public:
		int getId() const;
		void setAppId(int arg1);
		void connectToGame(int arg1, std::string arg2, boost::function<void()> resumeFunction, boost::function<void(std::string)> errorFunction);
		void followUser(int arg1, boost::function<void()> resumeFunction, boost::function<void(std::string)> errorFunction);
		void unloadGame(boost::function<void()> resumeFunction, boost::function<void(std::string)> errorFunction);
		void createPlace(std::string arg1, std::string arg2, int arg3, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction);
	};

} // namespace RBX
