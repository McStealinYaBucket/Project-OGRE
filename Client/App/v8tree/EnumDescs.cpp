/* App/v8tree/EnumDescs.cpp -- October 2013. The enum descriptors of the classes that now start from the 2016 source, kept
   apart so each specialisation comes before its first use. */
#include "stdafx.h"
#include "decomp.h"
#include "reflection/reflection.h"
#include "reflection/EnumConverter.h"
#include "Tool/ToolsArrow.h"
#include "V8DataModel/AssetService.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/ChangeHistoryService.h"
#include "V8DataModel/CharacterMesh.h"
#include "V8DataModel/ChatService.h"
#include "V8DataModel/DataModelMesh.h"
#include "V8DataModel/DialogRoot.h"
#include "V8DataModel/Explosion.h"
#include "V8DataModel/Feature.h"
#include "V8DataModel/FriendService.h"
#include "V8DataModel/Hopper.h"
#include "V8DataModel/HttpService.h"
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/KeyframeSequence.h"
#include "V8DataModel/MarketplaceService.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/PersonalServerService.h"
#include "V8DataModel/SkateboardPlatform.h"
#include "V8DataModel/SocialService.h"
#include "V8DataModel/SpecialMesh.h"
#include "V8DataModel/TeleportService.h"
#include "V8DataModel/UserController.h"
#include "V8World/Controller.h"
#include "V8World/World.h"
#include "Voxel/Cell.h"
#include "Voxel/Grid.h"
#include "V8World/World.h"
#include "V8DataModel/PhysicsSettings.h"

namespace RBX { namespace Reflection {


template<>
const Type& Type::getSingleton<Humanoid::NameOcclusion>()
{
	return EnumDesc<Humanoid::NameOcclusion>::singleton();
}


template<>
const Type& Type::getSingleton<Humanoid::Status>()
{
	return EnumDesc<Humanoid::Status>::singleton();
}


template<>
const Type& Type::getSingleton<AssetService::AccessType>()
{
	return EnumDesc<AssetService::AccessType>::singleton();
}


template<>
const Type& Type::getSingleton<Camera::CameraType>()
{
	return EnumDesc<Camera::CameraType>::singleton();
}


template<>
const Type& Type::getSingleton<Camera::CameraMode>()
{
	return EnumDesc<Camera::CameraMode>::singleton();
}


template<>
const Type& Type::getSingleton<Camera::CameraPanMode>()
{
	return EnumDesc<Camera::CameraPanMode>::singleton();
}


template<>
const Type& Type::getSingleton<ChangeHistoryService::RuntimeUndoBehavior>()
{
	return EnumDesc<ChangeHistoryService::RuntimeUndoBehavior>::singleton();
}


template<>
const Type& Type::getSingleton<CharacterMesh::BodyPart>()
{
	return EnumDesc<CharacterMesh::BodyPart>::singleton();
}


template<>
const Type& Type::getSingleton<DataModelMesh::LODType>()
{
	return EnumDesc<DataModelMesh::LODType>::singleton();
}


template<>
const Type& Type::getSingleton<Explosion::ExplosionType>()
{
	return EnumDesc<Explosion::ExplosionType>::singleton();
}


template<>
const Type& Type::getSingleton<Feature::TopBottom>()
{
	return EnumDesc<Feature::TopBottom>::singleton();
}


template<>
const Type& Type::getSingleton<Feature::LeftRight>()
{
	return EnumDesc<Feature::LeftRight>::singleton();
}


template<>
const Type& Type::getSingleton<Feature::InOut>()
{
	return EnumDesc<Feature::InOut>::singleton();
}


template<>
const Type& Type::getSingleton<FriendService::FriendStatus>()
{
	return EnumDesc<FriendService::FriendStatus>::singleton();
}


template<>
const Type& Type::getSingleton<FriendService::FriendEventType>()
{
	return EnumDesc<FriendService::FriendEventType>::singleton();
}


template<>
const Type& Type::getSingleton<HopperBin::BinType>()
{
	return EnumDesc<HopperBin::BinType>::singleton();
}


template<>
const Type& Type::getSingleton<HttpService::HttpContentType>()
{
	return EnumDesc<HttpService::HttpContentType>::singleton();
}


template<>
const Type& Type::getSingleton<MarketplaceService::CurrencyType>()
{
	return EnumDesc<MarketplaceService::CurrencyType>::singleton();
}


template<>
const Type& Type::getSingleton<PersonalServerService::PrivilegeType>()
{
	return EnumDesc<PersonalServerService::PrivilegeType>::singleton();
}


template<>
const Type& Type::getSingleton<SkateboardPlatform::MoveState>()
{
	return EnumDesc<SkateboardPlatform::MoveState>::singleton();
}


template<>
const Type& Type::getSingleton<SocialService::StuffType>()
{
	return EnumDesc<SocialService::StuffType>::singleton();
}

template<>
EnumDesc<HUMAN::StateType>::EnumDesc()
	:EnumDescriptor("HumanoidStateType", typeid(HUMAN::StateType))
{
	addPair(RBX::HUMAN::FALLING_DWN, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::FALLING_DWN));
	addPair(RBX::HUMAN::RUNNING, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::RUNNING));
	addPair(RBX::HUMAN::RUNNING_NO_PHYS, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::RUNNING_NO_PHYS));
	addPair(RBX::HUMAN::CLIMBING, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::CLIMBING));
	addPair(RBX::HUMAN::STRAFING_NO_PHYS, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::STRAFING_NO_PHYS));
	addPair(RBX::HUMAN::RAGDOLL, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::RAGDOLL));
	addPair(RBX::HUMAN::GETTING_UP, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::GETTING_UP));
	addPair(RBX::HUMAN::JUMPING, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::JUMPING));
	addPair(RBX::HUMAN::LANDED, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::LANDED));
	addPair(RBX::HUMAN::FLYING, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::FLYING));
	addPair(RBX::HUMAN::FREE_FALL, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::FREE_FALL));
	addPair(RBX::HUMAN::SEATED, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::SEATED));
	addPair(RBX::HUMAN::PLATFORM_STANDING, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::PLATFORM_STANDING));
	addPair(RBX::HUMAN::DEAD, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::DEAD));
	addPair(RBX::HUMAN::SWIMMING, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::SWIMMING));
	addPair(RBX::HUMAN::PHYSICS, RBX::HUMAN::HumanoidState::getStateNameByType(RBX::HUMAN::PHYSICS));
	addPair(RBX::HUMAN::xx, "None");
}




template<> EnumDesc<AdvArrowToolBase::JointCreationMode>::EnumDesc()
		:EnumDescriptor("JointCreationMode", typeid(AdvArrowToolBase::JointCreationMode))
	{
		addPair(AdvArrowToolBase::WELD_ALL, "All");
		addPair(AdvArrowToolBase::SURFACE_JOIN_ONLY, "Surface");
		addPair(AdvArrowToolBase::NO_JOIN, "None");
	}





template<>
EnumDesc<ChatService::ChatColor>::EnumDesc()
	:EnumDescriptor("ChatColor", typeid(ChatService::ChatColor))
{
	addPair(ChatService::CHAT_BLUE,  "Blue");
	addPair(ChatService::CHAT_GREEN, "Green");
	addPair(ChatService::CHAT_RED,	 "Red");
}


template<>
EnumDesc<EThrottle::EThrottleType>::EnumDesc()
	:EnumDescriptor("EnviromentalPhysicsThrottle", typeid(EThrottle::EThrottleType))
{
	addPair(EThrottle::ThrottleDefaultAuto,"DefaultAuto");
	addPair(EThrottle::ThrottleDisabled,"Disabled");
	addPair(EThrottle::ThrottleAlways,"Always");
	addPair(EThrottle::Skip2,"Skip2");
	addPair(EThrottle::Skip4,"Skip4");
	addPair(EThrottle::Skip8,"Skip8");
	addPair(EThrottle::Skip16,"Skip16");
}

template<>
EnumDesc<DialogRoot::DialogPurpose>::EnumDesc()
	:EnumDescriptor("DialogPurpose", typeid(DialogRoot::DialogPurpose))
{
	addPair(DialogRoot::QUEST_PURPOSE, "Quest");
	addPair(DialogRoot::HELP_PURPOSE, "Help");
	addPair(DialogRoot::SHOP_PURPOSE, "Shop");
}

template<>
EnumDesc<DialogRoot::DialogTone>::EnumDesc()
	:EnumDescriptor("DialogTone", typeid(DialogRoot::DialogTone))
{
	addPair(DialogRoot::NEUTRAL_TONE, "Neutral");
	addPair(DialogRoot::FRIENDLY_TONE, "Friendly");
	addPair(DialogRoot::ENEMY_TONE, "Enemy");
}




template<>
EnumDesc<RBX::KeyframeSequence::Priority>::EnumDesc()
:EnumDescriptor("AnimationPriority", typeid(KeyframeSequence::Priority))
{
	addPair(KeyframeSequence::IDLE, "Idle");
	addPair(KeyframeSequence::MOVEMENT, "Movement");
	addPair(KeyframeSequence::ACTION, "Action");
	addPair(KeyframeSequence::CORE, "Core");
}


template<>
	EnumDesc<MarketplaceService::InfoType>::EnumDesc()
		:EnumDescriptor("InfoType", typeid(MarketplaceService::InfoType))
	{
		addPair(MarketplaceService::INFO_ASSET, "Asset");
		addPair(MarketplaceService::INFO_PRODUCT, "Product");
	}


template<>
	EnumDesc<MarketplaceService::ProductPurchaseDecision>::EnumDesc()
		:EnumDescriptor("ProductPurchaseDecision", typeid(MarketplaceService::ProductPurchaseDecision))
	{
		addPair(MarketplaceService::DECISION_NOT_PROCESSED_YET, "NotProcessedYet");
		addPair(MarketplaceService::DECISION_PURCHASE_GRANTED, "PurchaseGranted");
	}


template<> EnumDesc<Voxel::CellMaterial>::EnumDesc()
		:EnumDescriptor("CellMaterial", typeid(Voxel::CellMaterial))
	{
		addPair(Voxel::CELL_MATERIAL_Deprecated_Empty, "Empty");
		addPair(Voxel::CELL_MATERIAL_Grass, "Grass");
		addPair(Voxel::CELL_MATERIAL_Sand, "Sand");
		addPair(Voxel::CELL_MATERIAL_Brick, "Brick");
		addPair(Voxel::CELL_MATERIAL_Granite, "Granite");
		addPair(Voxel::CELL_MATERIAL_Asphalt, "Asphalt");
		addPair(Voxel::CELL_MATERIAL_Iron, "Iron");
		addPair(Voxel::CELL_MATERIAL_Aluminum, "Aluminum");
		addPair(Voxel::CELL_MATERIAL_Gold, "Gold");
		addPair(Voxel::CELL_MATERIAL_Wood_Plank, "WoodPlank");
		addPair(Voxel::CELL_MATERIAL_Wood_Log, "WoodLog");
		addPair(Voxel::CELL_MATERIAL_Gravel, "Gravel");
		addPair(Voxel::CELL_MATERIAL_Cinder_Block, "CinderBlock");
		addPair(Voxel::CELL_MATERIAL_Stone_Block, "MossyStone");
		addPair(Voxel::CELL_MATERIAL_Cement, "Cement");
		addPair(Voxel::CELL_MATERIAL_Red_Plastic, "RedPlastic");
		addPair(Voxel::CELL_MATERIAL_Blue_Plastic, "BluePlastic");
		addPair(Voxel::CELL_MATERIAL_Water, "Water");
	}


template<> EnumDesc<Voxel::CellBlock>::EnumDesc()
		:EnumDescriptor("CellBlock", typeid(Voxel::CellBlock))
	{
		addPair(Voxel::CELL_BLOCK_Solid, "Solid" );
		addPair(Voxel::CELL_BLOCK_VerticalWedge, "VerticalWedge" );
		addPair(Voxel::CELL_BLOCK_CornerWedge, "CornerWedge" );
		addPair(Voxel::CELL_BLOCK_InverseCornerWedge, "InverseCornerWedge" );
		addPair(Voxel::CELL_BLOCK_HorizontalWedge, "HorizontalWedge" );
	}


template<> EnumDesc<Voxel::CellOrientation>::EnumDesc()
		:EnumDescriptor("CellOrientation", typeid(Voxel::CellOrientation))
	{
		addPair(Voxel::CELL_ORIENTATION_NegZ, "NegZ");
		addPair(Voxel::CELL_ORIENTATION_X, "X");
		addPair(Voxel::CELL_ORIENTATION_Z, "Z");
		addPair(Voxel::CELL_ORIENTATION_NegX, "NegX");
	}


template<> EnumDesc<Voxel::WaterCellForce>::EnumDesc()
		:EnumDescriptor("WaterForce", typeid(Voxel::WaterCellForce))
	{
		addPair(Voxel::WATER_CELL_FORCE_None, "None");
		addPair(Voxel::WATER_CELL_FORCE_Small, "Small");
		addPair(Voxel::WATER_CELL_FORCE_Medium, "Medium");
		addPair(Voxel::WATER_CELL_FORCE_Strong, "Strong");
		addPair(Voxel::WATER_CELL_FORCE_MaxForce, "Max");
	}


template<> EnumDesc<Voxel::WaterCellDirection>::EnumDesc()
		:EnumDescriptor("WaterDirection", typeid(Voxel::WaterCellDirection))
	{
		addPair(Voxel::WATER_CELL_DIRECTION_NegX, "NegX");
		addPair(Voxel::WATER_CELL_DIRECTION_X, "X");
		addPair(Voxel::WATER_CELL_DIRECTION_NegY, "NegY");
		addPair(Voxel::WATER_CELL_DIRECTION_Y, "Y");
		addPair(Voxel::WATER_CELL_DIRECTION_NegZ, "NegZ");
		addPair(Voxel::WATER_CELL_DIRECTION_Z, "Z");
	}


template<>
EnumDesc<PartInstance::FormFactor>::EnumDesc()
	:EnumDescriptor("FormFactor", typeid(PartInstance::FormFactor))  
{
	addPair(PartInstance::SYMETRIC, "Symmetric");
	addPair(PartInstance::BRICK, "Brick");
	addPair(PartInstance::PLATE, "Plate");
	addPair(PartInstance::CUSTOM, "Custom");
	addLegacyName("Block", PartInstance::BRICK);
}

template<>
EnumDesc<PartMaterial>::EnumDesc()
	:EnumDescriptor("Material", typeid(PartMaterial))
{
	addPair(PLASTIC_MATERIAL, "Plastic");
	addPair(WOOD_MATERIAL, "Wood");
	addPair(SLATE_MATERIAL, "Slate");
	addPair(CONCRETE_MATERIAL, "Concrete");
	addPair(RUST_MATERIAL, "CorrodedMetal");
	addPair(DIAMONDPLATE_MATERIAL, "DiamondPlate");
	addPair(ALUMINUM_MATERIAL, "Foil");
	addPair(GRASS_MATERIAL, "Grass");
	addPair(ICE_MATERIAL, "Ice");
	addPair(MARBLE_MATERIAL, "Marble");
	addPair(GRANITE_MATERIAL, "Granite");
	addPair(BRICK_MATERIAL, "Brick");
	addPair(PEBBLE_MATERIAL, "Pebble");
	addPair(SAND_MATERIAL, "Sand");
	addPair(FABRIC_MATERIAL, "Fabric");
	addPair(SMOOTH_PLASTIC_MATERIAL, "SmoothPlastic");
    addPair(METAL_MATERIAL, "Metal");
    addPair(WOODPLANKS_MATERIAL, "WoodPlanks");
    addPair(COBBLESTONE_MATERIAL, "Cobblestone");
	addPair(AIR_MATERIAL, "Air");
	addPair(WATER_MATERIAL, "Water");
	addPair(ROCK_MATERIAL, "Rock");

	addPair(GLACIER_MATERIAL, "Glacier");
	addPair(SNOW_MATERIAL, "Snow");
	addPair(SANDSTONE_MATERIAL, "Sandstone");
	addPair(MUD_MATERIAL, "Mud");
	addPair(BASALT_MATERIAL, "Basalt");
	addPair(GROUND_MATERIAL, "Ground");
	addPair(CRACKED_LAVA_MATERIAL, "CrackedLava");
    addPair(NEON_MATERIAL, "Neon");

	addLegacyName("Corroded Metal", RUST_MATERIAL);
	addLegacyName("Aluminum", ALUMINUM_MATERIAL);
}




template<>
EnumDesc<SpecialShape::MeshType>::EnumDesc()
	:EnumDescriptor("MeshType", typeid(SpecialShape::MeshType))
{
	addPair(SpecialShape::HEAD_MESH, "Head");
	addPair(SpecialShape::TORSO_MESH, "Torso");
	addPair(SpecialShape::WEDGE_MESH, "Wedge");
	addPair(SpecialShape::PRISM_MESH, "Prism");
	addPair(SpecialShape::PYRAMID_MESH, "Pyramid");
	addPair(SpecialShape::PARALLELRAMP_MESH, "ParallelRamp");
	addPair(SpecialShape::RIGHTANGLERAMP_MESH, "RightAngleRamp");
	addPair(SpecialShape::CORNERWEDGE_MESH, "CornerWedge");
	addPair(SpecialShape::BRICK_MESH, "Brick");
	addPair(SpecialShape::SPHERE_MESH, "Sphere");
	addPair(SpecialShape::CYLINDER_MESH, "Cylinder");
	addPair(SpecialShape::FILE_MESH, "FileMesh");
}


template<>
        EnumDesc<TeleportService::TeleportState>::EnumDesc()
            :EnumDescriptor("TeleportState", typeid(TeleportService::TeleportState))
        {
            addPair(TeleportService::TeleportState_RequestedFromServer, "RequestedFromServer");
            addPair(TeleportService::TeleportState_Started,             "Started");
            addPair(TeleportService::TeleportState_WaitingForServer,    "WaitingForServer");
            addPair(TeleportService::TeleportState_Failed,              "Failed");
            addPair(TeleportService::TeleportState_InProgress,          "InProgress");
        }


template<>
        EnumDesc<TeleportService::TeleportType>::EnumDesc()
            :EnumDescriptor("TeleportType", typeid(TeleportService::TeleportType))
        {
            addPair(TeleportService::TeleportType_ToPlace,				"ToPlace");
            addPair(TeleportService::TeleportType_ToInstance,			"ToInstance");
            addPair(TeleportService::TeleportType_ToReservedServer,     "ToReservedServer");
        }


template<>
EnumDesc<Controller::Button>::EnumDesc()
:EnumDescriptor("Button", typeid(Controller::Button))
{
	addPair(Controller::JUMP, "Jump");
	addPair(Controller::DISMOUNT, "Dismount");
}


template<>
	EnumDesc<LegacyController::InputType>::EnumDesc()
		:EnumDescriptor("InputType", typeid(LegacyController::InputType))
	{
		addPair(LegacyController::NO_INPUT, "NoInput");
		addPair(LegacyController::LEFT_TRACK_INPUT, "LeftTread");
		addPair(LegacyController::RIGHT_TRACK_INPUT, "RightTread");
		addPair(LegacyController::RIGHT_LEFT_INPUT, "Steer");
		addPair(LegacyController::BACK_FORWARD_INPUT, "Throtle");
		addPair(LegacyController::UP_DOWN_INPUT, "UpDown");
		addPair(LegacyController::BUTTON_1_INPUT, "Action1");
		addPair(LegacyController::BUTTON_2_INPUT, "Action2");
		addPair(LegacyController::BUTTON_3_INPUT, "Action3");
		addPair(LegacyController::BUTTON_4_INPUT, "Action4");
		addPair(LegacyController::BUTTON_3_4_INPUT, "Action5");
		addPair(LegacyController::CONSTANT_INPUT, "Constant");
		addPair(LegacyController::SIN_INPUT, "Sin");
	}

template<>
const Type& Type::getSingleton<AdvArrowToolBase::JointCreationMode>()
{
	return EnumDesc<AdvArrowToolBase::JointCreationMode>::singleton();
}

template<>
const Type& Type::getSingleton<ChatService::ChatColor>()
{
	return EnumDesc<ChatService::ChatColor>::singleton();
}

template<>
const Type& Type::getSingleton<Controller::Button>()
{
	return EnumDesc<Controller::Button>::singleton();
}

template<>
const Type& Type::getSingleton<DialogRoot::DialogPurpose>()
{
	return EnumDesc<DialogRoot::DialogPurpose>::singleton();
}

template<>
const Type& Type::getSingleton<DialogRoot::DialogTone>()
{
	return EnumDesc<DialogRoot::DialogTone>::singleton();
}

template<>
const Type& Type::getSingleton<EThrottle::EThrottleType>()
{
	return EnumDesc<EThrottle::EThrottleType>::singleton();
}

template<>
const Type& Type::getSingleton<HUMAN::StateType>()
{
	return EnumDesc<HUMAN::StateType>::singleton();
}

template<>
const Type& Type::getSingleton<KeyframeSequence::Priority>()
{
	return EnumDesc<KeyframeSequence::Priority>::singleton();
}

template<>
const Type& Type::getSingleton<LegacyController::InputType>()
{
	return EnumDesc<LegacyController::InputType>::singleton();
}

template<>
const Type& Type::getSingleton<MarketplaceService::InfoType>()
{
	return EnumDesc<MarketplaceService::InfoType>::singleton();
}

template<>
const Type& Type::getSingleton<MarketplaceService::ProductPurchaseDecision>()
{
	return EnumDesc<MarketplaceService::ProductPurchaseDecision>::singleton();
}

template<>
const Type& Type::getSingleton<PartInstance::FormFactor>()
{
	return EnumDesc<PartInstance::FormFactor>::singleton();
}

template<>
const Type& Type::getSingleton<PartMaterial>()
{
	return EnumDesc<PartMaterial>::singleton();
}

template<>
const Type& Type::getSingleton<SpecialShape::MeshType>()
{
	return EnumDesc<SpecialShape::MeshType>::singleton();
}

template<>
const Type& Type::getSingleton<TeleportService::TeleportState>()
{
	return EnumDesc<TeleportService::TeleportState>::singleton();
}

template<>
const Type& Type::getSingleton<TeleportService::TeleportType>()
{
	return EnumDesc<TeleportService::TeleportType>::singleton();
}

template<>
const Type& Type::getSingleton<Voxel::CellBlock>()
{
	return EnumDesc<Voxel::CellBlock>::singleton();
}

template<>
const Type& Type::getSingleton<Voxel::CellMaterial>()
{
	return EnumDesc<Voxel::CellMaterial>::singleton();
}

template<>
const Type& Type::getSingleton<Voxel::CellOrientation>()
{
	return EnumDesc<Voxel::CellOrientation>::singleton();
}

template<>
const Type& Type::getSingleton<Voxel::WaterCellDirection>()
{
	return EnumDesc<Voxel::WaterCellDirection>::singleton();
}

template<>
const Type& Type::getSingleton<Voxel::WaterCellForce>()
{
	return EnumDesc<Voxel::WaterCellForce>::singleton();
}

template<> EnumRegistrar<AdvArrowToolBase::JointCreationMode> EnumRegistrar<AdvArrowToolBase::JointCreationMode>::registrar(0);
template<> TypeRegistrar<AdvArrowToolBase::JointCreationMode> TypeRegistrar<AdvArrowToolBase::JointCreationMode>::registrar(0);
template<> EnumRegistrar<AssetService::AccessType> EnumRegistrar<AssetService::AccessType>::registrar(0);
template<> TypeRegistrar<AssetService::AccessType> TypeRegistrar<AssetService::AccessType>::registrar(0);
template<> EnumRegistrar<Camera::CameraMode> EnumRegistrar<Camera::CameraMode>::registrar(0);
template<> TypeRegistrar<Camera::CameraMode> TypeRegistrar<Camera::CameraMode>::registrar(0);
template<> EnumRegistrar<Camera::CameraPanMode> EnumRegistrar<Camera::CameraPanMode>::registrar(0);
template<> TypeRegistrar<Camera::CameraPanMode> TypeRegistrar<Camera::CameraPanMode>::registrar(0);
template<> EnumRegistrar<Camera::CameraType> EnumRegistrar<Camera::CameraType>::registrar(0);
template<> TypeRegistrar<Camera::CameraType> TypeRegistrar<Camera::CameraType>::registrar(0);
template<> EnumRegistrar<ChangeHistoryService::RuntimeUndoBehavior> EnumRegistrar<ChangeHistoryService::RuntimeUndoBehavior>::registrar(0);
template<> TypeRegistrar<ChangeHistoryService::RuntimeUndoBehavior> TypeRegistrar<ChangeHistoryService::RuntimeUndoBehavior>::registrar(0);
template<> EnumRegistrar<CharacterMesh::BodyPart> EnumRegistrar<CharacterMesh::BodyPart>::registrar(0);
template<> TypeRegistrar<CharacterMesh::BodyPart> TypeRegistrar<CharacterMesh::BodyPart>::registrar(0);
template<> EnumRegistrar<ChatService::ChatColor> EnumRegistrar<ChatService::ChatColor>::registrar(0);
template<> TypeRegistrar<ChatService::ChatColor> TypeRegistrar<ChatService::ChatColor>::registrar(0);
template<> EnumRegistrar<Controller::Button> EnumRegistrar<Controller::Button>::registrar(0);
template<> TypeRegistrar<Controller::Button> TypeRegistrar<Controller::Button>::registrar(0);
template<> EnumRegistrar<DataModelMesh::LODType> EnumRegistrar<DataModelMesh::LODType>::registrar(0);
template<> TypeRegistrar<DataModelMesh::LODType> TypeRegistrar<DataModelMesh::LODType>::registrar(0);
template<> EnumRegistrar<DialogRoot::DialogPurpose> EnumRegistrar<DialogRoot::DialogPurpose>::registrar(0);
template<> TypeRegistrar<DialogRoot::DialogPurpose> TypeRegistrar<DialogRoot::DialogPurpose>::registrar(0);
template<> EnumRegistrar<DialogRoot::DialogTone> EnumRegistrar<DialogRoot::DialogTone>::registrar(0);
template<> TypeRegistrar<DialogRoot::DialogTone> TypeRegistrar<DialogRoot::DialogTone>::registrar(0);
template<> EnumRegistrar<EThrottle::EThrottleType> EnumRegistrar<EThrottle::EThrottleType>::registrar(0);
template<> TypeRegistrar<EThrottle::EThrottleType> TypeRegistrar<EThrottle::EThrottleType>::registrar(0);
template<> EnumRegistrar<Explosion::ExplosionType> EnumRegistrar<Explosion::ExplosionType>::registrar(0);
template<> TypeRegistrar<Explosion::ExplosionType> TypeRegistrar<Explosion::ExplosionType>::registrar(0);
template<> EnumRegistrar<Feature::InOut> EnumRegistrar<Feature::InOut>::registrar(0);
template<> TypeRegistrar<Feature::InOut> TypeRegistrar<Feature::InOut>::registrar(0);
template<> EnumRegistrar<Feature::LeftRight> EnumRegistrar<Feature::LeftRight>::registrar(0);
template<> TypeRegistrar<Feature::LeftRight> TypeRegistrar<Feature::LeftRight>::registrar(0);
template<> EnumRegistrar<Feature::TopBottom> EnumRegistrar<Feature::TopBottom>::registrar(0);
template<> TypeRegistrar<Feature::TopBottom> TypeRegistrar<Feature::TopBottom>::registrar(0);
template<> EnumRegistrar<FriendService::FriendEventType> EnumRegistrar<FriendService::FriendEventType>::registrar(0);
template<> TypeRegistrar<FriendService::FriendEventType> TypeRegistrar<FriendService::FriendEventType>::registrar(0);
template<> EnumRegistrar<FriendService::FriendStatus> EnumRegistrar<FriendService::FriendStatus>::registrar(0);
template<> TypeRegistrar<FriendService::FriendStatus> TypeRegistrar<FriendService::FriendStatus>::registrar(0);
template<> EnumRegistrar<HUMAN::StateType> EnumRegistrar<HUMAN::StateType>::registrar(0);
template<> TypeRegistrar<HUMAN::StateType> TypeRegistrar<HUMAN::StateType>::registrar(0);
template<> EnumRegistrar<HopperBin::BinType> EnumRegistrar<HopperBin::BinType>::registrar(0);
template<> TypeRegistrar<HopperBin::BinType> TypeRegistrar<HopperBin::BinType>::registrar(0);
template<> EnumRegistrar<HttpService::HttpContentType> EnumRegistrar<HttpService::HttpContentType>::registrar(0);
template<> TypeRegistrar<HttpService::HttpContentType> TypeRegistrar<HttpService::HttpContentType>::registrar(0);
template<> EnumRegistrar<Humanoid::NameOcclusion> EnumRegistrar<Humanoid::NameOcclusion>::registrar(0);
template<> TypeRegistrar<Humanoid::NameOcclusion> TypeRegistrar<Humanoid::NameOcclusion>::registrar(0);
template<> EnumRegistrar<Humanoid::Status> EnumRegistrar<Humanoid::Status>::registrar(0);
template<> TypeRegistrar<Humanoid::Status> TypeRegistrar<Humanoid::Status>::registrar(0);
template<> EnumRegistrar<KeyframeSequence::Priority> EnumRegistrar<KeyframeSequence::Priority>::registrar(0);
template<> TypeRegistrar<KeyframeSequence::Priority> TypeRegistrar<KeyframeSequence::Priority>::registrar(0);
template<> EnumRegistrar<LegacyController::InputType> EnumRegistrar<LegacyController::InputType>::registrar(0);
template<> TypeRegistrar<LegacyController::InputType> TypeRegistrar<LegacyController::InputType>::registrar(0);
template<> EnumRegistrar<MarketplaceService::CurrencyType> EnumRegistrar<MarketplaceService::CurrencyType>::registrar(0);
template<> TypeRegistrar<MarketplaceService::CurrencyType> TypeRegistrar<MarketplaceService::CurrencyType>::registrar(0);
template<> EnumRegistrar<MarketplaceService::InfoType> EnumRegistrar<MarketplaceService::InfoType>::registrar(0);
template<> TypeRegistrar<MarketplaceService::InfoType> TypeRegistrar<MarketplaceService::InfoType>::registrar(0);
template<> EnumRegistrar<MarketplaceService::ProductPurchaseDecision> EnumRegistrar<MarketplaceService::ProductPurchaseDecision>::registrar(0);
template<> TypeRegistrar<MarketplaceService::ProductPurchaseDecision> TypeRegistrar<MarketplaceService::ProductPurchaseDecision>::registrar(0);
template<> EnumRegistrar<PartInstance::FormFactor> EnumRegistrar<PartInstance::FormFactor>::registrar(0);
template<> TypeRegistrar<PartInstance::FormFactor> TypeRegistrar<PartInstance::FormFactor>::registrar(0);
template<> EnumRegistrar<PartMaterial> EnumRegistrar<PartMaterial>::registrar(0);
template<> TypeRegistrar<PartMaterial> TypeRegistrar<PartMaterial>::registrar(0);
template<> EnumRegistrar<PersonalServerService::PrivilegeType> EnumRegistrar<PersonalServerService::PrivilegeType>::registrar(0);
template<> TypeRegistrar<PersonalServerService::PrivilegeType> TypeRegistrar<PersonalServerService::PrivilegeType>::registrar(0);
template<> EnumRegistrar<SkateboardPlatform::MoveState> EnumRegistrar<SkateboardPlatform::MoveState>::registrar(0);
template<> TypeRegistrar<SkateboardPlatform::MoveState> TypeRegistrar<SkateboardPlatform::MoveState>::registrar(0);
template<> EnumRegistrar<SocialService::StuffType> EnumRegistrar<SocialService::StuffType>::registrar(0);
template<> TypeRegistrar<SocialService::StuffType> TypeRegistrar<SocialService::StuffType>::registrar(0);
template<> EnumRegistrar<SpecialShape::MeshType> EnumRegistrar<SpecialShape::MeshType>::registrar(0);
template<> TypeRegistrar<SpecialShape::MeshType> TypeRegistrar<SpecialShape::MeshType>::registrar(0);
template<> EnumRegistrar<TeleportService::TeleportState> EnumRegistrar<TeleportService::TeleportState>::registrar(0);
template<> TypeRegistrar<TeleportService::TeleportState> TypeRegistrar<TeleportService::TeleportState>::registrar(0);
template<> EnumRegistrar<TeleportService::TeleportType> EnumRegistrar<TeleportService::TeleportType>::registrar(0);
template<> TypeRegistrar<TeleportService::TeleportType> TypeRegistrar<TeleportService::TeleportType>::registrar(0);
template<> EnumRegistrar<Voxel::CellBlock> EnumRegistrar<Voxel::CellBlock>::registrar(0);
template<> TypeRegistrar<Voxel::CellBlock> TypeRegistrar<Voxel::CellBlock>::registrar(0);
template<> EnumRegistrar<Voxel::CellMaterial> EnumRegistrar<Voxel::CellMaterial>::registrar(0);
template<> TypeRegistrar<Voxel::CellMaterial> TypeRegistrar<Voxel::CellMaterial>::registrar(0);
template<> EnumRegistrar<Voxel::CellOrientation> EnumRegistrar<Voxel::CellOrientation>::registrar(0);
template<> TypeRegistrar<Voxel::CellOrientation> TypeRegistrar<Voxel::CellOrientation>::registrar(0);
template<> EnumRegistrar<Voxel::WaterCellDirection> EnumRegistrar<Voxel::WaterCellDirection>::registrar(0);
template<> TypeRegistrar<Voxel::WaterCellDirection> TypeRegistrar<Voxel::WaterCellDirection>::registrar(0);
template<> EnumRegistrar<Voxel::WaterCellForce> EnumRegistrar<Voxel::WaterCellForce>::registrar(0);
template<> TypeRegistrar<Voxel::WaterCellForce> TypeRegistrar<Voxel::WaterCellForce>::registrar(0);

} }

#include "V8DataModel/NetworkSettings.h"
#include "Util/SystemAddress.h"
#include "Util/Region3int16.h"
#include "V8DataModel/GuiService.h"
#include "V8DataModel/PlayerGui.h"
namespace RBX { namespace Reflection {

template<>
EnumDesc<PacketPriority>::EnumDesc()
	: EnumDescriptor("PacketPriority", typeid(PacketPriority))
{
	addPair(IMMEDIATE_PRIORITY, "IMMEDIATE_PRIORITY");
	addPair(HIGH_PRIORITY, "HIGH_PRIORITY");
	addPair(MEDIUM_PRIORITY, "MEDIUM_PRIORITY");
	addPair(LOW_PRIORITY, "LOW_PRIORITY");
}

template<>
const Type& Type::getSingleton<PacketPriority>()
{
	return EnumDesc<PacketPriority>::singleton();
}
template<> EnumRegistrar<PacketPriority> EnumRegistrar<PacketPriority>::registrar(0);
template<> TypeRegistrar<PacketPriority> TypeRegistrar<PacketPriority>::registrar(0);

#define OGRE_PLAIN_TYPE(T, NAME)                                                                                        \
	template<> const Type& Type::getSingleton<T>() { static TType<T> type(NAME); return type; }                         \
	template<> int TypedPropertyDescriptor<T>::getDataSize(const DescribedBase*) const { return sizeof(T); }            \
	template<> bool TypedPropertyDescriptor<T>::hasStringValue() const { return false; }                                \
	template<> std::string TypedPropertyDescriptor<T>::getStringValue(const DescribedBase*) const { return ""; }        \
	template<> bool TypedPropertyDescriptor<T>::setStringValue(DescribedBase*, const std::string&) const { return false; } \
	template<> void TypedPropertyDescriptor<T>::readValue(DescribedBase*, const XmlElement*, IReferenceBinder&) const {} \
	template<> void TypedPropertyDescriptor<T>::writeValue(const DescribedBase*, XmlElement*) const {}                  \
	template<> T& Variant::convert<T>(void) { return genericConvert<T>(); }
OGRE_PLAIN_TYPE(RBX::SystemAddress, "SystemAddress")

} }
