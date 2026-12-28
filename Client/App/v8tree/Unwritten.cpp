/* App/v8tree/Unwritten.cpp -- October 2013. Members the classes that start from the 2016 source declare and nothing defines yet:
   placeholders, so the rebuilt exe calls something. Each moves to its own file as it is written. */
#include "stdafx.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "AppDraw/Draw.h"
#include "AppDraw/HitTest.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "Tool/AdvRunDragger.h"
#include "Tool/RunDragger.h"
#include "Util/HitTest.h"
#include "Util/IStepped.h"
#include "Util/UserInputBase.h"
#include "V8DataModel/ArcHandles.h"
#include "V8DataModel/Commands.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/Effect.h"
#include "V8DataModel/GameBasicSettings.h"
#include "V8DataModel/GuiService.h"
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/IEquipable.h"
#include "V8DataModel/JointInstance.h"
#include "V8DataModel/ManualJointHelper.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ScreenGui.h"
#include "V8DataModel/StudioToolMouseCommand.h"
#include "V8DataModel/Surface.h"
#include "V8DataModel/TerrainRegion.h"
#include "V8DataModel/TextBox.h"
#include "V8DataModel/ToolsSurface.h"
#include "V8DataModel/UserInputService.h"
#include "V8Kernel/BuoyancyConnector.h"
#include "V8Kernel/Kernel.h"
#include "V8World/ContactManager.h"
#include "V8World/MultiJoint.h"
#include "V8World/PolyCellContact.h"
#include "V8World/WeldJoint.h"
#include "V8World/World.h"
#include "humanoid/Flying.h"
#include "humanoid/GettingUp.h"
#include "humanoid/RunningNoPhysics.h"
#include "humanoid/Seated.h"
#include "humanoid/StrafingNoPhysics.h"
#include "script/ModuleScript.h"

// 2016 flags no 2013 string proves, off.
namespace FFlag { bool MarkRakNetSocketOnDelete = false; }
namespace FFlag { bool PGSUsesConstraintBasedBodyMovers = false; }
namespace DFFlag { bool PGSWakePrimitivesWithBodyMoverPropertyChanges = false; }
namespace DFFlag { bool ElasticEasingUseTwoPi = false; }
namespace FFlag { bool BallBlockNarrowphaseFixEnabled = false; }
namespace DFFlag { bool OrthonormalizeJointCoords = false; }
namespace DFFlag { bool PGSWakeOtherAssemblyForJoints = false; }

using namespace RBX;

void RBX::ModelInstance::legacyTraverseState(G3D::CoordinateFrame const&)
{
	STUB(0x7f250000);
}

//- RBX::Humanoid::Humanoid()
//- {
//- STUB(0x7d00000f);
//- }

void RBX::UserInputService::onServiceProvider(RBX::ServiceProvider*,RBX::ServiceProvider*)
{
	STUB(0x7f250002);
}

void RBX::PartInstance::legacyTraverseState(G3D::CoordinateFrame const&)
{
	STUB(0x7f250003);
}

void RBX::PartInstance::onNetworkIsSleepingChanged()
{
	STUB(0x7f250004);
}

void RBX::IStepped::onServiceProviderIStepped(RBX::ServiceProvider*,RBX::ServiceProvider*)
{
	STUB(0x7f250005);
}

bool RBX::World::getUsingPGSSolver()
{
	STUB(0x7f250006);
	return bool();
}

RBX::ModelInstance * RBX::Network::Players::findLocalCharacter(RBX::Instance*)
{
	STUB(0x7f250009);
	return 0;
}

RBX::ManualJointHelper::ManualJointHelper()
{
	STUB(0x7f25000a);
}

void RBX::ScreenGui::onServiceProvider(RBX::ServiceProvider*,RBX::ServiceProvider*)
{
	STUB(0x7f25000b);
}

void RBX::ScreenGui::onDescendantAdded(RBX::Instance*)
{
	STUB(0x7f25000c);
}

void RBX::ScreenGui::onDescendantRemoving(boost::shared_ptr<RBX::Instance> const&)
{
	STUB(0x7f25000d);
}

bool RBX::ScreenGui::canProcessMeAndDescendants()const
{
	STUB(0x7f25000e);
	return bool();
}

void RBX::ScreenGui::render2d(RBX::Adorn*)
{
	STUB(0x7f25000f);
}

void RBX::ScreenGui::render2dContext(RBX::Adorn*,RBX::Instance const*)
{
	STUB(0x7f250010);
}

void RBX::Draw::selectionBox(RBX::Part const&,RBX::Adorn*,G3D::Color4 const&,float)
{
	STUB(0x7f250011);
}

bool RBX::HandleHitTest::hitTestHandleLocal(RBX::Extents const&,G3D::CoordinateFrame const&,RBX::HandleType,RBX::RbxRay const&,G3D::Vector3&,RBX::NormalId&,int)
{
	STUB(0x7f250012);
	return bool();
}

RBX::ContentId RBX::UserInputService::getDefaultMouseCursor(bool,bool)
{
	STUB(0x7f250013);
	return RBX::ContentId();
}

bool RBX::ContactManager::intersectingOthers(G3D::Array<RBX::Primitive*,10,32> const&,float)
{
	STUB(0x7f250014);
	return bool();
}

RBX::Backpack * RBX::Network::Player::getPlayerBackpack()
{
	STUB(0x7f250015);
	return 0;
}

//- RBX::ArcHandles::ArcHandles()
//- {
//- STUB(0x7d00000e);
//- }

RBX::ModuleScript::ModuleScript()
{
	STUB(0x7f250017);
}

void RBX::GlueJoint::setFacePoint(int,G3D::Vector3 const&)
{
	STUB(0x7f25001a);
}

void RBX::UserInputBase::getNavKeys(RBX::NavKeys&,bool)const
{
	STUB(0x7f25001b);
}

G3D::Vector2 RBX::GuiService::getScreenResolution()
{
	STUB(0x7f25001c);
	return G3D::Vector2();
}

void RBX::Draw::selectionBox(RBX::Part const&,RBX::Adorn*,RBX::SelectState,float)
{
	STUB(0x7f25001d);
}

//- RBX::TextBox::TextBox()
//- {
//- STUB(0x7d00000d);
//- }


//- bool RBX::Network::ReplicatorJob::canSendPacket(boost::shared_ptr<RBX::Network::Replicator>&,PacketPriority)
//- {
//- STUB(0x7f250020);
//- return bool();
//- }

RBX::Network::AbuseReporter::AbuseReporter(std::string)
{
	STUB(0x7f250021);
}

void RBX::Network::Players::onServiceProvider(RBX::ServiceProvider*,RBX::ServiceProvider*)
{
	STUB(0x7f250022);
}

void RBX::Network::Player::destroy()
{
	STUB(0x7f250023);
}

RBX::SystemAddress const RBX::Network::Player::getRemoteAddressAsRbxAddress()const
{
	STUB(0x7f250024);
	return RBX::SystemAddress();
}


RBX::Motor6DJoint * RBX::Motor6D::getMotorJoint()
{
	STUB(0x7f250026);
	return 0;
}

RBX::Motor6DJoint const * RBX::Motor6D::getMotorJoint()const
{
	STUB(0x7f250027);
	return 0;
}

void RBX::Motor::applyPose(RBX::CachedPose const&)
{
	STUB(0x7f250028);
}

void RBX::Motor::setIsAnimatedJoint(bool)
{
	STUB(0x7f250029);
}

bool RBX::Network::Players::isCloudEdit(RBX::Instance const*)
{
	STUB(0x7f25002a);
	return bool();
}

bool RBX::CameraPanRightCommand::isEnabled()const
{
	STUB(0x7f25002b);
	return bool();
}

bool RBX::CameraPanLeftCommand::isEnabled()const
{
	STUB(0x7f25002c);
	return bool();
}

bool RBX::RunCommand::isEnabled()const
{
	STUB(0x7f25002d);
	return bool();
}

bool RBX::StopCommand::isEnabled()const
{
	STUB(0x7f25002e);
	return bool();
}

bool RBX::ResetCommand::isEnabled()const
{
	STUB(0x7f25002f);
	return bool();
}

bool RBX::AnchorVerb::isChecked()const
{
	STUB(0x7f250030);
	return bool();
}

void RBX::AnchorVerb::doIt(RBX::IDataState*)
{
	STUB(0x7f250031);
}

RBX::GuiObject * RBX::GuiService::getSelectedGuiObject()
{
	STUB(0x7f250032);
	return 0;
}

//- RBX::Reflection::PropertyDescriptor const & RBX::Surface::getSurfaceTypeStatic(RBX::NormalId)
//- {
//- STUB(0x7f250033);
//- static RBX::Reflection::PropertyDescriptor value; return value;
//- }

//- RBX::Reflection::PropertyDescriptor const & RBX::Surface::getSurfaceInputStatic(RBX::NormalId)
//- {
//- STUB(0x7f250034);
//- static RBX::Reflection::PropertyDescriptor value; return value;
//- }

//- RBX::Reflection::PropertyDescriptor const & RBX::Surface::getParamAStatic(RBX::NormalId)
//- {
//- STUB(0x7f250035);
//- static RBX::Reflection::PropertyDescriptor value; return value;
//- }

//- RBX::Reflection::PropertyDescriptor const & RBX::Surface::getParamBStatic(RBX::NormalId)
//- {
//- STUB(0x7f250036);
//- static RBX::Reflection::PropertyDescriptor value; return value;
//- }

bool RBX::HitTest::hitTest(RBX::Part const&,RBX::RbxRay&,G3D::Vector3&,float)
{
	STUB(0x7f250037);
	return bool();
}

G3D::Vector2 RBX::ScreenGui::getAbsolutePosition()const
{
	STUB(0x7f250038);
	return G3D::Vector2();
}

void RBX::UserInputService::popMouseIcon(RBX::ContentId)
{
	STUB(0x7f250039);
}

void RBX::UserInputService::pushMouseIcon(RBX::ContentId)
{
	STUB(0x7f25003a);
}

int RBX::Network::Players::getPlayerCount(RBX::Instance const*)
{
	STUB(0x7f25003b);
	return int();
}

int RBX::Kernel::numRealTimeConnectors()const
{
	STUB(0x7f25003c);
	return int();
}

void RBX::World::setUsingPGSSolver(bool)
{
	STUB(0x7f25003d);
}

int RBX::World::updateStepsRequiredForCyclicExecutive(float)
{
	STUB(0x7f25003e);
	return int();
}


RBX::ContentId RBX::UserInputService::getCurrentMouseIcon()
{
	STUB(0x7f250040);
	return RBX::ContentId();
}

RBX::TerrainRegion::TerrainRegion()
{
	STUB(0x7f250041);
}

bool RBX::UserInputService::IsUsingNewKeyboardEvents()
{
	STUB(0x7f250042);
	return bool();
}

void RBX::GameBasicSettings::verifySetParent(RBX::Instance const*)const
{
	STUB(0x7f250043);
}

bool RBX::FirstPersonCommand::isEnabled()const
{
	STUB(0x7f250044);
	return bool();
}

bool RBX::StatsCommand::isEnabled()const
{
	STUB(0x7f250045);
	return bool();
}

bool RBX::StatsCommand::isChecked()const
{
	STUB(0x7f250046);
	return bool();
}

bool RBX::RenderStatsCommand::isEnabled()const
{
	STUB(0x7f250047);
	return bool();
}

bool RBX::RenderStatsCommand::isChecked()const
{
	STUB(0x7f250048);
	return bool();
}

bool RBX::SummaryStatsCommand::isEnabled()const
{
	STUB(0x7f250049);
	return bool();
}

bool RBX::SummaryStatsCommand::isChecked()const
{
	STUB(0x7f25004a);
	return bool();
}

bool RBX::CustomStatsCommand::isEnabled()const
{
	STUB(0x7f25004b);
	return bool();
}

bool RBX::CustomStatsCommand::isChecked()const
{
	STUB(0x7f25004c);
	return bool();
}

bool RBX::PhysicsStatsCommand::isEnabled()const
{
	STUB(0x7f25004d);
	return bool();
}

bool RBX::PhysicsStatsCommand::isChecked()const
{
	STUB(0x7f25004e);
	return bool();
}

bool RBX::JoinCommand::isEnabled()const
{
	STUB(0x7f25004f);
	return bool();
}

bool RBX::NetworkStatsCommand::isEnabled()const
{
	STUB(0x7f250050);
	return bool();
}

bool RBX::NetworkStatsCommand::isChecked()const
{
	STUB(0x7f250051);
	return bool();
}

bool RBX::SnapSelectionVerb::isEnabled()const
{
	STUB(0x7f250052);
	return bool();
}

bool RBX::SelectChildrenVerb::isEnabled()const
{
	STUB(0x7f250053);
	return bool();
}

RBX::GameBasicSettings::CameraMode RBX::GameBasicSettings::getCameraModeWithDefault()const
{
	STUB(0x7f250054);
	return RBX::GameBasicSettings::CameraMode();
}

RBX::GameBasicSettings::RotationType RBX::GameBasicSettings::getRotationType()const
{
	STUB(0x7f250055);
	return RBX::GameBasicSettings::RotationType();
}

bool RBX::DataModel::askAddChild(RBX::Instance const*)const
{
	STUB(0x7f250056);
	return bool();
}

RBX::ConstraintSurfacePair::ConstraintSurfacePair(RBX::Primitive const&,unsigned int&,RBX::Primitive const&,unsigned int&)
{
	STUB(0x7f250057);
}

void RBX::ManualWeldJoint::setCell(G3D::Vector3int16 const&)
{
	STUB(0x7f250058);
}

G3D::Vector3int16 RBX::ManualWeldJoint::getCell()const
{
	STUB(0x7f250059);
	return G3D::Vector3int16();
}

RBX::AdvRunDragger::SnapInfo RBX::AdvRunDragger::bestProximatePart(G3D::Array<RBX::Primitive*,10,32> const&,bool (RBX::Contact::*)(float))
{
	STUB(0x7f25005a);
	return RBX::AdvRunDragger::SnapInfo();
}

bool RBX::HandleHitTest::hitTestHandleWorld(RBX::Extents const&,RBX::HandleType,RBX::RbxRay const&,G3D::Vector3&,RBX::NormalId&,int)
{
	STUB(0x7f25005b);
	return bool();
}

bool RBX::HandleHitTest::hitTestMoveHandleWorld(RBX::Extents const&,RBX::RbxRay const&,G3D::Vector3&,RBX::NormalId&,int)
{
	STUB(0x7f25005c);
	return bool();
}

bool RBX::ContactManager::intersectingOthers(RBX::Primitive*,float)
{
	STUB(0x7f25005d);
	return bool();
}

RBX::RunDragger::SnapInfo RBX::RunDragger::bestProximatePart(G3D::Array<RBX::Primitive*,10,32> const&,bool (RBX::Contact::*)(float))
{
	STUB(0x7f25005e);
	return RBX::RunDragger::SnapInfo();
}

bool RBX::UserInputService::isKeyDown(RBX::KeyCode)
{
	STUB(0x7f25005f);
	return bool();
}

RBX::SystemAddress RBX::Network::Players::findLocalSimulatorAddress(RBX::Instance const*)
{
	STUB(0x7f250060);
	return RBX::SystemAddress();
}






G3D::Vector3 const RBX::BuoyancyConnector::getWorldPosition()
{
	STUB(0x7f250066);
	return G3D::Vector3();
}

//- RBX::BuoyancyConnector::BuoyancyConnector(RBX::Body*,RBX::Body*,G3D::Vector3 const&)
//- {
//- STUB(0x7d00000c);
//- }

//- RBX::CellEdgeEdgePair::CellEdgeEdgePair(RBX::Primitive*,RBX::Primitive*,RBX::ContactParams const&,RBX::PolyCellContact*,bool)
//- {
//- STUB(0x7d00000b);
//- }

// Data the imported classes declare.
#include "V8World/ContactManager.h"
#include "V8DataModel/Selection.h"
namespace RBX {
	Vector3 ContactManager::dummySurfaceNormal;
	PartMaterial ContactManager::dummySurfaceMaterial;
	const char* const sFilteredSelection = "FilteredSelection";
	const char* const sLuaSourceContainer = "LuaSourceContainer";
	const char* const sModuleScript = "ModuleScript";
	const char* const sNullTool = "NullTool";
	const char* const sTerrainRegion = "TerrainRegion";
}

#include "rbx/Log.h"
#include "rbx/signal.h"
#include "V8DataModel/ICharacterSubject.h"
#include "security/FuzzyTokens.h"
#include "security/ApiSecurity.h"
boost::function<void(std::exception&)> rbx::signals::slot_exception_handler;
RBX::ILogProvider* RBX::Log::provider = NULL;
const float RBX::ICharacterSubject::maxMouseLockOffset = 1.5f;
namespace RBX {
	namespace Security {
		extern volatile const uintptr_t rbxTextBase = 0;
		extern volatile const size_t rbxTextSize = 0;
	}
}

#include "V8DataModel/TextBox.h"
#include "V8DataModel/ArcHandles.h"
namespace RBX {
	TextBox::TextBox()
		: DescribedCreatable<TextBox, GuiObject, sTextBox>("TextBox", true)
		, GuiTextMixin("TextBox", Color3::black())
	{
	}

}

#include "AppDraw/Draw.h"
#include "V8DataModel/Hopper.h"
#include "V8DataModel/LocalWorkspace.h"
#include "V8DataModel/Decal.h"
#include "V8DataModel/TerrainRegion.h"
#include "V8DataModel/JointInstance.h"
bool RBX::Draw::m_showHoverOver = true;
G3D::Color4 RBX::Draw::m_hoverOverColor(0.7f, 0.9f, 1.0f, 1.0f);
G3D::Color4 RBX::Draw::m_selectColor(0.1f, 0.6f, 1.0f, 1.0f);
RBX_REGISTER_CLASS(RBX::LegacyHopperService);
RBX_REGISTER_CLASS(RBX::LocalWorkspace);
RBX_REGISTER_CLASS(RBX::DecalTexture);
RBX_REGISTER_CLASS(RBX::TerrainRegion);
