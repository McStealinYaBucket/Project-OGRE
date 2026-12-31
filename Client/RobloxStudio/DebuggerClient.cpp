/* RobloxStudio/DebuggerClient.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * DebuggerClient.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */
#include "stdafx.h"
#include "decomp.h"
#include "DebuggerClient.h"

// Roblox Headers
#include "util/StandardOut.h"
#include "util/ScopedAssign.h"
#include "v8datamodel/datamodel.h"
#include "v8datamodel/changehistory.h"
#include "reflection/property.h"
#include "V8DataModel/Script.h"

// Qt Headers
#include <QMutex>
#include <QTimer>
#include <QInputDialog>
#include <QObject>

// Roblox Studio Headers
#include "RobloxScriptDoc.h"
#include "RobloxMainWindow.h"
#include "DebuggerWidgets.h"
#include "UpdateUIManager.h"
#include "ScriptTextEditor.h"
#include "RobloxDocManager.h"
#include "QtUtilities.h"
#include "RobloxSettings.h"
#include "V8DataModel/DebuggerBreakpoint.h"
#include "V8DataModel/DebuggerWatch.h"
#include "V8DataModel/ScriptDebugger.h"

#define STUDIO_EMIT_SIGNAL //dummy define to know where we are emitting a signal

FASTFLAG(LuaDebugger)
FASTFLAG(LuaDebuggerBreakOnError)

FASTFLAGVARIABLE(StudioRemoveDebuggerResumeLock, false)

static const char* kBreakOnErrorModeSetting = "BreakOnErrorMode";
static const char* kBreakOnErrorDialogDisabled = "BreakOnErrorDialogDisabled";

// sets the reflected property so that its change signal fires
static void setBreakpointEnabled(RBX::Scripting::DebuggerBreakpoint* breakpoint, bool enabled)
{
	RBX::Reflection::PropertyDescriptor* descriptor = breakpoint->findPropertyDescriptor("IsEnabled");
	if (descriptor)
		static_cast<RBX::Reflection::TypedPropertyDescriptor<bool>*>(descriptor)->setValue(breakpoint, enabled);
}

DebuggerClientManager& DebuggerClientManager::Instance()
{
	static DebuggerClientManager instance;
	return instance;
}

DebuggerClientManager::DebuggerClientManager()
: m_pCurrentDebuggerClient(NULL)
, m_pActiveDebuggerClient(NULL)
, m_pSeparatorAction(NULL)
, m_bIgnorePauseExecution(false)
, m_bDebuggerListUpdateRequested(false)
{
	if (!FFlag::LuaDebugger)
		return;

	RobloxMainWindow& rbxMainWindow = UpdateUIManager::Instance().getMainWindow();

	//connect with debugging commands
	rbxMainWindow.stepIntoAction->setData(STEP_INTO);
	rbxMainWindow.stepOutAction->setData(STEP_OUT);
	rbxMainWindow.stepOverAction->setData(STEP_OVER);

	//TODO: modify this code to use "actionState" paradigm
	connect(rbxMainWindow.stepIntoAction, SIGNAL(triggered()), this, SLOT(onStepAction()));
	connect(rbxMainWindow.stepOutAction, SIGNAL(triggered()), this, SLOT(onStepAction()));
	connect(rbxMainWindow.stepOverAction, SIGNAL(triggered()), this, SLOT(onStepAction()));

	//add shortcuts to action help
	QtUtilities::setActionShortcuts(*(rbxMainWindow.stepIntoAction), rbxMainWindow.stepIntoAction->shortcuts());
	QtUtilities::setActionShortcuts(*(rbxMainWindow.stepOverAction), rbxMainWindow.stepOverAction->shortcuts());
	QtUtilities::setActionShortcuts(*(rbxMainWindow.stepOutAction),  rbxMainWindow.stepOutAction->shortcuts());	
}

void DebuggerClientManager::setDataModel(shared_ptr<RBX::DataModel> spDataModel)
{
	STUB(0x7d0000a6);
}

shared_ptr<RBX::DataModel> DebuggerClientManager::getDataModel()
{ return m_spDataModel; }

bool DebuggerClientManager::actionState(const QString &actionID, bool &enableState, bool &checkedState)
{
	

	return false;
}

bool DebuggerClientManager::handleAction(const QString &actionID, bool checkedState)
{
	

	return false;
}

void DebuggerClientManager::addDebuggerClient(DebuggerClient* pDebuggerClient)
{
	if (!m_spDataModel)
		return;

	QMutexLocker lock(&m_debuggerClientMutex);
	std::vector<DebuggerClient *>::iterator iter = debuggerClients.begin();
	while (iter != debuggerClients.end())
	{
		if (*iter == pDebuggerClient)
			return;
		++iter;
	}

	debuggerClients.push_back(pDebuggerClient);	
}

void DebuggerClientManager::removeDebuggerClient(DebuggerClient* pDebuggerClient)
{
	if (!pDebuggerClient)
		return;

	QMutexLocker lock(&m_debuggerClientMutex);
	std::vector<DebuggerClient *>::iterator iter = debuggerClients.begin();
	while (iter != debuggerClients.end())
	{
		if (*iter == pDebuggerClient)
		{
			if (pDebuggerClient == m_pCurrentDebuggerClient)
				m_pCurrentDebuggerClient = NULL;

			if (pDebuggerClient == m_pActiveDebuggerClient)
				m_pActiveDebuggerClient = NULL;

			debuggerClients.erase(iter);
			break;
		}

		++iter;
	}
}

void DebuggerClientManager::setActiveDebuggerClient(DebuggerClient* pDebuggerClient)
{
	m_pActiveDebuggerClient = pDebuggerClient;
}

//- RBX::Reflection::Variant DebuggerClientManager::getWatchValue(boost::shared_ptr<RBX::Scripting::DebuggerWatch> spWatch)
//- {
//- STUB(0x7d0000a4);
//- }

// STUB: STUDIO 0x00496e30
RBX::Reflection::Variant DebuggerClientManager::getWatchValue(boost::shared_ptr<RBX::Scripting::DebuggerWatch> spWatch)
{
	if (m_pActiveDebuggerClient)
		return m_pActiveDebuggerClient->getWatchValue(spWatch);
	return RBX::Reflection::Variant();
}

void DebuggerClientManager::addWatch(const QString& watchKey)
{
	if (m_pActiveDebuggerClient)
		m_pActiveDebuggerClient->addWatch(watchKey);
}

//- void DebuggerClientManager::syncBreakpointState(shared_ptr<RBX::Scripting::DebuggerBreakpoint> spBreakpoint)
//- {
//- STUB(0x7d0000a3);
//- }

// STUB: STUDIO 0x00496f00
DebuggerClient* DebuggerClientManager::getOrCreateDebuggerClient(shared_ptr<RBX::Instance> spScript)
{
	if (!FFlag::LuaDebugger || !m_spDataModel || !m_spDataModel->isAncestorOf(spScript.get()))
		return NULL;

	DebuggerClient* pDebuggerClient = getDebuggerClient(spScript);
	if (!pDebuggerClient)
	{
		try
		{
			pDebuggerClient = new DebuggerClient(spScript);
		}
		catch (std::runtime_error const& exp)
		{
			RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO, "Exception: %s", exp.what());
		}
	}

	return pDebuggerClient;
}

// STUB: STUDIO 0x00497050
DebuggerClient* DebuggerClientManager::getDebuggerClient(shared_ptr<RBX::Instance> spScript)
{
	if (FFlag::LuaDebugger && m_spDataModel)
	{
		QMutexLocker lock(&m_debuggerClientMutex);
		for (size_t ii = 0; ii < debuggerClients.size(); ++ii)
		{
			if (debuggerClients[ii]->getScript() == spScript)
				return debuggerClients[ii];
		}
	}

	return NULL;
}

const std::vector<DebuggerClient *>& DebuggerClientManager::getDebuggerClients()
{ return debuggerClients; }

// STUB: STUDIO 0x004971a0
void DebuggerClientManager::breakpointEncounter(DebuggerClient *pDebuggerClient)
{
	static QMutex breakpointEncounterMutex;
	QMutexLocker lock(&breakpointEncounterMutex);

	//looking for the first breakpoint hit, ignore rest of the hits
	if (!m_pCurrentDebuggerClient)
	{
		m_pCurrentDebuggerClient = pDebuggerClient;

		RBX::RunService* pRunState = m_spDataModel->find<RBX::RunService>();
		if (pRunState && pRunState->getRunState() == RBX::RS_RUNNING)
			pRunState->pause();

		//open script document where we encountered first breakpoint
		QTimer::singleShot(0, this, SLOT(updateScriptDocument()));
	}
}

// STUB: STUDIO 0x00497280
void DebuggerClientManager::updateScriptDocument()
{
	//make sure we've a current document (important in case of Play solo)
	if (!RobloxDocManager::Instance().getCurrentDoc())
	{
		//TODO: how to ensure this doesn't go in an infinite loop? (counter?)
		QTimer::singleShot(0, this, SLOT(updateScriptDocument()));
		return;
	}

	if (m_pCurrentDebuggerClient)
	{
		boost::shared_ptr<RBX::Instance> spScript = m_pCurrentDebuggerClient->getScript(m_pCurrentDebuggerClient->getCurrentFrame());
		if (spScript)
		{
			DebuggerClient* pDebuggerClient = m_pCurrentDebuggerClient;
			if (spScript != m_pCurrentDebuggerClient->getScript())
			{
				pDebuggerClient = getDebuggerClient(spScript);
				if (pDebuggerClient)
					pDebuggerClient->setExternalDebuggerClient(m_pCurrentDebuggerClient);
			}

			RobloxDocManager::Instance().openDoc(LuaSourceBuffer::fromInstance(spScript));

			if (pDebuggerClient)
			{
				int textEditLine = m_pCurrentDebuggerClient->getCurrentLine() - 1;
				pDebuggerClient->setMarker(textEditLine, ":/16x16/images/Studio 2.0 icons/16x16/debugger_arrow.png", true);
				pDebuggerClient->highlightLine(textEditLine);
			}
		}

		STUDIO_EMIT_SIGNAL breakpointEncountered(m_pCurrentDebuggerClient->getCurrentLine(), m_pCurrentDebuggerClient);
		updateDebugActions(true);
		UpdateUIManager::Instance().updateToolBars();
	}
}

void DebuggerClientManager::updateDebuggersList()
{
	//Update document and debugger widgets
	//Here, we need to emit signal first and then update document data. signal emit will make sure correct thread is set!
	updateDocumentData(false, false);	
}

void DebuggerClientManager::updateDocumentData(bool openDoc, bool updateMarkers)
{
	if (m_pCurrentDebuggerClient && m_pCurrentDebuggerClient->updateDocument(openDoc, updateMarkers))
		updateDebugActions(true);

	UpdateUIManager::Instance().updateToolBars();
	m_bDebuggerListUpdateRequested = false;
}

void DebuggerClientManager::displayBreakOnErrorDialog()
{
	STUB(0x7d0000a2);
}

// STUB: STUDIO 0x004974b0
void DebuggerClientManager::startDebugging(RBX::RunTransition evt)
{
	try
	{
		if (evt.oldState == RBX::RS_STOPPED)
		{
			boost::shared_ptr<RBX::Scripting::DebuggerManager> spManager = RBX::Scripting::DebuggerManager::singleton();
			if (spManager && !spManager->getEnabled())
			{
				RBX::DataModel::LegacyLock lock(m_spDataModel, RBX::DataModelJob::Write);
				spManager->enableDebugging();
			}
			STUDIO_EMIT_SIGNAL debuggingStarted();
		}
		else if (evt.oldState == RBX::RS_PAUSED)
		{
			resumeAllClients(true);
		}
	}
	catch (std::runtime_error const& exp)
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO, "Exception: %s", exp.what());
	}
}

// STUB: STUDIO 0x00497600
void DebuggerClientManager::pauseDebugging(RBX::RunTransition evt)
{
	try
	{
		pauseAllClients(true);
	}
	catch (std::runtime_error const& exp)
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO, "Exception: %s", exp.what());
	}
}

// STUB: STUDIO 0x00497690
void DebuggerClientManager::stopDebugging(RBX::RunTransition evt)
{
	try
	{
		//reset current debugger client
		m_pCurrentDebuggerClient = NULL;
		RBX::Scripting::DebuggerManager::singleton().reset();
		resetAllClients();

		QMetaObject::invokeMethod(this, "updateDebugActions", Qt::QueuedConnection, Q_ARG(bool, false));
		STUDIO_EMIT_SIGNAL debuggingStopped();
	}
	catch (std::runtime_error const& exp)
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO, "Exception: %s", exp.what());
	}
}

// STUB: STUDIO 0x00497760
void DebuggerClientManager::onStepAction()
{
	try
	{
		QAction* pAction = qobject_cast<QAction*>(sender());
		if (!pAction)
			return;

		RBX::DataModel::LegacyLock lock(m_spDataModel, RBX::DataModelJob::Write);
		DebuggerClient* pDebuggerClient = m_pCurrentDebuggerClient;
		resumeAllClients(false);

		if (!m_pCurrentDebuggerClient && pDebuggerClient)
		{
			m_pCurrentDebuggerClient = NULL;
			switch (pAction->data().toInt())
			{
			case STEP_INTO:
				pDebuggerClient->stepInto();
				break;
			case STEP_OUT:
				pDebuggerClient->stepOut();
				break;
			case STEP_OVER:
				pDebuggerClient->stepOver();
				break;
			}
		}

		UpdateUIManager::Instance().updateToolBars();
	}
	catch (std::runtime_error const& exp)
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO, "Exception: %s", exp.what());
	}
}

// STUB: STUDIO 0x00497920
void DebuggerClientManager::onRunTransition(RBX::RunTransition evt)
{
	try
	{
		switch (evt.newState)
		{
		case RBX::RS_STOPPED:
			stopDebugging(evt);
			break;
		case RBX::RS_RUNNING:
			startDebugging(evt);
			break;
		case RBX::RS_PAUSED:
			pauseDebugging(evt);
			break;
		}
	}
	catch (std::runtime_error const& exp)
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO, "Exception: %s", exp.what());
	}

	UpdateUIManager::Instance().updateToolBars();
}

void DebuggerClientManager::onDebuggerAdded(boost::shared_ptr<RBX::Instance> spInstance)
{
	if (!m_spDataModel)
		return;

	shared_ptr<RBX::Scripting::ScriptDebugger> spDebugger = RBX::Instance::fastSharedDynamicCast<RBX::Scripting::ScriptDebugger>(spInstance);
	if (spDebugger && spDebugger->getScript())
		getOrCreateDebuggerClient(shared_from(spDebugger->getScript()));
}

// STUB: STUDIO 0x00497b20
void DebuggerClientManager::onDebuggerRemoved(boost::shared_ptr<RBX::Instance> spInstance)
{
	shared_ptr<RBX::Scripting::ScriptDebugger> spDebugger = RBX::Instance::fastSharedDynamicCast<RBX::Scripting::ScriptDebugger>(spInstance);
	if (spDebugger && spDebugger->getScript())
	{
		DebuggerClient* pDebuggerClient = getDebuggerClient(shared_from(spDebugger->getScript()));
		if (pDebuggerClient)
		{
			// this has to be done in Main thread
			if (!m_bDebuggerListUpdateRequested)
			{
				if (pDebuggerClient->isPaused() || pDebuggerClient->hasError())
				{
					m_bDebuggerListUpdateRequested = true;
					QMetaObject::invokeMethod(this, "updateDebuggersList", Qt::QueuedConnection);
				}
			}
			delete pDebuggerClient;
		}
	}
}

// STUB: STUDIO 0x00497c30
void DebuggerClientManager::pauseAllClients(bool forceAll)
{
	static QMutex pauseAllClientsMutex;
	QMutexLocker lock(&pauseAllClientsMutex);

	if (!m_bIgnorePauseExecution)
	{
		m_bIgnorePauseExecution = true;
		for (size_t ii = 0; ii < debuggerClients.size(); ++ii)
			debuggerClients[ii]->pauseExecution();
		m_bIgnorePauseExecution = false;
	}
}

// STUB: STUDIO 0x00497d40
void DebuggerClientManager::resumeAllClients(bool forceAll)
{
	DebuggerClient* pCurrentClient = m_pCurrentDebuggerClient;
	RBX::DataModel::LegacyLock lock(m_spDataModel, RBX::DataModelJob::Write);

	if (pCurrentClient)
	{
		pCurrentClient->resetExecution();
		STUDIO_EMIT_SIGNAL executionDataCleared();
		m_pCurrentDebuggerClient = NULL;
	}

	for (size_t ii = 0; ii < debuggerClients.size(); ++ii)
	{
		if (debuggerClients[ii] == pCurrentClient && !forceAll)
			continue;

		debuggerClients[ii]->resumeExecution();

		// a client stopped at a new breakpoint: leave the rest as they are
		if (m_pCurrentDebuggerClient)
			break;
	}
}

void DebuggerClientManager::resetAllClients()
{
	for (size_t ii = 0; ii < debuggerClients.size(); ++ii)
		debuggerClients[ii]->resetExecution();

	STUDIO_EMIT_SIGNAL executionDataCleared();
}

void DebuggerClientManager::updateDebugActions(bool add)
{
	RobloxMainWindow& rbxMainWindow = UpdateUIManager::Instance().getMainWindow();
	if (rbxMainWindow.isRibbonStyle())
		return;

	if (add)
	{
		if (!m_pSeparatorAction)
			m_pSeparatorAction = rbxMainWindow.runToolBar->insertSeparator(NULL);
		else
			rbxMainWindow.runToolBar->insertAction(NULL, m_pSeparatorAction);

			rbxMainWindow.runToolBar->insertAction(NULL, rbxMainWindow.stepIntoAction);
			rbxMainWindow.runToolBar->insertAction(NULL, rbxMainWindow.stepOverAction);
			rbxMainWindow.runToolBar->insertAction(NULL, rbxMainWindow.stepOutAction);
	}
	else
	{
		rbxMainWindow.runToolBar->removeAction(rbxMainWindow.stepOutAction);
		rbxMainWindow.runToolBar->removeAction(rbxMainWindow.stepOverAction);
		rbxMainWindow.runToolBar->removeAction(rbxMainWindow.stepIntoAction);
		rbxMainWindow.runToolBar->removeAction(m_pSeparatorAction);
	}
}

//--------------------------------------------------------------------------------------------
// DebuggerClient
//--------------------------------------------------------------------------------------------
// STUB: STUDIO 0x00498000
DebuggerClient::DebuggerClient(boost::shared_ptr<RBX::Instance> script)
: m_spScript(script)
, m_pExtDebuggerClient(NULL)
, m_pQDebuggerClient(NULL)
, m_CurrentFrame(0)
, m_bIgnoreBreakpointAddRemove(false)
, m_bIsActive(false)
, m_currentThreadID(0)
{
	DebuggerClientManager::Instance().addDebuggerClient(this);

	m_cConnections.push_back(m_spScript->ancestryChangedSignal.connect(boost::bind(&DebuggerClient::onAncestryChanged, this, _1, _2)));
	if (RBX::BaseScript* pBaseScript = dynamic_cast<RBX::BaseScript*>(m_spScript.get()))
		m_cConnections.push_back(pBaseScript->stopped.connect(boost::bind(&DebuggerClient::onScriptStopped, this)));

	m_spDataModel = shared_from(RBX::DataModel::get(m_spScript.get()));

	boost::shared_ptr<RBX::Scripting::DebuggerManager> spManager = RBX::Scripting::DebuggerManager::singleton();
	RBX::Script* pScript = dynamic_cast<RBX::Script*>(m_spScript.get());
	if (spManager && pScript)
	{
		m_spDebugger = spManager->addDebugger(pScript);
		m_cConnections.push_back(m_spDebugger->ancestryChangedSignal.connect(boost::bind(&DebuggerClient::onAncestryChanged, this, _1, _2)));

		const boost::unordered_map<int, RBX::Scripting::DebuggerBreakpoint*> breakpoints = m_spDebugger->getBreakpointMap();
		for (boost::unordered_map<int, RBX::Scripting::DebuggerBreakpoint*>::const_iterator iter = breakpoints.begin(); iter != breakpoints.end(); ++iter)
			DebuggerClientManager::Instance().breakpointAdded(shared_from(iter->second));

		m_cConnections.push_back(m_spDebugger->resuming.connect(boost::bind(&DebuggerClient::onDebuggerResume, this)));
		m_cConnections.push_back(m_spDebugger->encounteredBreak.connect(boost::bind(&DebuggerClient::onEncounteredBreakpoint, this, _1)));
		m_cConnections.push_back(m_spDebugger->watchAdded.connect(boost::bind(&DebuggerClient::onWatchAdded, this, _1)));
		m_cConnections.push_back(m_spDebugger->breakpointAdded.connect(boost::bind(&DebuggerClient::onBreakpointAdded, this, _1)));
		m_cConnections.push_back(m_spDebugger->breakpointRemoved.connect(boost::bind(&DebuggerClient::onBreakpointRemoved, this, _1)));
		m_cConnections.push_back(m_spDebugger->watchRemoved.connect(boost::bind(&DebuggerClient::onWatchRemoved, this, _1)));
	}
}

// STUB: STUDIO 0x0049a210
void DebuggerClient::onAncestryChanged(shared_ptr<RBX::Instance> child, shared_ptr<RBX::Instance> newParent)
{
	typedef boost::unordered_map<int, RBX::Scripting::DebuggerBreakpoint*> BreakpointMap;

	if (!m_spDebugger)
		return;

	if (!newParent)
	{
		const BreakpointMap breakpoints = m_spDebugger->getBreakpointMap();
		for (BreakpointMap::const_iterator iter = breakpoints.begin(); iter != breakpoints.end(); ++iter)
			DebuggerClientManager::Instance().breakpointRemoved(shared_from(iter->second));
		DebuggerClientManager::Instance().removeDebuggerClient(this);
	}
	else
	{
		const BreakpointMap breakpoints = m_spDebugger->getBreakpointMap();
		for (BreakpointMap::const_iterator iter = breakpoints.begin(); iter != breakpoints.end(); ++iter)
			DebuggerClientManager::Instance().breakpointAdded(shared_from(iter->second));
		DebuggerClientManager::Instance().addDebuggerClient(this);
	}
}

// STUB: STUDIO 0x004986f0
DebuggerClient::~DebuggerClient()
{
	DebuggerClientManager::Instance().removeDebuggerClient(this);

	for (std::list<rbx::signals::connection>::iterator iter=m_cConnections.begin(); iter != m_cConnections.end(); ++iter)
		(*iter).disconnect();
	m_cConnections.clear();

	if (m_pQDebuggerClient)
	{
		// we can have same text editor being used for a different script, so remove all connections as deletion can be delayed
		m_pQDebuggerClient->deActivate();
		// now, request deletion
		m_pQDebuggerClient->deleteLater();
	}
}

void DebuggerClient::setDocument(IRobloxDoc *pDocument)
{
	STUB(0x7d00009c);
}

void DebuggerClient::activate()
{
	if (m_bIsActive)
		return;

	if (m_pQDebuggerClient)
		m_pQDebuggerClient->activate();
	DebuggerClientManager::Instance().setActiveDebuggerClient(this);

	m_bIsActive = true;
}

void DebuggerClient::deActivate()
{
	if (!m_bIsActive)
		return;

	if (m_pQDebuggerClient)
		m_pQDebuggerClient->deActivate();
	DebuggerClientManager::Instance().setActiveDebuggerClient(NULL);

	m_bIsActive = false;
}

boost::shared_ptr<RBX::Instance> DebuggerClient::getScript()
{ return m_spScript; }

// STUB: STUDIO 0x00498c10
boost::shared_ptr<RBX::Instance> DebuggerClient::getScript(int frameNo)
{
	if (m_pExtDebuggerClient)
		return m_pExtDebuggerClient->getScript(frameNo);

	if (frameNo >= 0 && frameNo < static_cast<int>(m_CallStackAtPausedLine.size()))
	{
		if (boost::shared_ptr<RBX::Script> script = m_CallStackAtPausedLine[frameNo].script.lock())
			return script;
	}

	return m_spScript;
}

bool DebuggerClient::updateDocument(bool openDoc, bool updateMarkers)
{
	boost::shared_ptr<RBX::Instance> spScript = getScript(getCurrentFrame());
	if (!spScript)
		return false;

	DebuggerClient* pLuaDebuggerClient(this);
	if (spScript != getScript())
	{
		//if scripts are different then set the external debugger for querying values
		pLuaDebuggerClient = DebuggerClientManager::Instance().getDebuggerClient(spScript);
		//make sure we've a valid debugger client (script can be deleted by now)
		if (!pLuaDebuggerClient)
			return false;
		pLuaDebuggerClient->setExternalDebuggerClient(this);
	}

	if (openDoc)
		RobloxDocManager::Instance().openDoc(LuaSourceBuffer::fromInstance(spScript));

	if (updateMarkers)
	{
		int textEditLine = getCurrentLine() - 1;
		pLuaDebuggerClient->setMarker(textEditLine, ":/16x16/images/Studio 2.0 icons/16x16/debugger_arrow.png", true);
		pLuaDebuggerClient->highlightLine(textEditLine);
	}
	
	return true;
}

void DebuggerClient::setExternalDebuggerClient(DebuggerClient* pExtDebuggerClient)
{
	RBXASSERT(pExtDebuggerClient != this); // just want to see when does this happen?
	if (pExtDebuggerClient != this)
	{
		m_pExtDebuggerClient = pExtDebuggerClient;
		if (m_pQDebuggerClient)
			m_pQDebuggerClient->setExternalDebuggerClient(pExtDebuggerClient);
	}
}

//- RBX::Reflection::Variant DebuggerClient::getWatchValue(boost::shared_ptr<RBX::Scripting::DebuggerWatch> spWatch)
//- {
//- STUB(0x7d000126);
//- }

// STUB: STUDIO 0x00498e10
void DebuggerClient::addWatch(const QString& watchKey)
{
	if (watchKey.isEmpty() || !m_spDebugger)
		return;

	try
	{
		const std::vector<RBX::Scripting::DebuggerWatch*>& watches = m_spDebugger->getWatchList();
		for (size_t ii = 0; ii < watches.size(); ++ii)
		{
			if (QString::compare(watches[ii]->expression.c_str(), watchKey, Qt::CaseSensitive) == 0)
			{
				RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO, "Watch expression '%s' is already available", watchKey.toLocal8Bit().constData());
				return;
			}
		}

		RBX::DataModel::LegacyLock lock(m_spDataModel, RBX::DataModelJob::Write);
		boost::shared_ptr<RBX::Scripting::DebuggerWatch> spWatch = RBX::Creatable<RBX::Instance>::create<RBX::Scripting::DebuggerWatch>();
		spWatch->expression = watchKey.toStdString();
		spWatch->setParent(m_spDebugger.get());
		spWatch->checkExpressionSyntax();
	}
	catch (std::runtime_error const& exp)
	{
		RBX::StandardOut::singleton()->printf(RBX::MESSAGE_INFO, "Exception: %s", exp.what());
	}
}

// STUB: STUDIO 0x00498ca0
RBX::Reflection::Variant DebuggerClient::getWatchValue(boost::shared_ptr<RBX::Scripting::DebuggerWatch> spWatch)
{
	if (m_pExtDebuggerClient && m_pExtDebuggerClient != this)
		return m_pExtDebuggerClient->getWatchValue(spWatch);

	if (m_spDebugger && m_spDebugger->isPaused())
		return m_spDebugger->getWatchValue(spWatch.get());

	return RBX::Reflection::Variant();
}

void DebuggerClient::highlightLine(int textEditLine)
{ 
	if (m_pQDebuggerClient) 
		m_pQDebuggerClient->highlightLine(textEditLine); 
}

int DebuggerClient::getCurrentLine()
{
	if (m_spDebugger)
		return m_spDebugger->getCurrentLine();
	return -1;
}

void DebuggerClient::setCurrentFrame(int frame)
{
	m_CurrentFrame = frame;
}

void DebuggerClient::setCurrentLine(int textEditLine)
{
	if (m_pQDebuggerClient)
		m_pQDebuggerClient->setCurrentLine(textEditLine);
}

void DebuggerClient::setMarker(int textEditLine, const QString& marker, bool setBlockCurrent)
{
	if (m_pQDebuggerClient) 
		m_pQDebuggerClient->setMarker(textEditLine, marker, setBlockCurrent); 
}

QString DebuggerClient::getSourceCodeAtLine(int breakpointLine)
{
	if (breakpointLine > 0)
	{
		//there's an offset of 1 between breakpoint line and text editor block number
		if (m_pQDebuggerClient)
			return m_pQDebuggerClient->getSourceCodeAtLine(breakpointLine-1);

		try
		{
			if (m_ScriptLines.isEmpty())
			{
				QString scriptCode = LuaSourceBuffer::fromInstance(m_spScript).getScriptText().c_str();
				m_ScriptLines = scriptCode.split("\n");
			}

			if ((breakpointLine - 1) < m_ScriptLines.size())
				return m_ScriptLines[breakpointLine-1]; 
		}
		catch (std::runtime_error const&)
		{
			m_ScriptLines.clear();
		}
	}
	return "";
}

// STUB: STUDIO 0x00499320
void DebuggerClient::syncBreakpointState(int breakpointLine)
{
	if (!m_pQDebuggerClient || !m_spDebugger)
		return;

	RBXTextUserData::eBreakpointState state = RBXTextUserData::NO_BREAKPOINT;
	shared_ptr<RBX::Scripting::DebuggerBreakpoint> spBreakpoint = m_spDebugger->findBreakpoint(breakpointLine);
	if (spBreakpoint)
		state = spBreakpoint->isEnabled ? RBXTextUserData::ENABLED : RBXTextUserData::DISABLED;

	m_pQDebuggerClient->updateBreakpointState(breakpointLine - 1, state);
}

void DebuggerClient::pauseExecution()
{
	m_pExtDebuggerClient = NULL;
	if (m_spDebugger && !m_spDebugger->isPaused())
	{
		m_spDebugger->pause();
		if (m_bIsActive && m_pQDebuggerClient)
			m_pQDebuggerClient->updateEditor();
	}
}

// STUB: STUDIO 0x004994b0
void DebuggerClient::stepInto()
{
	if (m_spDebugger && m_spDebugger->isDebugging())
		m_spDebugger->stepInto();
}

// STUB: STUDIO 0x004994f0
void DebuggerClient::stepOver()
{
	if (m_spDebugger && m_spDebugger->isDebugging())
		m_spDebugger->stepOver();
}

// STUB: STUDIO 0x00499530
void DebuggerClient::stepOut()
{
	if (m_spDebugger && m_spDebugger->isDebugging())
		m_spDebugger->stepOut();
}

void DebuggerClient::resumeExecution()
{
	m_pExtDebuggerClient = NULL;
	if (m_spDebugger && m_spDebugger->isDebugging())
	{
		m_spDebugger->resume();
		if (m_bIsActive && m_pQDebuggerClient)
			m_pQDebuggerClient->updateEditor();
	}
}

// STUB: STUDIO 0x004993d0
void DebuggerClient::resetExecution()
{
	if (m_pQDebuggerClient)
	{
		m_pQDebuggerClient->clearLineHighlight();
		if (m_spDebugger)
			m_pQDebuggerClient->setMarker(m_spDebugger->getCurrentLine() - 1, "", false);
	}

	if (m_pExtDebuggerClient)
	{
		m_pExtDebuggerClient->resetExecution();
		m_pExtDebuggerClient = NULL;
	}

	m_CallStackAtPausedLine.clear();
	m_CurrentFrame = 0;
	m_spLocals.reset();
	m_spUpvalues.reset();
	m_spGlobals.reset();
}

bool DebuggerClient::isDebugging()
{
	if (m_spDebugger) 
		return m_spDebugger->isDebugging();
	return false;
}

bool DebuggerClient::isPaused()
{
	if (m_spDebugger)
		return m_spDebugger->isPaused();
	return false;
}

bool DebuggerClient::hasError()
{
	return !m_ErrorMessage.empty();
}

// STUB: STUDIO 0x00499570
void DebuggerClient::syncScriptWithTextEditor(const BreakpointDetails& textEditBreakpoints)
{
	if (!m_spDebugger)
		return;

	typedef boost::unordered_map<int, RBX::Scripting::DebuggerBreakpoint*> BreakpointMap;

	RBX::DataModel::LegacyLock lock(m_spDataModel, RBX::DataModelJob::Write);
	RBX::ScopedAssign<bool> ignore(m_bIgnoreBreakpointAddRemove, true);

	const BreakpointMap breakpoints = m_spDebugger->getBreakpointMap();
	for (BreakpointMap::const_iterator iter = breakpoints.begin(); iter != breakpoints.end(); ++iter)
		iter->second->setParent(NULL);

	for (BreakpointDetails::const_iterator iter = textEditBreakpoints.begin(); iter != textEditBreakpoints.end(); ++iter)
	{
		shared_ptr<RBX::Scripting::DebuggerBreakpoint> spBreakpoint = m_spDebugger->setBreakpoint(iter->line);
		if (spBreakpoint)
			setBreakpointEnabled(spBreakpoint.get(), iter->isEnabled);
	}
}

void DebuggerClient::syncTextEdtiorWithScript()
{
	STUB(0x7d00011c);
}

void DebuggerClient::toggleBreakpoint(int breakpointLine)
{
	STUB(0x7d000148);
}

// STUB: STUDIO 0x00499af0
void DebuggerClient::toggleBreakpointState(int breakpointLine)
{
	if (!m_spDebugger)
		return;

	shared_ptr<RBX::Scripting::DebuggerBreakpoint> spBreakpoint = m_spDebugger->findBreakpoint(breakpointLine);
	if (spBreakpoint)
	{
		RBX::DataModel::LegacyLock lock(m_spDataModel, RBX::DataModelJob::Write);
		setBreakpointEnabled(spBreakpoint.get(), !spBreakpoint->isEnabled);
	}
}

bool DebuggerClient::isValid()
{ return (m_spDataModel && m_spScript && m_spDebugger); }

int DebuggerClient::getCurrentThread()
{ return m_currentThreadID; }

void DebuggerClient::setCurrentThread(int threadID)
{
	STUB(0x7d000146);
}

bool DebuggerClient::isHighlightingRequired()
{
	STUB(0x7d000145);
	return bool();
}

bool DebuggerClient::isTopFrameCurrent()
{
	STUB(0x7d000144);
	return bool();
}

//- const RBX::Scripting::ScriptDebugger::PausedThreads& DebuggerClient::getPausedThreads()
//- {
//- STUB(0x7d000143);
//- static RBX::Scripting::ScriptDebugger::PausedThreads value; return value;
//- }

// FUNCTION: STUDIO 0x00499bf0
void DebuggerClient::onDebuggerResume()
{ resetExecution(); }

// STUB: STUDIO 0x00499c00
void DebuggerClient::onEncounteredBreakpoint(int breakpointLine)
{
	if (breakpointLine > 0)
	{
		DebuggerClientManager::Instance().breakpointEncounter(this);
		m_CallStackAtPausedLine = m_spDebugger->getStack();
	}
}

//- void DebuggerClient::onScriptErrorDetected(int errorLine, std::string errorMessage, RBX::Scripting::ScriptDebugger::Stack stack)
//- {
//- STUB(0x7d000141);
//- }

// STUB: STUDIO 0x00499c90
void DebuggerClient::onBreakpointAdded(shared_ptr<RBX::Instance> spInstance)
{
	if (m_bIgnoreBreakpointAddRemove)
		return;

	shared_ptr<RBX::Scripting::DebuggerBreakpoint> spBreakpoint = RBX::Instance::fastSharedDynamicCast<RBX::Scripting::DebuggerBreakpoint>(spInstance);
	if (spBreakpoint && spBreakpoint->getLine() >= 0)
	{
		DebuggerClientManager::Instance().breakpointAdded(spBreakpoint);
		if (m_pQDebuggerClient)
			m_pQDebuggerClient->updateBreakpointState(spBreakpoint->getLine() - 1, spBreakpoint->isEnabled ? RBXTextUserData::ENABLED : RBXTextUserData::DISABLED);
	}
}

// STUB: STUDIO 0x00499e30
void DebuggerClient::onBreakpointRemoved(shared_ptr<RBX::Instance> spInstance)
{
	if (m_bIgnoreBreakpointAddRemove)
		return;

	shared_ptr<RBX::Scripting::DebuggerBreakpoint> spBreakpoint = RBX::Instance::fastSharedDynamicCast<RBX::Scripting::DebuggerBreakpoint>(spInstance);
	if (spBreakpoint && spBreakpoint->getLine() > 0)
	{
		DebuggerClientManager::Instance().breakpointRemoved(spBreakpoint);
		if (m_pQDebuggerClient)
			m_pQDebuggerClient->updateBreakpointState(spBreakpoint->getLine() - 1);
	}
}

// STUB: STUDIO 0x00499ff0
void DebuggerClient::onWatchAdded(shared_ptr<RBX::Instance> spInstance)
{
	shared_ptr<RBX::Scripting::DebuggerWatch> spWatch = RBX::Instance::fastSharedDynamicCast<RBX::Scripting::DebuggerWatch>(spInstance);
	if (spWatch)
		DebuggerClientManager::Instance().watchAdded(spWatch);
}

// STUB: STUDIO 0x0049a100
void DebuggerClient::onWatchRemoved(shared_ptr<RBX::Instance> spInstance)
{
	shared_ptr<RBX::Scripting::DebuggerWatch> spWatch = RBX::Instance::fastSharedDynamicCast<RBX::Scripting::DebuggerWatch>(spInstance);
	if (spWatch)
		DebuggerClientManager::Instance().watchRemoved(spWatch);
}

// FUNCTION: STUDIO 0x0049a4d0
void DebuggerClient::onScriptStopped()
{
	if (m_pQDebuggerClient)
		m_pQDebuggerClient->clearLineHighlight();

	m_CallStackAtPausedLine.clear();
	m_CurrentFrame = 0;
	m_spLocals.reset();
	m_spUpvalues.reset();
	m_spGlobals.reset();
}

bool DebuggerClient::getValue(const QString& key, RBX::Reflection::Variant& value, int frame)
{
	STUB(0x7d00013b);
	return bool();
}

bool DebuggerClient::isKeyDefined(boost::shared_ptr<const RBX::Reflection::ValueMap> variables, const QString &key, RBX::Reflection::Variant &value)
{
	if(variables && !variables->empty())
	{
		for(RBX::Reflection::ValueMap::const_iterator iter = variables->begin(); iter != variables->end(); ++iter)
		{
			if (QString::compare(iter->first.c_str(), key, Qt::CaseSensitive) == 0)
			{
				value = iter->second;
				return true;
			}
		}
	}
	return false;
}

// STUB: STUDIO 0x0049a880
bool DebuggerClient::actionState(const QString &actionID, bool &enableState, bool &checkedState)
{
	static QString defaultActiveActions("insertBreakpointAction deleteBreakpointAction toggleBreakpointStateAction addWatchAction");
	if (defaultActiveActions.contains(actionID))
	{
		checkedState = false;
		enableState = true;
		return true;
	}

	if (DebuggerClientManager::Instance().actionState(actionID, enableState, checkedState))
		return true;

	static QString defaultDebugActions("stepIntoAction stepOverAction stepOutAction");
	if (defaultDebugActions.contains(actionID))
	{
		DebuggerClient* pClient = this;
		if (m_pExtDebuggerClient)
			pClient = m_pExtDebuggerClient;

		checkedState = false;
		enableState = pClient->isPaused() && !pClient->hasError();
		return true;
	}

	return false;
}

bool DebuggerClient::handleAction(const QString &actionID, bool checkedState)
{
	if (DebuggerClientManager::Instance().handleAction(actionID, checkedState))
		return true;

	return false;
}

//--------------------------------------------------------------------------------------------
// QDebuggerClient
//--------------------------------------------------------------------------------------------
// STUB: STUDIO 0x0049a9b0
QDebuggerClient::QDebuggerClient(DebuggerClient* pDebuggerClient, ScriptTextEditor* pTextEdit)
: m_pDebuggerClient(pDebuggerClient)
, m_pExtDebuggerClient(NULL)
, m_pBreakpointMenuAction(NULL)
, m_pSeparatorAction1(NULL)
, m_pSeparatorAction2(NULL)
, m_pTextEdit(pTextEdit)
, m_lastBlockCount(pTextEdit->blockCount())
, m_isModifiedByKeyBoard(false)
, m_ignoreAutoRepeatEvent(true)
{
	m_pToolTipWidget = new DebuggerToolTipWidget(m_pTextEdit);
}

QDebuggerClient::~QDebuggerClient()
{	
	m_pToolTipWidget->deleteLater();
	m_pToolTipWidget = NULL;
	m_pTextEdit = NULL;//this will get deleted as a part of ScriptDoc
}

// STUB: STUDIO 0x0049ab40
void QDebuggerClient::activate()
{	
	connect(m_pTextEdit, SIGNAL(toggleBreakpoint(int)), this, SLOT(onToggleBreakpoint(int)));
	connect(m_pTextEdit, SIGNAL(showToolTip(const QPoint&, const QString&)), this, SLOT(onShowToolTip(const QPoint&, const QString&)));
	connect(m_pTextEdit, SIGNAL(updateContextualMenu(QMenu*, QPoint)), this, SLOT(onUpdateContextualMenu(QMenu*, QPoint)));
	connect(m_pTextEdit->document(), SIGNAL(contentsChanged()), this, SLOT(onContentsChanged()));

	RobloxMainWindow& rbxMainWindow = UpdateUIManager::Instance().getMainWindow();
	connect(rbxMainWindow.insertBreakpointAction, SIGNAL(triggered()), this, SLOT(onInsertBreakpoint()));
	connect(rbxMainWindow.deleteBreakpointAction, SIGNAL(triggered()), this, SLOT(onDeleteBreakpoint()));
	connect(rbxMainWindow.toggleBreakpointStateAction, SIGNAL(triggered()), this, SLOT(onToggleBreakpointState()));
	connect(rbxMainWindow.addWatchAction, SIGNAL(triggered()), this, SLOT(onAddWatch()));

	if (m_pDebuggerClient->isHighlightingRequired())
		highlightLine(m_pDebuggerClient->getCurrentLine() - 1);
	m_pTextEdit->installEventFilter(this);	
}

void QDebuggerClient::deActivate()
{
	m_pTextEdit->removeEventFilter(this);
	cleanupContextMenu();

	disconnect(m_pTextEdit, SIGNAL(toggleBreakpoint(int)), this, SLOT(onToggleBreakpoint(int)));
	disconnect(m_pTextEdit, SIGNAL(showToolTip(const QPoint&, const QString&)), this, SLOT(onShowToolTip(const QPoint&, const QString&)));
	disconnect(m_pTextEdit, SIGNAL(updateContextualMenu(QMenu*, QPoint)), this, SLOT(onUpdateContextualMenu(QMenu*, QPoint)));
	disconnect(m_pTextEdit->document(), SIGNAL(contentsChanged()), this, SLOT(onContentsChanged()));

	RobloxMainWindow& rbxMainWindow = UpdateUIManager::Instance().getMainWindow();
	disconnect(rbxMainWindow.insertBreakpointAction, SIGNAL(triggered()), this, SLOT(onInsertBreakpoint()));
	disconnect(rbxMainWindow.deleteBreakpointAction, SIGNAL(triggered()), this, SLOT(onDeleteBreakpoint()));
	disconnect(rbxMainWindow.toggleBreakpointStateAction, SIGNAL(triggered()), this, SLOT(onToggleBreakpointState()));
	disconnect(rbxMainWindow.addWatchAction, SIGNAL(triggered()), this, SLOT(onAddWatch()));
}

void QDebuggerClient::highlightLine(int textEditLine)
{ QMetaObject::invokeMethod(this, "highlightLine_MT", Qt::AutoConnection, Q_ARG(int, textEditLine)); }

void QDebuggerClient::clearLineHighlight()
{ QMetaObject::invokeMethod(this, "clearLineHighlight_MT", Qt::AutoConnection); }

void QDebuggerClient::setCurrentLine(int textEditLine)
{ QMetaObject::invokeMethod(this, "setCurrentLine_MT", Qt::AutoConnection, Q_ARG(int, textEditLine)); }

void QDebuggerClient::setMarker(int textEditLine, const QString& marker, bool setBlockCurrent)
{ QMetaObject::invokeMethod(this, "setMarker_MT", Qt::AutoConnection, Q_ARG(int, textEditLine), Q_ARG(QString, marker), Q_ARG(bool, setBlockCurrent)); }

void QDebuggerClient::updateEditor()
{
	if (m_pTextEdit)
		m_pTextEdit->update();
}

QString QDebuggerClient::getSourceCodeAtLine(int textEditLine)
{
	QString text;
	QTextBlock currentBlock = m_pTextEdit->document()->findBlockByNumber(textEditLine);
	if(currentBlock.isValid())
		text = currentBlock.text();

	return text;
}

void QDebuggerClient::updateBreakpointState(int textEditLine, RBXTextUserData::eBreakpointState state)
{ updateTextUserData(textEditLine, state);	}

void QDebuggerClient::onInsertBreakpoint()
{
	QTextBlock block = m_pTextEdit->textCursor().block();
	if (block.isValid())
	{
		m_pDebuggerClient->toggleBreakpoint(block.blockNumber()+1);
		updateTextUserData(block.blockNumber(), RBXTextUserData::ENABLED);
	}
}

void QDebuggerClient::onDeleteBreakpoint()
{
	QTextBlock block = m_pTextEdit->textCursor().block();
	if (block.isValid())
	{
		m_pDebuggerClient->toggleBreakpoint(block.blockNumber()+1);
		updateTextUserData(block.blockNumber(), RBXTextUserData::NO_BREAKPOINT);
	}
}

void QDebuggerClient::onToggleBreakpoint(int textEditLine)
{	m_pDebuggerClient->toggleBreakpoint(textEditLine+1); }

void QDebuggerClient::onToggleBreakpointState()
{
	QTextBlock block = m_pTextEdit->textCursor().block();
	if (block.isValid())
		m_pDebuggerClient->toggleBreakpointState(block.blockNumber()+1);
}

void QDebuggerClient::onAddWatch()
{
	QString watchExpression(m_pTextEdit->textCursor().selectedText());
	// if there's no selected text then get user input
	if (watchExpression.isEmpty())
		watchExpression = QInputDialog::getText(m_pTextEdit, tr("Watch"), tr("Watch Expression:"), QLineEdit::Normal, watchExpression, NULL, Qt::WindowTitleHint | Qt::WindowSystemMenuHint);
	// if we've got an input, add watch
	if (!watchExpression.isEmpty())
	{
		m_pDebuggerClient->addWatch(watchExpression);
		// make sure watch widget is visible
		DebuggerViewsManager::Instance().showDockWidget(DebuggerViewsManager::eDV_WATCH);
	}
}

void QDebuggerClient::highlightLine_MT(int textEditLine)
{
	if(!m_pTextEdit || textEditLine < 0 || textEditLine > m_pTextEdit->blockCount())
		return;

	// do not highlight if there's no breakpoint hit or error
	DebuggerClient* pDebuggerClient = m_pExtDebuggerClient ? m_pExtDebuggerClient : m_pDebuggerClient;
	if (!pDebuggerClient || (!pDebuggerClient->isPaused() && !pDebuggerClient->hasError()))
		return;

	if (m_pToolTipWidget)
		m_pToolTipWidget->hideToolTip();

	QTextBlock blockToSet = m_pTextEdit->document()->findBlockByNumber(textEditLine);
	if(!blockToSet.isValid())
		return;

	//make block current
	setCurrentBlock(blockToSet);

	//highlight block
	highlightBlock(blockToSet);
}

void QDebuggerClient::clearLineHighlight_MT()
{
	// Clear text edit extra selections
	m_pTextEdit->removeFromExtraSelections(m_extraSelections);
	m_extraSelections.clear();
}

void QDebuggerClient::setCurrentLine_MT(int textEditLine)
{
	if(!m_pTextEdit || textEditLine < 0 || textEditLine > m_pTextEdit->blockCount())
		return;

	QTextBlock block = m_pTextEdit->document()->findBlockByNumber(textEditLine);
	if(!block.isValid())
		return;

	//make block current
	setCurrentBlock(block);
}

void QDebuggerClient::setMarker_MT(int textEditLine, QString marker, bool setBlockCurrent)
{
	if(!m_pTextEdit || textEditLine < 0 || textEditLine > m_pTextEdit->blockCount())
		return;

	QTextBlock block = m_pTextEdit->document()->findBlockByNumber(textEditLine);
	if(!block.isValid())
		return;

	//set marker
	RBXTextUserData* pUserData = dynamic_cast<RBXTextUserData*>(block.userData());
	if (pUserData)
		pUserData->setMarker(marker);

	//make block current
	if (setBlockCurrent)
		setCurrentBlock(block);
}

void QDebuggerClient::setCurrentBlock(const QTextBlock &blockToSet)
{
	QTextCursor cursor = m_pTextEdit->textCursor();
	cursor.setPosition(blockToSet.position());
	m_pTextEdit->setTextCursor(cursor);
}

void QDebuggerClient::highlightBlock(const QTextBlock &blockToHighlight)
{
	QTextEdit::ExtraSelection selection;
	selection.format.setProperty(QTextFormat::FullWidthSelection, true);
	QColor backgroundColor(QColor(Qt::yellow).lighter(180));
	DebuggerClient* pDebuggerClient = m_pExtDebuggerClient ? m_pExtDebuggerClient : m_pDebuggerClient;
	if (pDebuggerClient->hasError())
		backgroundColor = QColor(Qt::red).lighter(180);
	selection.format.setBackground(QBrush(backgroundColor));
	selection.cursor = QTextCursor(blockToHighlight);
	selection.cursor.clearSelection();

	if (m_pTextEdit->addToExtraSelections(selection, true))
		m_extraSelections.append(selection);
}

// STUB: STUDIO 0x0049b6b0
bool QDebuggerClient::onShowToolTip(const QPoint& pos, const QString& key)
{
	DebuggerClient* pDebuggerClient = m_pExtDebuggerClient ? m_pExtDebuggerClient : m_pDebuggerClient;
	if (pDebuggerClient->hasError() && pDebuggerClient->isTopFrameCurrent())
	{		
		QTextCursor cursor = m_pTextEdit->cursorForPosition(m_pTextEdit->viewport()->mapFromGlobal(pos));
		if (cursor.block().isValid() && (cursor.block().blockNumber() == (pDebuggerClient->getCurrentLine() - 1)) && !pDebuggerClient->getErrorMessage().empty())
		{			
			m_pToolTipWidget->showToolTip(pos, "Error", pDebuggerClient->getErrorMessage());
			QTreeWidgetItem* pItem = m_pToolTipWidget->topLevelItem(0);
			if (pItem)
				pItem->setIcon(0, QIcon(":/16x16/images/Studio 2.0 icons/16x16/stop_16.png"));
			return true;
		}
	}

	//if empty key or no debugging, hide any visible tooltip
	// variable name can start with a letter or '_'
	if (key.isEmpty() || (!key.at(0).isLetter() && key.at(0) != '_') || !pDebuggerClient->isDebugging() || !(pDebuggerClient->isPaused() || pDebuggerClient->hasError()))
	{
		m_pToolTipWidget->hideToolTip();
		return false;
	}

	//if the key hasn't been changed just mouse is move then move the tooltip
	if (m_pToolTipWidget->isKeyValid(key))
	{
		m_pToolTipWidget->showAt(pos);
		return true;
	}

	//hide if tooptip is already visible
	m_pToolTipWidget->hideToolTip();
	
	//now get the value corresponding to the key and show tooltip
	RBX::Reflection::Variant value;
	if (!pDebuggerClient->getValue(key, value, m_pDebuggerClient->getCurrentFrame()))
		return false;
	m_pToolTipWidget->showToolTip(pos, key, value);
	return true;
}

void QDebuggerClient::onContentsChanged()
{
	if (m_lastBlockCount != m_pTextEdit->blockCount())
	{
		m_pDebuggerClient->syncScriptWithTextEditor(getBreakpointDetails());
		m_lastBlockCount = m_pTextEdit->blockCount();		
	}
	else if (!m_isModifiedByKeyBoard)
	{
		//update only if contents are not changed by keyboard, it must have been changed by an action (Undo/Redo/Comment Selection etc)
		removeBreakpointState();
		m_pDebuggerClient->syncTextEdtiorWithScript();
	}
}

void QDebuggerClient::updateTextUserData(int textEditLine, RBXTextUserData::eBreakpointState state)
{
	QTextBlock block = m_pTextEdit->document()->findBlockByNumber(textEditLine);
	if(block.isValid())
	{
		RBXTextUserData* pUserData = dynamic_cast<RBXTextUserData*>(block.userData());
		if(pUserData)
		{
			pUserData->setBreakpointState(state);
			updateEditor();
		}
	}
}

// STUB: STUDIO 0x0049b960
void QDebuggerClient::modifyContextualMenu(QMenu* pContextualMenu)
{
	if (!pContextualMenu || m_pBreakpointMenuAction)
		return;

	RobloxMainWindow& rbxMainWindow = UpdateUIManager::Instance().getMainWindow();

	QMenu* pBreakpointMenu = new QMenu(tr("Breakpoint"), pContextualMenu);
	pBreakpointMenu->setObjectName("BreakpointMenu");
	pBreakpointMenu->addAction(rbxMainWindow.insertBreakpointAction);
	pBreakpointMenu->addAction(rbxMainWindow.deleteBreakpointAction);
	pBreakpointMenu->addAction(rbxMainWindow.toggleBreakpointStateAction);

	connect(pBreakpointMenu, SIGNAL(aboutToShow()), &UpdateUIManager::Instance(), SLOT(onMenuShow()));

	m_pBreakpointMenuAction = pContextualMenu->insertMenu(rbxMainWindow.commentSelectionAction, pBreakpointMenu);
	m_pSeparatorAction1 = pContextualMenu->insertSeparator(rbxMainWindow.commentSelectionAction);

	pContextualMenu->insertAction(rbxMainWindow.commentSelectionAction, rbxMainWindow.addWatchAction);
	m_pSeparatorAction2 = pContextualMenu->insertSeparator(rbxMainWindow.commentSelectionAction);
}

void QDebuggerClient::cleanupContextMenu()
{
	QMenu* pContextualMenu = m_pTextEdit->getContextualMenu();
	if (pContextualMenu && m_pBreakpointMenuAction)
	{
		pContextualMenu->removeAction(m_pBreakpointMenuAction); delete m_pBreakpointMenuAction;
		m_pBreakpointMenuAction = NULL;

		QMenu* pBreakpointMenu = pContextualMenu->findChild<QMenu*>("BreakpointMenu");
		if (pBreakpointMenu)
		{
			disconnect(pBreakpointMenu, SIGNAL(aboutToShow()), &UpdateUIManager::Instance(), SLOT(onMenuShow()));
			delete pBreakpointMenu;
		}

		pContextualMenu->removeAction(m_pSeparatorAction1); delete m_pSeparatorAction1; m_pSeparatorAction1 = NULL;
		pContextualMenu->removeAction(m_pSeparatorAction2); delete m_pSeparatorAction2; m_pSeparatorAction2 = NULL;
		pContextualMenu->removeAction(UpdateUIManager::Instance().getMainWindow().addWatchAction);
	}
}

void QDebuggerClient::onUpdateContextualMenu(QMenu* pContextualMenu, QPoint pos)
{
	if (!pContextualMenu)
		return;

	// if required, update contextual menu 
	modifyContextualMenu(pContextualMenu);

	// check if we need to update cursor position
	QTextCursor clickedCursor      = m_pTextEdit->cursorForPosition(pos);
	QTextCursor selectedTextCursor = m_pTextEdit->textCursor();	

	int startPos = selectedTextCursor.selectionStart();
	int endPos   = selectedTextCursor.selectionEnd();

	if ( selectedTextCursor.hasSelection() && (clickedCursor.position() >= startPos) && (clickedCursor.position() <= endPos) )
	{
		// if clicked inside the selected text
		QTextBlock startBlock = m_pTextEdit->document()->findBlock(startPos);
		QTextBlock endBlock   = m_pTextEdit->document()->findBlock(endPos);

		if (startBlock.blockNumber() != endBlock.blockNumber())
		{
			// if blocks number are different i.e. multiple line selection, then disable breakpoint and watch actions
			m_pBreakpointMenuAction->setEnabled(false);
			UpdateUIManager::Instance().getMainWindow().addWatchAction->setEnabled(false);
			return;
		}
	}
	else
	{
		// if clicked outside selected text then set clicked position and remove selection if any
		m_pTextEdit->setTextCursor(clickedCursor);
	}

	// now update relevent actions
	QTextBlock block = m_pTextEdit->textCursor().block();
	if (block.isValid())
	{
		RBXTextUserData* pUserData = dynamic_cast<RBXTextUserData*>(block.userData());
		if(pUserData)
		{
			RBXTextUserData::eBreakpointState state = pUserData->getBreakpointState();

			RobloxMainWindow& rbxMainWindow = UpdateUIManager::Instance().getMainWindow();
			rbxMainWindow.insertBreakpointAction->setVisible(state == RBXTextUserData::NO_BREAKPOINT);
			rbxMainWindow.deleteBreakpointAction->setVisible(state != RBXTextUserData::NO_BREAKPOINT);
			rbxMainWindow.toggleBreakpointStateAction->setVisible(state != RBXTextUserData::NO_BREAKPOINT);

			//update action text appropriately
			if (state == RBXTextUserData::ENABLED)
			{
				rbxMainWindow.toggleBreakpointStateAction->setText(tr("Disable Breakpoint"));
				rbxMainWindow.toggleBreakpointStateAction->setToolTip(tr("Disable Breakpoint"));
			}
			else if (state == RBXTextUserData::DISABLED)
			{
				rbxMainWindow.toggleBreakpointStateAction->setText(tr("Enable Breakpoint"));
				rbxMainWindow.toggleBreakpointStateAction->setToolTip(tr("Enable Breakpoint"));
			}
			
			m_pBreakpointMenuAction->setEnabled(true);
			rbxMainWindow.addWatchAction->setEnabled(true);
		}
	}
}

bool QDebuggerClient::eventFilter(QObject *obj, QEvent *evt)	
{
	if (obj == m_pTextEdit)
	{
		// For scenario mentioned in DE7694: to avoid accidental modification of script text keep on ignoring auto repeat events till it stops
		if (m_ignoreAutoRepeatEvent && ((evt->type() == QEvent::KeyPress) || (evt->type() == QEvent::KeyRelease)))
		{			
			if (static_cast<QKeyEvent*>(evt)->isAutoRepeat())
			{
				evt->accept();
				return true;
			}
			else
			{
				m_ignoreAutoRepeatEvent = false;
			}
		}

		if (evt->type() == QEvent::FocusOut)
		{
			m_ignoreAutoRepeatEvent = true;
		}
		else if ((evt->type() == QEvent::KeyPress) || (evt->type() == QEvent::ShortcutOverride))
		{
			m_isModifiedByKeyBoard = true;
			//if either of the modifiers are set, then user might be using a shortcut or else ignore all contents changed by keyboard
			Qt::KeyboardModifiers modifier = static_cast<QKeyEvent *>(evt)->modifiers();
			if (modifier & Qt::ShiftModifier || modifier & Qt::ControlModifier || modifier & Qt::AltModifier)			
				m_isModifiedByKeyBoard = false;
		}
		else if (evt->type() == QEvent::KeyRelease)
		{
			m_isModifiedByKeyBoard = false;
		}
	}

	return false;
}

DebuggerClient::BreakpointDetails QDebuggerClient::getBreakpointDetails()
{
	DebuggerClient::BreakpointDetails textEditBreakpoints;

	QTextBlock block = m_pTextEdit->document()->firstBlock();
	while (block.isValid())
	{
		RBXTextUserData* pUserData = dynamic_cast<RBXTextUserData*>(block.userData());
		if(pUserData)
		{
			RBXTextUserData::eBreakpointState state = pUserData->getBreakpointState();
			if (state != RBXTextUserData::NO_BREAKPOINT)
				textEditBreakpoints.push_back(DebuggerClient::BreakpointDetail(block.blockNumber() + 1, state == RBXTextUserData::ENABLED ? true: false));
		}

		block = block.next();
	}

	return textEditBreakpoints;
}

// STUB: STUDIO 0x0049bf00
void QDebuggerClient::removeBreakpointState()
{
	QTextBlock block = m_pTextEdit->document()->firstBlock();
	while (block.isValid())
	{
		RBXTextUserData* pUserData = dynamic_cast<RBXTextUserData*>(block.userData());
		if(pUserData)
			pUserData->setBreakpointState(RBXTextUserData::NO_BREAKPOINT);

		block = block.next();
	}
}
