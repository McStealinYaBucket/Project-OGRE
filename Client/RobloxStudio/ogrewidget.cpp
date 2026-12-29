/* RobloxStudio/ogrewidget.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * ogrewidget.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "decomp.h"
#include "stdafx.h"
#include "ogrewidget.h"
#include "rbx/TaskScheduler.h"

// Qt Headers
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QApplication>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QDropEvent>
#include <QUrl>
#include <QTimer>

// Roblox Headers
#include "FastLog.h"
#include "util/Http.h"

// Roblox Studio Headers
#include "RobloxSettings.h"
#include "RobloxCustomWidgets.h"
#include "CommonInsertWidget.h"
#include "RobloxMainWindow.h"
#include "UpdateUIManager.h"
#include "InsertObjectListWidgetItem.h"
#include "RobloxDocManager.h"
#include "RobloxIDEDoc.h"
#include "Util/UIEvent.h"

#include "Util/RobloxGoogleAnalytics.h"
//- #include "Util/PhysicalProperties.h"
#include "v8datamodel/Workspace.h"
#include "RobloxPluginHost.h"
#include "StudioUtilities.h"
#include "V8DataModel/InputObject.h"

LOGGROUP(TaskSchedulerTiming)
LOGGROUP(RenderRequest)
FASTFLAG(GoogleAnalyticsTrackingEnabled)
DYNAMIC_FASTFLAGVARIABLE(BackTabInputInStudio, false)
FASTFLAGVARIABLE(DontSwallowInputForStudioShortcuts, false)
DYNAMIC_FASTFLAG(MaterialPropertiesEnabled)
FASTFLAG(QtHardwareMouse)

static RBX::KeyCode keyCodeTOUIKeyCode(int keyCode);
static RBX::ModCode modifiersToUIModCode(int modifier);

// STUB: STUDIO 0x004e5730
QOgreWidget::QOgreWidget(const QString& name,QWidget *parent)
: QWidget(parent)
, m_pMouseMoveTimer(new QTimer(this))
, m_pRobloxView(NULL)
, m_bIgnoreEnterEvent(0)
, m_bIgnoreLeaveEvent(false)
, m_bUpdateInProgress(false)
, m_bMouseCommandInvoked(false)
, m_hasApplicationFocus(true)
{
    setObjectName(name);

	connect(m_pMouseMoveTimer, SIGNAL(timeout()), this, SLOT(checkForMouseMove()));

	//set default states
	setAttribute(Qt::WA_PaintOnScreen, true);
	setAttribute(Qt::WA_OpaquePaintEvent, true);
	setAttribute(Qt::WA_NoSystemBackground, true);

	setFocusPolicy(Qt::StrongFocus);
	setAutoFillBackground(true);
	setAcceptDrops(true);
	setMinimumSize(100, 100);
    setMaximumSize(1920,1200);
    setSizePolicy(QSizePolicy::Maximum,QSizePolicy::Maximum);
    setContextMenuPolicy(Qt::PreventContextMenu);
}

// FUNCTION: STUDIO 0x004e58b0
void QOgreWidget::setRobloxView(RobloxView *rbxView)
{	
	m_pRobloxView = rbxView;

	if (!m_pRobloxView)
		return;

	QPoint mousePos = mapFromGlobal(QCursor::pos());
	if (rect().contains(mousePos))
		enterEvent(NULL);
	else 
		leaveEvent(NULL);
}

// STUB: STUDIO 0x004e5910
void QOgreWidget::activate()
{
	qApp->installEventFilter(this);
    
    // reset bounds to force a resize if parent or size changed
	// Roblox view can already be destroyed in resetting case
	if(m_pRobloxView)
		m_pRobloxView->setBounds(width(),height());

}

void QOgreWidget::deActivate()
{
	qApp->removeEventFilter(this);
}

// FUNCTION: STUDIO 0x004e5960
bool QOgreWidget::eventFilter(QObject * watched, QEvent * evt)
{
	QEvent::Type eventType = evt->type();

	if (eventType == QEvent::ApplicationActivate)
		m_hasApplicationFocus = true;
	else if (eventType == QEvent::ApplicationDeactivate)
		m_hasApplicationFocus = false;

	// whenever popup widgets are shown, QOgreWidget receives only enter and leave event but no mouse move event
	// so, do not handle enter/leave event in all such cases
	// e.g Color Picker Widget which comes up from the Properties Window
	if ((watched != this ) && watched->isWidgetType() && (static_cast<QWidget *>(watched)->windowFlags() & Qt::Popup) == Qt::Popup)
	{
		// In case of Floating Dock Widget, do not show ArrowCursor when the mouse is over Ogre Window
		if(watched->inherits("QDockWidget")) 
			return QWidget::eventFilter(watched, evt);

		if (eventType == QEvent::Show)
		{
			m_bIgnoreEnterEvent++;
		}
		else if (eventType == QEvent::Hide)
		{		
			--m_bIgnoreEnterEvent;
			if (!m_bIgnoreEnterEvent)
			{
				QPoint mousePos = mapFromGlobal(QCursor::pos());
				if (rect().contains(mousePos))
					enterEvent(NULL);
			}	
		}
	}

	// This is needed for Modal Dialog Show/Hide on Mac	
#ifdef Q_WS_MAC
	if ( eventType == QEvent::ActivationChange || eventType == QEvent::FocusIn || eventType == QEvent::FocusOut )
	{
		if (rect().contains(mapFromGlobal(QCursor::pos())))
			isActiveWindow() ? enterEvent(NULL) : leaveEvent(NULL);
	}
	else if (eventType == QEvent::Hide && watched->inherits("QDialog"))
	{
		if (rect().contains(mapFromGlobal(QCursor::pos())) && isActiveWindow())
			m_bIgnoreLeaveEvent = true;
	}
#else
	if( eventType == QEvent::ActivationChange ) 
	{
		if (rect().contains(mapFromGlobal(QCursor::pos())))
			isActiveWindow() ? enterEvent(NULL) : leaveEvent(NULL);
	}
#endif

	return QWidget::eventFilter(watched, evt);
}

// FUNCTION: STUDIO 0x004e5ab0
bool QOgreWidget::event(QEvent * evt)
{
	if ((evt->type() != OGRE_VIEW_UPDATE) || !m_pRobloxView)
		return QWidget::event(evt);

	if (!m_bUpdateInProgress)
	{	
		m_bUpdateInProgress = true;
		m_pRobloxView->updateView();
		m_bUpdateInProgress = false;
	}

	return true;
}

// FUNCTION: STUDIO 0x004e5af0
void QOgreWidget::closeEvent(QCloseEvent *)
{
	if (m_pRobloxView) 
		delete m_pRobloxView;
	m_pRobloxView = NULL;
}

// FUNCTION: STUDIO 0x004e5b10
void QOgreWidget::enterEvent(QEvent *)
{	
	m_pMouseMoveTimer->start(16);

	if(!m_pRobloxView)
		return;

	//inform rbx view about the change
	m_pRobloxView->handleMouseInside(true);

	//enable mouse tracking
	setMouseTracking(true);
}

// STUB: STUDIO 0x004e5b80
void QOgreWidget::leaveEvent(QEvent *)
{
	m_pMouseMoveTimer->stop();

	if(!m_pRobloxView)
		return;

	//inform rbx view about the change
	m_pRobloxView->handleMouseInside(false);

	//disable mouse tracking
	setMouseTracking(false);
}

// STUB: STUDIO 0x004e5c00
void QOgreWidget::focusOutEvent(QFocusEvent* focusEvent)
{
    QWidget::focusOutEvent(focusEvent);

	if (m_pRobloxView)
		m_pRobloxView->resetKeyState();
}

// FUNCTION: STUDIO 0x004e5c50
void QOgreWidget::resizeEvent(QResizeEvent *evt)
{
	if (!m_pRobloxView) 
		return;

	m_pRobloxView->setBounds(evt->size().width(), evt->size().height());

	QPoint mousePos = mapFromGlobal(QCursor::pos());
	if (rect().contains(mousePos))
		enterEvent(NULL);
}

// STUB: STUDIO 0x004e5ce0
void QOgreWidget::mousePressEvent(QMouseEvent *evt)
{
	if (!m_pRobloxView)
		return;

	QPoint pos = evt->pos();

	int eventType = 0;
	switch (evt->button())
	{
	case Qt::LeftButton:
		eventType = RobloxView::MouseLeftDown;
		break;
	case Qt::RightButton:
		eventType = RobloxView::MouseRightDown;
		break;
	}

	m_pRobloxView->handleMouse(eventType, pos.x(), pos.y(), modifiersToUIModCode(evt->modifiers()));
	evt->accept();
}

// STUB: STUDIO 0x004e5d80
void QOgreWidget::mouseReleaseEvent(QMouseEvent *evt)
{
	if (!m_pRobloxView)
		return;

	int eventType = 0;
	switch (evt->button())
	{
	case Qt::LeftButton:
		eventType = RobloxView::MouseLeftUp;
		break;
	case Qt::RightButton:
		eventType = RobloxView::MouseRightUp;
		break;
	}

	evt->accept();
	QPoint pos = evt->pos();
	m_pRobloxView->handleMouse(eventType, pos.x(), pos.y(), modifiersToUIModCode(evt->modifiers()));
}

// STUB: STUDIO 0x004e5e10
void QOgreWidget::mouseMoveEvent(QMouseEvent *evt)
{
	if (m_pRobloxView)
	{
		lastMovePoint = evt->pos();
		lastMoveModCode = modifiersToUIModCode(evt->modifiers());
		m_pRobloxView->handleMouse(RobloxView::MouseMove, lastMovePoint.x(), lastMovePoint.y(), lastMoveModCode);
	}

	evt->accept();
}


// STUB: STUDIO 0x004e5f10
void QOgreWidget::keyPressEvent(QKeyEvent * evt)
{
	if (m_pRobloxView && !evt->isAutoRepeat())
	{
		RBX::ModCode modCode = modifiersToUIModCode(evt->modifiers());
		m_pRobloxView->handleKey(RobloxView::KeyDown, keyCodeTOUIKeyCode(evt->key()), modCode);
		evt->accept();
	}
	else
		QWidget::keyPressEvent(evt);
}

bool QOgreWidget::focusNextPrevChild(bool next)
{
	return false;
}

// STUB: STUDIO 0x004e5f90
void QOgreWidget::keyReleaseEvent(QKeyEvent * evt)
{
	if (m_pRobloxView && !evt->isAutoRepeat())
	{
		RBX::ModCode modCode = modifiersToUIModCode(evt->modifiers());
		m_pRobloxView->handleKey(RobloxView::KeyUp, keyCodeTOUIKeyCode(evt->key()), modCode);
		evt->accept();
	}
	else
		QWidget::keyReleaseEvent(evt);
}

// STUB: STUDIO 0x004e6010
void QOgreWidget::wheelEvent(QWheelEvent *evt)
{
    if (!m_pRobloxView)
		return;

	QPoint currentPos = evt->pos();
	m_pRobloxView->handleScrollWheel(evt->delta(), currentPos.x(), currentPos.y());
	evt->accept();
}

// FUNCTION: STUDIO 0x004e6050
void QOgreWidget::paintEvent(QPaintEvent *evt)
{
	if (!m_pRobloxView)
		return QWidget::paintEvent(evt);

	m_pRobloxView->requestUpdateView();	

	evt->accept();
}

// STUB: STUDIO 0x004e6080
void QOgreWidget::dragEnterEvent(QDragEnterEvent *evt)
{
	if (!isValidDrag(evt))
		return QWidget::dragEnterEvent(evt);

	const QMimeData *pMimeData = evt->mimeData();
	if (pMimeData && pMimeData->hasUrls())
	{
		QList<QUrl> urlList = pMimeData->urls();
		m_pRobloxView->handleDropOperation(urlList.at(0).toString(), m_bMouseCommandInvoked);
	}
	else 
	{
		QListWidget *pListWidget = static_cast<QListWidget *>(evt->source());
		QList<QListWidgetItem *> itemList = pListWidget->selectedItems();
		if (itemList.size() <= 0)
			return QWidget::dragEnterEvent(evt);

		InsertObjectListWidgetItem *pListWidgetItem = dynamic_cast<InsertObjectListWidgetItem *>(itemList.at(0));
		if (pListWidgetItem)
        {
            if (FFlag::GoogleAnalyticsTrackingEnabled)
            {
				RBX::RobloxGoogleAnalytics::trackEvent(GA_CATEGORY_ACTION, "InsertObject", pListWidgetItem->text().toStdString().c_str());
            }

			m_pRobloxView->handleDropOperation(pListWidgetItem->getInstance(), m_bMouseCommandInvoked);
        }
	}

	evt->acceptProposedAction();
}

// STUB: STUDIO 0x004e6300
void QOgreWidget::dragMoveEvent(QDragMoveEvent *evt)
{
	if (!m_pRobloxView)
		return QWidget::dragMoveEvent(evt);

	if (m_bMouseCommandInvoked)
	{
		lastMovePoint = evt->pos();
		m_pRobloxView->handleMouse(RobloxView::MouseMove, lastMovePoint.x(), lastMovePoint.y(), lastMoveModCode);
	}

	evt->acceptProposedAction();
}

// STUB: STUDIO 0x004e63d0
void QOgreWidget::dropEvent(QDropEvent *evt)
{
	if (m_pRobloxView && evt->mimeData())
	{
		if (m_bMouseCommandInvoked)
		{
			QPoint pos = evt->pos();
			m_pRobloxView->handleMouse(RobloxView::MouseLeftUp, pos.x(), pos.y(), 0);
		}

		evt->acceptProposedAction();
		setFocus();
	}
	else
		QWidget::dropEvent(evt);
}

// FUNCTION: STUDIO 0x004e6450
void QOgreWidget::dragLeaveEvent(QDragLeaveEvent *evt)
{
	if(!m_pRobloxView) 
		return QWidget::dragLeaveEvent(evt);

	m_pRobloxView->cancelDropOperation(m_bMouseCommandInvoked);

	evt->accept();
}

#ifdef Q_WS_WIN
// STUB: STUDIO 0x004e6480
bool QOgreWidget::winEvent(MSG * msg, long * result)
{
	if ( (msg->message == WM_KEYUP) && //key up
		 (msg->wParam == VK_SNAPSHOT) && //print screen key
		 (UpdateUIManager::Instance().getMainWindow().getBuildMode() == BM_BASIC) )//build mode is basic
	{
		//invoke snapshot command
		QMetaObject::invokeMethod(UpdateUIManager::Instance().getMainWindow().screenShotAction, "triggered", Qt::QueuedConnection);
		return true;
	}

	return QWidget::winEvent(msg, result);
}
#endif

// STUB: STUDIO 0x004e6510
bool QOgreWidget::isValidDrag(QDragEnterEvent *evt)
{
	bool result = false;

	const QMimeData *pMimeData = evt->mimeData();
	if (m_pRobloxView && pMimeData)
	{
		// All drags from HTML should be called via window.external.Insert in JS
		if (pMimeData->hasFormat("text/html"))
			return false;

		if (pMimeData->hasUrls())
		{
			QList<QUrl> urlList = pMimeData->urls();
			QString urlQStr = urlList.at(0).toString();
			QString fileStr = urlList.at(0).toLocalFile();
			if (!urlQStr.isEmpty() && fileStr.isEmpty())
				result = true;
		}
		else 
		{
			QWidget *pSourceWidget = evt->source();
			if (pSourceWidget && (pSourceWidget->objectName() == "InsertObjectListWidget"))
				result = true;
		}
	}

	return result;
}

// STUB: STUDIO 0x004e6840
static RBX::KeyCode keyCodeTOUIKeyCode(int keyCode)
{
	/// Handle all albhabets
	if (keyCode >= 65 && keyCode <= 90)
		return RBX::KeyCode(keyCode - Qt::Key_A + 'a');

	// Handle Numbers
	if(keyCode >= Qt::Key_0 && keyCode <= Qt::Key_9)
		return RBX::KeyCode(keyCode);

	// Handle F1 to F15
	if(keyCode >= Qt::Key_F1 && keyCode <= Qt::Key_F15)
		return RBX::KeyCode(keyCode - 0xFFFF16);


	RBX::KeyCode rbxKey = RBX::SDLK_UNKNOWN;

	// Handle Special Unordered Keys Here
	switch(keyCode)
	{
	case Qt::Key_CapsLock:
		rbxKey = RBX::SDLK_CAPSLOCK;
		break;
	case Qt::Key_Backspace :
		rbxKey = RBX::SDLK_BACKSPACE;
		break;
	case Qt::Key_Up :
		rbxKey = RBX::SDLK_UP;
		break;
	case Qt::Key_Down :
		rbxKey = RBX::SDLK_DOWN;
		break;
	case Qt::Key_Left :
		rbxKey = RBX::SDLK_LEFT;
		break;
	case Qt::Key_Right :
		rbxKey = RBX::SDLK_RIGHT;
		break;
	case Qt::Key_Insert :
		rbxKey = RBX::SDLK_INSERT;
		break;
	case Qt::Key_Delete :
		rbxKey = RBX::SDLK_DELETE;
		break;
	case Qt::Key_Home :
		rbxKey = RBX::SDLK_HOME;
		break;
	case Qt::Key_End :
		rbxKey = RBX::SDLK_END;
		break;
	case Qt::Key_PageUp :
		rbxKey = RBX::SDLK_PAGEUP;
		break;
	case Qt::Key_PageDown :
		rbxKey = RBX::SDLK_PAGEDOWN;
		break;
	case Qt::Key_Space :
		rbxKey = RBX::SDLK_SPACE;
		break;
	case Qt::Key_Control:
		rbxKey = RBX::SDLK_LCTRL;	
		break;
	case Qt::Key_Alt:
		rbxKey = RBX::SDLK_LALT;		
		break;
	case Qt::Key_Shift:
		rbxKey = RBX::SDLK_LSHIFT;
		break;
	case Qt::Key_Escape:
		rbxKey = RBX::SDLK_ESCAPE;
		break;
	case Qt::Key_Minus:
		rbxKey = RBX::SDLK_MINUS;
		break;
	case Qt::Key_Equal:
		rbxKey = RBX::SDLK_EQUALS;
		break;
	case Qt::Key_Tab:
		rbxKey = RBX::SDLK_TAB;
		break;
	case Qt::Key_Backtab:
		{
			
		}
	case Qt::Key_BracketLeft:
		rbxKey = RBX::SDLK_LEFTBRACKET;
		break;
	case Qt::Key_BracketRight:
		rbxKey = RBX::SDLK_RIGHTBRACKET;
		break;
	case Qt::Key_Return:
	case Qt::Key_Enter:
		rbxKey = RBX::SDLK_RETURN;
		break;
	case Qt::Key_Semicolon:
		rbxKey = RBX::SDLK_SEMICOLON;
		break;
	case Qt::Key_QuoteLeft:
		rbxKey = RBX::SDLK_BACKQUOTE;
		break;
	case Qt::Key_Apostrophe:
		rbxKey = RBX::SDLK_QUOTE;
		break;
	case Qt::Key_QuoteDbl:
		rbxKey = RBX::SDLK_QUOTEDBL;
		break;
	case Qt::Key_Backslash:
		rbxKey = RBX::SDLK_BACKSLASH;
		break;
	case Qt::Key_Comma:
		rbxKey = RBX::SDLK_COMMA;
		break;
	case Qt::Key_Period:
		rbxKey = RBX::SDLK_PERIOD;
		break;
	case Qt::Key_Slash:
		rbxKey = RBX::SDLK_SLASH;
		break;
	case Qt::Key_multiply:
		rbxKey = RBX::SDLK_KP_MULTIPLY;
		break;
	case Qt::Key_NumLock:
		rbxKey = RBX::SDLK_NUMLOCK;
		break;
	case Qt::Key_ScrollLock:
		rbxKey = RBX::SDLK_SCROLLOCK;
		break;
	case Qt::Key_Asterisk:
		rbxKey = RBX::SDLK_ASTERISK;
		break;
	case Qt::Key_Plus:
		rbxKey = RBX::SDLK_PLUS;
		break;
	}

	return rbxKey;
}

static RBX::ModCode modifiersToUIModCode(int modifier)
{
	unsigned int modCode = 0;

	if (modifier & Qt::ShiftModifier)
	{
		modCode = modCode | RBX::KMOD_LSHIFT;
	} 
	if (modifier & Qt::ControlModifier)
	{
		modCode = modCode | RBX::KMOD_LCTRL;
	} 
	if (modifier & Qt::AltModifier)
	{
		modCode = modCode | RBX::KMOD_LALT;
	} 

	return (RBX::ModCode) modCode;
}

// STUB: STUDIO 0x004e6740
void QOgreWidget::checkForMouseMove()
{
	if (!m_hasApplicationFocus)
		return;

	QPoint currentPos = mapFromGlobal(QCursor::pos());
	if (currentPos != lastMovePoint && rect().contains(currentPos, true))
	{
		if (m_pRobloxView)
			m_pRobloxView->handleMouse(RobloxView::MouseMove, currentPos.x(), currentPos.y(), lastMoveModCode);

		lastMovePoint = currentPos;
	}
}
