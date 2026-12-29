/* RobloxStudio/FindDialog.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * FindDialog.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "FindDialog.h"

// Qt Headers
#include <QLineEdit>
#include <QRadioButton>
#include <QCheckBox>
#include <QTextDocument>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QKeyEvent>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QTextBlock>

// Roblox Studio Headers
#include "RobloxMainWindow.h"
#include "UpdateUIManager.h"
#include "ScriptTextEditor.h"
#include "RobloxFindWidget.h"
#include "RobloxDocManager.h"
#include "RobloxScriptDoc.h"

BasicFindDialog::BasicFindDialog(QWidget *parent) 
: QDialog(parent,Qt::WindowTitleHint | Qt::WindowSystemMenuHint)
, m_pFindListener(0)
, m_pFindEdit(0)
, m_pFindNextButton(0)
, m_pFindPreviousButton(0)
, m_pCloseButton(0)
, m_pDownRadioButton(0)
, m_pCaseCheckBox(0)
, m_pWholeCheckBox(0)
, m_pRegExCheckBox(0)
{
}

// FUNCTION: STUDIO 0x004db110
BasicFindDialog::~BasicFindDialog()
{
	m_pFindListener = NULL;
}

void BasicFindDialog::setFindListener(IFindListener* listener)
{
    m_pFindListener = listener;
}

// STUB: STUDIO 0x004db130
void BasicFindDialog::setFocus()
{
	QDialog::setFocus();
	if(isActiveWindow())
	{
		m_pFindEdit->setFocus();
		if(m_pFindEdit->text().size() > 0)
		{
			m_pFindEdit->setCursorPosition(m_pFindEdit->text().size());
			m_pFindEdit->selectAll();
		}
	}
}

// STUB: STUDIO 0x004db1f0
void BasicFindDialog::setVisible(bool visible)
{
	QDialog::setVisible(visible);
	if ( visible )
	{
		if ( m_pFindListener )
        {
            if ( m_pFindListener->hasSelection() )
                m_pFindEdit->setText(m_pFindListener->getSelectedText());
            else
                m_pFindEdit->setText(FindReplaceProvider::instance().getSearchStr());
        }

		m_pFindEdit->setFocus();
	}
}

bool BasicFindDialog::isFindNextEnabled()
{
	return (m_pFindEdit->text().size() > 0);
}

// STUB: STUDIO 0x004db2a0
void BasicFindDialog::textToFindChanged() 
{
	bool bEnable = m_pFindEdit->text().size() > 0;
    m_pFindNextButton->setEnabled(bEnable);
    m_pFindPreviousButton->setEnabled(bEnable);
	UpdateUIManager::Instance().getMainWindow().findNextAction->setEnabled(bEnable);
    UpdateUIManager::Instance().getMainWindow().findPreviousAction->setEnabled(bEnable);
}

// FUNCTION: STUDIO 0x004db320
bool BasicFindDialog::getSearchParameters(bool forward,QRegExp& outRegExp,QTextDocument::FindFlags& outflags)
{
    QString toSearch = m_pFindEdit->text();
	FindReplaceProvider::instance().setSearchStr(toSearch);
	if ( toSearch.isEmpty() )
		return false;

    outflags = 0;

    bool down = m_pDownRadioButton->isChecked();
	if( (!down && forward) || (down && !forward) )
		outflags |= QTextDocument::FindBackward;

    if(m_pCaseCheckBox->isChecked())
        outflags |= QTextDocument::FindCaseSensitively;
    if(m_pWholeCheckBox->isChecked())
        outflags |= QTextDocument::FindWholeWords;

    outRegExp.setPattern(toSearch);

    if ( !m_pRegExCheckBox->isChecked() )
        outRegExp.setPatternSyntax(QRegExp::FixedString);
    outRegExp.setCaseSensitivity(m_pCaseCheckBox->isChecked() ? Qt::CaseSensitive : Qt::CaseInsensitive);

    if ( !outRegExp.isValid() )
        return false;

    return true;
}

// FUNCTION: STUDIO 0x004db460
bool BasicFindDialog::find(bool forward,bool loop) 
{
    QRegExp regExp;
    QTextDocument::FindFlags flags;
    
    if ( !getSearchParameters(forward,regExp,flags) )
        return false;

    if ( m_pFindListener )
        return m_pFindListener->find(loop,regExp,flags);
    else
        return false;
}

// STUB: STUDIO 0x004db530
void BasicFindDialog::keyPressEvent(QKeyEvent* evt)
{
    QAction* previous = UpdateUIManager::Instance().getMainWindow().findPreviousAction;
    if ( evt->matches(QKeySequence::FindPrevious) )
    {
        previous->trigger();
        evt->accept();
        return;
    }

    QAction* next = UpdateUIManager::Instance().getMainWindow().findNextAction;
    if ( evt->matches(QKeySequence::FindNext) )
    {
        next->trigger();
        evt->accept();
        return;
    }

	QDialog::keyPressEvent(evt);
}

// STUB: STUDIO 0x004db5a0
FindDialog::FindDialog(QWidget *parent) 
: BasicFindDialog(parent)
{
	initDialog();
}

// STUB: STUDIO 0x004db630
void FindDialog::initDialog()
{
	QLabel *findLabel = new QLabel("Find what: ");
	m_pFindEdit = new QLineEdit;

	m_pFindNextButton = new QPushButton("Find Next");
	m_pFindNextButton->setEnabled(false);
    m_pFindPreviousButton = new QPushButton("Find Previous");
	m_pFindPreviousButton->setEnabled(false);
	m_pCloseButton = new QPushButton("Close");

	m_pCaseCheckBox = new QCheckBox("Match case");
	m_pWholeCheckBox = new QCheckBox("Match whole word only");
	m_pRegExCheckBox = new QCheckBox("Regular expression");

	QGroupBox *directionBox = new QGroupBox("Direction");
	QRadioButton *upRadioButton = new QRadioButton("Up");
	m_pDownRadioButton = new QRadioButton("Down");
	QHBoxLayout *directionLayout = new QHBoxLayout();
	directionLayout->addWidget(upRadioButton);
	directionLayout->addWidget(m_pDownRadioButton);
	directionBox->setLayout(directionLayout);

	m_pDownRadioButton->setChecked(true);

	QGridLayout *findLayout = new QGridLayout();
	findLayout->addWidget(findLabel, 0, 0);
	findLayout->addWidget(m_pFindEdit, 0, 1);

	QVBoxLayout *conditionsLayout = new QVBoxLayout();
	conditionsLayout->addWidget(m_pWholeCheckBox);
	conditionsLayout->addWidget(m_pCaseCheckBox);
	conditionsLayout->addWidget(m_pRegExCheckBox);

	QHBoxLayout *secondRowLayout = new QHBoxLayout();
	secondRowLayout->addLayout(conditionsLayout);
	secondRowLayout->addWidget(directionBox);

	QVBoxLayout *firstColLayout = new QVBoxLayout();
	firstColLayout->addLayout(findLayout);
	firstColLayout->addLayout(secondRowLayout);

	QVBoxLayout *buttonsLayout = new QVBoxLayout();
	buttonsLayout->addWidget(m_pFindNextButton);
    buttonsLayout->addWidget(m_pFindPreviousButton);
	buttonsLayout->addWidget(m_pCloseButton);

	QGridLayout *mainLayout = new QGridLayout();
	mainLayout->addLayout(firstColLayout, 0, 0);
	mainLayout->addLayout(buttonsLayout, 0, 1, Qt::AlignTop);
	setLayout(mainLayout);

	setWindowTitle("Find");

	connect(m_pFindEdit, SIGNAL(textChanged(QString)), this, SLOT(textToFindChanged()));
    connect(m_pFindNextButton, SIGNAL(clicked()), this, SLOT(findNext()));
    connect(m_pFindPreviousButton, SIGNAL(clicked()), this, SLOT(findPrevious()));
    connect(m_pCloseButton, SIGNAL(clicked()), this, SLOT(close()));
}

// STUB: STUDIO 0x004dc000
ReplaceDialog::ReplaceDialog(QWidget *parent)
: BasicFindDialog(parent)
{
	initDialog();
}

// STUB: STUDIO 0x004dc0d0
void ReplaceDialog::initDialog()
{
	QLabel *findLabel = new QLabel("Find what: ");
	m_pFindEdit = new QLineEdit;

	QLabel *replaceLabel = new QLabel("Replace with: ");
	m_pReplaceEdit = new QLineEdit;

	m_pFindNextButton = new QPushButton("Find Next");
	m_pFindNextButton->setEnabled(false);
    m_pFindPreviousButton = new QPushButton("Find Previous");
	m_pFindPreviousButton->setEnabled(false);
	m_pReplaceButton = new QPushButton("Replace");
	m_pReplaceButton->setEnabled(false);
	m_pReplaceAllButton = new QPushButton("Replace All");
	m_pReplaceAllButton->setEnabled(false);
	m_pCloseButton = new QPushButton("Close");

	m_pCaseCheckBox = new QCheckBox("Match case");
	m_pWholeCheckBox = new QCheckBox("Match whole word only");
	m_pRegExCheckBox = new QCheckBox("Regular expression");

	QGroupBox *directionBox = new QGroupBox("Direction");
	QRadioButton *upRadioButton = new QRadioButton("Up");
	m_pDownRadioButton = new QRadioButton("Down");
	QHBoxLayout *directionLayout = new QHBoxLayout();
	directionLayout->addWidget(upRadioButton);
	directionLayout->addWidget(m_pDownRadioButton);
	directionBox->setLayout(directionLayout);

	m_pDownRadioButton->setChecked(true);

	QGridLayout *findLayout = new QGridLayout();
	findLayout->addWidget(findLabel, 0, 0);
	findLayout->addWidget(m_pFindEdit, 0, 1);
	findLayout->addWidget(replaceLabel, 1, 0);
	findLayout->addWidget(m_pReplaceEdit, 1, 1);

	QVBoxLayout *conditionsLayout = new QVBoxLayout();
	conditionsLayout->addWidget(m_pWholeCheckBox);
	conditionsLayout->addWidget(m_pCaseCheckBox);
	conditionsLayout->addWidget(m_pRegExCheckBox);

	QHBoxLayout *secondRowLayout = new QHBoxLayout();
	secondRowLayout->addLayout(conditionsLayout);
	secondRowLayout->addWidget(directionBox);

	QVBoxLayout *firstColLayout = new QVBoxLayout();
	firstColLayout->addLayout(findLayout);
	firstColLayout->addLayout(secondRowLayout);

	QVBoxLayout *buttonsLayout = new QVBoxLayout();
	buttonsLayout->addWidget(m_pFindNextButton);
    buttonsLayout->addWidget(m_pFindPreviousButton);
	buttonsLayout->addWidget(m_pReplaceButton);
	buttonsLayout->addWidget(m_pReplaceAllButton);
	buttonsLayout->addWidget(m_pCloseButton);

	QGridLayout *mainLayout = new QGridLayout();
	mainLayout->addLayout(firstColLayout, 0, 0);
	mainLayout->addLayout(buttonsLayout, 0, 1, Qt::AlignTop);
	setLayout(mainLayout);

	setWindowTitle("Replace");

	connect(m_pFindEdit, SIGNAL(textChanged(QString)), this, SLOT(textToFindChanged()));
    connect(m_pFindNextButton, SIGNAL(clicked()), this, SLOT(findNext()));
    connect(m_pFindPreviousButton, SIGNAL(clicked()), this, SLOT(findPrevious()));
    connect(m_pCloseButton, SIGNAL(clicked()), this, SLOT(close()));
	connect(m_pReplaceButton, SIGNAL(clicked()), this, SLOT(replace()));
    connect(m_pReplaceAllButton, SIGNAL(clicked()), this, SLOT(replaceAll()));
}

// FUNCTION: STUDIO 0x004dcca0
void ReplaceDialog::replace() 
{
	if ( !m_pFindListener )
		return;

    QRegExp regExp;
    QTextDocument::FindFlags flags;
    
    if ( !getSearchParameters(true,regExp,flags) )
        return;

    if ( m_pFindListener->hasSelection() && isSelectionValid() )
        m_pFindListener->replace(m_pReplaceEdit->text(),regExp,flags);

    find(true,true);
}

// FUNCTION: STUDIO 0x004dcd80
void ReplaceDialog::replaceAll() 
{
	if ( !m_pFindListener )
		return;

    QRegExp regExp;
    QTextDocument::FindFlags flags;
    
    if ( !getSearchParameters(true,regExp,flags) )
        return;

    m_pFindListener->goToStart(flags);

    while ( find(true,false) )
        m_pFindListener->replace(m_pReplaceEdit->text(),regExp,flags);
}

// FUNCTION: STUDIO 0x004dce80
void ReplaceDialog::textToFindChanged() 
{
	bool bEnable = m_pFindEdit->text().size() > 0;
    m_pFindNextButton->setEnabled(bEnable);
    m_pFindPreviousButton->setEnabled(bEnable);
	m_pReplaceButton->setEnabled(bEnable);
	m_pReplaceAllButton->setEnabled(bEnable);
}

// STUB: STUDIO 0x004dcee0
bool ReplaceDialog::isSelectionValid()
{
	QString selectedText = m_pFindListener->getSelectedText();
	if ( !selectedText.isEmpty() )
	{
		QString toSearch = m_pFindEdit->text();
		if ( !toSearch.isEmpty() )
		{
			QRegExp reg(toSearch);
			if ( !m_pRegExCheckBox->isChecked() )
				reg.setPatternSyntax(QRegExp::FixedString);

			reg.setCaseSensitivity(m_pCaseCheckBox->isChecked() ? Qt::CaseSensitive : Qt::CaseInsensitive);

			//selection and replacement string should be matching
			if ( selectedText.indexOf(reg) == 0 )
				return true;
		}
	}

	return false;
}

// STUB: STUDIO 0x004dd030
FindReplaceProvider& FindReplaceProvider::instance()
{
	static FindReplaceProvider inst;
	return inst;
}

// STUB: STUDIO 0x004dd0a0
FindReplaceProvider::FindReplaceProvider()
{
	m_pFindDialog = new FindDialog(&UpdateUIManager::Instance().getMainWindow());
	m_pFindDialog->hide();

	m_pReplaceDialog = new ReplaceDialog(&UpdateUIManager::Instance().getMainWindow());
	m_pReplaceDialog->hide();
}

FindReplaceProvider::~FindReplaceProvider()
{
	m_pFindDialog = NULL;       // Will be deleted by parent i.e. main window
	m_pReplaceDialog = NULL;    // Will be deleted by parent i.e. main window
}

// Inlined at both 2013 callers (STUDIO 0x4ae8da, 0x4ae9af).
void FindReplaceProvider::setFindListener(IFindListener* listener)
{
	if ( m_pFindDialog )
		m_pFindDialog->setFindListener(listener);
	if ( m_pReplaceDialog )
		m_pReplaceDialog->setFindListener(listener);
}

// FUNCTION: STUDIO 0x004dd180
bool FindReplaceProvider::isFindNextEnabled()
{
	return (m_pFindDialog->isFindNextEnabled() || m_pReplaceDialog->isFindNextEnabled());
}

// FUNCTION: STUDIO 0x004dd1e0
void FindReplaceProvider::find(bool forward)
{
	if(m_pReplaceDialog->isVisible())
		m_pReplaceDialog->find(forward,true);
	else
		m_pFindDialog->find(forward,true);
}
