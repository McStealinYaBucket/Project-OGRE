/* RobloxStudio/RobloxFindWidget.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * FindWidget.h
 * Copyright (c) 2014 ROBLOX Corp. All Rights Reserved.
 */

#pragma once

#include <QObject>
#include <QToolButton>
#include <QListView>
#include <QMutex>
#include <QTextCursor>
#include <QTextDocument>

#include "LuaSourceBuffer.h"
#include "V8DataModel/Script.h"

class FindData
{
public:
	FindData()
		: m_line(0)
		, m_lineText("")
	{}
	FindData(QString text)
		: m_line(0)
		, m_lineText(text)
	{}
	FindData(LuaSourceBuffer instance,
			 int lineNumber,
			 QString text,
			 QString hierarchy = QString())
		: m_instance(instance)
		, m_line(lineNumber)
		, m_lineText(text)
		, m_hierarchy(hierarchy)
	{}

	void setPlaceData(int position, int length) { m_position = position; m_length = length; }

	int getPosition() { return m_position; }
	int getLength() { return m_length; }

	Qt::ItemFlags flags() const;

	QString toString() const;

	LuaSourceBuffer getInstance() { return m_instance; }

	int getLine() { return m_line; }

private:
	LuaSourceBuffer         m_instance;
	int						m_line;
	QString					m_lineText;
	QString					m_hierarchy;

	int						m_position;
	int						m_length;

};

class FindListModel;





































class RobloxFindWidget;



















































































