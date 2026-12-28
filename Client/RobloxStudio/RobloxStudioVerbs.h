/* RobloxStudio/RobloxStudioVerbs.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxStudioVerbs.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

// Qt Headers
#include <QProcess>
#include <QMutex>

// Roblox Headers
#include "v8tree/Verb.h"
#include "v8datamodel/Commands.h"
#include "MobileDevelopmentDeployer.h"

//Studio Headers
#include "RobloxIDEDoc.h"
#include "RobloxDocManager.h"
#include "PairRbxDeviceDialog.h"
#include "ManageEmulationDeviceDialog.h"
#include "ScriptPickerDialog.h"

namespace RBX {
	class Instance;
	class DataModel;
	class VideoControl;
	class ViewBase;
	class ChangeHistoryService;
	class LuaSourceContainer;
}

class RobloxMainWindow;
class WebDialog;
class IRobloxDoc;
class InsertAdvancedObjectDialog;


class GroupSelectionVerb : public RBX::EditSelectionVerb
{
private:
	typedef RBX::EditSelectionVerb Super;

public:
	GroupSelectionVerb(RBX::DataModel* dataModel);
	virtual bool isEnabled() const;
	virtual void doIt(RBX::IDataState* dataState);
};

class UngroupSelectionVerb : public RBX::EditSelectionVerb
{
private:
	typedef RBX::EditSelectionVerb Super;

public:
	UngroupSelectionVerb(RBX::DataModel* dataModel);
	virtual bool isEnabled() const;
	virtual void doIt(RBX::IDataState* dataState);
};

class UnionSelectionVerb;
















class NegateSelectionVerb;











class SeparateSelectionVerb;












class CutVerb : public RBX::DeleteSelectionVerb
{
public:
	CutVerb(RBX::DataModel* dataModel);
	virtual void doIt(RBX::IDataState* dataState);
};

class CopyVerb : public RBX::EditSelectionVerb
{
public:
	CopyVerb(RBX::DataModel* dataModel);
	virtual void doIt(RBX::IDataState* dataState);
};

class PasteVerb :public QObject, public RBX::Verb
{
	Q_OBJECT
public:
	PasteVerb(RBX::DataModel* dataModel, bool pasteInto);
	virtual bool isEnabled() const;
	virtual void doIt(RBX::IDataState* dataState);

private Q_SLOTS:
    void onClipboardModified();
	
private:
	void createInstancesFromClipboard(shared_ptr<RBX::Instances> items);
	void insertInstancesIntoParent(shared_ptr<RBX::Instances> items);
	void createInstancesFromClipboardDep(RBX::Instances& itemsToPaste);
	void insertInstancesIntoParentDep(RBX::Instances& itemsToPaste);
	
	bool isPasteInfoAvailable() const;

	RBX::DataModel *m_pDataModel;
	const bool      m_bPasteInto;
    bool            m_bIsPasteInfoAvailable;
};

class DuplicateSelectionVerb;







class UndoVerb: public RBX::Verb
{
public:
	UndoVerb(RBX::VerbContainer* pVerbContainer);
	void doIt(RBX::IDataState* dataState);

	virtual bool isChecked() const 
	{ return false; }

	virtual bool isEnabled() const;
	virtual std::string getText() const;
private:
	RBX::DataModel*                              m_pDataModel;
	boost::shared_ptr<RBX::ChangeHistoryService> m_pChangeHistory;
};

class RedoVerb: public RBX::Verb
{
public:
	RedoVerb(RBX::VerbContainer* pVerbContainer);
	void doIt(RBX::IDataState* dataState);

	virtual bool isChecked() const
	{ return false; }

	virtual bool isEnabled() const;
	virtual std::string getText() const;
private:
	RBX::DataModel*                              m_pDataModel;
	boost::shared_ptr<RBX::ChangeHistoryService> m_pChangeHistory;
};

class InsertModelVerb:public RBX::Verb
{
public:
	InsertModelVerb(RBX::VerbContainer* pVerbContainer, bool insertInto);
	void doIt(RBX::IDataState* dataState);

	virtual bool isChecked() const
	{ return false; }

	virtual bool isEnabled() const { return true; };

private:
	void insertModel();
	
private:
	RBX::DataModel *m_pDataModel;
	const bool      m_bInsertInto;
};

class SelectionSaveToFileVerb:public RBX::Verb
{
public:
	SelectionSaveToFileVerb(RBX::VerbContainer* pVerbContainer);

	virtual void doIt(RBX::IDataState* dataState);
	virtual bool isEnabled() const;
	
private:
	void saveToFile();
	std::auto_ptr<XmlElement> writeSelection();

	RBX::DataModel *m_pDataModel;
};

class PublishToRobloxAsVerb: public RBX::Verb
{
public:
	PublishToRobloxAsVerb(RBX::VerbContainer* pVerbContainer, RobloxMainWindow* mainWnd);
    virtual ~PublishToRobloxAsVerb();

	void doIt(RBX::IDataState* dataState);

	virtual bool isChecked() const
	{ return false; }

	virtual bool isEnabled() const;
	void initDialog();

	QDialog* getPublishDialog();
private:
	RBX::DataModel *m_pDataModel;
	RobloxMainWindow *m_pMainWindow;
	WebDialog *m_dlg;
};

class PublishToRobloxVerb : public RBX::Verb
{
public:
	PublishToRobloxVerb(RBX::VerbContainer* pVerbContainer, RobloxMainWindow* mainWnd);
	
	virtual void doIt(RBX::IDataState* dataState);
	virtual bool isChecked() const { return false; }
	virtual bool isEnabled() const;
	void onEventPublishingFinished();

private:

    void save(RBX::ContentId contentID,bool* outError,QString* outErrorTitle,QString* outErrorText);

	bool m_bIsPublishInProcess;
	RBX::DataModel *m_pDataModel;
	RobloxMainWindow *m_pMainWindow;
	QMutex publishingMutex;
};

class PublishSelectionToRobloxVerb: public RBX::Verb
{
public:
	PublishSelectionToRobloxVerb(RBX::VerbContainer* pVerbContainer, RobloxMainWindow* mainWnd);
    virtual ~PublishSelectionToRobloxVerb();

	void doIt(RBX::IDataState* dataState);
	
	virtual bool isChecked() const
	{ return false; }
	
	virtual bool isEnabled() const;
	
private:
	RBX::DataModel *m_pDataModel;
	RobloxMainWindow *m_pMainWindow;
	WebDialog* m_dlg;
};

class CreateNewLinkedSourceVerb;
















class PublishAsPluginVerb;














class LaunchInstancesVerb;



















class StartServerAndPlayerVerb;












class ServerPlayersStateInitVerb;








class CreatePluginVerb;











class PairRbxDevVerb;












class ManageEmulationDevVerb;












class AudioToggleVerb;












class AnalyzePhysicsToggleVerb;















class PlaySoloVerb: public RBX::Verb
{

public:
	PlaySoloVerb(RBX::VerbContainer* pVerbContainer);
	void doIt(RBX::IDataState* dataState);
	
	virtual bool isEnabled() const { return true; }
		
	
private:	
	RBX::DataModel *m_pDataModel;
};

class StartServerVerb: public RBX::Verb
{
	
public:
	StartServerVerb(RBX::VerbContainer* pVerbContainer);
	void doIt(RBX::IDataState* dataState);
	
	virtual bool isEnabled() const { return true; }
	
	
private:	
	RBX::DataModel *m_pDataModel;
};

class StartPlayerVerb: public RBX::Verb
{
	
public:
	StartPlayerVerb(RBX::VerbContainer* pVerbContainer);
	void doIt(RBX::IDataState* dataState);
	
	virtual bool isEnabled() const { return true; }
	
	
private:	
	RBX::DataModel *m_pDataModel;
};

class ToggleFullscreenVerb : public RBX::Verb
{
public:
	ToggleFullscreenVerb(RBX::VerbContainer* container);
	virtual void doIt(RBX::IDataState* dataState);
	virtual bool isEnabled() const;
};

class ShutdownClientVerb : public RBX::Verb
{
public:
	ShutdownClientVerb(RBX::VerbContainer* container, IRobloxDoc *pDoc);
	virtual void doIt(RBX::IDataState* dataState);
	
private:
	IRobloxDoc *m_pIDEDoc;
};

class ShutdownClientAndSaveVerb : public RBX::Verb
{
public:
	ShutdownClientAndSaveVerb(RBX::VerbContainer* container, IRobloxDoc* pDoc);
	virtual void doIt(RBX::IDataState* dataState);
	
private:
	IRobloxDoc* m_pIDEDoc;
};

class LeaveGameVerb : public RBX::Verb
{
public:
	LeaveGameVerb(RBX::VerbContainer* container, IRobloxDoc *pDoc);
	virtual void doIt(RBX::IDataState* dataState);
	
private:
	IRobloxDoc *m_pIDEDoc;
};



class ToggleAxisWidgetVerb : public RBX::Verb
{
public:
	ToggleAxisWidgetVerb(RBX::DataModel*);
	virtual void doIt(RBX::IDataState* dataState);
	virtual bool isEnabled() const  { return true; }
	virtual bool isChecked() const;
private:
	RBX::DataModel *m_pDataModel;
};

class Toggle3DGridVerb : public RBX::Verb
{
public:
	Toggle3DGridVerb(RBX::DataModel*);
	virtual void doIt(RBX::IDataState* dataState);
	virtual bool isEnabled() const;
	virtual bool isChecked() const;
private:
	RBX::DataModel *m_pDataModel;
};

class ToggleCollisionCheckVerb : public RBX::Verb
{
public:
	ToggleCollisionCheckVerb(RBX::DataModel*);
	virtual void doIt(RBX::IDataState* dataState);
	virtual bool isEnabled() const { return true; }
	virtual bool isChecked() const;
};

class ToggleLocalSpaceVerb;










class ScreenshotVerb : public QObject, public RBX::Verb
{
	Q_OBJECT
public:
	ScreenshotVerb(RBX::DataModel* pDataModel);

	virtual void doIt(RBX::IDataState*);
	virtual bool isEnabled() const;

	static void DoPostImage(shared_ptr<RBX::DataModel> spDataModel, const QString &fileName, const QString &seoStr);

	void reconnectScreenshotSignal();

private Q_SLOTS:
	void showPostImageWebDialog();
	void copyImageToClipboard();

private:
	void onScreenshotFinished(const std::string &filename);
	void onUploadSignal(bool finished);
	QString getSEOStr();


	static void PostImageFinished(std::string *pResponse, std::exception *pException, weak_ptr<RBX::DataModel> pWeakDataModel);
	static void showMessage(shared_ptr<RBX::DataModel> pWeakDataModel, const char* message);

	boost::shared_ptr<RBX::DataModel>  m_spDataModel;
	QString                            m_fileToUpload;
};

class InsertAdvancedObjectViewVerb;










class JointToolHelpDialogVerb;










class StudioMaterialVerb;











class StudioColorVerb;














class OpenToolBoxWithOptionsVerb;













class InsertBasicObjectVerb;











class JointCreationModeVerb;










#ifdef Q_WS_WIN32   // must be Q_WS_WIN32 so moc picks it up

class RecordToggleVerb:public QObject, public RBX::Verb
{
	Q_OBJECT
public:
	RecordToggleVerb(RBX::DataModel*, RBX::ViewBase* pViewGfx);
	~RecordToggleVerb();

	virtual bool isEnabled() const;
	virtual bool isChecked() const;
	virtual bool isSelected() const;
	virtual void doIt(RBX::IDataState* dataState);

	void startRecording();
	void stopRecording(bool showUploadDialog = true);
	bool isRecording() const;

private Q_SLOTS:
	void uploadVideo();

private:
	void action();

	boost::scoped_ptr<RBX::VideoControl> m_pVideoControl;
	boost::scoped_ptr<boost::thread>     m_helperThread;

	RBX::DataModel                      *m_pDataModel; 
	boost::function<void()>              m_job;

	RBX::CEvent                          m_jobWait;
	RBX::CEvent                          m_jobDone;
	RBX::CEvent                          m_threadDone;

	bool                                 m_bStop;
	bool                                 m_bIsBusy;
private Q_SLOTS:
	void recordingNotSupported();	// 2013 QMetaObject
};

//- class ExportSelectionVerb;class ExportPlaceVerb;class LaunchHelpForSelectionVerb;class DummyVerb;#endif






















































#endif
