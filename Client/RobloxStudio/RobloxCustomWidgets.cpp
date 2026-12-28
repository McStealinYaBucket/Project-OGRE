/* RobloxStudio/RobloxCustomWidgets.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * RobloxCustomWidgets.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "RobloxCustomWidgets.h"

// Qt Headers
#include <QPainter>
#include <QApplication>
#include <QMouseEvent>
#include <QHelpEvent>
#include <QToolTip>
#include <QStyleOption>
#include <QStylePainter>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidgetItem>
#include <QDesktopWidget>
#include <QtCore>

// Roblox Headers
#include "util/BrickColor.h"
//- #include "V8DataModel/ToolsPart.h"
#include "V8DataModel/Commands.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/ContentProvider.h"
#include "appdraw/Draw.h"

// Roblox Studio Headers
#include "PropertyItems.h"
#include "RobloxGameExplorer.h"
#include "RobloxPropertyWidget.h"
#include "UpdateUIManager.h"
#include "RobloxDocManager.h"
#include "RobloxIDEDoc.h"
#include "RobloxTreeWidget.h"
#include "RobloxMainWindow.h"


#define COLOR_COLS      8
#define MATERIAL_COLS   4
#define MARGIN_Y        4
#define MARGIN_X        4

#define COLOR_SPACE     6
#define MATERIAL_SPACE  6

#define COLOR_SIZE     30
#define MAT_IMAGE_SIZE 26

#define COLOR_POLY_SIDE 14
#define COLOR_POLY_DIFF 2

const QRectF ColorPickerFrame::m_selectionRectangleAdjustment = QRectF(-2, -2, 3, 3);
const QRectF ColorPickerFrame::m_secondaryRectangleAdjustment = QRectF(-1, -1, 0, 0);

ColorPickerFrame::ColorPickerFrame(QWidget *parent)
: PickerFrame(parent)
, m_selectedColorIndex(12)
, m_hoveredColorIndex(12)
, m_closeOnMouseRelease(false)
{
	STUB(0x7d000024);
}

void ColorPickerFrame::setSelectedItemQString(QString selectedItem)
{
	m_selectedColorIndex = -1;
	for(int index = 0; index < (int)m_colorsInfo.size(); index++)
	{
		if (m_colorsInfo[index].colorName == selectedItem)
		{
			m_selectedColorIndex = index;
			m_hoveredColorIndex = index;
			break;
		}
	}
}

QString ColorPickerFrame::getSelectedItemQString()
{	return m_selectedColorIndex < 0 ? QString("") : m_colorsInfo[m_selectedColorIndex].colorName; }

void ColorPickerFrame::setSelectedItem(int selectedItem)
{
	m_selectedColorIndex = -1;
	for(size_t index = 0; index < m_colorsInfo.size(); index++)
	{
		if (m_colorsInfo[index].colorValue == selectedItem)
		{
			m_selectedColorIndex = index;
			m_hoveredColorIndex = index;
			break;
		}
	}
}

int ColorPickerFrame::getSelectedItem()
{	return m_selectedColorIndex < 0 ? -1 : m_colorsInfo[m_selectedColorIndex].colorValue; }

void ColorPickerFrame::setSelectedIndex(int index)
{
	m_selectedColorIndex = -1;
	if (index >=0 && index < (int)m_colorsInfo.size())
		m_selectedColorIndex = index;
}

int ColorPickerFrame::getSelectedIndex()
{
	if (m_selectedColorIndex >=0 && m_selectedColorIndex < (int)m_colorsInfo.size())
		return m_selectedColorIndex;
	return -1;
}

void ColorPickerFrame::paintEvent(QPaintEvent *)
{
	QPainter painter( this );
	painter.save();

	painter.setPen(QPen(Qt::black));
	painter.drawRect(1, 1, width() - 1, height() - 1);
	painter.fillRect( QRect(1, 1, width() - 1, height() - 1), QApplication::palette().window());

	paintPolygonGrid(painter);
	painter.restore();
}

void ColorPickerFrame::mousePressEvent(QMouseEvent* evt)
{
	int colorIndex = getColorIndex(evt->pos());
	if (colorIndex >= 0)
	{
		m_selectedColorIndex = colorIndex;

		Q_EMIT currentBrickColorChanged(m_colorsInfo[colorIndex].colorValue);
	}
    
    // Ideally, we would like to close the picker here. We can't, because then
    // MouseRelease event goes to the window below it and messes up the logic there.
    // Instead, we raise a flag that the picker should close on MouseRelease and
    // then close it there.
    m_closeOnMouseRelease = true;
}

void ColorPickerFrame::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_closeOnMouseRelease)
    {
        this->close();
        m_closeOnMouseRelease = false;
    }
}

bool ColorPickerFrame::event(QEvent *evt)
{
	if (evt->type() == QEvent::ToolTip) 
	{
		QHelpEvent *helpEvent = static_cast<QHelpEvent *>(evt);
		int colorIndex = getColorIndex(helpEvent->pos());

		if (colorIndex >= 0)
		{
			RBX::BrickColor color(m_colorsInfo[colorIndex].colorValue);
			QToolTip::showText(helpEvent->globalPos(), color.name().c_str());
		}
		else
		{
			QToolTip::hideText();
		}

		return true;
	}

	return QFrame::event(evt);
}

int ColorPickerFrame::getColorIndex(const QPoint& pos)
{
	for(int index = 0; index < (int)m_colorsInfo.size(); index++)
	{
		if(m_colorsInfo[index].polygon.containsPoint(pos, Qt::OddEvenFill))
			return index;
	}

	return -1;
}

void ColorPickerFrame::paintPolygonGrid(QPainter& painter)
{
	painter.setRenderHint(QPainter::Antialiasing, true);
	painter.setRenderHint(QPainter::HighQualityAntialiasing, true);

	bool itemHovered = false;	
	for(size_t colorIndex = 0; colorIndex < m_colorsInfo.size(); colorIndex++)
	{
		painter.setPen(QPen(Qt::black, 2));
		painter.drawPolyline(m_colorsInfo[colorIndex].polygon);

		QPainterPath path;
		path.addPolygon(m_colorsInfo[colorIndex].polygon);
		QColor color(m_colorsInfo.at(colorIndex).color);
		painter.fillPath(path, QBrush(color));

		if (colorIndex == m_selectedColorIndex)
		{
			painter.setPen(QPen(Qt::red, 2));
			painter.drawPolyline(m_colorsInfo[colorIndex].polygon);

			QPolygonF smaller(getPolygon(PolygonSize_Small));
			smaller.translate((m_colorsInfo[colorIndex].polygon[4] + m_colorsInfo[colorIndex].polygon[1])/2);
			painter.setPen(QPen(Qt::yellow, 2));
			painter.drawPolyline(smaller);
		}

		if (m_colorsInfo[colorIndex].polygon.containsPoint(mapFromGlobal(QCursor::pos()), Qt::OddEvenFill))
		{
			itemHovered = true;

			painter.setPen(QPen(Qt::blue, 2));
			painter.drawPolyline(m_colorsInfo[colorIndex].polygon);

			QPolygonF smaller(getPolygon(PolygonSize_Small));
			smaller.translate((m_colorsInfo[colorIndex].polygon[4] + m_colorsInfo[colorIndex].polygon[1])/2);
			painter.setPen(QPen(Qt::white, 2));
			painter.drawPolyline(smaller);

			if (colorIndex != m_hoveredColorIndex)
			{
				m_hoveredColorIndex = colorIndex;
				Q_EMIT currentBrickColorChanged(m_colorsInfo[m_hoveredColorIndex].colorValue);				
			}
		}
	}

	if (!itemHovered)
	{
		m_hoveredColorIndex = -1;
		Q_EMIT currentBrickColorChanged(-1);
	}
}

int ColorPickerFrame::getMaxPolygonsInARow()
{
	int colorCount = RBX::BrickColor::colorPalette().size();
	int temp = 3, result = 0;
	while (true)
	{
		if ((temp*temp - temp/2*(temp/2+1)) > colorCount)
			break;
		result = temp;
		temp += 2;
	}
	return result;
}

static QPolygonF getPolygonFromSide(int side)
{
	QPolygonF polygon;
	qreal dx = qSqrt(3)/2 * side;
	polygon << QPointF(dx, -side/2) << QPointF(0, -side) << QPointF(-dx, -side/2)
		    << QPointF(-dx, side/2) << QPointF(0, side) << QPointF(dx, side/2) << QPointF(dx, -side/2);
	return polygon;
}

QPolygonF ColorPickerFrame::getPolygon(PolygonSize polySize)
{
	if (polySize == PolygonSize_Small)
	{
		static QPolygonF smallPolygon(getPolygonFromSide(COLOR_POLY_SIDE - COLOR_POLY_DIFF));
		return smallPolygon;
	}
	
	RBXASSERT(polySize == PolygonSize_Normal);
	static QPolygonF normalPolygon(getPolygonFromSide(COLOR_POLY_SIDE));
	return normalPolygon;
}

MaterialPickerFrame::MaterialPickerFrame( QWidget *parent ) 
: PickerFrame(parent)
, m_selectedMaterial(0)
{
	m_materialValues.append(RBX::PLASTIC_MATERIAL);
	m_materialValues.append(RBX::WOOD_MATERIAL);
	m_materialValues.append(RBX::WOODPLANKS_MATERIAL);
	m_materialValues.append(RBX::SLATE_MATERIAL);
	m_materialValues.append(RBX::CONCRETE_MATERIAL);
	m_materialValues.append(RBX::METAL_MATERIAL);
	m_materialValues.append(RBX::RUST_MATERIAL);
	m_materialValues.append(RBX::DIAMONDPLATE_MATERIAL);
	m_materialValues.append(RBX::ALUMINUM_MATERIAL);
	m_materialValues.append(RBX::GRASS_MATERIAL);
	m_materialValues.append(RBX::ICE_MATERIAL);
	m_materialValues.append(RBX::BRICK_MATERIAL);
	m_materialValues.append(RBX::SAND_MATERIAL);
	m_materialValues.append(RBX::FABRIC_MATERIAL);
	m_materialValues.append(RBX::GRANITE_MATERIAL);
	m_materialValues.append(RBX::MARBLE_MATERIAL);
	m_materialValues.append(RBX::PEBBLE_MATERIAL);
	m_materialValues.append(RBX::COBBLESTONE_MATERIAL);
	m_materialValues.append(RBX::SMOOTH_PLASTIC_MATERIAL);	
	
	//create individual images
	QImage materialsImage(":/images/MaterialPalette.PNG");

    int materialWidth = materialsImage.width();

    for (int count=0; count < qFloor(materialWidth / MAT_IMAGE_SIZE); count++)
		m_materialImages.append(materialsImage.copy(MAT_IMAGE_SIZE*count, 0, MAT_IMAGE_SIZE, MAT_IMAGE_SIZE));

	//resize frame with the created image size taking margins into consideration
    int width = (qMin(MATERIAL_COLS, m_materialImages.size()) * (MATERIAL_SPACE + MAT_IMAGE_SIZE)) + (MARGIN_X * 4) - MATERIAL_SPACE;
    int height = (qCeil((float)m_materialImages.size() / (float)MATERIAL_COLS) * (MATERIAL_SPACE + MAT_IMAGE_SIZE)) + (MARGIN_Y * 4) - MATERIAL_SPACE;

    resize(width, height);
}

void MaterialPickerFrame::setSelectedItemQString(const QString& selectedItem)
{
	m_selectedMaterial = -1;
	for(int index = 0; index < m_materialNames.count(); index++)
	{
		if(m_materialNames[index] == selectedItem)
		{
			m_selectedMaterial = index;
			break;
		}
	}
}

QString MaterialPickerFrame::getSelectedItemQString()
{	return m_selectedMaterial < 0 ? QString("") : m_materialNames[m_selectedMaterial]; }

void MaterialPickerFrame::setSelectedItem(int selectedItem)
{
	m_selectedMaterial = -1;
	for(int index = 0; index < m_materialValues.count(); index++)
	{
		if(m_materialValues[index] == selectedItem)
		{
			m_selectedMaterial = index;
			break;
		}
	}
}

int  MaterialPickerFrame::getSelectedItem()
{	return m_selectedMaterial < 0 ? -1 : m_materialValues[m_selectedMaterial]; }

void MaterialPickerFrame::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.save();

    painter.fillRect(QRect(1, 1, width() - 1, height() - 1), QApplication::palette().window());

    QPointF mousePos = this->mapFromGlobal(QCursor::pos());

    for (int materialIndex = 0; materialIndex < m_materialImages.size(); materialIndex++)
    {
        int xOffset = (2 * MARGIN_X) + (materialIndex % MATERIAL_COLS) * (MAT_IMAGE_SIZE + MATERIAL_SPACE);
        int yOffset = (2 * MARGIN_Y) + (materialIndex / MATERIAL_COLS) * (MAT_IMAGE_SIZE + MATERIAL_SPACE);

        painter.setPen(QPen(Qt::black, 1));
        painter.drawRect(xOffset, yOffset, 26, 26);

        painter.drawImage(xOffset, yOffset, m_materialImages.at(materialIndex));

        QRectF currentMaterialRect(xOffset, yOffset, MAT_IMAGE_SIZE, MAT_IMAGE_SIZE);

        if (materialIndex == m_selectedMaterial)
        {
            painter.setPen(QPen(Qt::red, 1));
            painter.drawRect(currentMaterialRect.adjusted(-MATERIAL_SPACE / 2, -MATERIAL_SPACE / 2, MATERIAL_SPACE / 2, MATERIAL_SPACE / 2));
        }

        if(currentMaterialRect.contains(mousePos))
        {
            painter.setPen(QPen(Qt::blue, 1));
            painter.drawRect(currentMaterialRect.adjusted(-MATERIAL_SPACE / 2, -MATERIAL_SPACE / 2, MATERIAL_SPACE / 2, MATERIAL_SPACE / 2));
        }
    }

    painter.restore();
}

void MaterialPickerFrame::mousePressEvent(QMouseEvent *evt)
{
	int materialIndex = getMaterialIndex(evt->pos());
	if (materialIndex >= 0)
	{
		m_selectedMaterial = materialIndex;
		Q_EMIT currentMaterialChanged(m_materialValues[materialIndex]);
	}
	
	this->close();
}

bool MaterialPickerFrame::event(QEvent *evt)
{
	if (evt->type() == QEvent::ToolTip) 
	{
		QHelpEvent *helpEvent = static_cast<QHelpEvent *>(evt);
		int materialIndex = getMaterialIndex(helpEvent->pos());
		if (materialIndex >= 0)
		{
			std::string materialName = RBX::Reflection::EnumDesc<RBX::PartMaterial>::singleton().convertToString((RBX::PartMaterial)m_materialValues[materialIndex]);
			QToolTip::showText(helpEvent->globalPos(), materialName.c_str());
		}
		else
			QToolTip::hideText();

		return true;
	}

	return QFrame::event(evt);
}

int MaterialPickerFrame::getMaterialIndex(const QPoint& pos)
{
	if(rect().contains(pos)) 
	{
		int materialIndex = ((pos.x() - MARGIN_X)/(MAT_IMAGE_SIZE + MATERIAL_SPACE)) + MATERIAL_COLS * ((pos.y() - MARGIN_Y)/(MAT_IMAGE_SIZE + MATERIAL_SPACE));

		if (materialIndex >= 0 && materialIndex < m_materialValues.size())
			return materialIndex;
	}

	return -1;
}

CustomToolButton::CustomToolButton(QWidget *parent) 
: QToolButton(parent)
, m_pPickerFrame(NULL)
, m_bMenuButtonPressed(false)
, m_toolButtonStyle(Qt::ToolButtonIconOnly)
{
	setPopupMode(QToolButton::MenuButtonPopup);
}

CustomToolButton::~CustomToolButton()
{
}

void CustomToolButton::paintEvent (QPaintEvent *evt)
{
	if (!m_bMenuButtonPressed)
	{
		QToolButton::paintEvent(evt);
		return;
	}

	//initialize options to have push on menu behavior
	QStyleOptionToolButton styleOptions;
	initStyleOptions(&styleOptions);

	//draw tool button appropriately
	QStylePainter pPainter(this);	
	pPainter.drawComplexControl(QStyle::CC_ToolButton, styleOptions);
}

void CustomToolButton::mousePressEvent ( QMouseEvent *e )
{	
	if (e->button() == Qt::LeftButton) 
	{
		QStyleOptionToolButton styleOption;
		initStyleOption(&styleOption);

        QRect popupRect = style()->subControlRect(QStyle::CC_ToolButton, &styleOption, QStyle::SC_ToolButtonMenu, this);
        if (popupRect.isValid() && popupRect.contains(e->pos())) 
		{
			showPopupFrame();
			return;
        }
    }

	QToolButton::mousePressEvent(e);	
}

void CustomToolButton::initStyleOptions(QStyleOptionToolButton *pOption)
{	
	if (!pOption)
		return;

	pOption->initFrom(this);
    
	pOption->icon = icon();
	pOption->iconSize = iconSize();
	pOption->pos = pos();
	pOption->font = font();
    pOption->text = text();

	pOption->features = QStyleOptionToolButton::HasMenu|QStyleOptionToolButton::MenuButtonPopup;		
	pOption->subControls = QStyle::SC_ToolButtonMenu;

	pOption->activeSubControls = QStyle::SC_ToolButtonMenu;

	pOption->state |= QStyle::State_Sunken;
	pOption->toolButtonStyle = toolButtonStyle();
}

void CustomToolButton::showPopupFrame()
{
	PickerFrame *pPickerFrame = getPickerFrame();
	if (!pPickerFrame)
		return;

	m_bMenuButtonPressed = true;

	QEventLoop eventLoop;
	pPickerFrame->setEventLoop(&eventLoop);

	//TODO: Calculate correct position
	pPickerFrame->move(getPopupLocation(pPickerFrame->size()));
	pPickerFrame->show();
	repaint();
	
	Q_EMIT frameShown();

	//start event loop
	eventLoop.exec();
	
	Q_EMIT frameHidden();

	m_bMenuButtonPressed = false;
	repaint();
}

QPoint CustomToolButton::getPopupLocation(const QSize &pickerFrameSize)
{
	QPoint location;
	QRect screen = QApplication::desktop()->availableGeometry(this);
	QRect rect = this->rect();

	if (mapToGlobal(QPoint(0, rect.bottom())).y() + pickerFrameSize.height() <= screen.height()) 
		location = mapToGlobal(rect.bottomLeft()); 
	else 
		location = mapToGlobal(rect.topLeft() - QPoint(0, pickerFrameSize.height()));

	location.rx() = qMax(screen.left(), qMin(location.x(), screen.right() - pickerFrameSize.width()));
	location.ry() += 1;

	return location;
}

//delayed creation of picker frames
PickerFrame* MaterialPickerToolButton::getPickerFrame()
{
	if (!m_pPickerFrame)
	{
		m_pPickerFrame = new MaterialPickerFrame(this);
		connect(m_pPickerFrame, SIGNAL(changed(const QString &)), this, SIGNAL(changed(const QString &)));
	}

	return m_pPickerFrame;
}

PickerFrame* ColorPickerToolButton::getPickerFrame()
{
	STUB(0x7d000023);
	return 0;
}


































PopupLaunchEditor::PopupLaunchEditor(PropertyItem *pParentItem, QWidget *pParent, const QIcon &itemIcon, const QString &labelText, int buttonWidth, QWidget *proxyWidget)
: QWidget(pParent)
, m_pParentItem(pParentItem)
{
	QHBoxLayout *pLayout = new QHBoxLayout(this);

	QPixmap pix = itemIcon.pixmap(QSize(16, 16));

	QToolButton *pButton = new QToolButton(this);
	pButton->setText(tr("..."));
	pButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Ignored);
	pButton->setFixedWidth(buttonWidth);

	if (!pix.isNull())
		pButton->setIcon(QIcon(pix));
	
	pLayout->addWidget(pButton);
	pLayout->setMargin(0);
	pLayout->setSpacing(4);
	
	if (proxyWidget)
	{
		pLayout->addWidget(proxyWidget);
	}
	else 
	{
		QLabel *pTextLabel  = new QLabel(labelText, this);
		pTextLabel->setSizePolicy(QSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored));
		pLayout->addWidget(pTextLabel);
	}

	setSizePolicy(QSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed));
	setFocusProxy(proxyWidget ? proxyWidget : pButton);
	
	connect(pButton, SIGNAL(clicked()), this, SLOT(onButtonClicked()));
	connect(proxyWidget, SIGNAL(editingFinished()), this, SLOT(onEditFinished()));
}

void PopupLaunchEditor::onEditFinished()
{
	if (m_pParentItem)
	{
		m_pParentItem->setModelDataSafe(this);
		m_pParentItem->getTreeWidget()->closeEditor(this, QAbstractItemDelegate::NoHint);
	}
}

void PopupLaunchEditor::onButtonClicked()
{
	if (m_pParentItem)
	{
		m_pParentItem->buttonClicked();
		m_pParentItem->getTreeWidget()->closeEditor(this, QAbstractItemDelegate::NoHint);
	}
}

SignalConnector::SignalConnector(PropertyItem *pPropertyItem)
: m_pPropertyItem(pPropertyItem)
{
}

bool SignalConnector::connectSignalArg1(QObject *pSender, const char * signal)
{	return connect(pSender, signal, this, SLOT(genericSlotArg1(const QString &))); }

void SignalConnector::genericSlotArg1(const QString &arg)
{ 	m_pPropertyItem->onEvent(sender(), arg); }

















































































































































































//--------------------------------------------------------------------------------------------
// PartSelectionTool
//--------------------------------------------------------------------------------------------
const char* const sPartSelectionTool = "PartSelectionTool";


















































































































































































































