/* ClientReplicator.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2006 ROBLOX Corporation, All Rights Reserved */

#include "ClientReplicator.h"
#include "decomp.h"
#include "Client.h"
#include "Util.h"
#include "Marker.h"

#include "network/Players.h"
#include "ConcurrentRakPeer.h"
#include "FastLog.h"
#include "Network/Client.h"
#include "script/LuaSourceContainer.h"
#include "script/ModuleScript.h"
#include "V8DataModel/Script.h"
#include "Util/ProgramMemoryChecker.h"
#include "V8DataModel/HackDefines.h"
#include "Util/ScopedAssign.h"
#include "V8DataModel/HackDefines.h"
#include "V8DataModel/JointInstance.h"
#include "V8DataModel/JointsService.h"
#include "V8DataModel/TimerService.h"
#include "V8DataModel/message.h"
#include "V8World/Joint.h"
#include "v8datamodel/MegaCluster.h"
#include "v8datamodel/PlayerGui.h"
#include "V8DataModel/ScriptContext.h"
#include "RoundRobinPhysicsSender.h"
#include "DirectPhysicsReceiver.h"


// TODO - eliminate this - better place for distributed physics switch
#include "V8DataModel/Workspace.h"
#include "v8datamodel/DataModel.h"
#include "V8DataModel/PartInstance.h"
#include "v8datamodel/TeleportService.h"
//- #include "v8datamodel/ReplicatedFirst.h"
#include "V8World/Assembly.h"
#include "Replicator.StatsItem.h"
#include "Replicator.GCJob.h"
#include "NetworkFilter.h"
#include "humanoid/Humanoid.h"

// For security
#include "humanoid/HumanoidState.h"
#include "humanoid/FallingDown.h"

// TODO remove this
#include "v8world/World.h"

#include <boost/scoped_ptr.hpp>
//- #include "VMProtect/VMProtectSDK.h"
#include "Replicator.StreamJob.h"
#include "Replicator.ChangePropertyItem.h"
//- #include "util/PhysicalProperties.h"
#include "util/ProtectedString.h"
#include "util/UDim.h"
#include "util/Axes.h"

#include "rbx/Profiler.h"

#if defined(_WIN32) && !defined(RBX_PLATFORM_DURANGO)
#include "util/CheatEngine.h"
#include "security/ApiSecurity.h"
#endif

FASTFLAG(DebugLocalRccServerConnection)
DYNAMIC_LOGVARIABLE(PartStreamingRequests, 0)
LOGGROUP(Network)
DYNAMIC_FASTINTVARIABLE(ClientInstanceQuotaCap, 10000)
DYNAMIC_FASTINTVARIABLE(ClientInstanceQuotaInitial, 2000)
FASTFLAG(DebugProtocolSynchronization)
FASTINT(StreamingCriticalLowMemWatermarkMB)
FASTFLAG(RemoveUnusedPhysicsSenders)

FASTFLAG(ClientABTestingEnabled)
FASTFLAGVARIABLE(CopyArrayReferences, true)

FASTFLAG(FilterSinglePass)

namespace{
    //- static RBX::Network::MccReport mccReport = {};
}

namespace RBX { namespace Network {

	class ClientReplicator::ClientStatsItem : public Replicator::Stats
	{
		Item* itemCount;
		Item* pendingInstanceRequests;
		Stats::Item* streamPacketsReceived;
		Stats::Item* streamReceiverAvgTimePerPacket;

		Item* numRegionsToGC;
		Item* gcDistance;
		Item* numStreamedRegions;

	public:
		ClientStatsItem(const shared_ptr<const ClientReplicator>& replicator)
			:Replicator::Stats(replicator)
		{
	STUB(0x7d000008);
}

		/*override*/ void update() 
		{
	STUB(0x7d000007);
}
	};

#if defined(_WIN32) && !defined(RBX_STUDIO_BUILD) && !defined(RBX_PLATFORM_DURANGO)
    // Periodically check that the program memory hashing job is still running
    class ClientReplicator::BadAppCheckerJob : public DataModelJob {
        shared_ptr<ClientReplicator> clientReplicator;
        Time lastRunTime;
        HwndScanner hwndScanner;
        FileScanner fileScanner;
        DbvmCanary dbvmScanner;
        SpeedhackDetect speedhackScanner;

        unsigned char scanCounter;
        static const unsigned int kNumScans = 7;
        static const unsigned int kCeHwndScanMask   = 1<<0;
        static const unsigned int kCeTitleScanMask  = 1<<1;
        static const unsigned int kCeAttachScanMask = 1<<2;
        static const unsigned int kCeLogScanMask    = 1<<3;
        static const unsigned int kCeDbvmGtx        = 1<<4;
        static const unsigned int kCeDbvmStx        = 1<<5;
        static const unsigned int kCeDll            = 1<<6;
        static const unsigned int kCeAllScansMask   = (1<<kNumScans) - 1;

        void doScans(unsigned int scanMask)
        {
#if defined(_WIN32) && !defined(_NOOPT) && !defined(_DEBUG)
            bool isCeDetectedLocal = false;
            DataModel* dataModel = DataModel::get(clientReplicator.get());
            if (scanMask & kCeDll)
            {
                isCeDetectedLocal = isCeDetectedLocal || (isCeBadDll());
            }
            if (scanMask & kCeDbvmGtx)
            {
                dbvmScanner.checkAndLocalUpdate();
            }
            if (scanMask & kCeDbvmStx)
            {
                dbvmScanner.kernelUpdate();
            }
            if (ceHwndChecks && (kCeHwndScanMask & scanMask))
            {
                hwndScanner.scan();
            }
            isCeDetectedLocal = isCeDetectedLocal || (ceHwndChecks 
                && (scanMask & kCeTitleScanMask) && hwndScanner.detectTitle());
            isCeDetectedLocal = isCeDetectedLocal || (ceHwndChecks
                && (scanMask & kCeAttachScanMask) && hwndScanner.detectFakeAttach());
            isCeDetectedLocal = isCeDetectedLocal || (ceHwndChecks
                && (scanMask * kCeAttachScanMask) && hwndScanner.detectEarlyKick());
#if 0
            // This code results in false positives, but it isn't clear why.
            // This should be debugged.
            if (speedhackScanner.isSpeedhack())
            {

            }
#endif
            if(ceDetected || isCeDetectedLocal)
            {


            }
            #endif
        }

    public:
        BadAppCheckerJob(shared_ptr<ClientReplicator> clientReplicator) :
            DataModelJob("BatteryProfiler", DataModelJob::None, false,
            shared_from(DataModel::get(clientReplicator.get())), Time::Interval(0)),
            clientReplicator(clientReplicator),
            lastRunTime(Time::nowFast()),
            scanCounter(0) {}

        virtual Time::Interval sleepTime(const Stats& stats)
        {
            return computeStandardSleepTime(stats, 1); 
        }

        virtual Error error(const Stats& stats)
        {
	STUB(0x7d000006);
	return Error();
}

        virtual TaskScheduler::StepResult stepDataModelJob(const Stats& stats) 
        { 
            doScans(1<<scanCounter);
            lastRunTime = Time::nowFast();
            scanCounter = (scanCounter + 1) % kNumScans;
            return TaskScheduler::Stepped;
        }

        Time getLastRunTime() const
        {
            return lastRunTime;
        }

    };
#endif // #ifdef _WIN32



#if !defined(RBX_STUDIO_BUILD) && !defined(RBX_PLATFORM_DURANGO)
	// Periodically hash program memory, and raise an alert if the hash changes
	class ClientReplicator::MemoryCheckerJob : public DataModelJob {

		boost::shared_ptr<ClientReplicator> clientReplicator;
		boost::scoped_ptr<ProgramMemoryChecker> memoryChecker;
		unsigned int firstHash;
		Time lastRunTime;
        Time lastHashTime;
#ifdef _WIN32
//- NtApiCaller ntApi;
#endif
        Humanoid hsceFakeHumanoid;
        shared_ptr<HUMAN::Dead> hsceFakeHumanoidState;
        static const unsigned int kTimeToCompleteHash = 3;
        //- static const unsigned int kStepFrequency = ProgramMemoryChecker::kSteps/kTimeToCompleteHash;

	public:
        rbx::signal<void()> hashReadySignal;

		MemoryCheckerJob(shared_ptr<ClientReplicator> clientReplicator) :
			DataModelJob("US14116", DataModelJob::None, false,
				shared_from(DataModel::get(clientReplicator.get())), Time::Interval(0)),
			clientReplicator(clientReplicator),
			lastRunTime(Time::nowFast()),
            lastHashTime(Time::nowFast()) 
        {
	STUB(0x7d000005);
}

		virtual Time::Interval sleepTime(const Stats& stats)
		{
	STUB(0x7d000038);
	return Time::Interval();
}

		//- virtual Error error(const Stats& stats)
//- {
//- return computeStandardError(stats, kStepFrequency);
//- }

		virtual TaskScheduler::StepResult stepDataModelJob(const Stats& stats) 
		{
	STUB(0x7d000004);
	return TaskScheduler::StepResult();
}

		Time getLastRunTime() const {
			return lastRunTime;
		}

        Time getLastHashTime() const {
            return lastHashTime;
        }
	};
#endif

#if defined(_WIN32) && !defined(RBX_PLATFORM_DURANGO) && !defined(RBX_STUDIO_BUILD)
	// Periodically check that the program memory hashing job is still running
	class ClientReplicator::MemoryCheckerCheckerJob : public DataModelJob {

		shared_ptr<ClientReplicator> clientReplicator;
		Time lastKnownValidXXHashRun;
        Time lastCheckTime;
        int runSlips;
        int hashSlips;
        //- NtApiCaller ntApi;
        int runCount;
        unsigned int pageSize;
        unsigned int encodedReport;

        __forceinline bool memPermissionChanged(uintptr_t regionBase, size_t regionSize, size_t protection)
        {
	STUB(0x7d000003);
	return bool();
}

        //- __forceinline void populateMccReport(RBX::Network::MccReport& report)
//- {
//- STUB(0x7d000002);
//- }

	public:
        rbx::signal<void()> reportReadySignal;

		//- MemoryCheckerCheckerJob(shared_ptr<ClientReplicator> clientReplicator) :
//- DataModelJob("US14116_pt2", DataModelJob::None, false,
//- shared_from(DataModel::get(clientReplicator.get())), Time::Interval(0)),
//- clientReplicator(clientReplicator),
//- runSlips(0),
//- hashSlips(0),
//- lastKnownValidXXHashRun(Time::nowFast()),
//- lastCheckTime(Time::nowFast()),
//- runCount(0),
//- encodedReport(kGf2EncodeLut[MCC_INIT_IDX])
//- {
//- STUB(0x7d000001);
//- }
		
		virtual Time::Interval sleepTime(const Stats& stats)
		{
			return computeStandardSleepTime(stats, 1); 
		}

		//- virtual Error error(const Stats& stats)
//- {
//- return computeStandardErrorCyclicExecutiveSleeping(stats, 1);
//- }


		//- virtual TaskScheduler::StepResult stepDataModelJob(const Stats& stats)
//- {
//- bool isBadTextSection = false;
//- bool isBadVmpSection = false;
//- bool isBadRdataSection = false;
//- bool isHwbpSet = false;
//- bool isGtxHook = false;
//- bool isVehUnhook = false;
//- bool isFreeConsoleHooked = false;
//- ++runCount;
#if (!defined(NOOPT) && !defined(DEBUG)) && !defined(RBX_PLATFORM_DURANGO)
            // a switch statement might result in a jump table, which is not compatible with VMProtect.
//- if (runCount % 8 == 0)
//- {
//- isBadTextSection =(memPermissionChanged(RBX::Security::rbxTextBase, RBX::Security::rbxTextSize, PAGE_EXECUTE_READ));
//- }
//- else if (runCount % 8 == 2)
//- {
//- isBadVmpSection = (memPermissionChanged(RBX::Security::rbxVmpBase, RBX::Security::rbxVmpSize, PAGE_EXECUTE_READ));
//- }
//- else if (runCount % 8 == 4)
//- {
//- isBadRdataSection = (memPermissionChanged(RBX::Security::rbxRdataBase, RBX::Security::rbxRdataSize, PAGE_READONLY));
//- }
//- else if (runCount % 8 == 6)
//- {
                // Debugger Check
//- CONTEXT ctx;
//- ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
//- HANDLE thisThread = reinterpret_cast<HANDLE>(~(size_t)(1));
//- isHwbpSet = (ntApi.getThreadContext(thisThread, &ctx) && ((ctx.Dr7 & 0xFF) != 0));
//- }
#endif
//- const unsigned short kHotPatchProlog = 0xFF8B;
//- isGtxHook = (*((unsigned short*)(&::GetThreadContext)) != kHotPatchProlog);        // check for early hook
//- if (vehHookLocationHv)
//- {
//- uintptr_t hookLoc = vehHookLocationHv;
//- uintptr_t relJump = *reinterpret_cast<uintptr_t*>(hookLoc);
//- uintptr_t jumpTarget = vehStubLocationHv;
//- isVehUnhook = ((hookLoc + sizeof(void*) + relJump) != jumpTarget)
//- || (!ntApi.isNtdllAddress(reinterpret_cast<uintptr_t>(vehHookContinue))); // check for basic hook
//- }
//- if (runCount % 8 == 7)
//- {
//- populateMccReport(::mccReport);
//- reportReadySignal();

                // this is just to troll exploit developers who are too lazy to write a GUI.
//- if (FFlag::CopyArrayReferences)
//- {
//- FreeConsole();
//- }
//- if (*reinterpret_cast<uint16_t*>(&FreeConsole) != 0xFF8B)
//- {
//- isFreeConsoleHooked =  true;
//- }
//- }
//- if (isBadTextSection)
//- {

//- encodedReport ^= kGf2EncodeLut[MCC_TEXT_IDX];
//- }
//- if (isBadVmpSection)
//- {

//- encodedReport ^= kGf2EncodeLut[MCC_VMP_IDX];
//- }
//- if (isBadRdataSection)
//- {

//- encodedReport ^= kGf2EncodeLut[MCC_RDATA_IDX];
//- }
//- else if (runCount % 8 == 5)
//- {
//- encodedReport ^= kGf2EncodeLut[MCC_NULL0_IDX];
//- }
//- else
//- {
//- encodedReport ^= kGf2EncodeLut[MCC_NULL1_IDX];
//- }
//- if (isHwbpSet)
//- {

//- encodedReport ^= kGf2EncodeLut[MCC_HWBP_IDX];
//- }
//- if (isGtxHook)
//- {
 // change this later
//- encodedReport ^=  kGf2EncodeLut[MCC_GTX_IDX];
//- }
//- if (isVehUnhook)
//- {
 // change this later
//- encodedReport ^= kGf2EncodeLut[MCC_VEH_IDX];
//- }
//- if (isFreeConsoleHooked)
//- {
//- encodedReport ^= kGf2EncodeLut[MCC_FREECONSOLE_IDX];
//- }
//- if ( (runCount % 8 == 6) && !FFlag::FilterSinglePass)
//- {
//- encodedReport ^= kGf2EncodeLut[MCC_FAKE_FFLAG_IDX];
//- }
//- return TaskScheduler::Stepped;
//- }
	};
#endif
}}

using namespace RBX;
using namespace RBX::Network;

const char* const RBX::Network::sClientReplicator = "ClientReplicator";

REFLECTION_BEGIN();
static Reflection::BoundFuncDesc<ClientReplicator, void(bool)> func_requestServerStats(&ClientReplicator::requestServerStats, "RequestServerStats", "request", Security::RobloxScript);
static Reflection::EventDesc<ClientReplicator, void(shared_ptr<const Reflection::ValueTable>)> event_StatsReceived(&ClientReplicator::statsReceivedSignal, "StatsReceived", "stats", Security::RobloxScript);
REFLECTION_END();

shared_ptr<Replicator::Stats> ClientReplicator::createStatsItem()
{
	return Creatable<Instance>::create<ClientStatsItem>(shared_from(this));
};

class CFrameAcknowledgementItem : public PooledItem
{
	ClientReplicator* client;
	const shared_ptr<const PartInstance> instance;
public:
	CFrameAcknowledgementItem(ClientReplicator* client, shared_ptr<const PartInstance> instance):PooledItem(*client),instance(instance),client(client)
	{}

	/*implement*/ bool write(RakNet::BitStream& bitStream) 
	{
		client->writePropAcknowledgementIfNeeded(instance.get(), PartInstance::prop_CFrame, bitStream);
		return true;
	}
};
ClientReplicator::ClientReplicator(RakNet::SystemAddress systemAddress, Client* client, RakNet::SystemAddress clientAddress, NetworkSettings* networkSettings)
: Super( systemAddress, client->rakPeer, networkSettings, /*ClusterDebounce*/true)
{
	STUB(0x7d0000f4);
}
ClientReplicator::~ClientReplicator()
{
    sendDisconnectionSignal("", false);
}
// FUNCTION: STUDIO 0x0064d900
Player* ClientReplicator::findTargetPlayer() const
{
	return players ? players->getLocalPlayer() : 0;
}
// STUB: PLAYER 0x005c0050
// STUB: STUDIO 0x00651820
bool ClientReplicator::isLegalSendInstance(const Instance* instance)
{
	return !Instance::fastDynamicCast<Message>(instance);
}
bool ClientReplicator::isLegalSendProperty(Instance* instance, const Reflection::PropertyDescriptor& desc)
{
	STUB(0x7d0000ce);
	return bool();
}
bool ClientReplicator::isLegalSendEvent(Instance* instance, const Reflection::EventDescriptor& desc)
{
	STUB(0x7d0000cd);
	return bool();
}
// FUNCTION: PLAYER 0x005bca40
// FUNCTION: STUDIO 0x0064d6c0
bool ClientReplicator::canSendItems()
{ 
	return receivedGlobals; 
}
bool ClientReplicator::isCloudEdit() const
{
	STUB(0x7d0000cc);
	return bool();
}
class ClientReplicator::RequestCharacterItem : public Item
{
public:
    RequestCharacterItem(Replicator* replicator):Item(*replicator)
    {}
    /*implement*/ bool write(RakNet::BitStream& bitStream)
    {
	STUB(0x7d0000cb);
	return bool();
}
};
// STUB: STUDIO 0x00651a50
RakNet::PluginReceiveResult ClientReplicator::OnReceive(RakNet::Packet *packet)
{
	if (packet->systemAddress != remotePlayerId || packet->data[0] != 0x8e) // protocol mismatch
		return Super::OnReceive(packet);

	std::string message = RBX::format("Protocol mismatch from %s", RakNetAddressToString(packet->systemAddress).c_str());
	StandardOut::singleton()->printf(MESSAGE_ERROR, message.c_str());
	FASTLOGS(FLog::Network, "Protocol mismatch %s", message.c_str());

	Client* client = Instance::fastDynamicCast<Client>(getParent());
	RBXASSERT(client);
	client->connectionFailedSignal(RakNetAddressToString(packet->systemAddress), packet->data[0],
		"Network protocol mismatch. Please upgrade.");
	requestDisconnect();
	return RakNet::RR_CONTINUE_PROCESSING;
}
// STUB: PLAYER 0x005bf090
// STUB: STUDIO 0x006507b0
void ClientReplicator::processPacket(RakNet::Packet* packet)
{
	if (packet->data[0] != 0x81) // the schema and globals packet
	{
		Super::processPacket(packet);
		return;
	}

	RakNet::BitStream bitStream(packet->data, packet->length, false);
	bitStream.IgnoreBits(8);

	bool experimentalPhysics;
	RBX::operator>>(bitStream, experimentalPhysics);
	const_cast<NetworkSettings&>(settings()).distributedPhysicsEnabled = experimentalPhysics;
	if (experimentalPhysics)
		createPhysicsSender(NetworkSettings::RoundRobin);
	createPhysicsReceiver(NetworkSettings::Direct, false);

	if (canUseProtocolVersion(18))
	{
		RBX::operator>>(bitStream, m_unk0x2250);
		if (m_unk0x2250)
		{
			gcJob.reset(new GCJob(*this));
			TaskScheduler::singleton().add(gcJob);
		}
	}

	for (std::vector<Instance*>::iterator iter = topReplicationContainers.begin(); iter != topReplicationContainers.end(); ++iter)
	{
		Guid::Data id;
		deserializeId(bitStream, id);
		Instance* instance = *iter;
		guidRegistry->assignGuid(instance, id);
		resolvePendingReferences(instance, id);
	}
	receivedGlobals = true;
}
// STUB: PLAYER 0x005bca50
// STUB: STUDIO 0x0064d6d0
void ClientReplicator::receiveCluster(RakNet::BitStream& inBitstream, Instance* instance)
{
	if (m_unk0x2250)
	{
		FASTLOG(FLog::Network, "Received 1 terrain region.");
		++numInstancesRead;
	}
	Super::receiveCluster(inBitstream, instance);
}
void ClientReplicator::terrainCellChanged(const Voxel::CellChangeInfo& info)
{
	STUB(0x7d0000f2);
}
//- void ClientReplicator::onTerrainRegionChanged(const Voxel2::Region& region)
//- {
//- STUB(0x7d0000f1);
//- }
bool ClientReplicator::wantReplicate(const Instance* source) const
{
	STUB(0x7d0000f0);
	return bool();
}
// STUB: PLAYER 0x005bf280
// STUB: STUDIO 0x006509d0
void ClientReplicator::postProcessPacket()
{
	if (m_unk0x2250)
		updateClientCapacity();
}
//- shared_ptr<DeserializedItem> ClientReplicator::deserializeItem(RakNet::BitStream& inBitstream, RBX::Network::Item::ItemType itemType)
//- {
//- STUB(0x7d0000ee);
//- }
// STUB: PLAYER 0x005bd830
// STUB: STUDIO 0x0064e980
void ClientReplicator::readItem(RakNet::BitStream& inBitstream, RBX::Network::Item::ItemType itemType)
{
	if (itemType == Item::ItemTypeStreamData)
		readStreamData(inBitstream);
	else
		Super::readItem(inBitstream, itemType);
}
void ClientReplicator::processTag(int tag)
{
	STUB(0x7d0000ec);
}
void ClientReplicator::readTag(RakNet::BitStream& inBitstream)
{
	STUB(0x7d0000eb);
}
void ClientReplicator::readTagItem(DeserializedTagItem* item)
{
	STUB(0x7d0000ea);
}
shared_ptr<Reflection::ValueTable> ClientReplicator::readStats(RakNet::BitStream& inBitstream)
{
	STUB(0x7d0000e9);
	return shared_ptr<Reflection::ValueTable>();
}
void ClientReplicator::readRockyItem(RakNet::BitStream& inBitstream, uint8_t& idx, RBX::Security::NetPmcChallenge& key)
{
	STUB(0x7d0000e8);
}
//- void ClientReplicator::doNetPmcCheck(shared_ptr<ClientReplicator> rep, uint8_t idx, RBX::Security::NetPmcChallenge challenge)
//- {
//- STUB(0x7d0000e7);
//- }
void ClientReplicator::processRockyItem(RakNet::BitStream& inBitstream)
{
	STUB(0x7d00011c);
}
void ClientReplicator::markerReceived()
{
}
shared_ptr<Instance> ClientReplicator::sendMarker()
{
	shared_ptr<Instance> superMarker = Super::sendMarker();
	if (Marker* marker = Instance::fastDynamicCast<Marker>(superMarker.get()))
	{
		marker->receivedSignal.connect(boost::bind(&ClientReplicator::markerReceived, this));
	}
	return superMarker;
}
void ClientReplicator::processStreamDataRegionId(Replicator::StreamJob::RegionIteratorSuccessor successorBitMask, StreamRegion::Id id)
{
	if (successorBitMask == Replicator::StreamJob::ITER_INCX)
	{
		id = lastReadStreamId + Vector3int32(1,0,0);
	}
	else if (successorBitMask == Replicator::StreamJob::ITER_INCY)
	{
		id = lastReadStreamId + Vector3int32(0,1,0);
	}
	else if (successorBitMask == Replicator::StreamJob::ITER_INCZ)
	{
		id = lastReadStreamId + Vector3int32(0,0,1);
	}
	else if (successorBitMask != Replicator::StreamJob::ITER_NONE)
	{
		RBXASSERT(false);
	}
	lastReadStreamId = id;
	if (gcJob)
		gcJob->insertRegion(id);
}
void ClientReplicator::readStreamDataItem(DeserializedStreamDataItem* item)
{
	STUB(0x7d00011b);
}
void ClientReplicator::readStreamData(RakNet::BitStream& bitStream)
{
	STUB(0x7d00011a);
}
bool ClientReplicator::checkDistributedReceive(PartInstance* part)
{
	bool clientIsOwner = (part->getNetworkOwner() == RakNetToRbxAddress(clientAddress));
    return !clientIsOwner;
}
bool ClientReplicator::checkDistributedSend(const PartInstance* part)
{
    return true;
}
// assumes part is root
bool ClientReplicator::checkDistributedSendFast(const PartInstance* part)
{
    return true;
}
class ClientReplicator::ClientCapacityUpdateItem : public Item
{
	int numInstanceDiff;
    short maxRegionRadius;
public:
	ClientCapacityUpdateItem(Replicator* replicator, int _numInstanceDiff, short _maxRegionRadius):Item(*replicator), numInstanceDiff(_numInstanceDiff), maxRegionRadius(_maxRegionRadius)
	{}
	/*implement*/ bool write(RakNet::BitStream& bitStream)
	{
		writeItemType(bitStream, ItemTypeUpdateClientQuota);
		bitStream << numInstanceDiff;
        bitStream << maxRegionRadius;
		return true;
	}
};
void ClientReplicator::requestCharacter()
{
	requestCharacterImpl();
}
void ClientReplicator::requestCharacterImpl()
{
	pendingItems.push_back(new RequestCharacterItem(this));
	// we signal game loading to the client/lua here... we should formalize these client start up functions and move this with it at some point
	if(DataModel* dataModel = DataModel::get(this))
	{
		dataModel->gameLoaded();
	}
	if (Player* targetPlayer = findTargetPlayer())
		playerCharacterAddedConnection = targetPlayer->characterAddedSignal.connect(boost::bind(&ClientReplicator::onPlayerCharacterAdded, this));
	else
	{
		RBXASSERT(false);
		processAllPacketsPerStep = false;
	}
}
void ClientReplicator::requestServerStats(bool request)
{
	STUB(0x7d000119);
}
bool ClientReplicator::hasEnoughMemoryToReceiveInstances()
{
	STUB(0x7d000118);
	return bool();
}
bool ClientReplicator::needGC()
{
	STUB(0x7d000117);
	return bool();
}
bool ClientReplicator::canUpdateClientCapacity() 
{
    double nowTime = Time::nowFastSec();
    if (nowTime - sampleTimer > kMaxIncomePacketWaitTime/2)
    {
        sampleTimer = nowTime;
        return true;
    }
    else
    {
        return false;
    }
}
void ClientReplicator::updateMemoryStats()
{
	STUB(0x7d000116);
}
void ClientReplicator::updateClientCapacity()
{
	STUB(0x7d000115);
}
void ClientReplicator::onPlayerCharacterAdded()
{
	// we are only interested in first time this happen to signify the player has successfully joined the game
	playerCharacterAddedConnection.disconnect();
	processAllPacketsPerStep = false;
}
// FUNCTION: PLAYER 0x00576990
// FUNCTION: STUDIO 0x00650b30
void ClientReplicator::dataOutStep()
{
	propSync.expireItems();
	Super::dataOutStep();
}
bool ClientReplicator::processChangedParentPropertyForStreaming(const Guid::Data& parentId, Reflection::Property prop)
{
	STUB(0x7d000113);
	return bool();
}
// STUB: PLAYER 0x005c0c20
// STUB: STUDIO 0x00652480
void ClientReplicator::readChangedProperty(RakNet::BitStream& bitStream, Reflection::Property prop)
{
	bool versionReset;
	RBX::operator>>(bitStream, versionReset);
	propSync.onReceivedPropertyChanged(prop, versionReset);

	if (m_unk0x2250 && prop.getDescriptor() == Instance::propParent)
	{
		int start = bitStream.GetReadOffset();
		Guid::Data id;
		deserializeId(bitStream, id);
		Instance* instance = static_cast<Instance*>(prop.getInstance());
		Instance* parent;
		bool found = guidRegistry->lookupByGuid(id, parent);
		RBXASSERT(gcJob);
		if (gcJob && instance && !found)
		{
			gcJob->notifyServerGcingInstanceAndDescendants(shared_from(instance));
			streamOutInstance(instance, true);
			return;
		}
		bitStream.SetReadOffset(start);
	}

	if (prop.getDescriptor() == PartInstance::prop_CFrame)
		if (PartInstance* part = static_cast<PartInstance*>(prop.getInstance()))
			pendingItems.push_back(new (cframePool.get()) CFrameAcknowledgementItem(this, shared_from(part)));

	Super::readChangedProperty(bitStream, prop);
}
//- void ClientReplicator::readChangedPropertyItem(DeserializedChangePropertyItem* item, Reflection::Property prop)
//- {
//- STUB(0x7d000111);
//- }
// FUNCTION: PLAYER 0x005bfbf0
// FUNCTION: STUDIO 0x006513c0
void ClientReplicator::writePropAcknowledgementIfNeeded(const Instance* instance, const Reflection::PropertyDescriptor& desc, RakNet::BitStream& outBitStream)
{
	int version;
	if (propSync.onPropertySend(Reflection::ConstProperty(desc, instance), version) != PropSync::Slave::DontSendAcknowledgement)
	{
		Item::writeItemType(outBitStream, Item::ItemTypePropAcknowledgement);
		RBX::operator<<(outBitStream, version);
		propDictionary.send(outBitStream, &desc);
		serializeId(outBitStream, instance);
	}
}
bool ClientReplicator::isLimitedByOutgoingBandwidthLimit() const {
	if (const RakNet::RakNetStatistics* rakStats = getRakNetStats()) {
		return rakStats->isLimitedByOutgoingBandwidthLimit;
	}
	return true;
}
// FUNCTION: PLAYER 0x005bfc70
// FUNCTION: STUDIO 0x00651440
void ClientReplicator::writeChangedProperty(const Instance* instance, const Reflection::PropertyDescriptor& desc, RakNet::BitStream& outBitStream)
{
	// Write the ItemTypePropAcknowledgement message before sending the property
	writePropAcknowledgementIfNeeded(instance, desc, outBitStream);
	Super::writeChangedProperty(instance, desc, outBitStream);
}
// FUNCTION: PLAYER 0x005bfca0
// FUNCTION: STUDIO 0x00651470
void ClientReplicator::writeChangedRefProperty(const Instance* instance,
	const Reflection::RefPropertyDescriptor& desc, const Guid::Data& newRefGuid,
	RakNet::BitStream& outBitStream)
{
	// Write the ItemTypePropAcknowledgement message before sending the property
	writePropAcknowledgementIfNeeded(instance, desc, outBitStream);
	Super::writeChangedRefProperty(instance, desc, newRefGuid, outBitStream);
}
// STUB: STUDIO 0x00651860
FilterResult ClientReplicator::filterChangedProperty(Instance* instance, const Reflection::PropertyDescriptor& desc)
{
	FilterResult result = Super::filterChangedProperty(instance, desc);
	if (m_unk0x2250 && result == Accept)
		if (Humanoid* humanoid = Instance::fastDynamicCast<Humanoid>(instance))
			if (!humanoid->getTorsoSlow())
				return Reject;
	return result;
}
FilterResult ClientReplicator::filterReceivedParent(Instance* instance, Instance* parent)
{
	FilterResult result = Super::filterReceivedParent(instance, parent);
	if (result == Accept)
	{
		// Can't set if parent is locked
		if (instance->getIsParentLocked())
		{
			StandardOut::singleton()->printf(MESSAGE_WARNING, "trying to set locked parent!");
			return Reject;
		}
	}
	return result;
}
void ClientReplicator::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	STUB(0x7d00010e);
}
void ClientReplicator::onHashReady()
{
	STUB(0x7d00010d);
}
void ClientReplicator::onMccReady()
{
	STUB(0x7d00010c);
}
// FUNCTION: PLAYER 0x005bcb30
// FUNCTION: STUDIO 0x0064d7a0
bool ClientReplicator::canUseProtocolVersion(int protocolVersion) const {
	return protocolVersion <= 18;
}
void ClientReplicator::deserializeSFFlags(RakNet::BitStream& inBitStream)
{
    unsigned short numOfSFFlags;
    inBitStream.Read(numOfSFFlags);
    while (numOfSFFlags--)
    {
        RakNet::RakString name;
        RakNet::RakString varValue;
        inBitStream.Read(name);
        inBitStream.Read(varValue);
        //RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO, 
        //    "Received FFLag: %s: %s", name.C_String(), varValue.C_String());
        std::string stdName(name.C_String());
        std::string stdValue(varValue.C_String());
        FLog::SetValueFromServer(stdName, stdValue);
    }
}
void ClientReplicator::streamOutPartHelper(const Guid::Data& data,
		PartInstance* part, shared_ptr<Instance> descendant) {
	if (shared_ptr<JointInstance> jointInstance =
			Instance::fastSharedDynamicCast<JointInstance>(descendant)) {
		const Reflection::RefPropertyDescriptor* refPropDescriptor = NULL;
		if (jointInstance->getPart0() == part) {
			refPropDescriptor = &JointInstance::prop_Part0;
		} else if (jointInstance->getPart1() == part) {
			refPropDescriptor = &JointInstance::prop_Part1;
		} else {
			return;
		}
		// HACK: re-use the "removingInstance" functionality to suppress
		// replication of events and property changes while we set the joint's
		// part reference (to the streamed out part) to NULL.
		{
			RBX::ScopedAssign<Instance*> assign(removingInstance, jointInstance.get());
			refPropDescriptor->setRefValue(jointInstance.get(), NULL);
		}
		addPendingRef(refPropDescriptor, jointInstance, data);
	}
}
void ClientReplicator::streamOutAutoJointHelper(std::vector<shared_ptr<PartInstance> > pendingRemovalParts, shared_ptr<Instance> instance)
{
    if (shared_ptr<JointInstance> jointInstance =
        Instance::fastSharedDynamicCast<JointInstance>(instance))
    {
        RBXASSERT(Joint::isManualJoint(jointInstance->getJoint()) == false);

        PartInstance* partInstance0 = jointInstance->getPart0();
        PartInstance* partInstance1 = jointInstance->getPart1();

        if (partInstance0 == NULL && partInstance1 == NULL)
            return;
        for (std::vector<shared_ptr<PartInstance> >::iterator iter = pendingRemovalParts.begin(); iter != pendingRemovalParts.end(); iter++)
        {
            shared_ptr<PartInstance> pendingRemovalPart = *iter;
            if (pendingRemovalPart)
            {
                const Reflection::RefPropertyDescriptor* refPropDescriptor = NULL;
                Guid::Data data;
                if (partInstance0 == pendingRemovalPart.get())
                {
                    refPropDescriptor = &JointInstance::prop_Part0;
                    partInstance0->getGuid().extract(data);
                }
                else if (partInstance1 == pendingRemovalPart.get())
                {
                    refPropDescriptor = &JointInstance::prop_Part1;
                    partInstance1->getGuid().extract(data);
                }
                else
                {
                    continue;
                }
                {
                    RBX::ScopedAssign<Instance*> assign(removingInstance, jointInstance.get());
                    refPropDescriptor->setRefValue(jointInstance.get(), NULL);
                }
                addPendingRef(refPropDescriptor, jointInstance, data);
            }
        }
    }
}

void unregisterHelper(GuidItem<Instance>::Registry* registry, const shared_ptr<Instance>& instance)
{
	registry->tryUnregister(instance.get());
}

void ClientReplicator::streamOutTerrain(const Vector3int16 &cellPos) {
	STUB(0x7d00010a);
}

void ClientReplicator::streamOutInstance(Instance* instance, bool deleteImmediately)
{
	STUB(0x7d000109);
}

int ClientReplicator::getNumRegionsToGC() const
{ 
	return gcJob ? gcJob->getNumRegionsToGC() : 0; 
}

short ClientReplicator::getGCDistance() const
{ 
	return gcJob ? gcJob->getGCDistance() : 0; 
}

void ClientReplicator::renderStreamedRegions(Adorn* adorn)
{
	if (gcJob)
		gcJob->render3dAdorn(adorn);
}

int ClientReplicator::getNumStreamedRegions() const
{
	return gcJob ? gcJob->getNumRegions() : 0;
}

void ClientReplicator::renderPartMovementPath(Adorn* adorn)
{
	STUB(0x7d000137);
}

using namespace RBX::Reflection;

void ClientReplicator::learnSchema(RakNet::BitStream& inBitStream)
{
	STUB(0x7d000136);
}

void ClientReplicator::writeProperties(const Instance* instance, RakNet::BitStream& outBitstream, PropertyCacheType cacheType, bool useDictionary)
{
	STUB(0x7d000135);
}

bool ClientReplicator::ProcessOutdatedChangedProperty(RakNet::BitStream& inBitstream, const RBX::Guid::Data& id, const Instance* instance, const Reflection::PropertyDescriptor* propertyDescriptor, unsigned int propId)
{
	STUB(0x7d000134);
	return bool();
}

//- bool ClientReplicator::ProcessOutdatedProperties(RakNet::BitStream& inBitstream, Instance* instance, PropertyCacheType cacheType, bool useDictionary, bool preventBounceBack, std::vector<PropValuePair>* valueArray)
//- {
//- STUB(0x7d000133);
//- }

bool ClientReplicator::ProcessOutdatedInstance(RakNet::BitStream& inBitstream, bool isJoinData, const RBX::Guid::Data& id, const Reflection::ClassDescriptor* classDescriptor, unsigned int classId)
{
	STUB(0x7d00015a);
	return bool();
}

bool ClientReplicator::ProcessOutdatedEventInvocation(RakNet::BitStream& inBitstream, const RBX::Guid::Data& id, const Instance* instance, const Reflection::EventDescriptor* eventDescriptor, unsigned int eventId)
{
	STUB(0x7d000159);
	return bool();
}

bool ClientReplicator::ProcessOutdatedEnumSerialization(const Reflection::Type& type, const Reflection::Variant& value, RakNet::BitStream& outBitStream)
{
	STUB(0x7d000158);
	return bool();
}

bool ClientReplicator::ProcessOutdatedEnumDeserialization(RakNet::BitStream& inBitStream, const Reflection::Type& type, Reflection::Variant& value)
{
	STUB(0x7d000157);
	return bool();
}

bool ClientReplicator::ProcessOutdatedPropertyEnumSerialization(const Reflection::ConstProperty& property, RakNet::BitStream& outBitStream)
{
	STUB(0x7d000156);
	return bool();
}

bool ClientReplicator::ProcessOutdatedPropertyEnumDeserialization(Reflection::Property& property, RakNet::BitStream& inBitStream)
{
	STUB(0x7d000155);
	return bool();
}

void ClientReplicator::skipPropertyValue(RakNet::BitStream& inBitStream, const shared_ptr<ClientReplicator::ReflectionPropertyContainer>& prop, bool useDictionary)
{
	STUB(0x7d000154);
}

void ClientReplicator::skipPropertiesInternal(const shared_ptr<ClientReplicator::ReflectionPropertyContainer>& prop, RakNet::BitStream& inBitstream, bool useDictionary)
{
	STUB(0x7d000153);
}

void ClientReplicator::skipChangedProperty(RakNet::BitStream& bitStream, const shared_ptr<ClientReplicator::ReflectionPropertyContainer>& prop)
{
	STUB(0x7d000152);
}

void ClientReplicator::skipEventInvocation(RakNet::BitStream& bitStream, const shared_ptr<ReflectionEventContainer>& event)
{
	STUB(0x7d000151);
}

bool ClientReplicator::getServerBasedProperty(const Name& className, int propertyId, shared_ptr<ClientReplicator::ReflectionPropertyContainer>& serverBasedProperty)
{
    ReflectionClassMap::const_iterator classIter = serverClasses.find(&className);

    if (classIter != serverClasses.end())
    {
        const shared_ptr<ReflectionClassContainer>& reflectionClass = classIter->second;

        ReflectionPropertyList::const_iterator propIter = reflectionClass->properties.begin();
        for (; propIter != reflectionClass->properties.end(); propIter++)
        {
            const shared_ptr<ReflectionPropertyContainer>& reflectionProperty = *propIter;
            if (reflectionProperty->id == propertyId)
            {
                serverBasedProperty = reflectionProperty;
                return true;
            }
        }
    }

    return false;
}

bool ClientReplicator::getServerBasedEvent(const Name& className, int eventId, shared_ptr<ClientReplicator::ReflectionEventContainer>& serverBasedEvent)
{
    ReflectionClassMap::const_iterator classIter = serverClasses.find(&className);

    if (classIter != serverClasses.end())
    {
        const shared_ptr<ReflectionClassContainer>& reflectionClass = classIter->second;

        ReflectionEventList::const_iterator eventIter = reflectionClass->events.begin();
        for (; eventIter != reflectionClass->events.end(); eventIter++)
        {
            const shared_ptr<ReflectionEventContainer>& reflectionEvent = *eventIter;
            if (reflectionEvent->id == eventId)
            {
                serverBasedEvent = reflectionEvent;
                return true;
            }
        }
    }

    return false;
}

bool ClientReplicator::isClassRemoved(const Instance* instance)
{
	STUB(0x7d000150);
	return bool();
}

bool ClientReplicator::isPropertyRemoved(const Instance* instance, const Name& propertyName)
{
	STUB(0x7d00014f);
	return bool();
}

bool ClientReplicator::isEventRemoved(const Instance* instance, const Name& eventName)
{
	STUB(0x7d00014e);
	return bool();
}

bool ClientReplicator::hasEnumChanged(const Reflection::EnumDescriptor& enumDesc, size_t& newMSB)
{
	STUB(0x7d00014d);
	return bool();
}

//- SharedStringProtectedDictionary& ClientReplicator::getSharedPropertyProtectedDictionaryById(unsigned int propertyId)
//- {
//- STUB(0x7d00014c);
//- static SharedStringProtectedDictionary value; return value;
//- }

SharedStringDictionary& ClientReplicator::getSharedPropertyDictionaryById(unsigned int propertyId)
{
	STUB(0x7d00014b);
	static SharedStringDictionary value; return value;
}

SharedStringDictionary& ClientReplicator::getSharedEventDictionaryById(unsigned int eventId)
{
	STUB(0x7d00014a);
	static SharedStringDictionary value; return value;
}

//- SharedBinaryStringDictionary& ClientReplicator::getSharedPropertyBinaryDictionaryById(unsigned int propertyId)
//- {
//- STUB(0x7d000149);
//- static SharedBinaryStringDictionary value; return value;
//- }

bool ClientReplicator::isProtectedStringEnabled()
{
    return true;
}

//- std::string ClientReplicator::encodeProtectedString(const ProtectedString& value, const Instance* instance, const Reflection::PropertyDescriptor& desc)
//- {
//- STUB(0x7d000183);
//- }

//- boost::optional<ProtectedString> ClientReplicator::decodeProtectedString(const std::string& value, const Instance* instance, const Reflection::PropertyDescriptor& desc)
//- {
//- STUB(0x7d000182);
//- }

