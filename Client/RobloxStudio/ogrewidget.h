/* RobloxStudio/ogrewidget.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * ogrewidget.h
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

// Qt Headers
#include <QString>
#include <QWidget>

// Roblox Headers
#include "util/KeyCode.h"
#include "RobloxView.h"

class RobloxView;
class QTimer;

class QOgreWidget : public QWidget
{
   Q_OBJECT
	public:
        QOgreWidget(const QString& name,QWidget* parent = NULL);
	
		void setRobloxView(RobloxView *rbxView);

		void activate();
		void deActivate();

		bool hasApplicationFocus() { return m_hasApplicationFocus; }


	protected:
		/*override*/bool eventFilter (QObject * watched, QEvent * evt);
		/*override*/bool event(QEvent * evt);
		/*override*/void closeEvent(QCloseEvent *);

		/*override*/void enterEvent(QEvent *);
		/*override*/void leaveEvent(QEvent *);

		/*override*/void focusOutEvent(QFocusEvent* focusEvent);
	
        /*override*/void resizeEvent(QResizeEvent *evt);
	
		/*override*/void mousePressEvent( QMouseEvent *evt );
	    /*override*/void mouseReleaseEvent( QMouseEvent *evt );
	    /*override*/void mouseMoveEvent( QMouseEvent *evt );
	
		/*override*/void keyPressEvent(QKeyEvent *evt);
		/*override*/void keyReleaseEvent(QKeyEvent *evt);

		/*override*/bool focusNextPrevChild(bool next);
	
		/*override*/void wheelEvent(QWheelEvent *evt);
	
		/*override*/void paintEvent(QPaintEvent *evt);

		/*override*/QPaintEngine* paintEngine () const { return NULL; }
	
		//drag-drop related override
		/*override*/void dragEnterEvent(QDragEnterEvent *evt);
		/*override*/void dragMoveEvent(QDragMoveEvent *evt);
		/*override*/void dropEvent(QDropEvent *evt);
		/*override*/void dragLeaveEvent(QDragLeaveEvent *evt);

#ifdef Q_WS_WIN
		virtual bool winEvent(MSG * msg, long * result);
#endif
		
    private:
		typedef QWidget Super;

		bool isValidDrag(QDragEnterEvent *evt);

		QTimer*		m_pMouseMoveTimer;	// 0x14, runs checkForMouseMove while the mouse is inside
		RobloxView	*m_pRobloxView;
		int			m_bIgnoreEnterEvent;
		bool		m_bIgnoreLeaveEvent;
		bool		m_bUpdateInProgress;
		bool		m_bMouseCommandInvoked;
		bool		m_hasApplicationFocus;

		QPoint lastMovePoint;
		RBX::ModCode lastMoveModCode;
public Q_SLOTS:
	void checkForMouseMove();	// 2013 QMetaObject
 };
