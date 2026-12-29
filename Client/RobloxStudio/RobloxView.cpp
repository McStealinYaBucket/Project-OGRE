/* RobloxStudio/RobloxView.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxView.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "decomp.h"
#include "stdafx.h"
#include "RobloxView.h"

// Qt Headers
#include <QApplication>
#include <QCursor>
#include <QPixmapCache>
#include <QStringList>
#include <QMouseEvent>
#include <QEvent>

// Roblox Headers
#include "rbx/Tasks/Coordinator.h"
#include "rbx/CEvent.h"
#include "rbx/SystemUtil.h"
#include "Network/Players.h"
#include "Network/api.h"
#include "V8DataModel/Script.h"
//- #include "v8datamodel/BaseRenderJob.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Game.h"
#include "v8datamodel/UserController.h"
#include "v8datamodel/ContentProvider.h"
#include "v8datamodel/ToolMouseCommand.h"
#include "v8datamodel/UserInputService.h"
#include "v8datamodel/Decal.h"
#include "v8datamodel/GameBasicSettings.h"
#include "util/FileSystem.h"
#include "util/standardout.h"
#include "util/Profiling.h"
#include "util/ContentId.h"
#include "v8xml/XmlSerializer.h"
#include "v8xml/Serializer.h"
#include "GfxBase/ViewBase.h"
#include "GfxBase/RenderSettings.h"
#include "GfxBase/FrameRateManager.h"
#include "RenderSettingsItem.h"
#include "tool/ICancelableTool.h"
#include "AppDraw/Draw.h"

#ifdef _WIN32
    #include "LogManager.h"
#endif

#ifdef Q_WS_MAC
    #include "BreakpadCrashReporter.h"
#endif

// Roblox Studio Headers
#include "RobloxMainWindow.h"
#include "UserInput.h"
#include "UserInputUtil.h"
#include "ogrewidget.h"
#include "FunctionMarshaller.h"
#include "RobloxCustomWidgets.h"
#include "RenderStatsItem.h"
#include "StudioUtilities.h"
#include "RobloxSettings.h"
#include "UpdateUIManager.h"
#include "AuthoringSettings.h"
#include "QtUtilities.h"
#include "RobloxMouseConfig.h"
#include "RobloxTreeWidget.h"
#include "CommonInsertWidget.h"

#include "Util/RobloxGoogleAnalytics.h"
#include "RobloxDocManager.h"
#include "RobloxIDEDoc.h"

#include "rbx/Profiler.h"

LOGGROUP(HardwareMouse)
LOGGROUP(TaskSchedulerTiming)
LOGVARIABLE(RenderRequest, 0)

FASTFLAG(GoogleAnalyticsTrackingEnabled)
FASTFLAG(StudioSeparateActionByActivationMethod)
FASTFLAG(StudioRecordToolboxInsert)

FASTFLAGVARIABLE(DirectX11Enable, false)
FASTFLAG(UserBetterInertialScrolling)

FASTINTVARIABLE(StudioRightClickBuffer, 500)
FASTINTVARIABLE(StudioRightClickDelay, 150)
FASTINTVARIABLE(StudioRightClickMax, 700)

// should point to local file that is the default cursor for 3D window
static std::string defaultMouseCursorPath = "Textures/advCursor-default.png";

class RobloxView::RenderJobCyclic /*- : public RBX::BaseRenderJob */
{
	shared_ptr<RBX::DataModel> 					m_pDataModel;
	RobloxView                                 *m_pRbxView;
	QOgreWidget                                *m_pQOgreWidget;
	bool									    viewUpdateRequested;
	double									    m_timestamp;
	bool										isBusySkipRender;

public:
	RBX::CEvent									updateView;
	RBX::CEvent									viewUpdated;

	//- RenderJobCyclic(RobloxView *pRbxView, shared_ptr<RBX::DataModel> pDataModel, QOgreWidget* pQOgreWidget)
//- : RBX::BaseRenderJob( CRenderSettingsItem::singleton().getMinFrameRate(), CRenderSettingsItem::singleton().getMaxFrameRate(), pDataModel)
//- , m_pRbxView(pRbxView)
//- , m_pDataModel(pDataModel)
//- , m_pQOgreWidget(pQOgreWidget)
//- , viewUpdateRequested(false)
//- , updateView(false)
//- , viewUpdated(false)
//- , isBusySkipRender(false)
//- {
//- STUB(0x7d000086);
//- }

	~RenderJobCyclic()
	{
	}

	double getTimestamp() {
		return m_timestamp;
	}

	void setIsBusySkipRender(bool value)
	{
		isBusySkipRender = value;
	}

	bool ogreWidgetHasFocus()
	{
		return m_pQOgreWidget->hasApplicationFocus();
	}

	bool tryJobAgain()
	{
	STUB(0x7d000085);
	return bool();
}

	// Have to define to compile
//- virtual RBX::Time::Interval sleepTime(const Stats&)
//- {
//- STUB(0x7d000084);
//- return RBX::Time::Interval();
//- }

	//- virtual RBX::TaskScheduler::StepResult stepDataModelJob(const Stats&)
//- {
//- STUB(0x7d000083);
//- return RBX::TaskScheduler::StepResult();
//- }
};

//Job code has been taken from Client/Roblox/RobloxWnd.cpp
class RobloxView::RenderRequestJob : public RBX::DataModelJob
{
	RobloxView                                *m_pRbxView;
	boost::shared_ptr<RBX::Tasks::Coordinator> m_pSequence;
	shared_ptr<RBX::DataModel>                 m_pDataModel;
	QOgreWidget                               *m_pQOgreWidget;
	volatile bool                              m_bIsAwake;

	double m_timestamp;
	
public:
	RenderRequestJob(RobloxView *pRbxView, shared_ptr<RBX::DataModel> pDataModel, QOgreWidget* pQOgreWidget)
	: RBX::DataModelJob("RenderRequest", RBX::DataModelJob::Render, false, pDataModel, RBX::Time::Interval(0))
	, m_pRbxView(pRbxView)	
	, m_pDataModel(pDataModel)
	, m_pQOgreWidget(pQOgreWidget)
	, m_bIsAwake(false)
	{
	STUB(0x7d000082);
}
	
	~RenderRequestJob()
{
	STUB(0x7d000081);
}
	
	void wake()
	{
		m_bIsAwake = true;
		RBX::TaskScheduler::singleton().reschedule(shared_from_this());
	}
	
	virtual RBX::Time::Interval sleepTime(const Stats& stats)
	{
	STUB(0x7d000080);
	return RBX::Time::Interval();
}
	
	//- virtual Job::Error error(const Stats& stats)
//- {
//- if (m_bIsAwake)
//- return computeStandardError(stats, RBX::DataModel::throttleAt30Fps ? CRenderSettingsItem::singleton().getMinFrameRate() : 1000);
			
//- return Job::Error();
//- }

	double getTimestamp() {
		return m_timestamp;
	}
	
	virtual RBX::TaskScheduler::StepResult stepDataModelJob(const Stats&)
	{
		m_timestamp = RBX::Time::nowFastSec();

		m_bIsAwake = false;
		//do view update
		QApplication::postEvent(m_pQOgreWidget, new RobloxCustomEvent(OGRE_VIEW_UPDATE));	

		return RBX::TaskScheduler::Stepped;
	}
	
};

class RobloxView::RenderJob : public RBX::DataModelJob
{
	boost::weak_ptr<RBX::DataModel> m_pDataModel;
	RBX::Time                       m_LastRenderTime;
	volatile bool                   m_bIsAwake;
	
public:	
	RenderJob(RobloxView *, shared_ptr<RBX::DataModel> pDataModel)
	: RBX::DataModelJob("Render", RBX::DataModelJob::Render, false, pDataModel, RBX::Time::Interval(.02))
	, m_pDataModel(pDataModel)
	, m_bIsAwake(false)
	, updateView(false)
	, viewUpdated(false)
	{
	STUB(0x7d00007f);
}

	RBX::CEvent updateView;
	RBX::CEvent viewUpdated;
	
	void wake()
	{
		m_bIsAwake = true;
		RBX::TaskScheduler::singleton().reschedule(shared_from_this());
	}
	
	RBX::Time::Interval timeSinceLastRender() const
	{
		return RBX::Time::now<RBX::Time::Fast>() - m_LastRenderTime;
	}
	
	virtual RBX::Time::Interval sleepTime(const Stats&)
	{
		return m_bIsAwake ? RBX::Time::Interval(0) : RBX::Time::Interval::max();
	}
	
	virtual Job::Error error(const Stats& stats)
	{
	STUB(0x7d00007e);
	return Job::Error();
}
	
	virtual RBX::TaskScheduler::StepResult stepDataModelJob(const Stats&)
	{
        m_LastRenderTime = RBX::Time::now<RBX::Time::Fast>();
        
		shared_ptr<RBX::DataModel> pDataModel(m_pDataModel.lock());
		if (!pDataModel)
			return RBX::TaskScheduler::Done;
		
		RBX::DataModel::scoped_write_request request(pDataModel.get());
		m_bIsAwake = false;
		
		//start view update
		updateView.Set();

		//wait till view is updated
		viewUpdated.Wait();

		return RBX::TaskScheduler::Stepped;
	}
};

class RobloxView::WrapMouseJob : public RBX::DataModelJob
{
	RobloxView      *m_pRbxView;
	RBX::DataModel  *m_pDataModel;

public:
	WrapMouseJob(RobloxView* pRbxView, shared_ptr<RBX::DataModel> pDataModel)
	: RBX::DataModelJob("WrapMouse", RBX::DataModelJob::Write, true, pDataModel, RBX::Time::Interval(0))
	, m_pRbxView(pRbxView)
	, m_pDataModel(pDataModel.get())
	{
	STUB(0x7d00007d);
}
	
	virtual RBX::Time::Interval sleepTime(const Stats& stats)
	{
		return computeStandardSleepTime(stats, 60);
	}
	
	virtual Job::Error error(const Stats& stats)
	{
		Job::Error result = computeStandardError(stats, 60);
		return result;
	}
	
	virtual RBX::TaskScheduler::StepResult stepDataModelJob(const Stats&)
	{
		RBX::DataModel::scoped_write_request request(m_pDataModel);

		if(m_pRbxView)
			m_pRbxView->processWrapMouse();

		return RBX::TaskScheduler::Stepped;
	}
	
};

static RBX::ViewBase* createGameWindow(QOgreWidget *pQtWrapperWindow);

// Partial: the render request, render and wrap mouse jobs the constructor starts last (from 0x004f65bb) are not
// written, so nothing draws yet.
// STUB: STUDIO 0x004f6320
RobloxView::RobloxView(QOgreWidget *pQtWrapperWidget, boost::shared_ptr<RBX::Game> game)
	: m_pDataModel(game->getDataModel())
	, m_pMarshaller(NULL)
	, m_pQtWrapperWidget(pQtWrapperWidget)
	, m_bIgnoreCursorChange(false)
	, m_rightClickContextAllowed(true)
	, m_rightClickMenuPending(false)
	, m_mouseCursorHidden(false)
	, m_Width(0)
	, m_Height(0)
	, m_hoverOverLastTime(RBX::Time::nowFast())
	, m_hoverOverAccum(0)
	, m_DataModelHashNeeded(true)
	, m_updateViewStepId(0)
{
	RBX::Log::current()->writeEntry(RBX::Log::Information, "		RobloxView::RobloxView - start");

	RBX::Log::current()->writeEntry(RBX::Log::Information, "			CreateGameWindow");
	m_pViewBase.reset(createGameWindow(m_pQtWrapperWidget));

	RBX::Log::current()->writeEntry(RBX::Log::Information, "			UserInput");
	m_pUserInput.reset(new UserInput(this, game->getDataModel()));

	RBX::Log::current()->writeEntry(RBX::Log::Information, "			Marshaller");
	m_pMarshaller = RBX::FunctionMarshaller::GetWindow();

	RBX::Log::current()->writeEntry(RBX::Log::Information, "			ProfilingSection");
	m_profilingSection.reset(new RBX::Profiling::CodeProfiler("Render"));

	m_pQtWrapperWidget->setRobloxView(this);
	setBounds(m_pQtWrapperWidget->width(), m_pQtWrapperWidget->height());

	RBX::Log::current()->writeEntry(RBX::Log::Information, "			BindToWorkspace");
	bindToWorkspace();
}
											 
RobloxView::~RobloxView(void)
{
	STUB(0x7d00007b);
}

void RobloxView::onEvent_playerAdded(shared_ptr<RBX::Instance> playerAdded)
{
	if( RBX::Network::Player* localPlayer = RBX::Network::Players::findLocalPlayer(m_pDataModel.get()) )
		if( RBX::Network::Player* thePlayerAdded = RBX::Instance::fastDynamicCast<RBX::Network::Player>(playerAdded.get()) )
			if(localPlayer == thePlayerAdded)
				buildGui(true);
}

void RobloxView::bindToWorkspace()
{
	STUB(0x7d00007a);
}

void RobloxView::buildGui(bool buildInGameGui)
{
	if(m_pViewBase)
		m_pViewBase->buildGui(buildInGameGui);
}

void RobloxView::configureStats()
{
	STUB(0x7d000079);
}

void RobloxView::setBounds(unsigned int width, unsigned int height)
{
	m_Width = width; m_Height = height;
	if (m_pViewBase)
		m_pViewBase->onResize(width, height);
}

//- void RobloxView::handleMouse(RBX::InputObject::UserInputType event,
//- RBX::InputObject::UserInputState state,
//- int x, int y,
//- RBX::ModCode modifiers)
//- {
//- STUB(0x7d000078);
//- }

//- void RobloxView::handleKey(RBX::InputObject::UserInputType event,
//- RBX::InputObject::UserInputState state,
//- RBX::KeyCode keyCode,
//- RBX::ModCode modifiers,
//- const char keyWithModifier,
//- bool processed)
//- {
//- STUB(0x7d000077);
//- }

void RobloxView::handleFocus(bool focus)
{
	STUB(0x7d000076);
}

void RobloxView::resetKeyState()
{
	if (m_pUserInput)
		m_pUserInput->resetKeyState();
}

void RobloxView::handleMouseInside(bool inside)
{
	if (!m_pUserInput)
		return;

	if (inside)
	{
		m_pUserInput->onMouseInside();
		getCursorPos(&m_previousCursorPos);

		// need to immediately set cursor to what the game has
		m_bIgnoreCursorChange = false;
		setCursorImage();
	}
	else 
	{
		// should unload any cursors we added (Qt keeps a stack of cursor changes otherwise, also some platforms need this to properly set mouse icons)
		m_pQtWrapperWidget->unsetCursor();
		m_bIgnoreCursorChange = false;

		m_pUserInput->onMouseLeave();
	}
}

void RobloxView::handleTextBoxGainFocus()
{
    m_pQtWrapperWidget->setLuaTextBoxHasFocus(true);
}

void RobloxView::handleTextBoxReleaseFocus()
{
    m_pQtWrapperWidget->setLuaTextBoxHasFocus(false);
}

void RobloxView::handleMouseIconEnabledEvent(bool iconEnabled)
{
	m_mouseCursorHidden = !iconEnabled;

	if (m_mouseCursorHidden)
	{
		m_pQtWrapperWidget->unsetCursor();
		m_pQtWrapperWidget->setCursor(Qt::BlankCursor);
	}
	else
	{
		handleMouseCursorChange();
	}
}

void RobloxView::handleMouseCursorChange()
{
	if (!m_bIgnoreCursorChange && m_pUserInput)	
		setCursorImage();
}

void RobloxView::handleScrollWheel(float delta, int x, int y)
{
	STUB(0x7d000075);
}

shared_ptr<const RBX::Instances> RobloxView::handleDropOperation(const QString& url, int x, int y, bool &mouseCommandInvoked)
{
	if (!m_pDataModel)
		throw std::runtime_error("Can't insert at this time");

	shared_ptr<RBX::Instances> instances(new RBX::Instances());
	
	try
	{
		RBX::ContentProvider* cp = NULL;
		{
			RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);
			cp = m_pDataModel.get()->create<RBX::ContentProvider>();
		}

		RBXASSERT(cp);

		// load instances in a different thread
		bool hasError = false;

		RBX::ContentId contentId(url.toStdString());

		UpdateUIManager::Instance().waitForLongProcess("Inserting...", 
			boost::bind(&RobloxView::loadContent, this, shared_from(cp), contentId, 
			boost::ref(*instances), boost::ref(hasError)));

		

		if (hasError || instances->size() < 1)
			throw std::runtime_error("Dragged object cannot be inserted.");

		RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);
		RBX::LuaSourceContainer::blockingLoadLinkedScriptsForInstances(cp, *instances);

        if (FFlag::GoogleAnalyticsTrackingEnabled)
        {
            // Get the assetID from the url and use it as the event label.
            QStringList urlSplit = url.split("?id=");
            if (!urlSplit.empty())
            {
                QString assetID = urlSplit.last();
				RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ACTION, "Insert", assetID.toStdString().c_str());
            }
        }

		RBX::InsertMode insertMode = RBX::INSERT_TO_3D_VIEW;
		if ((instances->size() == 1) && RBX::Instance::fastSharedDynamicCast<RBX::Decal>(instances->at(0)))
		{
			RBX::Selection* sel = RBX::ServiceProvider::create<RBX::Selection>(m_pDataModel->getWorkspace());
			if ((sel->size() == 1) && RBX::Instance::fastSharedDynamicCast<RBX::PartInstance>(sel->front()))
				insertMode = RBX::INSERT_TO_TREE;
		}

		insertInstances(x, y, *instances, mouseCommandInvoked, insertMode);
	}
	// Catch any invalid asset url being dragged into Roblox Ogre Widget, this can come from different application
	catch (std::exception const& e) 
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
	}

	return instances;
}

void RobloxView::handleDropOperation(boost::shared_ptr<RBX::Instance> pInstanceToInsert, int x,  int y, bool &mouseCommandInvoked)
{
	if (!m_pDataModel || !pInstanceToInsert)
		return;
	
	try
	{
		shared_ptr<RBX::Instance> pClonedObjectToInsert = pInstanceToInsert->clone(RBX::EngineCreator);
		if (!pClonedObjectToInsert)
			return;
		
		RBX::Instances instances;
		instances.push_back(pClonedObjectToInsert);

		RBX::InsertMode insertMode = RBX::INSERT_TO_3D_VIEW;
		if (RBX::Instance::fastDynamicCast<RBX::Decal>(pClonedObjectToInsert.get()) != NULL)
			insertMode = RBX::INSERT_TO_TREE;
		insertInstances(x, y, instances, mouseCommandInvoked, insertMode);
	}
	
	catch (std::exception const& e) 
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
	}
}

void RobloxView::cancelDropOperation(bool resetMouseCommand)
{
	RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);

	std::for_each(m_DraggedItems.begin(), 
				  m_DraggedItems.end(), 
				  boost::bind(&RBX::Instance::setParent, _1, (RBX::Instance*) NULL));
	m_DraggedItems.clear();
	
	if (resetMouseCommand)	
	{
		RBX::MouseCommand* pCurrentMouseCommand = m_pDataModel->getWorkspace()->getCurrentMouseCommand();
		RBX::ICancelableTool* pCancelableTool = NULL;
					
		if((pCurrentMouseCommand != NULL) && (pCancelableTool = dynamic_cast<RBX::ICancelableTool*>(pCurrentMouseCommand)))
			m_pDataModel->getWorkspace()->setMouseCommand(pCancelableTool->onCancelOperation());
	}
}

void RobloxView::insertInstances(int x, int y, const RBX::Instances &instances, bool &mouseCommandInvoked, RBX::InsertMode insertMode)
{
	STUB(0x7d0000f6);
}

void RobloxView::loadContent(boost::shared_ptr<RBX::ContentProvider> cp, RBX::ContentId contentId, RBX::Instances& instances, bool& hasError)
{
	STUB(0x7d0000f5);
}

void RobloxView::processWrapMouse()
{
	STUB(0x7d0000f4);
}

void RobloxView::getCursorPos(G3D::Vector2 *pPos)
{
	if (!m_pQtWrapperWidget || !pPos)
		return;

	//map global position to local widget
	QPoint viewPos  = QCursor::pos();
	QPoint localPos = m_pQtWrapperWidget->mapFromGlobal(viewPos);

	//now get the position
	pPos->x = localPos.x();
	pPos->y = localPos.y();
}

void RobloxView::setDefaultCursorImage()
{
    if ( !RBX::MouseCommand::isAdvArrowToolEnabled() )
    {
        m_pQtWrapperWidget->setCursor(Qt::BlankCursor);
        return;
    }

	m_pQtWrapperWidget->setCursor(Qt::ArrowCursor);
}

bool RobloxView::setCursorImageInternal_deprecated(const std::string fileName)
{
    if ( !RBX::MouseCommand::isAdvArrowToolEnabled() )
    {
        m_pQtWrapperWidget->setCursor(Qt::BlankCursor);
        return true;
    }
     
	QString qs = fileName.c_str();
	QPixmap pix;
    if ( !QPixmapCache::find(qs,&pix) )
    {
        pix.load(qs);
        QPixmapCache::insert(qs,pix);
    }

	if(!pix.isNull()) // we have a valid image file, lets set the cursor
		m_pQtWrapperWidget->setCursor(QCursor(pix));

	return !pix.isNull();
}

bool RobloxView::setCursorImageInternal(const RBX::ContentId& contentId, shared_ptr<const std::string> imageContent)
{
	if ( !RBX::MouseCommand::isAdvArrowToolEnabled() )
    {
        m_pQtWrapperWidget->setCursor(Qt::BlankCursor);
        return true;
    }
     
	QString qs = contentId.toString().c_str();
	QPixmap pix;
    if ( !QPixmapCache::find(qs,&pix) )
    {
		QImage image;
		image.loadFromData((uchar*)imageContent->c_str(), imageContent->size());
		pix = QPixmap::fromImage(image);
		QPixmapCache::insert(qs, pix);
    }

	if(!pix.isNull()) // we have a valid image file, lets set the cursor
		m_pQtWrapperWidget->setCursor(QCursor(pix));

	return !pix.isNull();
}

void RobloxView::setCursorImage(bool forceShowCursor)
{
	if (!m_pQtWrapperWidget)
		return;

	if (m_mouseCursorHidden && !forceShowCursor)
	{
		m_pQtWrapperWidget->setCursor(Qt::BlankCursor);
		return;
	}

	RBX::ContentId cursorContent = m_pUserInput->getCurrentCursorId();

	if (cursorContent.toString().empty())
	{
		if (RBX::Network::Players::findLocalPlayer(m_pDataModel.get()) != NULL)
		{
			RBX::ToolMouseCommand* pToolMouseCommand = dynamic_cast<RBX::ToolMouseCommand*>(m_pDataModel->getWorkspace()->getCurrentMouseCommand());
			if (pToolMouseCommand != NULL)
				cursorContent = RBX::ContentId::fromAssets("Textures/ArrowCursor.png");
		}
		else
		{
			setDefaultCursorImage();
			return;
		}
	}

	bool cursorIsSet = false;

	// first, unload our current cursor (we are guaranteed to set this later)
	m_pQtWrapperWidget->unsetCursor();

	// If we want the default cursor just set with Qt arrow cursor...
	if (!cursorContent.toString().compare("rbxasset://" + defaultMouseCursorPath))
	{
		setDefaultCursorImage();
		cursorIsSet = true;
	}
	else
	{
		if (m_pDataModel)
		{
			if (RBX::DataModel* dm = m_pDataModel.get())
			{
				shared_ptr<const std::string> imageContent;
				try
				{
					imageContent = RBX::ServiceProvider::create<RBX::ContentProvider>(dm)->requestContentString(
						cursorContent, RBX::ContentProvider::PRIORITY_MFC);
				}
				catch (const std::exception& e)
				{
					FASTLOG2(FLog::HardwareMouse, "RobloxView::setCursorImage failed to load cursorContent %s because %s", cursorContent.c_str(), e.what());

					// cursor load failed (either from web or local asset)
					// make sure we still set cursor to something
					setDefaultCursorImage();
					return;
				}

				if (!imageContent || imageContent->empty() ||
					!setCursorImageInternal(cursorContent, imageContent))
				{
					setDefaultCursorImage();
				}
	
				cursorIsSet = true;
			}
		}
	}

	if (!cursorIsSet)
		setDefaultCursorImage();
}

void RobloxView::setCursorPos(G3D::Vector2 *pPos, bool isLMB, bool force, bool updatePos)
{
	if (!m_pQtWrapperWidget || !pPos || !isValidCursorPos(pPos, isLMB, force))
		return;

    // need to set previous position before the call to setPos.
    // otherwise we'll send an extra delta that we don't want.
	if (updatePos)
		m_previousCursorPos = *pPos;

	//map local to global
	QPoint localPos(pPos->x, pPos->y);
	QPoint globalPos = m_pQtWrapperWidget->mapToGlobal(localPos);

	//now set the position
	QCursor::setPos(globalPos);
}

bool RobloxView::hasApplicationFocus()
{
	if (m_pQtWrapperWidget)
		return m_pQtWrapperWidget->hasApplicationFocus();
	return false;
}

bool RobloxView::isValidCursorPos(G3D::Vector2 *pPos, bool isLMB, bool force)
{
	if (force)
		return true;
 
	if (isLMB)
	{		 
		QPoint cursorPos = m_pQtWrapperWidget->mapFromGlobal(QCursor::pos());		
		return !m_pQtWrapperWidget->rect().contains(QPoint(cursorPos.x(), cursorPos.y()), true);
	}

	return (m_mousePressedPos == *pPos);
}

void RobloxView::requestUpdateView()
{ 
	if (m_pRenderRequestJob && !(RbxViewCyclicFlagsEnabled()))
	{
		m_pRenderRequestJob->wake(); 
}
}

void RobloxView::doRender(const double timeStamp)
{
    m_pViewBase->renderPrepare(this);
}

void RobloxView::updateView()
{
	STUB(0x7d0000f3);
}

/**
 * Updates the hover over color and updates the selection color.
 *  If hover over animation is enabled, the hover over color will be changed.
 */
void RobloxView::updateHoverOver()
{
    // adjust the hover over and select colors
    G3D::Color4 hoverOverColor = AuthoringSettings::singleton().hoverOverColor;
    G3D::Color4 selectColor = AuthoringSettings::singleton().selectColor;

	// animation time
    const RBX::Time currentTime = RBX::Time::nowFast();
    const double deltaTime = (currentTime - m_hoverOverLastTime).msec();
    m_hoverOverAccum += deltaTime;

	// determine length of cycle
    int animateTime;
    switch ( AuthoringSettings::singleton().hoverAnimateSpeed )
    {
        case AuthoringSettings::VerySlow:
            animateTime = 2000;             // 2 seconds
            break;
        case AuthoringSettings::Slow:
            animateTime = 1000;             // 1 seconds
            break;
        default:
        case AuthoringSettings::Medium:
            animateTime = 500;              // 1/2 second
            break;
        case AuthoringSettings::Fast:
            animateTime = 250;              // 1/4 second
            break;
        case AuthoringSettings::VeryFast:
            animateTime = 100;              // 1/10 second
            break;
    }

	// adjust time accumulator to a reasonable value
    while ( m_hoverOverAccum > animateTime * 2 )
        m_hoverOverAccum -= animateTime * 2;
    m_hoverOverLastTime = currentTime;

	// adjust colors based on animation time
    if ( AuthoringSettings::singleton().animateHoverOver )
    {
        if ( m_hoverOverAccum < animateTime )
        {
            hoverOverColor = selectColor.lerp(
                hoverOverColor,
                m_hoverOverAccum / animateTime );
        }
        else
        {
            hoverOverColor = hoverOverColor.lerp(
                selectColor,
                (m_hoverOverAccum - animateTime) / animateTime );
        } 
    }
    
	// set new colors
    RBX::Draw::setSelectColor(selectColor);
    RBX::Draw::setHoverOverColor(hoverOverColor);
}

// IMetric 
double RobloxView::getMetricValue(const std::string& metric) const
{
	STUB(0x7d0000f2);
	return double();
}

std::string RobloxView::getMetric(const std::string& metric) const
{
	STUB(0x7d0000f1);
	return std::string();
}

void RobloxView::handleContextMenu()
{
    m_rightClickMenuPending = false;
    if(!m_rightClickContextAllowed)
        return;

    int x = m_rightClickPosition.x();
    int y = m_rightClickPosition.y();

    handleContextMenu(x, y);
}

/**
 * Displays a context menu at a given screen location.
 *  If nothing is selected, a left click will be simulated in order to attempt to select
 *  an object under the cursor.
 */
void RobloxView::handleContextMenu(int x, int y)
{
	STUB(0x7d0000f0);
}

bool RobloxView::rightClickContextMenuAllowed()
{
	STUB(0x7d0000ef);
	return bool();
}

/**
 * Callback for user clicking on insert part in context menu menu.
 */
void RobloxView::onInsertPart()
{
    InsertObjectWidget::InsertObject("Part",m_pDataModel, InsertObjectWidget::InsertMode_ContextMenu, &m_rightClickPosition);
	
}

/**
 * Callback for user clicking on insert basic object in context menu sub menu.
 */
void RobloxView::onInsertObject()
{
    QAction* action = static_cast<QAction*>(sender());
    QString className = action->text();
    InsertObjectWidget::InsertObject(className,m_pDataModel, InsertObjectWidget::InsertMode_ContextMenu, &m_rightClickPosition);
	
	
}

bool RobloxView::eventFilter(QObject * watched, QEvent * evt)
{
	STUB(0x7d0000ee);
	return bool();
}

bool RobloxView::RbxViewCyclicFlagsEnabled()
{
	STUB(0x7d0000ed);
	return bool();
}

static RBX::ViewBase* createGameWindow(QOgreWidget *pQtWrapperWindow)
{
	STUB(0x7d0000ec);
	return 0;
}

void RobloxMainWindow::onScriptInputReturnPressed()
{
	STUB(0x7e000002);
}
