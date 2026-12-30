#include "stdafx.h"
#include "V8DataModel/PluginManager.h"
#include "V8DataModel/Script.h"
#include "V8DataModel/ScriptContext.h"
#include "Util/FileSystem.h"
#include "Util/standardout.h"
#include "FastLog.h"
LOGGROUP(Plugins)
#include "V8DataModel/InputObject.h"
#include "V8DataModel/UserInputService.h"
#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/DataModel.h"
#include "V8Xml/SerializerV2.h"
#include "V8Xml/Serializer.h"
#include "Tool/ToolsArrow.h"
#include <luaconf.h>
#include "script/LuaInstanceBridge.h"
#include <boost/thread/once.hpp>
#include "Util/Object.h"
#include "V8Tree/Instance.h"
#include "decomp.h"
#include "V8DataModel/Button.h"
#include "decomp.h"
#include "V8DataModel/Plugin.h"
#include "V8DataModel/Workspace.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "V8DataModel/Toolbar.h"
#include "Util/AsyncHttpQueue.h"
#include "V8DataModel/Button.h"
#include "decomp.h"
#include "V8Tree/Instance.h"
#include "decomp.h"
namespace RBX {
//- static Reflection::BoundFuncDesc<PluginManager, boost::shared_ptr<RBX::Instance>()> func_createPlugin(&PluginManager::createPlugin, "CreatePlugin", Security::LocalUser);
static Reflection::BoundFuncDesc<Button, void(bool)> func_setButtonActive(&Button::setActive, "SetActive", "active", Security::LocalUser);
static Reflection::BoundFuncDesc<Plugin, boost::shared_ptr<RBX::Instance>()> func_getMouseLua(&Plugin::getMouseLua, "GetMouse", Security::LocalUser);
static Reflection::BoundFuncDesc<Plugin, void(bool)> func_activate(&Plugin::activate, "Activate", "exclusiveMouse", Security::LocalUser);
static Reflection::BoundFuncDesc<Plugin, boost::shared_ptr<RBX::Instance>(std::string)> func_createToolbar(&Plugin::createToolbar, "CreateToolbar", "name", Security::LocalUser);
static Reflection::BoundFuncDesc<Toolbar, boost::shared_ptr<RBX::Instance>(std::string, std::string, std::string)> func_createButton(&Toolbar::createButton, "CreateButton", "text", "tooltip", "iconname", Security::LocalUser);
}
const char* const RBX::sPluginManager = "PluginManager";
const char* const RBX::sPlugin = "Plugin";
const char *const RBX::sToolbar = "Toolbar";
const char *const RBX::sButton = "Button";
using namespace RBX;
namespace
{
	void runAllPluginScriptsHelper(ScriptContext* scriptContext, shared_ptr<Plugin> plugin,
		shared_ptr<Instance> descendant)
	{
	STUB(0x7d000128);
}
}
// STUB: STUDIO 0x007f8c20
Button::Button()
	: active(false)
{
}
void Button::setToolbar(Toolbar *toolbar)
{
	this->toolbar = toolbar;
}
// STUB: PLAYER 0x008a3a30
// STUB: STUDIO 0x007f9a50
void Button::setActive(bool value)
{
	STUB(0x7d000050);
}
void Button::markDeleted()
{
	STUB(0x7d000125);
}
// STUB: PLAYER 0x008a1430
void Button::processIconLoaded(ContentId contentId, AsyncHttpQueue::RequestResult result,
	std::istream* stream, shared_ptr<const std::string> unused)
{
	STUB(0x7d000124);
}
// FUNCTION: STUDIO 0x007f8d40
Toolbar::Toolbar()
	: isDeleted(false)
{
}
// IStudioPluginHost as 2013 calls it: createButton (slot 2) copies the three strings into
// by-value arguments; StudioPluginHost.h declares them const&.
class IStudioPluginHostByValue_unk
{
public:
	virtual void setNotifier(IHostNotifier* notifier) = 0;
	virtual void* createToolbar(const std::string& name) = 0;
	virtual void* createButton(void* tbId, std::string text, std::string tooltip, std::string iconFilePath) = 0;
};
// STUB: PLAYER 0x008a3ad0
// STUB: STUDIO 0x007f9af0
shared_ptr<Instance> Toolbar::createButton(std::string text, std::string tooltip, std::string iconName) {
	shared_ptr<Button> button = Creatable<Instance>::create<Button>();
	std::string iconPath;
	if (!iconName.empty())
	{
		iconPath = PluginManager::singleton()->getLastPath();
		if (!iconPath.empty())
		{
			iconPath += "\\";
			iconPath += iconName;
		}
	}
	void* buttonId = reinterpret_cast<IStudioPluginHostByValue_unk*>(host)->createButton(id, text, tooltip, iconPath);
	button->SetId(buttonId);
	button->setToolbar(this);
	button->setHost(host);
	buttonsMap[buttonId] = button;
	return button;
}
Button *Toolbar::getButton(void *id) {
	buttonsIter i = buttonsMap.find(id);
	if (i != buttonsMap.end()) {
		return i->second.get();
	}
	return NULL;
}
void Toolbar::reset() {
	for (buttonsIter i = buttonsMap.begin(); i != buttonsMap.end();i ++) {
		i->second->setActive(false);
	}
}
void Toolbar::markDeleted() {
	for (buttonsIter i = buttonsMap.begin(); i != buttonsMap.end();i ++) {
		i->second->markDeleted();
	}
	isDeleted = true;
}
// FUNCTION: PLAYER 0x008a2f00
Plugin::Plugin()
	: tool(false) {
}
Plugin::~Plugin() {
}
void Plugin::setDataModel(DataModel *dm) {
	dataModel = dm;
	luaMouse = Creatable<Instance>::create<PluginMouse>();
	mouse = static_cast<PluginMouse*>(luaMouse.get());
	mouse->setWorkspace(dm->getWorkspace());
}
// STUB: PLAYER 0x0089f600
// STUB: STUDIO 0x007f5fc0
shared_ptr<Instance> Plugin::createToolbar(std::string name) {
	return pluginManager->createToolbar(this, name);
}
void Plugin::saveSelectedToRoblox() {
    pluginManager->getStudioHost()->uiAction("saveToRobloxAction");
}
// FUNCTION: PLAYER 0x0089f680
// FUNCTION: STUDIO 0x007f6040
shared_ptr<Instance> Plugin::getMouseLua() {
	return luaMouse;
}
void Plugin::setSetting(std::string key, Reflection::Variant variant) {
	STUB(0x7d000120);
}
Reflection::Variant Plugin::getSetting(std::string key) {
	STUB(0x7d00011f);
	return Reflection::Variant();
}
int Plugin::getStudioUserId() {
	int userId;
	if (pluginManager->getStudioHost()->getLoggedInUserId(&userId)) {
		return userId;
	}
	else {
		return 0;
	}
}
bool Plugin::isCollisionOn() const {
	return AdvArrowToolBase::advCollisionCheckMode;
}
float Plugin::getGridSize() const {
	return DragUtilities::getGrid().x;
}
AdvArrowToolBase::JointCreationMode Plugin::getJoinMode() {
	return RBX::AdvArrowTool::getJointCreationMode();
}
// STUB: PLAYER 0x0089f6b0
// STUB: STUDIO 0x007f6070
void Plugin::activate(bool exclusiveMouse) {
	pluginManager->activate(this, dataModel);
	setActive(true);
	if (exclusiveMouse) {
		tool = exclusiveMouse;
		Workspace *ws = dataModel->getWorkspace();
		ws->setNullMouseCommand();
	}
}
void Plugin::setActive(bool state) {
	active = state;
	if (!state) {
		tool = false;
	}
}
void Plugin::setAssetId(int assetId) {
	STUB(0x7d00011e);
}
void Plugin::openScriptDoc(shared_ptr<RBX::Instance> script, int lineNumber) {
	pluginManager->getStudioHost()->openScriptDoc(script, lineNumber);
}
PluginManager::PluginManager()
	: currentDataModel(NULL) {
}
static shared_ptr<PluginManager> doPluginManagerSingleton() {
	static shared_ptr<PluginManager> sing = Creatable<Instance>::create<PluginManager>();
	return sing;
}
void initPluginManagerSingleton() {
	doPluginManagerSingleton();
}
shared_ptr<PluginManager> PluginManager::singleton() {
	static boost::once_flag flag = BOOST_ONCE_INIT;
	boost::call_once(&initPluginManagerSingleton, flag);
	return doPluginManagerSingleton();
}
void PluginManager::addModelPlugin(DataModel* dataModel, Instances instances, int assetId) {
	boost::mutex::scoped_lock lock(mutex);
	StateDataEntry& entry = state[dataModel];
	shared_ptr<Plugin> pluginContainer = Creatable<Instance>::create<Plugin>();
	pluginContainer->setPluginManager(this);
	pluginContainer->setDataModel(dataModel);
	pluginContainer->setActive(false);
	pluginContainer->setName(format("Plugin_%d", assetId));
	pluginContainer->setAssetId(assetId);
	for (size_t i = 0; i < instances.size(); ++i) {
		instances[i]->setParent(pluginContainer.get());
	}
	entry.addPlugin(pluginContainer);
}
void PluginManager::startModelPluginScripts(DataModel* dataModel) {
	boost::mutex::scoped_lock lock(mutex);
	stateIter iter = state.find(dataModel);
	if (iter != state.end()) {
		StateDataEntry& entry = iter->second;
		DataModel::LegacyLock legacylock(dataModel, DataModelJob::Write);
		if (ScriptContext* scriptContext = dataModel->create<ScriptContext>()) {
			for (pluginsIter pluginIter = entry.plugins.begin();
				pluginIter != entry.plugins.end(); ++pluginIter) {
				(*pluginIter)->visitDescendants(
					boost::bind(&runAllPluginScriptsHelper, scriptContext, *pluginIter, _1));
			}
		}
	}
}
int PluginManager::createPlugin(lua_State* L) {
	STUB(0x7d00011d);
	return int();
}
void PluginManager::deletePlugins(DataModel *dataModel) {
	RBX::Plugin *activePlugin = getActivePlugin(dataModel);
	if (activePlugin) {
		activate(NULL, dataModel);
	}
	deleteStudioUI(dataModel);
	state.erase(dataModel);
}
void PluginManager::deleteStudioUI(DataModel *dataModel) {
	stateIter iter = state.find(dataModel);
	if (iter != state.end()) {
		iter->second.deleteStudioUI(studioHost);
	}
}
Plugin *PluginManager::getActivePlugin(DataModel *dataModel) {
	stateIter iter = state.find(dataModel);
	if (iter != state.end()) {
		return iter->second.active;
	} 
	else {
		return NULL;
	}
}
void PluginManager::DeactivatePlugins() {
	activate(NULL, currentDataModel);
	allPluginsDeactivatedSignal();
}
// STUB: PLAYER 0x008a3f50
// STUB: STUDIO 0x007f9e50
void PluginManager::activate(Plugin *plugin, DataModel *dataModel) {
	if (plugin != NULL) {
		stateIter iter = state.find(plugin->getDataModel());
		RBXASSERT(iter != state.end());

		for (StateDataEntry::toolbarsIter i = iter->second.toolbars.begin();i != iter->second.toolbars.end();i ++)
		{
			i->second->reset();
		}

		pluginsList pluginlist = iter->second.plugins;
		for (pluginsIter i = pluginlist.begin(); i != pluginlist.end(); ++i)
		{
			(*i)->setActive(false);
			(*i)->deactivationSignal();		
		}

		iter->second.setActivePlugin(plugin);
	}
	else
	{
		Plugin *active = getActivePlugin(dataModel);
		if (active)
		{
			stateIter iter = state.find(dataModel);
			if (iter != state.end())
			{
				iter->second.active = NULL;
			} 

			active->setActive(false);
			active->deactivationSignal();
		}
	}
}

// STUB: PLAYER 0x008a32a0
shared_ptr<Instance> PluginManager::StateDataEntry::getToolbar(std::string name, IStudioPluginHost *host, DataModel* dataModel)
{
	toolbarsIter iter = toolbars.find(name);
	if (iter == toolbars.end())
	{
		RBXASSERT(dataModel);
		shared_ptr<Toolbar> t = Creatable<Instance>::create<Toolbar>();
		t->SetId(host->createToolbar(name));
		t->setHost(host);
		t->setDataModel(dataModel);
		toolbars[name] = t;

		hideStudioUI(false, host);
	}

	iter = toolbars.find(name);
	RBXASSERT(iter != toolbars.end());

	return iter->second;
}

void PluginManager::StateDataEntry::fireButtonClick(void *id)
{
	for (toolbarsIter i = toolbars.begin();i != toolbars.end(); i++)
	{
		if (i->second.get() == NULL)
		{
			continue;
		}

		Button *btn = i->second->getButton(id);
		if (btn) 
		{
			btn->clickSignal();
			break;
		}
	}
}

void PluginManager::StateDataEntry::disableStudioUI(bool hide, IStudioPluginHost *host)
{
	FASTLOG(FLog::Plugins, "PluginManager::StateDataEntry::disableStudioUI");
	std::vector<void*> t;
	for (toolbarsIter i = toolbars.begin();i != toolbars.end(); i++)
	{
		t.push_back(i->second->getId());
		FASTLOG1(FLog::Plugins, "PluginManager::StateDataEntry::disableStudioUI - Toolbar %p", i->second->getId());
	}
	host->disableToolbars(t, hide);
	hidden = hide;
}

// STUB: PLAYER 0x008a0cd0
// FUNCTION: STUDIO 0x007f7360
void PluginManager::StateDataEntry::hideStudioUI(bool hide, IStudioPluginHost *host)
{
	FASTLOG(FLog::Plugins, "PluginManager::StateDataEntry::hideStudioUI");
	std::vector<void*> t;
	for (toolbarsIter i = toolbars.begin();i != toolbars.end(); i++)
	{
		t.push_back(i->second->getId());
		FASTLOG1(FLog::Plugins, "PluginManager::StateDataEntry::hideStudioUI - Toolbar %p", i->second->getId());
	}
	host->hideToolbars(t, hide);
	hidden = hide;
}

void PluginManager::StateDataEntry::deleteStudioUI(IStudioPluginHost *host)
{
	std::vector<void*> t;
	for (toolbarsIter i = toolbars.begin();i != toolbars.end(); i++)
	{
		t.push_back(i->second->getId());
	}
	if (t.empty())
	{
		return;
	}
	host->deleteToolbars(t);
	for (toolbarsIter i = toolbars.begin();i != toolbars.end(); i++)
	{
		i->second->markDeleted();
	}
	toolbars.erase(toolbars.begin(), toolbars.end());
}















































// STUB: PLAYER 0x008a3490
// STUB: STUDIO 0x007f93c0
shared_ptr<Instance> PluginManager::createToolbar(Plugin *plugin, std::string name)
{
	stateIter iter = state.find(plugin->getDataModel());	
	RBXASSERT(iter != state.end());
	return iter->second.getToolbar(name, studioHost, plugin->getDataModel());
}
// STUB: PLAYER 0x008a1710
// STUB: STUDIO 0x007f79e0
void PluginManager::buttonClick(DataModel *dataModel, void *id) {
	stateIter iter = state.find(dataModel);	
	RBXASSERT(iter != state.end());

	// The click event is exposed in LUA, which in turn may try to change the
	// datamodel. Grab a write lock before propagating the click.
	if (iter != state.end()) 
	{
		RBX::DataModel::LegacyLock lock(dataModel, DataModelJob::Write);
		iter->second.fireButtonClick(id);
	}
}

void PluginManager::disableStudioUI(DataModel *dataModel, bool hide)
{
	stateIter iter = state.find(dataModel);
	if (iter != state.end())
	{
        iter->second.disableStudioUI(hide, studioHost);
	}
}

void PluginManager::hideStudioUI(DataModel *dataModel, bool hide)
{
	stateIter iter = state.find(dataModel);
	if (iter != state.end())
	{
		if (iter->second.hidden != hide)
		{
			iter->second.hideStudioUI(hide, studioHost);
		}
	}
}

void PluginManager::exportPlace(std::string filePath)
{
	STUB(0x7d00011c);
}

void PluginManager::exportSelection(std::string filePath)
{
	STUB(0x7d00011b);
}

void Plugin::openWikiPage(std::string url)
{
	pluginManager->getStudioHost()->openWikiPage(url);
}

shared_ptr<Instance> Plugin::csgUnion(shared_ptr<const Instances> instances)
{
	return pluginManager->getStudioHost()->csgUnion(instances, dataModel);
}

shared_ptr<const Instances> Plugin::csgNegate(shared_ptr<const Instances> instances)
{
	return pluginManager->getStudioHost()->csgNegate(instances, dataModel);
}

shared_ptr<const Instances> Plugin::csgSeparate(shared_ptr<const Instances> instances)
{
	return pluginManager->getStudioHost()->csgSeparate(instances, dataModel);
}

void Plugin::promptForExistingAssetId(std::string assetType, boost::function<void(int)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	pluginManager->getStudioHost()->promptForExistingAssetId(assetType, resumeFunction, errorFunction);
}

void PluginManager::fireDragEnterEvent(DataModel* dataModel, shared_ptr<const RBX::Instances> instances, Vector2 location)
{
	STUB(0x7d00025e);
}

// Ours only (not in the 2016 file)
namespace RBX {
// STUB: PLAYER 0x008a30b0
// STUB: STUDIO 0x007f8fe0
//- boost::shared_ptr<RBX::Instance> PluginManager::createPlugin()
//- {
//- STUB(0x7f8fe0);
//- return boost::shared_ptr<RBX::Instance>();
//- }
}
