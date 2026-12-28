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

FASTFLAG(StudioEmbeddedFindDialogEnabled)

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
    setWindowFlags(Qt::WindowStaysOnTopHint | windowFlags());
}

BasicFindDialog::~BasicFindDialog()
{
	m_pFindListener = NULL;
}

void BasicFindDialog::setFindListener(IFindListener* listener)
{
    m_pFindListener = listener;
}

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

void BasicFindDialog::textToFindChanged() 
{
	bool bEnable = m_pFindEdit->text().size() > 0;
    m_pFindNextButton->setEnabled(bEnable);
    m_pFindPreviousButton->setEnabled(bEnable);
	UpdateUIManager::Instance().getMainWindow().findNextAction->setEnabled(bEnable);
    UpdateUIManager::Instance().getMainWindow().findPreviousAction->setEnabled(bEnable);
}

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








































































































































FindDialog::FindDialog(QWidget *parent) 
: BasicFindDialog(parent)
{
	initDialog();
}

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

ReplaceDialog::ReplaceDialog(QWidget *parent)
: BasicFindDialog(parent)
{
	initDialog();
}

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

void ReplaceDialog::textToFindChanged() 
{
	bool bEnable = m_pFindEdit->text().size() > 0;
    m_pFindNextButton->setEnabled(bEnable);
    m_pFindPreviousButton->setEnabled(bEnable);
	m_pReplaceButton->setEnabled(bEnable);
	m_pReplaceAllButton->setEnabled(bEnable);
}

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

FindReplaceProvider& FindReplaceProvider::instance()
{
	static FindReplaceProvider inst;
	return inst;
}

FindReplaceProvider::FindReplaceProvider()
	: m_pEmbeddedFindReplaceWidget(NULL)
	, m_pFindDialog(NULL)
	, m_pReplaceDialog(NULL)
	, m_pFindAllDialog(NULL)
	, m_pGotoLineDialog(NULL)
{
	STUB(0x7d00001c);
}

FindReplaceProvider::~FindReplaceProvider()
{
	m_pFindDialog = NULL;       // Will be deleted by parent i.e. main window
	m_pReplaceDialog = NULL;    // Will be deleted by parent i.e. main window
	m_pFindAllDialog = NULL;
	m_pGotoLineDialog = NULL;
	m_pEmbeddedFindReplaceWidget = NULL;
}

void FindReplaceProvider::setFindListener(IFindListener* listener)
{
	STUB(0x7d00001b);
}

bool FindReplaceProvider::isFindNextEnabled()
{
	return (m_pFindDialog->isFindNextEnabled() || m_pReplaceDialog->isFindNextEnabled());
}

void FindReplaceProvider::find(bool forward)
{
	if(m_pReplaceDialog->isVisible())
		m_pReplaceDialog->find(forward,true);
	else
		m_pFindDialog->find(forward,true);
}





































































































	//- QPushButton:hover
//- {
//- background: #E4EEFE;
//- }

//- QPushButton:checked
//- {
//- border: 1px solid #B8B8B8;
//- background: #DBDBDB;
//- }
//- );

	QString comboBoxStyleSheet = STRINGIFY(
	QComboBox 
	{
		border: 0px;
	}
	);

	//- m_pFindComboBox = new QComboBox();
	//- m_pFindComboBox->setEditable(true);
	//- m_pFindComboBox->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
	//- m_pFindComboBox->lineEdit()->setPlaceholderText("Find...");
	//- m_pFindComboBox->setAutoCompletion(false);

	//- setFocusProxy(m_pFindComboBox);

	//- m_pReplaceComboBox = new QComboBox();
	//- m_pReplaceComboBox->setEditable(true);
	//- m_pReplaceComboBox->hide();
	//- m_pReplaceComboBox->lineEdit()->setPlaceholderText("Replace...");
	//- m_pReplaceComboBox->setAutoCompletion(false);
	
	//- m_pToggleReplaceButton = new QPushButton(QIcon(":/16x16/images/Studio 2.0 icons/16x16/expand_gray_16.png"), "");
	//- m_pToggleReplaceButton->setFixedSize(18, 18);
	//- m_pToggleReplaceButton->setStyleSheet(pushButtonStyleSheet);
	//- m_pToggleReplaceButton->setAutoDefault(false);

	//- m_pFindNextButton = new QPushButton(QIcon(":/16x16/images/Studio 2.0 icons/16x16/arrowright_black_16.png"), "");
	//- m_pFindNextButton->setFixedSize(18, 18);
	//- m_pFindNextButton->setStyleSheet(pushButtonStyleSheet);
	//- m_pFindNextButton->setAutoDefault(true);
	//- m_pFindNextButton->setToolTip("Find Next");

	//- m_pFindPreviousButton = new QPushButton(QIcon(":/16x16/images/Studio 2.0 icons/16x16/arrowleft_black_16.png"), "");
	//- m_pFindPreviousButton->setFixedSize(18, 18);
	//- m_pFindPreviousButton->setStyleSheet(pushButtonStyleSheet);
	//- m_pFindPreviousButton->setAutoDefault(false);
	//- m_pFindPreviousButton->setToolTip("Find Previous");

	//- m_pCloseDialogButton = new QPushButton(QIcon(":/16x16/images/Studio 2.0 icons/16x16/delete_x_16_b.png"), "");
	//- m_pCloseDialogButton->setFixedSize(18, 18);
	//- m_pCloseDialogButton->setStyleSheet(pushButtonStyleSheet);
	//- m_pCloseDialogButton->setAutoDefault(false);
	//- m_pCloseDialogButton->setToolTip("Close");

	//- m_pReplaceNextButton = new QPushButton(QIcon(":/16x16/images/Studio 2.0 icons/16x16/replace.png"), "");
	//- m_pReplaceNextButton->setFixedSize(18, 18);
	//- m_pReplaceNextButton->setStyleSheet(pushButtonStyleSheet);
	//- m_pReplaceNextButton->hide();
	//- m_pReplaceNextButton->setAutoDefault(false);
	//- m_pReplaceNextButton->setToolTip("Replace Next");

	//- m_pReplaceAllButton = new QPushButton(QIcon(":/16x16/images/Studio 2.0 icons/16x16/replace_all.png"), "");
	//- m_pReplaceAllButton->setFixedSize(18, 18);
	//- m_pReplaceAllButton->setStyleSheet(pushButtonStyleSheet);
	//- m_pReplaceAllButton->hide();
	//- m_pReplaceAllButton->setAutoDefault(false);
	//- m_pReplaceAllButton->setToolTip("Replace All");

	//- m_pMatchCaseButton = new QPushButton(QIcon(":/16x16/images/Studio 2.0 icons/16x16/match_case.png"), "");
	//- m_pMatchCaseButton->setFixedSize(18, 18);
	//- m_pMatchCaseButton->setStyleSheet(pushButtonStyleSheet);
	//- m_pMatchCaseButton->setCheckable(true);
//- m_pMatchCaseButton->setAutoDefault(false);
	//- m_pMatchCaseButton->setToolTip("Match Case");
	
	//- m_pMatchWholeWordButton = new QPushButton(QIcon(":/16x16/images/Studio 2.0 icons/16x16/match_whole_word.png"), "");
	//- m_pMatchWholeWordButton->setFixedSize(18, 18);
	//- m_pMatchWholeWordButton->setStyleSheet(pushButtonStyleSheet);
	//- m_pMatchWholeWordButton->setCheckable(true);
	//- m_pMatchWholeWordButton->setAutoDefault(false);
	//- m_pMatchWholeWordButton->setToolTip("Match Whole Word");
	
	//- m_pRegularExpressionButton = new QPushButton(QIcon(":/16x16/images/Studio 2.0 icons/16x16/regexp.png"), "");
	//- m_pRegularExpressionButton->setFixedSize(18, 18);
	//- m_pRegularExpressionButton->setStyleSheet(pushButtonStyleSheet);
	//- m_pRegularExpressionButton->setCheckable(true);
	//- m_pRegularExpressionButton->setAutoDefault(false);
	//- m_pRegularExpressionButton->setToolTip("Regular Expression");

	//- m_pNumberOfResultsFound = new QLabel();
	//- m_pNumberOfResultsFound->setText("");

	QBrush colorBrush(QColor(128, 128, 128, 255));
	QPalette palette;
	//- palette.setBrush(QPalette::Inactive, QPalette::WindowText, colorBrush);
	//- palette.setBrush(QPalette::Active, QPalette::WindowText, colorBrush);

	//- m_pNumberOfResultsFound->setPalette(palette);
	
	QFrame* bottomFrame = new QFrame();
	//- bottomFrame->setStyleSheet("background-color: #c4c4c4");
	//- bottomFrame->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
	//- bottomFrame->setFixedHeight(4);

	QSpacerItem* spacer1 = new QSpacerItem(2, 10, QSizePolicy::Fixed, QSizePolicy::Fixed);
	QSpacerItem* spacer2 = new QSpacerItem(2, 10, QSizePolicy::Fixed, QSizePolicy::Fixed);

	QGridLayout* mainLayout = new QGridLayout();

	//- mainLayout->setSpacing(2);
	//- mainLayout->setContentsMargins(QMargins(0, 4, 0, 0));

	//- mainLayout->addItem(spacer1, 1, 0);
	//- mainLayout->addWidget(m_pToggleReplaceButton, 1, 1);
	//- mainLayout->addWidget(m_pFindComboBox, 1, 2, 1, 4);
	//- mainLayout->addWidget(m_pFindPreviousButton, 1, 6);
	//- mainLayout->addWidget(m_pFindNextButton, 1, 7);
	//- mainLayout->addWidget(m_pCloseDialogButton, 1, 8);
	//- mainLayout->addItem(spacer2, 1, 9);

	//- mainLayout->addWidget(m_pReplaceComboBox, 2, 2, 1, 4);
	//- mainLayout->addWidget(m_pReplaceNextButton, 2, 6);
	//- mainLayout->addWidget(m_pReplaceAllButton, 2, 7);

	//- mainLayout->addWidget(m_pMatchCaseButton, 3, 2);
	//- mainLayout->addWidget(m_pMatchWholeWordButton, 3, 3);
	//- mainLayout->addWidget(m_pRegularExpressionButton, 3, 4);
	//- mainLayout->addWidget(m_pNumberOfResultsFound, 3, 5);

	//- mainLayout->addWidget(bottomFrame, 4, 0, 1, 10);

	//- setLayout(mainLayout);
	
	//- connect(m_pCloseDialogButton, SIGNAL(pressed()), this, SLOT(onCloseDialog()));
	//- connect(m_pFindComboBox->lineEdit(), SIGNAL(textChanged(QString)), this, SLOT(find()));

	//- connect(m_pMatchCaseButton, SIGNAL(clicked()), this, SLOT(find()));
	//- connect(m_pMatchWholeWordButton, SIGNAL(clicked()), this, SLOT(find()));
	//- connect(m_pRegularExpressionButton, SIGNAL(clicked()), this, SLOT(find()));
	//- connect(m_pToggleReplaceButton, SIGNAL(pressed()), this, SLOT(toggleReplaceVisible()));
	
//- connect(m_pFindPreviousButton, SIGNAL(pressed()), this, SLOT(findPrevious()));
	//- connect(m_pFindNextButton, SIGNAL(pressed()), this, SLOT(findNext()));
	//- connect(m_pReplaceNextButton, SIGNAL(pressed()), this, SLOT(replaceNext()));
	//- connect(m_pReplaceAllButton, SIGNAL(pressed()), this, SLOT(replaceAll()));
























































































































