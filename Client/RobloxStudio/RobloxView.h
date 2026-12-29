/* RobloxStudio/RobloxView.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxView.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once
#include "rbx/Declarations.h"
#include "V8Tree/Instance.h"

//this will make sure that we can use qt with boost (else moc compiler errors)
#ifndef QT_NO_KEYWORDS
    #define QT_NO_KEYWORDS
#endif

// Standard C/C++ Headers
#include <exception>

// Qt Headers
#include <QObject>
#include <QString>
#include <QPoint>
#include <QDateTime>

// 3rd Party Headers
#include "G3D/Vector2.h"

// Roblox Headers
#include "util/KeyCode.h"
#include "util/IMetric.h"
#include "util/InsertMode.h"
#include "Util/UIEvent.h"
#include "v8tree/Instance.h"

// Purpose:
// Exception that means a popup should be created with the stored message.
class CreatePopupException : public std::exception
{
	public:
		CreatePopupException(const QString & message)
		{
			m_message = message;
		}

		virtual ~CreatePopupException() throw()
		{

		}

		QString m_message;
};


namespace RBX {
	class DataModel;
	class ViewBase;
	class FunctionMarshaller;
	class Game;
	class OverlayDataModel;
	class Instance;
    class ContentProvider;
	namespace Tasks {
		class Sequence;
	}
	namespace Profiling	{
		class CodeProfiler;
	}
}

class QOgreWidget;
class UserInput;
class RenderStatsItem;
class RobloxMainWindow;

class RobloxView : public QObject, public RBX::IMetric
{
    Q_OBJECT

public:

	// event types of handleMouse and handleKey (STUDIO 0x004f7380)
	enum InputEventType
	{
		MouseRightDown = 1,
		MouseRightUp = 2,
		MouseLeftDown = 3,
		MouseLeftUp = 4,
		MouseMove = 5,
		KeyDown = 10,
		KeyUp = 11
	};

	RobloxView(QOgreWidget *pQtWrapperWidget, boost::shared_ptr<RBX::Game> game);
    virtual ~RobloxView(void);
    
    void init();
	
	//event handling
	void handleMouse(int eventType, int x, int y, int modifiers);
	void handleKey(int eventType, int keyCode, int modifiers);

	void handleScrollWheel(float delta, int x, int y);
	void handleMouseInside(bool inside);

	// used to set our engine's key state back to all keys up (used when ogre window loses focus)
	void resetKeyState();

	// Handle the Drop from HTML Toolbox JavaScript to Ogre Widget
	void handleDropOperation(const QString& url, bool &mouseCommandInvoked);
	void handleDropOperation(boost::shared_ptr<RBX::Instance> pInstanceToInsert, bool &mouseCommandInvoked);
	void cancelDropOperation(bool resetMouseCommand);
	
	//view data handling
	void getCursorPos(G3D::Vector2 *pPos);
	void setCursorPos(G3D::Vector2 *pPos, bool isLMB, bool force = false, bool updatePos = true);

	void setCursorImage(RBX::ContentId cursorContent);

	bool hasApplicationFocus();

	void setBounds(unsigned int width, unsigned int height);
	unsigned int getWidth()  { return m_Width;  }
	unsigned int getHeight() { return m_Height; }

	//user input processing
	void processWrapMouse();
		
	//view update
	void requestUpdateView();
	void updateView();

	//IMetric override
	double getMetricValue(const std::string& metric) const;
	std::string getMetric(const std::string& metric) const;	

    void buildGui(bool buildInGameGui);
	void onEvent_playerAdded(shared_ptr<RBX::Instance> playerAdded);

	RBX::ViewBase* getViewBase() { return m_pViewBase.get(); }
    
    virtual bool eventFilter(QObject * watched, QEvent * evt);

	static bool RbxViewCyclicFlagsEnabled();

private Q_SLOTS:

    void onInsertPart();
    void onInsertObject();
    void handleContextMenu();
    
private:

	class WrapMouseJob;
	class RenderJob;
	class RenderRequestJob;

	void bindToWorkspace();
	void configureStats();
	bool isValidCursorPos(G3D::Vector2 *pPos, bool isLMB, bool force);

	bool setCursorImageInternal_deprecated(const std::string fileName);

	void setDefaultCursorImage();

	void insertInstances(const RBX::Instances &instances, bool &mouseCommandInvoked);

    bool rightClickContextMenuAllowed();

	void handleMouseCursorChange();
    void handleContextMenu(int x,int y);

    void updateHoverOver();

	void doRender(const double timeStamp);

	RBX::Instances                                      m_DraggedItems;
	
	boost::scoped_ptr<RBX::ViewBase>					m_pViewBase;
	boost::scoped_ptr<UserInput>						m_pUserInput;
	
	boost::shared_ptr<RBX::DataModel> const				m_pDataModel;
	boost::shared_ptr<RBX::OverlayDataModel> const		m_pOverlayDataModel;

	RBX::FunctionMarshaller								*m_pMarshaller;

	QOgreWidget											*m_pQtWrapperWidget;

	boost::shared_ptr<RenderJob>						m_pRenderJob;
	boost::shared_ptr<RenderRequestJob>					m_pRenderRequestJob;
	boost::shared_ptr<WrapMouseJob>						m_pWrapMouseJob;
	boost::shared_ptr<RenderStatsItem>					m_renderStatsItem;		// Used for displaying RenderStats in RBX::Stats
	boost::shared_ptr<RBX::Instance>					m_frameRateManagerStatsItem;	// 0x5c
	boost::scoped_ptr<RBX::Profiling::CodeProfiler>		m_profilingSection;

	rbx::signals::scoped_connection						m_cursorIdChangedConnection;	// 0x68

	G3D::Vector2										m_previousCursorPos;		// 0x6c
	G3D::Vector2										m_mousePressedPos;			// 0x74
	bool												m_rightMouseDown;			// 0x7c
	bool												m_rightMouseDragged;		// 0x7d
	
	unsigned int										m_Width;
	unsigned int										m_Height;

    RBX::Time                                           m_hoverOverLastTime;
    double                                              m_hoverOverAccum;

    QPoint                                              m_rightClickPosition;
    bool                                                m_rightClickContextAllowed;
    bool                                                m_rightClickMenuPending;

    QDateTime                                           m_lastRightClickBlockingEventDate;
    QDateTime                                           m_rightClickMouseDownDate;

};
