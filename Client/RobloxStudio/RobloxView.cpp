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
#include "V8DataModel/OverlayDataModel.h"
#include "V8DataModel/RootInstance.h"
#include "Network/Client.h"
#include "v8xml/TextXmlParser.h"
#include "v8xml/SerializerV2.h"
#include "rbx/TaskScheduler.h"

LOGGROUP(HardwareMouse)
LOGGROUP(TaskSchedulerTiming)
LOGVARIABLE(RenderRequest, 0)

FASTFLAG(GoogleAnalyticsTrackingEnabled)
FASTFLAG(StudioSeparateActionByActivationMethod)
FASTFLAG(StudioRecordToolboxInsert)

FASTFLAGVARIABLE(DirectX11Enable, false)
FASTFLAG(QtHardwareMouse)
FASTFLAGVARIABLE(QtRightClickContextMenu, false)

bool g_studioAvatarMode = false;	// STUDIO 0x00fa500b, set by the "-avatar" command line option

static volatile bool s_renderingLinked = true;

// CRenderSettings' latched graphics mode (STUDIO 0x00f65698)
static RBX::CRenderSettings::GraphicsMode s_latchedGraphicsMode = RBX::CRenderSettings::UnknownGraphicsMode;

static inline RBX::CRenderSettings::GraphicsMode getLatchedGraphicsMode()
{
	if (s_latchedGraphicsMode == RBX::CRenderSettings::UnknownGraphicsMode)
		s_latchedGraphicsMode = CRenderSettingsItem::singleton().getGraphicsMode();
	return s_latchedGraphicsMode;
}
FASTFLAG(UserBetterInertialScrolling)

FASTINTVARIABLE(StudioRightClickBuffer, 500)
FASTINTVARIABLE(StudioRightClickDelay, 150)
FASTINTVARIABLE(StudioRightClickMax, 700)

// should point to local file that is the default cursor for 3D window
static std::string defaultMouseCursorPath = "Textures/advCursor-default.png";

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
		m_timestamp = RBX::Time::nowFastSec();

		// With isSynchronizedWithPhysics set (off by default) 2013 also puts this job and the physics job in one Tasks::Sequence.
}
	
	~RenderRequestJob()
	{
	}
	
	void wake()
	{
		m_bIsAwake = true;
		RBX::TaskScheduler::singleton().reschedule(shared_from_this());
	}
	
	virtual RBX::Time::Interval sleepTime(const Stats& stats)
	{
		if (!m_bIsAwake)
			return RBX::Time::Interval::max();
		return computeStandardSleepTime(stats, 60);
	}
	
	virtual Job::Error error(const Stats& stats)
	{
		if (!m_bIsAwake)
			return Job::Error();
		return computeStandardError(stats, 60);
	}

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
		if (!m_bIsAwake)
			return Job::Error();
		return computeStandardError(stats, 60);
	}
	
	virtual RBX::TaskScheduler::StepResult stepDataModelJob(const Stats&)
	{
        m_LastRenderTime = RBX::Time::now<RBX::Time::Fast>();
        
		shared_ptr<RBX::DataModel> pDataModel(m_pDataModel.lock());
		if (!pDataModel)
			return RBX::TaskScheduler::Done;
		
		RBX::DataModel::scoped_read_request request(pDataModel.get());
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

// STUB: STUDIO 0x004f6320
RobloxView::RobloxView(QOgreWidget *pQtWrapperWidget, boost::shared_ptr<RBX::Game> game)
	: m_pDataModel(game->getDataModel())
	, m_pOverlayDataModel(game->getOverlayDataModel())
	, m_pMarshaller(NULL)
	, m_pQtWrapperWidget(pQtWrapperWidget)
	, m_Width(0)
	, m_Height(0)
	, m_hoverOverLastTime(RBX::Time::nowFast())
	, m_hoverOverAccum(0)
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

	if (m_pViewBase)	// NULL without a rendering library: the jobs would wait on a view for ever
	{
		RBX::Log::current()->writeEntry(RBX::Log::Information, "			RenderRequestJob");
		m_pRenderRequestJob.reset(new RenderRequestJob(this, m_pDataModel, m_pQtWrapperWidget));

		RBX::Log::current()->writeEntry(RBX::Log::Information, "			RenderJob");
		m_pRenderJob.reset(new RenderJob(this, m_pDataModel));

		RBX::Log::current()->writeEntry(RBX::Log::Information, "			WrapMouseJob");
		m_pWrapMouseJob.reset(new WrapMouseJob(this, m_pDataModel));

		RBX::Log::current()->writeEntry(RBX::Log::Information, "			ConfigureStats");
		configureStats();

		RBX::TaskScheduler::singleton().add(m_pRenderJob);
		RBX::TaskScheduler::singleton().add(m_pRenderRequestJob);
		RBX::TaskScheduler::singleton().add(m_pWrapMouseJob);
	}

	m_cursorIdChangedConnection = m_pUserInput->cursorIdChangedSignal.connect(boost::bind(&RobloxView::handleMouseCursorChange, this));
}

// STUB: STUDIO 0x004f69e0
RobloxView::~RobloxView(void)
{
	if (m_renderStatsItem)
	{
		m_renderStatsItem->setParent(NULL);
		m_renderStatsItem.reset();
	}

	if (m_frameRateManagerStatsItem)
	{
		m_frameRateManagerStatsItem->setParent(NULL);
		m_frameRateManagerStatsItem.reset();
	}

	if (m_pRenderJob)
	{
		m_pRenderJob->viewUpdated.Set();
		RBX::TaskScheduler::singleton().removeBlocking(m_pRenderJob, boost::bind(&RBX::FunctionMarshaller::ProcessMessages, m_pMarshaller));
		m_pRenderJob.reset();
	}

	if (m_pRenderRequestJob)
	{
		RBX::TaskScheduler::singleton().removeBlocking(m_pRenderRequestJob, boost::bind(&RBX::FunctionMarshaller::ProcessMessages, m_pMarshaller));
		m_pRenderRequestJob.reset();
	}

	if (m_pWrapMouseJob)
	{
		RBX::TaskScheduler::singleton().removeBlocking(m_pWrapMouseJob, boost::bind(&RBX::FunctionMarshaller::ProcessMessages, m_pMarshaller));
		m_pWrapMouseJob.reset();
	}

	{
		RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);

		RBX::ServiceProvider::create<RBX::ControllerService>(m_pDataModel.get())->setHardwareDevice(NULL);

		if (m_pViewBase)	// NULL while no rendering library is linked
			m_pViewBase->bindWorkspace(boost::shared_ptr<RBX::DataModel>());

		m_cursorIdChangedConnection.disconnect();
		m_pUserInput.reset();
	}

	if (m_pViewBase)	// NULL while no rendering library is linked
		m_pViewBase->bindOverlayDataModel(boost::shared_ptr<RBX::OverlayDataModel>());

	RBX::FunctionMarshaller::ReleaseWindow(m_pMarshaller);

	m_pViewBase.reset();
}

// STUB: STUDIO 0x004f6f30
void RobloxView::onEvent_playerAdded(shared_ptr<RBX::Instance> playerAdded)
{
	if( RBX::Network::Player* localPlayer = RBX::Network::Players::findLocalPlayer(m_pDataModel.get()) )
		if( RBX::Network::Player* thePlayerAdded = RBX::Instance::fastDynamicCast<RBX::Network::Player>(playerAdded.get()) )
			if(localPlayer == thePlayerAdded)
				buildGui(true);
}

// STUB: STUDIO 0x004f7000
void RobloxView::bindToWorkspace()
{
	if (m_pOverlayDataModel)
	{
		RBXASSERT(m_pDataModel->currentThreadHasWriteLock() || m_pOverlayDataModel->currentThreadHasWriteLock());
	}
	else
	{
		RBXASSERT(m_pDataModel->currentThreadHasWriteLock());
	}

	if (m_pViewBase)	// NULL while no rendering library is linked
	{
		if (m_pOverlayDataModel)
			m_pViewBase->bindOverlayDataModel(m_pOverlayDataModel);

		m_pViewBase->bindWorkspace(m_pDataModel);
		m_pViewBase->buildGui(g_studioAvatarMode);
	}

	if (!g_studioAvatarMode)
	{
		if (RBX::Network::Players* players = RBX::ServiceProvider::create<RBX::Network::Players>(m_pDataModel.get()))
			players->onDemandWrite()->childAddedSignal.connect(boost::bind(&RobloxView::onEvent_playerAdded, this, _1));
	}

	RBX::ServiceProvider::create<RBX::ControllerService>(m_pDataModel.get())->setHardwareDevice(m_pUserInput.get());
}

void RobloxView::buildGui(bool buildInGameGui)
{
	if(m_pViewBase)
		m_pViewBase->buildGui(buildInGameGui);
}

void RobloxView::configureStats()
{
	RBX::Stats::StatsService* stats = RBX::ServiceProvider::create<RBX::Stats::StatsService>(m_pDataModel.get());

	m_renderStatsItem = RenderStatsItem::create(m_pViewBase->getRenderStats());
	m_renderStatsItem->setName("Render");
	m_renderStatsItem->setParent(stats);
	// 2013 then adds m_profilingSection's bucket and, given a frame rate manager, a "FrameRateManager" item.
}

void RobloxView::setBounds(unsigned int width, unsigned int height)
{
	m_Width = width; m_Height = height;
	if (m_pViewBase)
		m_pViewBase->onResize(width, height);
}

// STUB: STUDIO 0x004f7380
void RobloxView::handleMouse(int eventType, int x, int y, int modifiers)
{
	if (!m_pUserInput)
		return;

	switch (eventType)
	{
	case MouseRightDown:
		getCursorPos(&m_mousePressedPos);
		m_rightMouseDragged = false;
		m_rightMouseDown = true;
		m_pQtWrapperWidget->setCursor(Qt::BlankCursor);
		break;
	case MouseRightUp:
		m_rightMouseDown = false;
		setCursorImage(m_pUserInput->getCurrentCursorId());
		if (FFlag::QtRightClickContextMenu && (modifiers == 0 || modifiers == 0x100 || modifiers == 0x200) &&
			!m_rightMouseDragged && !m_pUserInput->areEditModeMovementKeysDown() && !g_studioAvatarMode)
		{
			handleContextMenu(x, y);
			return;
		}
		break;
	case MouseMove:
		{
			G3D::Vector2 position(x, y);
			G3D::Vector2 delta = position - m_previousCursorPos;
			x = delta.x;
			y = delta.y;
			m_previousCursorPos = position;
			m_rightMouseDragged = true;
		}
		break;
	}

	int messageType = 0;
	switch (eventType)
	{
	case MouseRightDown:	messageType = 1; break;
	case MouseRightUp:		messageType = 2; break;
	case MouseLeftDown:		messageType = 3; break;
	case MouseLeftUp:		messageType = 4; break;
	case MouseMove:			messageType = 5; break;
	case KeyDown:			messageType = 10; break;
	case KeyUp:				messageType = 11; break;
	}

	m_pUserInput->PostUserInputMessage(messageType, MAKEXYLPARAM(x, y), modifiers);
}

void RobloxView::handleKey(int eventType, int keyCode, int modifiers)
{
	if (m_pUserInput)
		m_pUserInput->PostUserInputMessage(eventType, modifiers, keyCode);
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

		if (FFlag::QtHardwareMouse)
		{
			// need to immediately set cursor to what the game has
			m_rightMouseDown = false;
			setCursorImage(m_pUserInput->getCurrentCursorId());
		}
	}
	else 
	{
		if (FFlag::QtHardwareMouse)
		{
			m_pQtWrapperWidget->unsetCursor();
			m_rightMouseDown = false;
		}

		m_pUserInput->onMouseLeave();
	}
}

// FUNCTION: STUDIO 0x004f7520
void RobloxView::handleMouseCursorChange()
{
	if (FFlag::QtHardwareMouse && !m_rightMouseDown && m_pUserInput)
		setCursorImage(m_pUserInput->getCurrentCursorId());
}

// FUNCTION: STUDIO 0x004f7560
void RobloxView::handleScrollWheel(float delta, int x, int y)
{
	if (m_pUserInput)
		m_pUserInput->PostUserInputMessage(delta > 0 ? 8 : 9, MAKEXYLPARAM(x, y), (unsigned int)delta);
}

// STUB: STUDIO 0x004f75d0
void RobloxView::handleDropOperation(const QString& url, bool &mouseCommandInvoked)
{
	if (!m_pDataModel || RBX::Network::Client::clientIsPresent(m_pDataModel.get()))
		throw std::runtime_error("Can't insert at this time");

	try
	{
		RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);

		std::auto_ptr<std::istream> content = RBX::ServiceProvider::create<RBX::ContentProvider>(m_pDataModel.get())->getContent(RBX::ContentId(url.toStdString()));

		RBX::Instances instances;
		{
			TextXmlParser machine(content->rdbuf());
			std::auto_ptr<XmlElement> root = machine.parse();

			SerializerV2 serializer;
			serializer.loadInstancesFromText(root.get(), instances);
		}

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

		insertInstances(instances, mouseCommandInvoked);
	}
	// Catch any invalid asset url being dragged into Roblox Ogre Widget, this can come from different application
	catch (std::exception const& e) 
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
	}
}

// STUB: STUDIO 0x004f78f0
void RobloxView::handleDropOperation(boost::shared_ptr<RBX::Instance> pInstanceToInsert, bool &mouseCommandInvoked)
{
	if (!m_pDataModel || !pInstanceToInsert || RBX::Network::Client::clientIsPresent(m_pDataModel.get()))
		return;
	
	try
	{
		shared_ptr<RBX::Instance> pClonedObjectToInsert = pInstanceToInsert->clone(RBX::EngineCreator);
		if (!pClonedObjectToInsert)
			return;
		
		RBX::Instances instances;
		instances.push_back(pClonedObjectToInsert);

		insertInstances(instances, mouseCommandInvoked);
	}
	
	catch (std::exception const& e) 
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
	}
}

// STUB: STUDIO 0x004f7a50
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

// STUB: STUDIO 0x004f7b80
void RobloxView::insertInstances(const RBX::Instances &instances, bool &mouseCommandInvoked)
{
	RBX::DataModel::LegacyLock lock(m_pDataModel, RBX::DataModelJob::Write);

	m_DraggedItems.clear();
	mouseCommandInvoked = false;

	RBX::Instances remaining;
	m_pDataModel->getWorkspace()->insertInstances(instances, m_pDataModel->getWorkspace(), RBX::INSERT_TO_3D_VIEW,
		RBX::SUPPRESS_PROMPTS, NULL, &remaining);

	if (!remaining.empty())
		mouseCommandInvoked = m_pDataModel->getWorkspace()->startPartDropDrag(remaining);

	for (size_t i = 0; i < instances.size(); ++i)
		m_DraggedItems.push_back(instances[i]);
}

void RobloxView::processWrapMouse()
{
	STUB(0x7d0000f4);
}

// FUNCTION: STUDIO 0x004f7d20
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

// STUB: STUDIO 0x004f7d60
void RobloxView::setDefaultCursorImage()
{
    if ( !RBX::MouseCommand::isAdvArrowToolEnabled() )
    {
        m_pQtWrapperWidget->setCursor(Qt::BlankCursor);
        return;
    }

	m_pQtWrapperWidget->setCursor(Qt::ArrowCursor);
}

// STUB: STUDIO 0x004f7e00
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

// STUB: STUDIO 0x004f7fa0
void RobloxView::setCursorImage(RBX::ContentId cursorContent)
{
	if (!m_pQtWrapperWidget)
		return;

	if (cursorContent.toString().empty())
	{
		if (RBX::Network::Players::findLocalPlayer(m_pDataModel.get()) != NULL)
		{
			if (dynamic_cast<RBX::ToolMouseCommand*>(m_pDataModel->getWorkspace()->getCurrentMouseCommand()))
				cursorContent = RBX::ContentId::fromAssets("Textures/ArrowCursor.png");
		}
		else
		{
			setDefaultCursorImage();
			return;
		}
	}

	// first, unload our current cursor (we are guaranteed to set this later)
	m_pQtWrapperWidget->unsetCursor();

	// If we want the default cursor just set with Qt arrow cursor...
	if (cursorContent.toString().compare("rbxasset://" + defaultMouseCursorPath) && m_pDataModel)
	{
		QImage image;
		std::string fileName;
		try
		{
			fileName = RBX::ServiceProvider::create<RBX::ContentProvider>(m_pDataModel.get())->getFile(cursorContent);

			if (!setCursorImageInternal_deprecated(fileName))
				setDefaultCursorImage();
		}
		catch (const std::exception& e)
		{
			FASTLOG2(FLog::HardwareMouse, "RobloxView::setCursorImage failed to load cursorContent %s because %s", cursorContent.c_str(), e.what());

			// cursor load failed (either from web or local asset)
			// make sure we still set cursor to something
			setDefaultCursorImage();
		}
	}
	else
		setDefaultCursorImage();
}

// STUB: STUDIO 0x004f81e0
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

// FUNCTION: STUDIO 0x004f8250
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
	if (m_pRenderRequestJob)
		m_pRenderRequestJob->wake();
}

void RobloxView::doRender(const double timeStamp)
{
    m_pViewBase->renderPrepare(this);
}

// STUB: STUDIO 0x004f8350
void RobloxView::updateView()
{
	m_pQtWrapperWidget->checkForMouseMove();

	if (!m_pRenderJob || !m_pRenderRequestJob)
		return;

	if (UpdateUIManager::Instance().getMainWindow().isMinimized() || !m_pQtWrapperWidget->isVisible())
	{
		m_pViewBase->skipFrame();
		return;
	}

	// The render job holds the data model while this thread prepares the frame.
	m_pRenderJob->wake();
	m_pRenderJob->updateView.Wait();

	bool released = false;
	try
	{
		updateHoverOver();
		m_pViewBase->startFrame();
		if (m_pViewBase->needsPreRender())
			m_pViewBase->preRender();

		const double timeStamp = m_pRenderRequestJob->getTimestamp();
		doRender(timeStamp);

		m_pRenderJob->viewUpdated.Set();
		released = true;

		m_pViewBase->renderPerform(timeStamp);
		m_pViewBase->getAndClearDoScreenshot();
		m_pViewBase->update();
	}
	catch (std::exception& e)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, e.what());
	}
	catch (...)
	{
		RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR, "Unknown exception occurred during view update");
	}

	if (!released)
		m_pRenderJob->viewUpdated.Set();
	m_pRenderRequestJob->wake();

	m_pQtWrapperWidget->checkForMouseMove();
}

/**
 * Updates the hover over color and updates the selection color.
 *  If hover over animation is enabled, the hover over color will be changed.
 */
// STUB: STUDIO 0x004f8680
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
// STUB: STUDIO 0x004f8840
double RobloxView::getMetricValue(const std::string& metric) const
{
	RBX::FrameRateManager* frm = m_pViewBase ? m_pViewBase->getFrameRateManager() : NULL;

	if (metric == "Video Memory")
		return RBX::SystemUtil::getVideoMemory();

	if (metric == "Render FPS")
		return m_pRenderJob ? m_pRenderJob->averageStepsPerSecond() : 0;

	if (metric == "Render Duty")
		return m_pRenderJob ? m_pRenderJob->averageDutyCycle() : 0;

	if (metric == "Render Nominal FPS")
		return frm ? 1000.0 / frm->GetFrameTimeAverage() : 0;

	if (m_pViewBase && (metric == "Delta Between Renders" || metric == "Ogre" || metric == "Total Render" ||
		metric == "Present Time" || metric == "GPU Delay"))
		return m_pViewBase->getMetricValue(metric);

	return 0;
}

// STUB: STUDIO 0x004f8980
std::string RobloxView::getMetric(const std::string& metric) const
{
	if (!m_pViewBase)
		return "No View";

	if (metric == "Graphics Mode")
		return RBX::Reflection::EnumDesc<RBX::CRenderSettings::GraphicsMode>::singleton().convertToString(getLatchedGraphicsMode());

	RBX::FrameRateManager* frm = m_pViewBase->getFrameRateManager();

	if (metric == "FRM")
		return frm && frm->IsBlockCullingEnabled() ? "On" : "Off";

	if (metric == "Anti-Aliasing")
		return frm && frm->getAntialiasingMode() == RBX::CRenderSettings::AntialiasingOn ? "On" : "Off";

	RBXASSERT(0);
	return "";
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
// STUB: STUDIO 0x004f8e80
void RobloxView::onInsertPart()
{
    InsertObjectWidget::InsertObject("Part",m_pDataModel, InsertObjectWidget::InsertMode_ContextMenu, &m_rightClickPosition);
	
}

/**
 * Callback for user clicking on insert basic object in context menu sub menu.
 */
// STUB: STUDIO 0x004f8f10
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

// STUB: STUDIO 0x004f8fb0
static RBX::ViewBase* createGameWindow(QOgreWidget *pQtWrapperWindow)
{
	if (!pQtWrapperWindow)
		return NULL;

	if (!s_renderingLinked)	// ViewBase::CreateView is unresolved: calling it would crash on opening a place
		return NULL;

	RBX::ViewBase::InitPluginModules();

	RBX::ViewBase* rbxView = NULL;
	std::vector<RBX::CRenderSettings::GraphicsMode> modes;

	RBX::CRenderSettings::GraphicsMode graphicsMode = getLatchedGraphicsMode();
	switch (graphicsMode)
	{
	case RBX::CRenderSettings::NoGraphics:
		break;
	case RBX::CRenderSettings::Direct3D9:
	case RBX::CRenderSettings::OpenGL:
		modes.push_back(graphicsMode);
		break;
	default:
		modes.push_back(RBX::CRenderSettings::Direct3D9);
		modes.push_back(RBX::CRenderSettings::OpenGL);
		break;
	}

	RBX::OSContext context;
	context.hWnd = pQtWrapperWindow->winId();
	context.width = 800;
	context.height = 600;

	bool success = false;
	size_t modei = 0;
	while (!success && modei < modes.size())
	{
		graphicsMode = modes[modei];
		try
		{
			rbxView = RBX::ViewBase::CreateView(graphicsMode, &context, &CRenderSettingsItem::singleton());
			success = true;
		}
		catch (std::exception& e)
		{
			RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING, "Mode %d failed: \"%s\"", graphicsMode, e.what());

			modei++;
			if (modei < modes.size())
				RBX::StandardOut::singleton()->printf(RBX::MESSAGE_WARNING, "Trying mode %d...", modes[modei]);
		}
	}

	if (!modes.empty() && !success)
	{
		RobloxSettings settings;
		settings.setValue("lastGFXMode", 0);
		throw std::runtime_error("Your graphics drivers seem to be too old for Roblox to use.\n\nVisit http://www.roblox.com/drivers for info on how to perform a driver upgrade.");
	}

	if (RBX::SystemUtil::getVideoMemory() < 0x1000000)
		throw CreatePopupException(QString("Roblox requires a graphics card with 16MB available memory.\nCurrent size is %1 MB, not all features will be available.")
			.arg(RBX::SystemUtil::getVideoMemory() >> 20, 0, 10, QChar(QLatin1Char(' '))));

	if (success && rbxView)
	{
		RobloxSettings settings;
		settings.setValue("lastGFXMode", graphicsMode);

		rbxView->initResources();
	}

	return rbxView;
}

void RobloxMainWindow::onScriptInputReturnPressed()
{
	STUB(0x7e000002);
}
