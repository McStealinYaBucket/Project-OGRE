/* App/v8datamodel/FactoryRegistration.cpp -- October 2013: registers the engine's classes.
   The 2013 binary records no __FILE__ for this TU; the name is the 2016 tree's (factoryregistration.cpp).
   Order: the ClassRegistrar initializers of both exes, which agree (PLAYER 0x00a755a0..0x00a773e0, STUDIO
   0x00b167b0..0x00b185f0; 243 classes). The TU defines no class name, so its classDescriptor, create and
   Creator copies read each name through its extern (PLAYER 0x00786d70-0x0078a800, STUDIO 0x007336c0-0x00738940).
   Classes in 2013's list and not here yet: TaskScheduler, App, GenericSettings, LocalWorkspace, Selection, ChatFilter, GuiItem, LoginService. */

#include "stdafx.h"

#include "V8DataModel/TestService.h"
#include "V8DataModel/FunctionalTest.h"
#include "V8DataModel/Lighting.h"
#include "V8DataModel/DebugSettings.h"
#include "V8DataModel/PhysicsSettings.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/PhysicsService.h"
#include "V8DataModel/BadgeService.h"
#include "V8DataModel/Dialog.h"
#include "V8DataModel/DialogChoice.h"
#include "V8DataModel/Tool.h"
#include "V8DataModel/StudioTool.h"
#include "V8DataModel/Accoutrement.h"
#include "V8DataModel/Backpack.h"
#include "V8DataModel/BodyColors.h"
#include "V8DataModel/ClickDetector.h"
#include "V8DataModel/UserController.h"
#include "V8DataModel/ChatService.h"
#include "V8DataModel/TextService.h"
#include "V8DataModel/Explosion.h"
#include "V8DataModel/Team.h"
#include "V8Tree/Instance.h"
#include "V8DataModel/Flag.h"
#include "V8DataModel/FlagStand.h"
#include "V8DataModel/ForceField.h"
#include "V8DataModel/Fire.h"
#include "V8DataModel/GameSettings.h"
#include "V8DataModel/GameBasicSettings.h"
#include "V8DataModel/GeometryService.h"
#include "V8DataModel/GlobalSettings.h"
#include "V8DataModel/Hat.h"
#include "V8DataModel/Hint.h"
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/Status.h"
#include "V8DataModel/RunService.h"
#include "V8DataModel/Hopper.h"
#include "V8DataModel/LocalBackpack.h"
#include "V8DataModel/LocalScript.h"
#include "V8DataModel/LuaSettings.h"
#include "V8DataModel/CoreScript.h"
#include "V8DataModel/StarterScript.h"
#include "V8DataModel/Message.h"
#include "V8DataModel/ShirtGraphic.h"
#include "V8DataModel/Shirt.h"
#include "V8DataModel/Pants.h"
#include "V8DataModel/Smoke.h"
#include "V8DataModel/Sparkles.h"
#include "V8DataModel/StarterPackService.h"
#include "V8DataModel/StarterGuiService.h"
#include "V8DataModel/UserInputService.h"
#include "V8DataModel/CoreGuiService.h"
#include "V8DataModel/StarterGear.h"
#include "V8DataModel/Visit.h"
#include "V8DataModel/ObjectValue.h"
#include "V8DataModel/StringValue.h"
#include "V8DataModel/Value.h"
#include "V8DataModel/IntConstrainedValue.h"
#include "V8DataModel/DoubleConstrainedValue.h"
#include "V8DataModel/Platform.h"
#include "V8DataModel/SkateboardPlatform.h"
#include "V8DataModel/Seat.h"
#include "V8DataModel/VehicleSeat.h"
#include "V8DataModel/DebrisService.h"
#include "V8DataModel/TimerService.h"
#include "V8DataModel/SpawnerService.h"
#include "V8DataModel/ContentFilter.h"
#include "V8DataModel/InsertService.h"
#include "V8DataModel/FriendService.h"
#include "V8DataModel/RenderHooksService.h"
#include "V8DataModel/FWService.h"
#include "V8DataModel/CookiesService.h"
#include "V8DataModel/SocialService.h"
#include "V8DataModel/GamePassService.h"
#include "V8DataModel/MarketplaceService.h"
#include "V8DataModel/ContextActionService.h"
#include "V8DataModel/PersonalServerService.h"
#include "V8DataModel/AssetService.h"
#include "V8DataModel/ScriptService.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/ChangeHistoryService.h"
#include "V8DataModel/HttpService.h"
#include "V8DataModel/Clothing.h"
#include "V8DataModel/Skin.h"
#include "V8DataModel/CharacterMesh.h"
#include "V8DataModel/DataModelMesh.h"
#include "V8DataModel/FileMesh.h"
#include "V8DataModel/SpecialMesh.h"
#include "V8DataModel/BevelMesh.h"
#include "V8DataModel/BlockMesh.h"
#include "V8DataModel/CylinderMesh.h"
#include "V8Tree/Service.h"
#include "V8DataModel/RootInstance.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/BaseScript.h"
#include "V8DataModel/Script.h"
#include "V8DataModel/ScriptContext.h"
#include "V8DataModel/IScriptFilter.h"
#include "V8DataModel/ScriptInformationProvider.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/Pose.h"
#include "V8DataModel/Keyframe.h"
#include "V8DataModel/KeyframeSequenceProvider.h"
#include "V8DataModel/Animation.h"
#include "V8DataModel/AnimationTrack.h"
#include "V8DataModel/TeleportService.h"
#include "V8DataModel/CharacterAppearance.h"
#include "Network/NetworkPacketCache.h"
#include "Network/NetworkClusterPacketCache.h"
#include "V8DataModel/JointsService.h"
#include "V8DataModel/Glue.h"
#include "V8DataModel/Motor.h"
#include "V8DataModel/RotateP.h"
#include "V8DataModel/RotateV.h"
#include "V8DataModel/Snap.h"
#include "V8DataModel/Weld.h"
#include "V8DataModel/ManualSurfaceJointInstance.h"
#include "V8DataModel/ManualWeld.h"
#include "V8DataModel/BodyMover.h"
#include "V8DataModel/TouchTransmitter.h"
#include "V8DataModel/FaceInstance.h"
#include "V8DataModel/Sky.h"
#include "V8DataModel/PVInstance.h"
#include "V8DataModel/VelocityMotor.h"
#include "V8DataModel/Feature.h"
#include "V8DataModel/DynamicRotate.h"
#include "V8DataModel/JointInstance.h"
#include "V8DataModel/SpawnLocation.h"
#include "V8DataModel/Mouse.h"
#include "V8DataModel/Teams.h"
#include "V8DataModel/BackpackItem.h"
#include "V8DataModel/HopperBin.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/BasePlayerGui.h"
#include "V8DataModel/PlayerGui.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/FormFactorPart.h"
#include "V8DataModel/BasicPartInstance.h"
#include "V8DataModel/ExtrudedPartInstance.h"
#include "V8DataModel/PartWedge.h"
#include "V8DataModel/Decal.h"
#include "V8DataModel/Texture.h"
#include "V8DataModel/GuiBase.h"
#include "V8DataModel/GuiBase2d.h"
#include "V8DataModel/GuiBase3d.h"
#include "V8DataModel/GuiRoot.h"
#include "V8DataModel/GuiObject.h"
#include "V8DataModel/GuiButton.h"
#include "V8DataModel/GuiLabel.h"
#include "V8DataModel/GuiMain.h"
#include "V8DataModel/GuiLayerCollector.h"
#include "V8DataModel/BillboardGui.h"
#include "V8DataModel/ScreenGui.h"
#include "V8DataModel/SelectionLasso.h"
#include "V8DataModel/SelectionPartLasso.h"
#include "V8DataModel/SelectionPointLasso.h"
#include "V8DataModel/TextureTrail.h"
#include "V8DataModel/FloorWire.h"
#include "V8DataModel/GuiService.h"
#include "V8DataModel/Frame.h"
#include "V8DataModel/Scale9Frame.h"
#include "V8DataModel/GuiImageButton.h"
#include "V8DataModel/ImageLabel.h"
#include "V8DataModel/GuiTextButton.h"
#include "V8DataModel/TextBox.h"
#include "V8DataModel/TextLabel.h"
#include "V8DataModel/NotificationObject.h"
#include "V8DataModel/NotificationBox.h"
#include "V8DataModel/PartAdornment.h"
#include "V8DataModel/PVAdornment.h"
#include "V8DataModel/Handles.h"
#include "V8DataModel/HandlesBase.h"
#include "V8DataModel/ArcHandles.h"
#include "V8DataModel/SelectionBox.h"
#include "V8DataModel/SurfaceSelection.h"
#include "V8DataModel/CollectionService.h"
#include "V8DataModel/Configuration.h"
#include "V8DataModel/PlayerHUD.h"
#include "V8DataModel/MotorFeature.h"
#include "V8DataModel/Hole.h"
#include "V8DataModel/MegaCluster.h"
#include "V8DataModel/PluginMouse.h"
#include "V8DataModel/PluginManager.h"
#include "V8DataModel/Plugin.h"
#include "V8DataModel/PrismInstance.h"
#include "V8DataModel/PyramidInstance.h"
#include "V8DataModel/ParallelRampInstance.h"
#include "V8DataModel/RightAngleRampInstance.h"
#include "V8DataModel/CornerWedgeInstance.h"
#include "V8DataModel/CustomEvent.h"
#include "V8DataModel/CustomEventReceiver.h"
#include "V8DataModel/BindableFunction.h"
#include "V8DataModel/BindableEvent.h"
#include "V8DataModel/DebuggerManager.h"
#include "V8DataModel/ScriptDebugger.h"
#include "V8DataModel/DebuggerBreakpoint.h"
#include "V8DataModel/DebuggerWatch.h"
#include "V8DataModel/Light.h"
#include "V8DataModel/ReplicatedStorage.h"
#include "V8DataModel/ServerScriptService.h"
#include "V8DataModel/ServerStorage.h"
#include "V8DataModel/RemoteFunction.h"
#include "V8DataModel/RemoteEvent.h"
#include "V8DataModel/LuaDragger.h"
#include "V8DataModel/AdvLuaDragger.h"
#include "V8DataModel/VirtualUser.h"
#include "V8DataModel/FlagStandService.h"
#include "V8DataModel/LuaWebService.h"
#include "V8DataModel/CacheableContentProvider.h"
#include "V8DataModel/MeshContentProvider.h"
#include "V8DataModel/TextureContentProvider.h"
#include "V8DataModel/Controller.h"
#include "V8DataModel/HumanoidController.h"
#include "V8DataModel/VehicleController.h"
#include "V8DataModel/SkateboardController.h"
#include "V8DataModel/KeyframeSequence.h"
#include "V8DataModel/AnimationTrackState.h"
#include "V8DataModel/Animator.h"
#include "V8DataModel/Motor6D.h"
#include "V8DataModel/Rotate.h"
#include "V8DataModel/ManualGlue.h"
#include "V8DataModel/PlayerMouse.h"
#include "V8DataModel/TweenService.h"
#include "V8DataModel/Toolbar.h"
#include "V8DataModel/Button.h"
#include "Util/AsyncHttpQueue.h"
#include "Network/ChatFilter.h"

RBX_REGISTER_CLASS(RBX::TestService);
RBX_REGISTER_CLASS(RBX::FunctionalTest);
RBX_REGISTER_CLASS(RBX::Lighting);
RBX_REGISTER_CLASS(RBX::DebugSettings);
RBX_REGISTER_CLASS(RBX::PhysicsSettings);
RBX_REGISTER_CLASS(RBX::DataModel);
RBX_REGISTER_CLASS(RBX::PhysicsService);
RBX_REGISTER_CLASS(RBX::BadgeService);
RBX_REGISTER_CLASS(RBX::DialogRoot);
RBX_REGISTER_CLASS(RBX::DialogChoice);
RBX_REGISTER_CLASS(RBX::Tool);
RBX_REGISTER_CLASS(RBX::StudioTool);
RBX_REGISTER_CLASS(RBX::LuaDragger);
RBX_REGISTER_CLASS(RBX::AdvLuaDragger);
RBX_REGISTER_CLASS(RBX::Accoutrement);
RBX_REGISTER_CLASS(RBX::Backpack);
RBX_REGISTER_CLASS(RBX::BodyColors);
RBX_REGISTER_CLASS(RBX::ClickDetector);
RBX_REGISTER_CLASS(RBX::ControllerService);
RBX_REGISTER_CLASS(RBX::ChatService);
RBX_REGISTER_CLASS(RBX::TextService);
RBX_REGISTER_CLASS(RBX::VirtualUser);
RBX_REGISTER_CLASS(RBX::Explosion);
RBX_REGISTER_CLASS(RBX::Team);
RBX_REGISTER_CLASS(RBX::Instance);
RBX_REGISTER_CLASS(RBX::Flag);
RBX_REGISTER_CLASS(RBX::FlagStand);
RBX_REGISTER_CLASS(RBX::FlagStandService);
RBX_REGISTER_CLASS(RBX::ForceField);
RBX_REGISTER_CLASS(RBX::Fire);
RBX_REGISTER_CLASS(RBX::GameSettings);
RBX_REGISTER_CLASS(RBX::GameBasicSettings);
RBX_REGISTER_CLASS(RBX::GeometryService);
RBX_REGISTER_CLASS(RBX::GlobalAdvancedSettings);
RBX_REGISTER_CLASS(RBX::GlobalBasicSettings);
RBX_REGISTER_CLASS(RBX::Hat);
RBX_REGISTER_CLASS(RBX::Hint);
RBX_REGISTER_CLASS(RBX::Humanoid);
RBX_REGISTER_CLASS(RBX::Status);
RBX_REGISTER_CLASS(RBX::RunService);
RBX_REGISTER_CLASS(RBX::Hopper);
RBX_REGISTER_CLASS(RBX::LocalBackpack);
RBX_REGISTER_CLASS(RBX::LocalScript);
RBX_REGISTER_CLASS(RBX::LuaSettings);
RBX_REGISTER_CLASS(RBX::CoreScript);
RBX_REGISTER_CLASS(RBX::StarterScript);
RBX_REGISTER_CLASS(RBX::Message);
RBX_REGISTER_CLASS(RBX::ShirtGraphic);
RBX_REGISTER_CLASS(RBX::Shirt);
RBX_REGISTER_CLASS(RBX::Pants);
RBX_REGISTER_CLASS(RBX::Smoke);
RBX_REGISTER_CLASS(RBX::Sparkles);
RBX_REGISTER_CLASS(RBX::StarterPackService);
RBX_REGISTER_CLASS(RBX::StarterGuiService);
RBX_REGISTER_CLASS(RBX::UserInputService);
RBX_REGISTER_CLASS(RBX::CoreGuiService);
RBX_REGISTER_CLASS(RBX::StarterGear);
RBX_REGISTER_CLASS(RBX::Visit);
RBX_REGISTER_CLASS(RBX::ObjectValue);
RBX_REGISTER_CLASS(RBX::IntValue);
RBX_REGISTER_CLASS(RBX::DoubleValue);
RBX_REGISTER_CLASS(RBX::BoolValue);
RBX_REGISTER_CLASS(RBX::StringValue);
RBX_REGISTER_CLASS(RBX::Vector3Value);
RBX_REGISTER_CLASS(RBX::RayValue);
RBX_REGISTER_CLASS(RBX::CFrameValue);
RBX_REGISTER_CLASS(RBX::Color3Value);
RBX_REGISTER_CLASS(RBX::BrickColorValue);
RBX_REGISTER_CLASS(RBX::IntConstrainedValue);
RBX_REGISTER_CLASS(RBX::DoubleConstrainedValue);
RBX_REGISTER_CLASS(RBX::Platform);
RBX_REGISTER_CLASS(RBX::SkateboardPlatform);
RBX_REGISTER_CLASS(RBX::Seat);
RBX_REGISTER_CLASS(RBX::VehicleSeat);
RBX_REGISTER_CLASS(RBX::DebrisService);
RBX_REGISTER_CLASS(RBX::TimerService);
RBX_REGISTER_CLASS(RBX::SpawnerService);
RBX_REGISTER_CLASS(RBX::ContentFilter);
RBX_REGISTER_CLASS(RBX::InsertService);
RBX_REGISTER_CLASS(RBX::LuaWebService);
RBX_REGISTER_CLASS(RBX::FriendService);
RBX_REGISTER_CLASS(RBX::RenderHooksService);
RBX_REGISTER_CLASS(RBX::FWService);
RBX_REGISTER_CLASS(RBX::CookiesService);
RBX_REGISTER_CLASS(RBX::SocialService);
RBX_REGISTER_CLASS(RBX::GamePassService);
RBX_REGISTER_CLASS(RBX::MarketplaceService);
RBX_REGISTER_CLASS(RBX::ContextActionService);
RBX_REGISTER_CLASS(RBX::PersonalServerService);
RBX_REGISTER_CLASS(RBX::AssetService);
RBX_REGISTER_CLASS(RBX::ScriptService);
RBX_REGISTER_CLASS(RBX::ContentProvider);
RBX_REGISTER_CLASS(RBX::MeshContentProvider);
RBX_REGISTER_CLASS(RBX::TextureContentProvider);
RBX_REGISTER_CLASS(RBX::CacheableContentProvider);
RBX_REGISTER_CLASS(RBX::ChangeHistoryService);
RBX_REGISTER_CLASS(RBX::HttpService);
RBX_REGISTER_CLASS(RBX::Clothing);
RBX_REGISTER_CLASS(RBX::Skin);
RBX_REGISTER_CLASS(RBX::CharacterMesh);
RBX_REGISTER_CLASS(RBX::DataModelMesh);
RBX_REGISTER_CLASS(RBX::FileMesh);
RBX_REGISTER_CLASS(RBX::SpecialShape);
RBX_REGISTER_CLASS(RBX::BevelMesh);
RBX_REGISTER_CLASS(RBX::BlockMesh);
RBX_REGISTER_CLASS(RBX::CylinderMesh);
RBX_REGISTER_CLASS(RBX::ServiceProvider);
RBX_REGISTER_CLASS(RBX::RootInstance);
RBX_REGISTER_CLASS(RBX::ModelInstance);
RBX_REGISTER_CLASS(RBX::BaseScript);
RBX_REGISTER_CLASS(RBX::Script);
RBX_REGISTER_CLASS(RBX::ScriptContext);
RBX_REGISTER_CLASS(RBX::RuntimeScriptService);
RBX_REGISTER_CLASS(RBX::ScriptInformationProvider);
RBX_REGISTER_CLASS(RBX::Workspace);
RBX_REGISTER_CLASS(RBX::Controller);
RBX_REGISTER_CLASS(RBX::HumanoidController);
RBX_REGISTER_CLASS(RBX::VehicleController);
RBX_REGISTER_CLASS(RBX::SkateboardController);
RBX_REGISTER_CLASS(RBX::Pose);
RBX_REGISTER_CLASS(RBX::Keyframe);
RBX_REGISTER_CLASS(RBX::KeyframeSequence);
RBX_REGISTER_CLASS(RBX::KeyframeSequenceProvider);
RBX_REGISTER_CLASS(RBX::Animation);
RBX_REGISTER_CLASS(RBX::AnimationTrack);
RBX_REGISTER_CLASS(RBX::AnimationTrackState);
RBX_REGISTER_CLASS(RBX::Animator);
RBX_REGISTER_CLASS(RBX::TeleportService);
RBX_REGISTER_CLASS(RBX::CharacterAppearance);
RBX_REGISTER_CLASS(RBX::Network::PhysicsPacketCache);
RBX_REGISTER_CLASS(RBX::Network::InstancePacketCache);
RBX_REGISTER_CLASS(RBX::Network::ClusterPacketCache);
RBX_REGISTER_CLASS(RBX::JointsService);
RBX_REGISTER_CLASS(RBX::Glue);
RBX_REGISTER_CLASS(RBX::Motor);
RBX_REGISTER_CLASS(RBX::Motor6D);
RBX_REGISTER_CLASS(RBX::Rotate);
RBX_REGISTER_CLASS(RBX::RotateP);
RBX_REGISTER_CLASS(RBX::RotateV);
RBX_REGISTER_CLASS(RBX::Snap);
RBX_REGISTER_CLASS(RBX::Weld);
RBX_REGISTER_CLASS(RBX::ManualSurfaceJointInstance);
RBX_REGISTER_CLASS(RBX::ManualWeld);
RBX_REGISTER_CLASS(RBX::ManualGlue);
RBX_REGISTER_CLASS(RBX::BodyMover);
RBX_REGISTER_CLASS(RBX::TouchTransmitter);
RBX_REGISTER_CLASS(RBX::FaceInstance);
RBX_REGISTER_CLASS(RBX::Sky);
RBX_REGISTER_CLASS(RBX::PVInstance);
RBX_REGISTER_CLASS(RBX::VelocityMotor);
RBX_REGISTER_CLASS(RBX::Feature);
RBX_REGISTER_CLASS(RBX::DynamicRotate);
RBX_REGISTER_CLASS(RBX::JointInstance);
RBX_REGISTER_CLASS(RBX::SpawnLocation);
RBX_REGISTER_CLASS(RBX::Mouse);
RBX_REGISTER_CLASS(RBX::PlayerMouse);
RBX_REGISTER_CLASS(RBX::Teams);
RBX_REGISTER_CLASS(RBX::BackpackItem);
RBX_REGISTER_CLASS(RBX::HopperBin);
RBX_REGISTER_CLASS(RBX::Camera);
RBX_REGISTER_CLASS(RBX::BasePlayerGui);
RBX_REGISTER_CLASS(RBX::PlayerGui);
RBX_REGISTER_CLASS(RBX::PartInstance);
RBX_REGISTER_CLASS(RBX::FormFactorPart);
RBX_REGISTER_CLASS(RBX::BasicPartInstance);
RBX_REGISTER_CLASS(RBX::ExtrudedPartInstance);
RBX_REGISTER_CLASS(RBX::PART::Wedge);
RBX_REGISTER_CLASS(RBX::Decal);
RBX_REGISTER_CLASS(RBX::Texture);
RBX_REGISTER_CLASS(RBX::TweenService);
RBX_REGISTER_CLASS(RBX::GuiBase);
RBX_REGISTER_CLASS(RBX::GuiBase2d);
RBX_REGISTER_CLASS(RBX::GuiBase3d);
RBX_REGISTER_CLASS(RBX::GuiRoot);
RBX_REGISTER_CLASS(RBX::GuiObject);
RBX_REGISTER_CLASS(RBX::GuiButton);
RBX_REGISTER_CLASS(RBX::GuiLabel);
RBX_REGISTER_CLASS(RBX::GuiMain);
RBX_REGISTER_CLASS(RBX::GuiLayerCollector);
RBX_REGISTER_CLASS(RBX::BillboardGui);
RBX_REGISTER_CLASS(RBX::ScreenGui);
RBX_REGISTER_CLASS(RBX::SelectionLasso);
RBX_REGISTER_CLASS(RBX::SelectionPartLasso);
RBX_REGISTER_CLASS(RBX::SelectionPointLasso);
RBX_REGISTER_CLASS(RBX::TextureTrail);
RBX_REGISTER_CLASS(RBX::FloorWire);
RBX_REGISTER_CLASS(RBX::GuiService);
RBX_REGISTER_CLASS(RBX::Frame);
RBX_REGISTER_CLASS(RBX::Scale9Frame);
RBX_REGISTER_CLASS(RBX::GuiImageButton);
RBX_REGISTER_CLASS(RBX::ImageLabel);
RBX_REGISTER_CLASS(RBX::GuiTextButton);
RBX_REGISTER_CLASS(RBX::TextBox);
RBX_REGISTER_CLASS(RBX::TextLabel);
RBX_REGISTER_CLASS(RBX::NotificationObject);
RBX_REGISTER_CLASS(RBX::NotificationBox);
RBX_REGISTER_CLASS(RBX::PartAdornment);
RBX_REGISTER_CLASS(RBX::PVAdornment);
RBX_REGISTER_CLASS(RBX::Handles);
RBX_REGISTER_CLASS(RBX::HandlesBase);
RBX_REGISTER_CLASS(RBX::ArcHandles);
RBX_REGISTER_CLASS(RBX::SelectionBox);
RBX_REGISTER_CLASS(RBX::SurfaceSelection);
RBX_REGISTER_CLASS(RBX::CollectionService);
RBX_REGISTER_CLASS(RBX::Configuration);
RBX_REGISTER_CLASS(RBX::PlayerHUD);
RBX_REGISTER_CLASS(RBX::MotorFeature);
RBX_REGISTER_CLASS(RBX::Hole);
RBX_REGISTER_CLASS(RBX::MegaClusterInstance);
RBX_REGISTER_CLASS(RBX::PluginMouse);
RBX_REGISTER_CLASS(RBX::PluginManager);
RBX_REGISTER_CLASS(RBX::Plugin);
RBX_REGISTER_CLASS(RBX::Toolbar);
RBX_REGISTER_CLASS(RBX::Button);
RBX_REGISTER_CLASS(RBX::PrismInstance);
RBX_REGISTER_CLASS(RBX::PyramidInstance);
RBX_REGISTER_CLASS(RBX::ParallelRampInstance);
RBX_REGISTER_CLASS(RBX::RightAngleRampInstance);
RBX_REGISTER_CLASS(RBX::CornerWedgeInstance);
RBX_REGISTER_CLASS(RBX::CustomEvent);
RBX_REGISTER_CLASS(RBX::CustomEventReceiver);
RBX_REGISTER_CLASS(RBX::BindableFunction);
RBX_REGISTER_CLASS(RBX::BindableEvent);
RBX_REGISTER_CLASS(RBX::Scripting::DebuggerManager);
RBX_REGISTER_CLASS(RBX::Scripting::ScriptDebugger);
RBX_REGISTER_CLASS(RBX::Scripting::DebuggerBreakpoint);
RBX_REGISTER_CLASS(RBX::Scripting::DebuggerWatch);
RBX_REGISTER_CLASS(RBX::Light);
RBX_REGISTER_CLASS(RBX::PointLight);
RBX_REGISTER_CLASS(RBX::SpotLight);
RBX_REGISTER_CLASS(RBX::ReplicatedStorage);
RBX_REGISTER_CLASS(RBX::ServerScriptService);
RBX_REGISTER_CLASS(RBX::ServerStorage);
RBX_REGISTER_CLASS(RBX::RemoteFunction);
RBX_REGISTER_CLASS(RBX::RemoteEvent);
