/* RobloxStudio/FindDialog.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * FindDialog.h
 * Copyright (c) 2012 ROBLOX Corp. All Rights Reserved.
 */

#pragma once 

// Qt Headers
#include <QDialog>
#include <QTextDocument>
#include <QRegExp>
#include <QComboBox>

#include "RobloxFindWidget.h"

class QLineEdit;
class QPushButton;
class QRadioButton;
class QCheckBox;
class QGroupBox;
class QLabel;
class QGridLayout;

// STUDIO 2013: five slots, in this order (called at 0x4db4da, 0x4dcd3c, 0x4dcf11, 0x4dcd01, 0x4dcdef).
class IFindListener
{
public:

    /**
     * Finds the item after the current cursor location.
     *   The cursor will be moved to the new item and the item selected.
     */
    virtual bool find(bool loop,const QRegExp& regExp,QTextDocument::FindFlags flags) = 0;

    /**
     * Replaces the text for the current item.
     */
    virtual void replace(const QString& text,const QRegExp& regExp,QTextDocument::FindFlags flags) = 0;


    /**
     * Get the text at the current cursor location.
     *  The current text will be used to validate the selection and for populating the
     *  find dialog when shown.
     */
    virtual QString getSelectedText() = 0;

    /**
     * Checks if there is a current selected item.
     */
    virtual bool hasSelection() = 0;

    /**
     * Move the current item to the beginning.
     */
    virtual void goToStart(QTextDocument::FindFlags flags) = 0;
};

class BasicFindDialog : public QDialog 
{
    Q_OBJECT

public:
	virtual ~BasicFindDialog();

	void setFindListener(IFindListener* listener);
	bool isFindNextEnabled();

    bool find(bool forward,bool loop);

    bool getSearchParameters(bool forward,QRegExp& outRegExp,QTextDocument::FindFlags& outflags);

public Q_SLOTS:

    virtual void setFocus();

protected Q_SLOTS:
	
    void findNext() { find(true,true); }
    void findPrevious() { find(false,true); }
	
protected:
    BasicFindDialog(QWidget *parent = 0);    

	virtual void keyPressEvent(QKeyEvent* e);

protected Q_SLOTS:
    virtual void textToFindChanged();
	virtual void setVisible(bool);

protected:
    IFindListener   *m_pFindListener;
	QLineEdit		*m_pFindEdit;
	QPushButton		*m_pFindButton;
	QPushButton		*m_pFindNextButton;
    QPushButton		*m_pFindPreviousButton;
	QPushButton		*m_pCloseButton;
	QRadioButton	*m_pDownRadioButton;
	QCheckBox		*m_pCaseCheckBox;
	QCheckBox		*m_pWholeCheckBox;
	QCheckBox		*m_pRegExCheckBox;
};

































class FindDialog : public BasicFindDialog
{
	Q_OBJECT

public:
	FindDialog(QWidget *parent);
	void initDialog();
};

class ReplaceDialog : public BasicFindDialog
{
	Q_OBJECT

public:
	ReplaceDialog(QWidget *parent);

	void initDialog();

private Q_SLOTS:
    void replace();
    void replaceAll();
	virtual void textToFindChanged();

private:
	bool isSelectionValid();

	QLineEdit		*m_pReplaceEdit;
	QPushButton		*m_pReplaceButton;
	QPushButton		*m_pReplaceAllButton;
};




















































































// 0xc bytes in STUDIO (static at 0xfa9408): the two dialogs and the search string.
class FindReplaceProvider
{	
public:
	static FindReplaceProvider& instance();

	FindDialog* getFindDialog() { RBXASSERT(m_pFindDialog); return m_pFindDialog; }
	ReplaceDialog* getReplaceDialog() { RBXASSERT(m_pReplaceDialog); return m_pReplaceDialog; }

	void setFindListener(IFindListener* listener);
	bool isFindNextEnabled();

	void find(bool forward);

	void setSearchStr(const QString& str) { m_searchStr = str; }
	const QString& getSearchStr() { return m_searchStr; }

private:
	FindReplaceProvider();
	~FindReplaceProvider();

	FindDialog*					m_pFindDialog;
	ReplaceDialog*				m_pReplaceDialog;
	QString						m_searchStr;
};
