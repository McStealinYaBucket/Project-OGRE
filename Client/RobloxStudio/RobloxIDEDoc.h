/* RobloxStudio/RobloxIDEDoc.h -- October 2013. Class shape from the STUDIO constructor 0x004c5a30, the
   destructor 0x004c5c50 and the RobloxBasicDoc vtable 0x00d24a64 (27 slots). One Game, one view and one
   explorer: the edit and play pair of 2016, team create, and the per-document window title do not exist. */
/**
 * RobloxIDEDoc.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

// Standard C/C++ Headers
#include <map>
#include <string>
#include <vector>

// Qt Headers
#include <QMutex>
#include <QObject>
#include <QString>

// Roblox Headers
#include "rbx/signal.h"
#include "rbx/BaldPtr.h"
#include "v8datamodel/Game.h"

// Roblox Studio Headers
#include "RobloxBasicDoc.h"

class XmlElement;
class RobloxView;
class RobloxTreeWidget;
class QOgreWidget;
class RobloxMainWindow;
class RobloxDiagnosticsView;
class RecordToggleVerb;

namespace RBX
{
	class Verb;
	class Name;
	class DataModel;
}

// SIZE 0x90
class RobloxIDEDoc : public QObject, public RobloxBasicDoc
{
	Q_OBJECT

public:
	RobloxIDEDoc(RobloxMainWindow* pMainWindow);

	bool open(RobloxMainWindow* pMainWindow, const QString& fileName);

	IRobloxDoc::RBXCloseRequest requestClose();

	IRobloxDoc::RBXDocType docType() { return IRobloxDoc::IDE; }

	QString fileName() const        { return m_fileName; }
	QString displayName() const;
	QString keyName() const         { return "RobloxIDEDoc"; }

	QWidget* getViewer();

	bool isModified();
	bool isSimulating();
	bool isLocalDoc()               { return m_bIsLocalDocument; }

	bool save();
	bool saveAs(const QString& filename);
	bool autoSave(bool force);
	void setAutoSaveLoad();

	QString saveFileFilters();

	void activate();
	void deActivate();

	bool actionState(const QString& actionID, bool& enableState, bool& checkedState);
	bool handleDrop(const QString& fileName);
	bool handlePluginAction(void* pNotifier, void* pAction);
	void handleScriptCommand(const QString& execCommand);
	virtual bool doHandleAction(const QString& actionID, bool isChecked);

	void setInitializationScript(const QString& script) { m_initializationScript = script; }

	void initializeNewPlace();
	void enableUndo(bool enable);

	RBX::Verb* getVerb(const QString& name) const;

	RBX::DataModel* getDataModel() const
	{
		return (m_pGame && m_pGame->getDataModel()) ? m_pGame->getDataModel().get() : NULL;
	}

private Q_SLOTS:
	void updateUndoRedo();

protected:
	virtual ~RobloxIDEDoc();

private:
	virtual bool doClose();

	bool loadFile(const QString& fileName, bool& success);
	void createOptionalDMServices();
	void InitializeDefaultsFromSettings();
	void applyScriptChanges();
	void preFetchResources();
	void setDockViewsEnabled(bool state);
	void initializeDebuggerData(const QString& fileName);

	void createActionIDVerbMap();
	void mapFilesMenu();
	void mapEditMenu();
	void mapViewMenu();
	void mapFormatMenu();
	void mapToolMenu();
	void mapInsertMenu();
	void mapAdvToolsToolbar();
	void mapRunToolbar();
	void mapCameraToolbar();
	void mapStandardToolbar();
	void mapAdvanceBuildToolbar();

	void mapActionIDWithVerb(const QString& actionID, const RBX::Name& verbName) { m_actionIDVerbMap[actionID] = &verbName; }
	void mapActionIDWithVerb(const QString& actionID, const RBX::Verb* pVerb);
	void mapActionIDWithVerb(const QString& actionID, const char* verbName);

	void preProcessVerb(const QStringList& tokens);

	std::auto_ptr<XmlElement> saveRunState();
	void onIdeRun();
	void onIdeReset();
	bool isIdeRunEnabled();
	bool isIdeResetEnabled();

	bool isObjectRenameEnabled();
	void onObjectRename();

	void onWaypointChanged();
	void openUrl(const std::string url);

	void toggleStats(const QString& stats);
	void setStatsEnabled(const QString& stats, bool enabled);

	typedef std::map<QString, const RBX::Name*> tActionIDVerbMap;

	std::vector<RBX::Verb*>             m_verbs;                   // 0x1c
	RBX::Verb*                          m_pUndoVerb;               // 0x2c
	RBX::Verb*                          m_pRedoVerb;               // 0x30
	RecordToggleVerb*                   m_pRecordToggle;           // 0x34
	boost::shared_ptr<RBX::Game>        m_pGame;                   // 0x38
	boost::scoped_ptr<RobloxView>       m_pRobloxView;             // 0x40
	rbx::signals::scoped_connection     m_ChangeHistoryConnection; // 0x44
	rbx::signals::scoped_connection     m_openUrlConnection;       // 0x48
	boost::scoped_ptr<XmlElement>       m_pRunState;               // 0x4c  what onIdeReset loads back
	QWidget*                            m_WrapperWidget;           // 0x50
	QOgreWidget*                        m_pQOgreWidget;            // 0x54
	RobloxDiagnosticsView*              m_pDiagViewWidget;         // 0x58
	RobloxTreeWidget*                   m_pTreeWidget;             // 0x5c
	RobloxMainWindow*                   m_pMainWindow;             // 0x60
	tActionIDVerbMap                    m_actionIDVerbMap;         // 0x64
	QString                             m_fileName;                // 0x70
	QString                             m_displayName;             // 0x74
	QString                             m_titlePrefix;             // 0x78
	QString                             m_initializationScript;    // 0x7c
	bool                                m_bIsLocalDocument;        // 0x80
	QString                             m_AutoSaveName;            // 0x84
	bool                                m_IsAutoSaveLoad;          // 0x88
	bool                                m_RequiresSave;            // 0x89
	bool                                m_TestModeEnabled;         // 0x8a
	QMutex                              m_IOMutex;                 // 0x8c

	static int                          sIDEDocCount;
};
