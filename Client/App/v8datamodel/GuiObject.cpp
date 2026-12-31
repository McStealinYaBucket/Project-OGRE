#include "FastLog.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/DataModelJob.h"
DYNAMIC_FASTFLAG(ElasticEasingUseTwoPi)
DYNAMIC_FASTFLAG(TurnOffFakeEventsForInputEvents)
FASTFLAG(CheckMouseOverWithClipping)
FASTFLAG(TweenCallbacksDuringRenderStep)
/* App/v8datamodel/GuiObject.cpp — October 2013 (ctor + ZIndex + the resize
   arc: GuiObject::handleResize 0x3ABBE2 + GuiObject::getWindowRect
   0x3ABA9A + the NON-virtual parentless render entry legacyRender2d
   0x3AC2AC the bubble chat calls).
   Evidence: GuiObject C2 0x3A8E82 (GuiBase2d(name); signal/prop block TODO —
     see header; +513 = bool arg); setZIndex by Workspace::start/stop.
     getWindowRect/handleResize raws banked rarc12/rarc15, legacyRender2d's
     raw banked rarc10 (comments carry the raw lines).
   TODO: full decompile. */
#include "stdafx.h"
#include "decomp.h"
#include "V8DataModel/GuiObject.h"
#include "V8Tree/Property.h"
#include "V8DataModel/ScreenGui.h"
#include "GfxBase/Typesetter.h"
#include "V8DataModel/BillboardGui.h"
#include "Util/FastFlags.h"
#include "Util/BrickColor.h"
#include "security/SecurityContext.h"
#include "Gui/GuiDrawImage.h"
namespace RBX {
	const char* const sGuiObject = "GuiObject";
}
using namespace RBX;
REFLECTION_BEGIN();
REFLECTION_END();
// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {
}
DECOMP_SIZE_ASSERT(RBX::GuiObject, 0x21c);
// Registered at PLAYER 0x00a7bd20.
// GLOBAL: PLAYER 0x00d6f3ad
// GLOBAL: STUDIO 0x00efb97d
// FFlag::BorderSizePixelUpTo100
FASTFLAGVARIABLE(BorderSizePixelUpTo100, true)
namespace RBX {
	// The 2013 dynamic initializers (PLAYER 0x00a7bf70..0x00a7c490) build these in this order.
	// GLOBAL: PLAYER 0x00e0ec38
	// GLOBAL: STUDIO 0x00f93f00
	// GuiObject::prop_Size
	Reflection::PropDescriptor<GuiObject, UDim2> GuiObject::prop_Size("Size", category_Data, &GuiObject::getSize, &GuiObject::setSize);
	// GLOBAL: PLAYER 0x00e0f36c
	// GLOBAL: STUDIO 0x00f94634
	// GuiObject::prop_Position
	Reflection::PropDescriptor<GuiObject, UDim2> GuiObject::prop_Position("Position", category_Data, &GuiObject::getPosition, &GuiObject::setPosition);
	// GLOBAL: PLAYER 0x00e0ed84
	// GLOBAL: STUDIO 0x00f9404c
	// GuiObject::prop_BorderSizePixel
	Reflection::PropDescriptor<GuiObject, int> GuiObject::prop_BorderSizePixel("BorderSizePixel", category_Data, &GuiObject::getBorderSizePixel, &GuiObject::setBorderSizePixel);
	// GLOBAL: PLAYER 0x00e0eb54
	// GLOBAL: STUDIO 0x00f93e1c
	// GuiObject::prop_ZIndex
	Reflection::PropDescriptor<GuiObject, int> GuiObject::prop_ZIndex("ZIndex", category_Data, &GuiObject::getZIndex, &GuiObject::setZIndex);
	// GLOBAL: PLAYER 0x00e0f27c
	// GLOBAL: STUDIO 0x00f94544
	// GuiObject::prop_SizeConstraint
	Reflection::EnumPropDescriptor<GuiObject, GuiObject::SizeConstraint> GuiObject::prop_SizeConstraint("SizeConstraint", category_Data, &GuiObject::getSizeConstraint, &GuiObject::setSizeConstraint);
	// GLOBAL: PLAYER 0x00e0efa4
	// GLOBAL: STUDIO 0x00f94268
	// GuiObject::prop_BorderColor
	Reflection::PropDescriptor<GuiObject, BrickColor> GuiObject::prop_BorderColor("BorderColor", category_Data, &GuiObject::getBorderColor, &GuiObject::setBorderColor);
	// GLOBAL: PLAYER 0x00e0f39c
	// GLOBAL: STUDIO 0x00f94664
	// GuiObject::prop_BorderColor3
	Reflection::PropDescriptor<GuiObject, G3D::Color3> GuiObject::prop_BorderColor3("BorderColor3", category_Data, &GuiObject::getBorderColor3, &GuiObject::setBorderColor3);
	// GLOBAL: PLAYER 0x00e0f3c8
	// GLOBAL: STUDIO 0x00f94690
	// GuiObject::prop_BackgroundColor
	Reflection::PropDescriptor<GuiObject, BrickColor> GuiObject::prop_BackgroundColor("BackgroundColor", category_Data, &GuiObject::getBackgroundColor, &GuiObject::setBackgroundColor);
	// GLOBAL: PLAYER 0x00e0ea68
	// GLOBAL: STUDIO 0x00f93d30
	// GuiObject::prop_BackgroundColor3
	Reflection::PropDescriptor<GuiObject, G3D::Color3> GuiObject::prop_BackgroundColor3("BackgroundColor3", category_Data, &GuiObject::getBackgroundColor3, &GuiObject::setBackgroundColor3);
	// GLOBAL: PLAYER 0x00e0ebac
	// GLOBAL: STUDIO 0x00f93e74
	// GuiObject::prop_BackgroundTransparency
	Reflection::PropDescriptor<GuiObject, float> GuiObject::prop_BackgroundTransparency("BackgroundTransparency", category_Data, &GuiObject::getBackgroundTransparency, &GuiObject::setBackgroundTransparency);
	// GLOBAL: PLAYER 0x00e0f15c
	// GLOBAL: STUDIO 0x00f94424
	// GuiObject::prop_Draggable
	Reflection::PropDescriptor<GuiObject, bool> GuiObject::prop_Draggable("Draggable", category_Behavior, &GuiObject::getDraggable, &GuiObject::setDraggable);
	// GLOBAL: PLAYER 0x00e0ee0c
	// GLOBAL: STUDIO 0x00f940d0
	// GuiObject::prop_ClipsDescendants
	Reflection::PropDescriptor<GuiObject, bool> GuiObject::prop_ClipsDescendants("ClipsDescendants", category_Behavior, &GuiObject::getClipping, &GuiObject::setClipping);
	// GLOBAL: PLAYER 0x00e0ef78
	// GLOBAL: STUDIO 0x00f9423c
	// GuiObject::prop_Visible
	Reflection::PropDescriptor<GuiObject, bool> GuiObject::prop_Visible("Visible", category_Data, &GuiObject::getVisible, &GuiObject::setVisible);
	// GLOBAL: PLAYER 0x00e0ed58
	// GLOBAL: STUDIO 0x00f94020
	// GuiObject::prop_Active
	Reflection::PropDescriptor<GuiObject, bool> GuiObject::prop_Active("Active", category_Data, &GuiObject::getActive, &GuiObject::setActive);
	// GLOBAL: PLAYER 0x00e0ede0
	// GLOBAL: STUDIO 0x00f940a4
	// GuiObject::prop_Transparency
	Reflection::PropDescriptor<GuiObject, float> GuiObject::prop_Transparency("Transparency", category_Data, &GuiObject::getBackgroundTransparency, &GuiObject::setTransparencyLegacy, Reflection::PropertyDescriptor::LEGACY_SCRIPTING);
	// The remote events and their connection counts (dynamic initializers PLAYER 0x00a7c4e0..0x00a7c900).
	// GLOBAL: PLAYER 0x00e0f3f4
	// GLOBAL: STUDIO 0x00f946bc
	// event_MouseEnter
	static Reflection::RemoteEventDesc<GuiObject, void(int, int)> event_MouseEnter(&GuiObject::mouseEnterSignal, "MouseEnter", "x", "y", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
	// GLOBAL: PLAYER 0x00e0f0e0
	// GLOBAL: STUDIO 0x00f943a8
	// event_MouseLeave
	static Reflection::RemoteEventDesc<GuiObject, void(int, int)> event_MouseLeave(&GuiObject::mouseLeaveSignal, "MouseLeave", "x", "y", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
	// GLOBAL: PLAYER 0x00e0ee6c
	// GLOBAL: STUDIO 0x00f94130
	// event_MouseMoved
	static Reflection::RemoteEventDesc<GuiObject, void(int, int)> event_MouseMoved(&GuiObject::mouseMovedSignal, "MouseMoved", "x", "y", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
	// GLOBAL: PLAYER 0x00e0ecf0
	// GLOBAL: STUDIO 0x00f93fb8
	// event_MouseWheelForward
	static Reflection::RemoteEventDesc<GuiObject, void(int, int)> event_MouseWheelForward(&GuiObject::mouseWheelForwardSignal, "MouseWheelForward", "x", "y", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
	// GLOBAL: PLAYER 0x00e0f0a4
	// GLOBAL: STUDIO 0x00f9436c
	// event_MouseWheelBackward
	static Reflection::RemoteEventDesc<GuiObject, void(int, int)> event_MouseWheelBackward(&GuiObject::mouseWheelBackwardSignal, "MouseWheelBackward", "x", "y", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
	// GLOBAL: PLAYER 0x00e0f11c
	// GLOBAL: STUDIO 0x00f943e4
	// event_DragStopped
	static Reflection::RemoteEventDesc<GuiObject, void(int, int)> event_DragStopped(&GuiObject::dragStoppedSignal, "DragStopped", "x", "y", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
	// GLOBAL: PLAYER 0x00e0efd0
	// GLOBAL: STUDIO 0x00f94294
	// event_DragBegin
	static Reflection::RemoteEventDesc<GuiObject, void(UDim2)> event_DragBegin(&GuiObject::dragBeginSignal, "DragBegin", "initialPosition", Security::None, Reflection::RemoteEventCommon::SCRIPTING, Reflection::RemoteEventCommon::CLIENT_SERVER);
	// GLOBAL: PLAYER 0x00e0eaec
	// GLOBAL: STUDIO 0x00f93db4
	// GuiObject::prop_MouseEnterConnectionCount
	IMPLEMENT_EVENT_REPLICATOR(GuiObject, event_MouseEnter, "MouseEnter", MouseEnter)
	// GLOBAL: PLAYER 0x00e0ea3c
	// GLOBAL: STUDIO 0x00f93d04
	// GuiObject::prop_MouseLeaveConnectionCount
	IMPLEMENT_EVENT_REPLICATOR(GuiObject, event_MouseLeave, "MouseLeave", MouseLeave)
	// GLOBAL: PLAYER 0x00e0f24c
	// GLOBAL: STUDIO 0x00f94514
	// GuiObject::prop_MouseMovedConnectionCount
	IMPLEMENT_EVENT_REPLICATOR(GuiObject, event_MouseMoved, "MouseMoved", MouseMoved)
	// GLOBAL: PLAYER 0x00e0ea94
	// GLOBAL: STUDIO 0x00f93d5c
	// GuiObject::prop_MouseWheelForwardConnectionCount
	IMPLEMENT_EVENT_REPLICATOR(GuiObject, event_MouseWheelForward, "MouseWheelForward", MouseWheelForward)
	// GLOBAL: PLAYER 0x00e0f078
	// GLOBAL: STUDIO 0x00f94338
	// GuiObject::prop_MouseWheelBackwardConnectionCount
	IMPLEMENT_EVENT_REPLICATOR(GuiObject, event_MouseWheelBackward, "MouseWheelBackward", MouseWheelBackward)
	// GLOBAL: PLAYER 0x00e0eac0
	// GLOBAL: STUDIO 0x00f93d88
	// GuiObject::prop_DragStoppedConnectionCount
	IMPLEMENT_EVENT_REPLICATOR(GuiObject, event_DragStopped, "DragStopped", DragStopped)
	// GLOBAL: PLAYER 0x00e0f220
	// GLOBAL: STUDIO 0x00f944e8
	// GuiObject::prop_DragBeginConnectionCount
	IMPLEMENT_EVENT_REPLICATOR(GuiObject, event_DragBegin, "DragBegin", DragBegin)
	// FUNCTION: PLAYER 0x007bd250
	// FUNCTION: STUDIO 0x008d9c10
	void GuiObject::setSize(UDim2 value)
	{
		if (size != value)
		{
			size = value;
			raisePropertyChanged(prop_Size);
			checkForResize();
		}
	}
	// FUNCTION: PLAYER 0x007bd2e0
	// FUNCTION: STUDIO 0x008d9ca0
	void GuiObject::setSizeConstraint(SizeConstraint value)
	{
		if (sizeConstraint != value)
		{
			sizeConstraint = value;
			raisePropertyChanged(prop_SizeConstraint);
			checkForResize();
		}
	}
	// FUNCTION: PLAYER 0x007bd310
	// FUNCTION: STUDIO 0x008d9cd0
	void GuiObject::setPosition(UDim2 value)
	{
		if (position != value)
		{
			position = value;
			raisePropertyChanged(prop_Position);
			checkForResize();
		}
	}
	// FUNCTION: PLAYER 0x007bd3a0
	// FUNCTION: STUDIO 0x008d9d60
	void GuiObject::setClipping(bool value)
	{
		if (clipping != value)
		{
			clipping = value;
			raisePropertyChanged(prop_ClipsDescendants);
		}
	}
	// FUNCTION: PLAYER 0x007bd3d0
	// FUNCTION: STUDIO 0x008d9d90
	void GuiObject::setDraggable(bool value)
	{
		if (draggable != value)
		{
			draggable = value;
			raisePropertyChanged(prop_Draggable);
		}
	}
	// FUNCTION: PLAYER 0x007bd400
	// FUNCTION: STUDIO 0x008d9dc0
	void GuiObject::setBorderSizePixel(int value)
	{
		if (value < 0)
			value = 0;
		int maxValue = 1;
		if (FFlag::BorderSizePixelUpTo100)
			maxValue = 100;
		if (value > maxValue)
			value = maxValue;
		if (borderSizePixel != value)
		{
			borderSizePixel = value;
			raisePropertyChanged(prop_BorderSizePixel);
		}
	}
	// FUNCTION: PLAYER 0x007bd440
	// FUNCTION: STUDIO 0x008d9e00
	void GuiObject::setBackgroundColor3(G3D::Color3 value)
	{
		if (backgroundColor != value)
		{
			backgroundColor = value;
			raisePropertyChanged(prop_BackgroundColor);
			raisePropertyChanged(prop_BackgroundColor3);
		}
	}
	// FUNCTION: PLAYER 0x007bd4c0
	// FUNCTION: STUDIO 0x008d9e80
	void GuiObject::setBorderColor3(G3D::Color3 value)
	{
		if (borderColor != value)
		{
			borderColor = value;
			raisePropertyChanged(prop_BorderColor);
			raisePropertyChanged(prop_BorderColor3);
		}
	}
	// FUNCTION: PLAYER 0x007bd540
	// FUNCTION: STUDIO 0x008d9f00
	void GuiObject::setVisible(bool value)
	{
		if (visible != value)
		{
			visible = value;
			raisePropertyChanged(prop_Visible);
			if (!visible)
				m_unk0x1c0 = 0;
		}
	}
	// FUNCTION: PLAYER 0x007bd580
	// FUNCTION: STUDIO 0x008d9f40
	void GuiObject::setActive(bool value)
	{
		if (active != value)
		{
			active = value;
			raisePropertyChanged(prop_Active);
			if (!active)
				m_unk0x1c0 = 0;
		}
	}
	// FUNCTION: PLAYER 0x007bd610
	// FUNCTION: STUDIO 0x008d9fd0
	void GuiObject::setBackgroundTransparency(float value)
	{
		if (value != backgroundTransparency)
		{
			backgroundTransparency = value;
			raisePropertyChanged(prop_BackgroundTransparency);
		}
	}
	// mac: 0x3AC2AC (55B, rarc10 raw 3AC2B2..3AC2DE): see GuiObject.h for the ordering note.  Our spelling: the guard = getParent() == NULL (the +0x34 read = the landed getParent), the resize vcall = our unqualified virtual call (same dynamic dispatch as [vptr+0x98]), the tail-jmp = a plain statement (GCC's tail form carries the same (this, adorn) argument slots).
	// FUNCTION: PLAYER 0x007bd6a0
	// FUNCTION: STUDIO 0x008da060
	void GuiObject::legacyRender2d(RBX::Adorn* adorn, const G3D::Rect2D& rect)
	{
		if (getParent() == NULL)
		{
			handleResize(rect, true);
			recursiveRender2d(adorn);
		}
	}
	// GuiTarget::process: event types 1..9 are mouse events, 10 and 11 key events.
	// FUNCTION: PLAYER 0x007bd6d0
	// FUNCTION: STUDIO 0x008da090
	GuiResponse GuiObject::process(const GuiEvent& event)
	{
		if (event.isMouseEvent())
			return processMouseEvent(event);
		else if (event.isKeyEvent())
			return processKeyEvent(event);
		return GuiResponse::notSunk();
	}
	// FUNCTION: PLAYER 0x007be770
	// FUNCTION: STUDIO 0x008db0c0
	void GuiObject::setBackgroundColor(BrickColor value)
	{
		setBackgroundColor3(value.color3());
	}
	// FUNCTION: PLAYER 0x007be800
	// FUNCTION: STUDIO 0x008db150
	void GuiObject::setBorderColor(BrickColor value)
	{
		setBorderColor3(value.color3());
	}
	// STUB: PLAYER 0x007bf080
	// STUB: STUDIO 0x008dba90
	void GuiObject::renderSelectionBox(Adorn* adorn)
	{
		if (!selectionBox)
			return;
		const G3D::Rect2D rect = getRect2D();
		adorn->outlineRect2d(G3D::Rect2D::xyxy(rect.x0() - 1.0f, rect.y0() - 1.0f, rect.x1() + 1.0f, rect.y1() + 1.0f), 3.0f,
			G3D::Color4(0.1f, 0.6f, 1.0f, 1.0f));
	}
	// FUNCTION: PLAYER 0x007bf190
	// FUNCTION: STUDIO 0x008dbba0
	G3D::Rect2D GuiObject::Scale9Rect2D(const G3D::Rect2D& rect, float border, float minSize)
	{
		float scale = 1.0f;
		scale = std::min(scale, rect.width() / minSize);
		scale = std::min(scale, rect.height() / minSize);
		float xInset = border * scale;
		float yInset = border * scale;
		return G3D::Rect2D::xywh(rect.x0() + xInset, rect.y0() + yInset, rect.width() - xInset * 2, rect.height() - yInset * 2);
	}
	// FUNCTION: PLAYER 0x007bfe00
	// FUNCTION: STUDIO 0x008dc970
	void GuiObject::onPropertyChanged(const Reflection::PropertyDescriptor& descriptor)
	{
		eventReplicatorMouseEnter.onPropertyChanged(descriptor);
		eventReplicatorMouseLeave.onPropertyChanged(descriptor);
		eventReplicatorMouseMoved.onPropertyChanged(descriptor);
		eventReplicatorMouseWheelForward.onPropertyChanged(descriptor);
		eventReplicatorMouseWheelBackward.onPropertyChanged(descriptor);
		eventReplicatorDragStopped.onPropertyChanged(descriptor);
		eventReplicatorDragBegin.onPropertyChanged(descriptor);
	}
	// The 2016 security split: WritePlayer callers may use 0, everyone else 1 (minZIndex2d).
	// FUNCTION: PLAYER 0x007c1da0
	// FUNCTION: STUDIO 0x008de920
	void GuiObject::setZIndex(int value)
	{
		if (Security::Context::current().hasPermission(Security::RobloxScript))
		{
			if (value < minZIndex())
				value = minZIndex();
			else if (value > maxZIndex())
				value = maxZIndex();
		}
		else
		{
			if (value < minZIndex2d())
				value = minZIndex2d();
			else if (value > maxZIndex2d())
				value = maxZIndex2d();
		}
		if (zIndex != value)
		{
			zIndex = value;
			raisePropertyChanged(prop_ZIndex);
		}
	}
	// FUNCTION: PLAYER 0x007c34e0
	// FUNCTION: STUDIO 0x008e0060
	void GuiObject::setServerGuiObject()
	{
		serverGuiObject = true;
		eventReplicatorMouseEnter.setListenerMode(!mouseEnterSignal.empty());
		eventReplicatorMouseLeave.setListenerMode(!mouseLeaveSignal.empty());
		eventReplicatorMouseMoved.setListenerMode(!mouseMovedSignal.empty());
		eventReplicatorMouseWheelForward.setListenerMode(!mouseWheelForwardSignal.empty());
		eventReplicatorMouseWheelBackward.setListenerMode(!mouseWheelBackwardSignal.empty());
		eventReplicatorDragBegin.setListenerMode(!dragBeginSignal.empty());
		eventReplicatorDragStopped.setListenerMode(!dragStoppedSignal.empty());
	}
	// FUNCTION: PLAYER 0x007c39a0
	// FUNCTION: STUDIO 0x008e0520
	void GuiObject::forceResize()
	{
		if (GuiBase2d* parent = Instance::fastDynamicCast<GuiBase2d>(getParent()))
			handleResize(parent->getChildRect2D(), true);
	}
	// FUNCTION: PLAYER 0x007c3a00
	// FUNCTION: STUDIO 0x008e0580
	void GuiObject::checkForResize()
	{
		if (GuiBase2d* parent = Instance::fastDynamicCast<GuiBase2d>(getParent()))
			handleResize(parent->getChildRect2D(), false);
	}
	// mac: 0x3AC1EA (98B).
	// STUB: PLAYER 0x007c3a60
	// STUB: STUDIO 0x008e05e0
	bool GuiObject::askSetParent(const Instance* parent) const
	{
		if (parent == NULL)
			return false;
		if (Instance::fastDynamicCast<GuiBase2d>(parent) == NULL)
			return false;
		return !parent->askForbidChild(this);
	}
	// mac: 0x3AC01A (87B).
	// FUNCTION: PLAYER 0x007c4b00
	// FUNCTION: STUDIO 0x008e16a0
	GuiObject* GuiObject::firstAncestorClipping()
	{
		for (Instance* anc = getParent(); anc != NULL; anc = anc->getParent())
		{
			const GuiObject* go = Instance::fastDynamicCast<GuiObject>(anc);
			if (go != NULL && go->getClipping())
				return const_cast<GuiObject*>(go);
		}
		return NULL;
	}
	// The nine pieces of a sliced image drawn over rect: corners of the edge size (shrunk when rect
	// is under minSize), the rest stretched. Row by row. LTCG gave the original its own registers.
	// STUB: STUDIO 0x008db1e0
	static void splitScale9(const G3D::Rect2D& rect, const G3D::Vector2int16& scaleEdgeSize, const G3D::Vector2& minSize,
		Rect* out)
	{
		float scale = G3D::min(1.0f, (rect.x1() - rect.x0()) / minSize.x);
		scale = G3D::min(scale, (rect.y1() - rect.y0()) / minSize.y);

		const float edgeY = scaleEdgeSize.y * scale;
		const float edgeX = static_cast<float>(floor(static_cast<double>(scaleEdgeSize.x * scale)));
		const float left = edgeX + rect.x0();
		const float right = rect.x1() - edgeX;
		const float cornerY = static_cast<float>(floor(static_cast<double>(edgeY)));
		const float bottom = rect.y1() - cornerY;
		const float top = cornerY + rect.y0();

		out[0] = Rect(rect.x0(), rect.y0(), left, top);
		out[1] = Rect(left, rect.y0(), right, top);
		out[2] = Rect(right, rect.y0(), rect.x1(), top);
		out[3] = Rect(rect.x0(), top, left, bottom);
		out[4] = Rect(left, top, right, bottom);
		out[5] = Rect(right, top, rect.x1(), bottom);
		out[6] = Rect(rect.x0(), bottom, left, rect.y1());
		out[7] = Rect(left, bottom, right, rect.y1());
		out[8] = Rect(right, bottom, rect.x1(), rect.y1());
	}

	// 2016 name and parameters (GuiObject.h); Scale9Frame::render2d 0x00956f80 calls it.
	// STUB: PLAYER 0x007c4d20
	// STUB: STUDIO 0x008e18c0
	void GuiObject::render2dScale9Impl(Adorn* adorn, const ContentId& texId, const G3D::Vector2int16& scaleEdgeSize,
		const G3D::Vector2& minSize, GuiDrawImage& guiImageDraw, G3D::Rect2D& rect, GuiObject* clippingObject)
	{
		rect = getRect2D();
		Rect pieces[9];
		splitScale9(rect, scaleEdgeSize, minSize, pieces);

		if (guiImageDraw.setImage(adorn, static_cast<const TextureId&>(texId), 1, NULL))
		{
			for (unsigned int i = 0; i < 9; ++i)
			{
				const Rect& piece = pieces[i];
				if (piece.high.x - piece.low.x > 0.0f && piece.high.y - piece.low.y > 0.0f)
				{
					const unsigned int column = i % 3;
					const unsigned int row = i / 3;
					const G3D::Vector2 texul(column * (1.0f / 3.0f), row * (1.0f / 3.0f));
					const G3D::Vector2 texbr((column + 1) * (1.0f / 3.0f), (row + 1) * (1.0f / 3.0f));
					if (clippingObject)
						guiImageDraw.render2d(adorn, true, piece, Rect(clippingObject->getClippedRect()), texul, texbr, 0, false);
					else
						guiImageDraw.render2d(adorn, true, piece, texul, texbr, 0, false);
				}
			}
		}
	}
	// mac: 0x3AC072 (147B).
	G3D::Rect2D GuiObject::getClippedRect()
	{
		G3D::Rect2D out = getRect2D();
		for (GuiObject* anc = firstAncestorClipping(); anc != NULL;
			anc = anc->firstAncestorClipping())
		{
			out = out.intersect(anc->getRect2D());
		}
		return out;
	}
	// mac: 0x3AD14A (282B).
	bool GuiObject::mouseIsOver(const G3D::Vector2& point)
	{
		G3D::Rect2D rect = getRect2D();
		if (FFlag::CheckMouseOverWithClipping && firstAncestorClipping() != NULL)
			rect = getClippedRect();
		float ix = (float)(G3D::int16)(int)point.x;
		float iy = (float)(G3D::int16)(int)point.y;
		return ix >= rect.x0y0().x && rect.x1y1().x >= ix
			&& iy >= rect.x0y0().y && rect.x1y1().y >= iy;
	}
	// mac: 0x3ABA9A (327B; mangle __ZN3RBX9GuiObject13getWindowRectEPNS_9GuiBase2dE = ONE explicit GuiBase2d* start; the binary's __stdcall retn 4 = the sret struct return, and the RECEIVER slot [ebp+arg_4] is never read -- the single call site (handleResize 3ABBF4) passes this twice).  The walk (rarc15 raw): EVERY node isA(ScreenGui) -> verbatim [node+0xB0..+0xBC] copy (raw 3ABBA9..3ABBD2 = the PIC chunk loads landing on our typed ScreenGui members -- the chunk-crawl edi = ebx+24h and the PIC base = compiler artifacts); every climb STEP is gated on the PARENT isA(GuiBase2d) (raw 3ABAFC calls the sGuiBase2d-described classDescriptor), so the walk stops when the chain leaves the gui tree; after the break the stop node isA(BillboardGui) (raw 3ABB2C, sAdornmentGui described) -> verbatim [node+0xB4..+0xC0] (raw 3ABB4F..3ABB7D); else all four sret dwords = 0 (3ABB84..3ABB98).  A null start faults in the binary ([0+34h] read; the call site passes self, so the shape is unobservable) -- our walk is null-safe anyway. TODO: body (mouse enter/leave/move/wheel and drag handling).
	// STUB: PLAYER 0x007c5540
	// STUB: STUDIO 0x008e20e0
	GuiResponse GuiObject::processMouseEvent(const GuiEvent& event)
	{
		enum { MOUSE_NOTHING, MOUSE_HOVER, MOUSE_DOWN_OVER, MOUSE_DOWN_AWAY };		// m_unk0x1c0

		const bool isMouseOver = mouseIsOver(G3D::Vector2(event.mouseX, event.mouseY));
		const bool isMove = event.eventType == 5;
		const bool isLeftDown = event.eventType == 3;
		const bool isLeftUp = event.eventType == 4;
		const bool isDown = isLeftDown || event.eventType == 1;
		const bool isWheelForward = event.eventType == 8;
		const bool isWheelBackward = event.eventType == 9;
		const undefined4 state = m_unk0x1c0;

		if (isMouseOver)
		{
			if (state == MOUSE_NOTHING || state == MOUSE_DOWN_AWAY)
				mouseEnterSignal(event.mouseX, event.mouseY);
			if (isMove)
				mouseMovedSignal(event.mouseX, event.mouseY);
			if (isWheelForward)
				mouseWheelForwardSignal(event.mouseX, event.mouseY);
			if (isWheelBackward)
				mouseWheelBackwardSignal(event.mouseX, event.mouseY);
			if (isLeftDown && active && draggable)
			{
				lastMousePosition = G3D::Vector2(event.mouseX, event.mouseY);
				if (!dragging)
					dragBeginSignal(getPosition());
				dragging = true;
			}
		}
		else if (state == MOUSE_HOVER || state == MOUSE_DOWN_OVER)
			mouseLeaveSignal(event.mouseX, event.mouseY);

		if (isLeftUp && dragging)
		{
			dragStoppedSignal(event.mouseX, event.mouseY);
			dragging = false;
		}
		if (dragging)
			handleDrag(G3D::Vector2(event.mouseX, event.mouseY));

		m_unk0x1c0 = MOUSE_NOTHING;
		switch (state)
		{
		case MOUSE_NOTHING:
		case MOUSE_HOVER:
			if (isMouseOver)
				m_unk0x1c0 = isDown ? MOUSE_DOWN_OVER : MOUSE_HOVER;
			break;
		case MOUSE_DOWN_OVER:
		case MOUSE_DOWN_AWAY:
			if (isDown || isMove)
				m_unk0x1c0 = isMouseOver ? MOUSE_DOWN_OVER : MOUSE_DOWN_AWAY;
			break;
		}

		return isMouseOver && active ? GuiResponse::sunk() : GuiResponse::notSunk();
	}
	// FUNCTION: PLAYER 0x007c77c0
	// FUNCTION: STUDIO 0x008e4260
	GuiObject::GuiObject(const char* name, bool active)
		: Super(name)
		, selectionBox(false)
		, draggable(false)
		, dragging(false)
		, CONSTRUCT_EVENT_REPLICATOR(GuiObject, mouseEnterSignal, event_MouseEnter, MouseEnter)
		, CONSTRUCT_EVENT_REPLICATOR(GuiObject, mouseLeaveSignal, event_MouseLeave, MouseLeave)
		, CONSTRUCT_EVENT_REPLICATOR(GuiObject, mouseMovedSignal, event_MouseMoved, MouseMoved)
		, CONSTRUCT_EVENT_REPLICATOR(GuiObject, mouseWheelForwardSignal, event_MouseWheelForward, MouseWheelForward)
		, CONSTRUCT_EVENT_REPLICATOR(GuiObject, mouseWheelBackwardSignal, event_MouseWheelBackward, MouseWheelBackward)
		, CONSTRUCT_EVENT_REPLICATOR(GuiObject, dragStoppedSignal, event_DragStopped, DragStopped)
		, CONSTRUCT_EVENT_REPLICATOR(GuiObject, dragBeginSignal, event_DragBegin, DragBegin)
		, serverGuiObject(false)
		, clipping(false)
		, m_unk0x1c0(0)
		, size()
		, position()
		, sizeConstraint(RelativeXY)
		, borderSizePixel(1)
		, backgroundColor(BrickColor(BrickColor::brick_194).color3())
		, borderColor(BrickColor(BrickColor::brick_26).color3())
		, visible(true)
		, active(active)
		, backgroundTransparency(0.0f)
		, windowRectCache()
	{
		CONNECT_EVENT_REPLICATOR(MouseEnter);
		CONNECT_EVENT_REPLICATOR(MouseLeave);
		CONNECT_EVENT_REPLICATOR(MouseMoved);
		CONNECT_EVENT_REPLICATOR(DragStopped);
		CONNECT_EVENT_REPLICATOR(DragBegin);
		CONNECT_EVENT_REPLICATOR(MouseWheelForward);
		CONNECT_EVENT_REPLICATOR(MouseWheelBackward);
	}
	// STUB: PLAYER 0x007c87e0
	// STUB: STUDIO 0x008e52c0
	G3D::Rect2D GuiObject::getWindowRect(GuiBase2d* start)
	{
		Instance* node = start;
		while (node != NULL)
		{
			if (node->getDescriptor().isA(ScreenGui::classDescriptor()))
				return static_cast<ScreenGui*>(node)->windowRect;
			Instance* next = node->getParent();
			if (next == NULL || !next->getDescriptor().isA(GuiBase2d::classDescriptor()))
				break;
			node = next;
		}
		if (node != NULL && node->getDescriptor().isA(BillboardGui::classDescriptor()))
			return static_cast<BillboardGui*>(node)->getViewport();
		return G3D::Rect2D::xyxy(0.0f, 0.0f, 0.0f, 0.0f);
	}
	// mac: 0x3ABBE2 (113B; GuiObject's slot-38 override of GuiBase2d:: handleResize, rarc11 ZTV).  Binary ORDER: getWindowRect(this) -- raw 3ABBE9..3ABBFA passes the receiver twice ([ebp+arg_0] = [ebp+arg_4] = the self-pass, sret = var_18) -- then the VERBATIM four-dword copy into the +0x208..+0x214 cache (3ABC02..3ABC2E: sret dwords -> movss [esi+208h]/+20Ch/+210h/+214h), then the DIRECT (non-virtual; 3ABC48 mangle __ZN3RBX9GuiBase2d12 handleResizeERKN3G3D6Rect2DEb) base call with the INCOMING rect. In our spelling the verbatim copy = the plain Rect2D assign (a four-float copy, same observable).
	// FUNCTION: PLAYER 0x007c88f0
	// FUNCTION: STUDIO 0x008e53d0
	void GuiObject::handleResize(const G3D::Rect2D& rect, bool flag)
	{
		windowRectCache = getWindowRect(this);
		GuiBase2d::handleResize(rect, flag);
	}
} // namespace RBX
// EnumDesc<T> ctors, 2013 bytes (registration order, values and legacy names); they sit at the end of the file so no 2013 assert line above them moves.
#include "reflection/enumconverter.h"
#include "V8DataModel/GuiButton.h"
namespace RBX {
namespace Reflection {
// FUNCTION: PLAYER 0x007c29c0
// FUNCTION: STUDIO 0x008df540
template<>
EnumDesc<GuiObject::TweenEasingDirection>::EnumDesc()
	: EnumDescriptor("EasingDirection", typeid(GuiObject::TweenEasingDirection))
{
	addPair(GuiObject::EASING_DIRECTION_IN, "In");
	addPair(GuiObject::EASING_DIRECTION_OUT, "Out");
	addPair(GuiObject::EASING_DIRECTION_IN_OUT, "InOut");
}
template<>
const Type& Type::getSingleton<GuiObject::TweenEasingDirection>()
{
	return EnumDesc<GuiObject::TweenEasingDirection>::singleton();
}
template<> EnumRegistrar<GuiObject::TweenEasingDirection> EnumRegistrar<GuiObject::TweenEasingDirection>::registrar(0);
template<> TypeRegistrar<GuiObject::TweenEasingDirection> TypeRegistrar<GuiObject::TweenEasingDirection>::registrar(0);
// FUNCTION: PLAYER 0x007c2ae0
// FUNCTION: STUDIO 0x008df660
template<>
EnumDesc<GuiObject::TweenEasingStyle>::EnumDesc()
	: EnumDescriptor("EasingStyle", typeid(GuiObject::TweenEasingStyle))
{
	addPair(GuiObject::EASING_STYLE_LINEAR, "Linear");
	addPair(GuiObject::EASING_STYLE_SINE, "Sine");
	addPair(GuiObject::EASING_STYLE_BACK, "Back");
	addPair(GuiObject::EASING_STYLE_QUAD, "Quad");
	addPair(GuiObject::EASING_STYLE_QUART, "Quart");
	addPair(GuiObject::EASING_STYLE_QUINT, "Quint");
	addPair(GuiObject::EASING_STYLE_BOUNCE, "Bounce");
	addPair(GuiObject::EASING_STYLE_ELASTIC, "Elastic");
}
template<>
const Type& Type::getSingleton<GuiObject::TweenEasingStyle>()
{
	return EnumDesc<GuiObject::TweenEasingStyle>::singleton();
}
template<> EnumRegistrar<GuiObject::TweenEasingStyle> EnumRegistrar<GuiObject::TweenEasingStyle>::registrar(0);
template<> TypeRegistrar<GuiObject::TweenEasingStyle> TypeRegistrar<GuiObject::TweenEasingStyle>::registrar(0);
// FUNCTION: PLAYER 0x007c2c50
// FUNCTION: STUDIO 0x008df7d0
template<>
EnumDesc<GuiObject::TweenStatus>::EnumDesc()
	: EnumDescriptor("TweenStatus", typeid(GuiObject::TweenStatus))
{
	addPair(GuiObject::TWEEN_CANCELED, "Canceled");
	addPair(GuiObject::TWEEN_COMPLETED, "Completed");
}
template<>
const Type& Type::getSingleton<GuiObject::TweenStatus>()
{
	return EnumDesc<GuiObject::TweenStatus>::singleton();
}
template<> EnumRegistrar<GuiObject::TweenStatus> EnumRegistrar<GuiObject::TweenStatus>::registrar(0);
template<> TypeRegistrar<GuiObject::TweenStatus> TypeRegistrar<GuiObject::TweenStatus>::registrar(0);
// FUNCTION: PLAYER 0x007c2d60
// FUNCTION: STUDIO 0x008df8e0
template<>
EnumDesc<GuiButton::Style>::EnumDesc()
	: EnumDescriptor("ButtonStyle", typeid(GuiButton::Style))
{
	addPair(GuiButton::CUSTOM_STYLE, "Custom");
	addPair(GuiButton::ROBLOX_RED_STYLE, "RobloxButtonDefault");
	addPair(GuiButton::ROBLOX_GREY_STYLE, "RobloxButton");
}
template<>
const Type& Type::getSingleton<GuiButton::Style>()
{
	return EnumDesc<GuiButton::Style>::singleton();
}
template<> EnumRegistrar<GuiButton::Style> EnumRegistrar<GuiButton::Style>::registrar(0);
template<> TypeRegistrar<GuiButton::Style> TypeRegistrar<GuiButton::Style>::registrar(0);
} // namespace Reflection
// 2013 compiled GuiButton inside GuiObject.cpp; prop_Style lives here so EnumDesc<GuiButton::Style>'s convertToValue is emitted with singleton() inlined (PLAYER 0x0078dfd0).
// GLOBAL: PLAYER 0x00e0ec04
// GLOBAL: STUDIO 0x00f93ecc
// GuiButton::prop_Style
Reflection::EnumPropDescriptor<GuiButton, GuiButton::Style> GuiButton::prop_Style("Style", category_Data, &GuiButton::getStyle, &GuiButton::setStyle);
} // namespace RBX
// Fast variables 2013 registers from this object (initializers from PLAYER 0x00a7bd40, STUDIO 0x00b2e900).
#include "FastLog.h"
FASTFLAGVARIABLE(SinkActiveGuiObjectMouseEvents, true)
// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Network/Players.h"
#include "Gui/Adorn.h"
#include "Gui/Guidraw.h"
#include <complex>
#include "V8DataModel/TweenService.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/PlayerGui.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/UserInputService.h"
#include "v8datamodel/GuiService.h"
#include "v8datamodel/ImageLabel.h"
#include "V8DataModel/ScriptContext.h"
#include "script/ThreadRef.h"
#include "Util/standardout.h"
#include "decomp.h"
namespace RBX {
namespace {
static void fireTweenCallback(boost::function<void(GuiObject::TweenStatus)> callback, GuiObject::TweenStatus status)
{
	callback(status);
}
}

// FUNCTION: STUDIO 0x008dc900
GuiObject::Tween::Tween(const UDim2& start, const UDim2& end, float totalTime, TweenEasingDirection style, TweenEasingStyle variance, float delayTime)
	: start(start), end(end), elapsedTime(0.0f), totalTime(totalTime), style(style), variance(variance), delayTime(delayTime)
{
}

// STUB: PLAYER 0x007c7c10
// STUB: STUDIO 0x008e46f0
void GuiObject::UpdateTween(Tween& tween, GuiObject* obj, boost::function<void(GuiObject*, UDim2)> updateFunc, float timeStep)
{
	if (tween.delayTime > 0.0f)
	{
		tween.delayTime -= timeStep;
		if (tween.delayTime > 0.0f)
			return;

		updateFunc(obj, tween.start);
		tween.elapsedTime += std::abs(std::complex<float>(tween.delayTime));
	}
	else
	{
		tween.elapsedTime += timeStep;
	}

	if (tween.elapsedTime >= tween.totalTime)
	{
		updateFunc(obj, tween.end);
		if (!tween.callback.empty())
		{
			if (DataModel* dataModel = DataModel::get(obj))
				dataModel->submitTask(boost::bind(&fireTweenCallback, tween.callback, TWEEN_COMPLETED), DataModelJob::Write);
			tween.callback.clear();
		}
	}
	else
	{
		updateFunc(obj, TweenInterpolate(tween.style, tween.variance, tween.elapsedTime, tween.totalTime, tween.start, tween.end));
	}
}
//- bool GuiObject::tweenPosition(UDim2 endPosition, TweenEasingDirection style, TweenEasingStyle variance,float time,  bool overwrite, Lua::WeakFunctionRef callback) - { - STUB(0x7d00018b); - } - bool GuiObject::tweenSize(UDim2 endSize, TweenEasingDirection style, TweenEasingStyle variance, float time, bool overwrite, Lua::WeakFunctionRef callback) - { - STUB(0x7d00018a); - } - bool GuiObject::tweenSizeAndPosition(UDim2 endSize, UDim2 endPosition, TweenEasingDirection style, TweenEasingStyle variance, float time, bool overwrite, Lua::WeakFunctionRef callback) - { - STUB(0x7d000189); - }
// STUB: PLAYER 0x007c81e0
// STUB: STUDIO 0x008e4c40
bool GuiObject::tweenPositionDelay(UDim2 startPosition, UDim2 endPosition, float time, TweenEasingDirection style, TweenEasingStyle variance, float delayTime, bool overwrite, boost::function<void(TweenStatus)> callback)
{
	TweenService* tweenService = ServiceProvider::create<TweenService>(this);
	if (!tweenService)
		throw std::runtime_error("Can only tween objects in the workspace");

	if (!tweens)
	{
		tweens.reset(new Tweens());
		tweenService->addTweeningObject(shared_from(this));
	}

	if (tweens->positionTween)
	{
		if (!overwrite)
			return false;

		if (!tweens->positionTween->callback.empty())
		{
			if (DataModel* dataModel = DataModel::get(this))
				dataModel->submitTask(boost::bind(&fireTweenCallback, tweens->positionTween->callback, TWEEN_CANCELED), DataModelJob::Write);
		}
		tweens->positionTween.reset();
	}

	RBXASSERT(!tweens->positionTween);
	tweens->positionTween.reset(new Tween(startPosition, endPosition, time, style, variance, delayTime));
	tweens->positionTween->callback = callback;
	return true;
}
// STUB: PLAYER 0x007c8420
// STUB: STUDIO 0x008e4f00
bool GuiObject::tweenSizeDelay(UDim2 startSize, UDim2 endSize, float time, TweenEasingDirection style, TweenEasingStyle variance, float delayTime, bool overwrite, boost::function<void(TweenStatus)> callback)
{
	TweenService* tweenService = ServiceProvider::create<TweenService>(this);
	if (!tweenService)
		throw std::runtime_error("Can only tween objects in the workspace");

	if (!tweens)
	{
		tweens.reset(new Tweens());
		tweenService->addTweeningObject(shared_from(this));
	}

	if (tweens->sizeTween)
	{
		if (!overwrite)
			return false;

		if (!tweens->sizeTween->callback.empty())
		{
			if (DataModel* dataModel = DataModel::get(this))
				dataModel->submitTask(boost::bind(&fireTweenCallback, tweens->sizeTween->callback, TWEEN_CANCELED), DataModelJob::Write);
		}
		tweens->sizeTween.reset();
	}

	RBXASSERT(!tweens->sizeTween);
	tweens->sizeTween.reset(new Tween(startSize, endSize, time, style, variance, delayTime));
	tweens->sizeTween->callback = callback;
	return true;
}
// FUNCTION: PLAYER 0x007c86d0
// FUNCTION: STUDIO 0x008e51b0
bool GuiObject::tweenStep(const double& timeStep)
{
	if(!tweens)
		return true;
	if(tweens->positionTween){
		UpdateTween(*(tweens->positionTween), this, &GuiObject::setPosition, (float)timeStep);
		if(tweens->positionTween->isDone())
			tweens->positionTween.reset();
	}
	if(tweens->sizeTween){
		UpdateTween(*(tweens->sizeTween), this, &GuiObject::setSize, (float)timeStep);
		if(tweens->sizeTween->isDone())
			tweens->sizeTween.reset();
	}
	if(tweens->empty())
		tweens.reset();
	return !tweens;
}
// Lua tween API (2013 TweenSize, TweenPosition, TweenSizeAndPosition).
namespace {
// STUB: STUDIO 0x008e4910
static void callTweenLuaCallback(boost::shared_ptr<GuiObject> self, Lua::WeakFunctionRef callback, bool deferred, GuiObject::TweenStatus status)
{
	if (callback.empty())
		return;

	try
	{
		shared_ptr<Reflection::Tuple> args(new Reflection::Tuple());
		args->values.push_back(status);
		Lua::callCallback(callback, args, boost::intrusive_ptr<Lua::WeakThreadRef>());
	}
	catch (std::exception& e)
	{
		StandardOut::singleton()->printf(MESSAGE_ERROR, "%s", e.what());
	}
}
}

// STUB: STUDIO 0x008e7580
bool GuiObject::tweenSize(UDim2 endSize, TweenEasingDirection style, TweenEasingStyle variance, float time, bool overwrite, Lua::WeakFunctionRef callback)
{
	return tweenSizeDelay(getSize(), endSize, time, style, variance, 0.0f, overwrite,
		boost::bind(&callTweenLuaCallback, shared_from(this), callback, false, _1));
}

// STUB: STUDIO 0x008e7b20
bool GuiObject::tweenPosition(UDim2 endPosition, TweenEasingDirection style, TweenEasingStyle variance, float time, bool overwrite, Lua::WeakFunctionRef callback)
{
	return tweenPositionDelay(getPosition(), endPosition, time, style, variance, 0.0f, overwrite,
		boost::bind(&callTweenLuaCallback, shared_from(this), callback, false, _1));
}

// STUB: STUDIO 0x008e7c50
bool GuiObject::tweenSizeAndPosition(UDim2 endSize, UDim2 endPosition, TweenEasingDirection style, TweenEasingStyle variance, float time, bool overwrite, Lua::WeakFunctionRef callback)
{
	if (!overwrite && tweens && !tweens->empty())
		return false;

	const bool sizeResult = tweenSize(endSize, style, variance, time, overwrite, callback);
	const bool positionResult = tweenPosition(endPosition, style, variance, time, overwrite, callback);
	return positionResult && sizeResult;
}

static Reflection::BoundFuncDesc<GuiObject, bool(UDim2, GuiObject::TweenEasingDirection, GuiObject::TweenEasingStyle, float, bool, Lua::WeakFunctionRef)> func_TweenSize(&GuiObject::tweenSize, "TweenSize", "endSize", "easingDirection", GuiObject::EASING_DIRECTION_OUT, "easingStyle", GuiObject::EASING_STYLE_QUAD, "time", 1.0f, "override", false, "callback", Lua::WeakFunctionRef(), Security::None);
static Reflection::BoundFuncDesc<GuiObject, bool(UDim2, GuiObject::TweenEasingDirection, GuiObject::TweenEasingStyle, float, bool, Lua::WeakFunctionRef)> func_TweenPosition(&GuiObject::tweenPosition, "TweenPosition", "endPosition", "easingDirection", GuiObject::EASING_DIRECTION_OUT, "easingStyle", GuiObject::EASING_STYLE_QUAD, "time", 1.0f, "override", false, "callback", Lua::WeakFunctionRef(), Security::None);
static Reflection::BoundFuncDesc<GuiObject, bool(UDim2, UDim2, GuiObject::TweenEasingDirection, GuiObject::TweenEasingStyle, float, bool, Lua::WeakFunctionRef)> func_TweenSizeAndPosition(&GuiObject::tweenSizeAndPosition, "TweenSizeAndPosition", "endSize", "endPosition", "easingDirection", GuiObject::EASING_DIRECTION_OUT, "easingStyle", GuiObject::EASING_STYLE_QUAD, "time", 1.0f, "override", false, "callback", Lua::WeakFunctionRef(), Security::None);

// STUB: PLAYER 0x007bd9f0
// STUB: STUDIO 0x008da340
UDim2 GuiObject::TweenInterpolate(TweenEasingDirection style, TweenEasingStyle variance, 
								  float elapsedTime, float totalTime, const UDim2& startValue, const UDim2& endValue)
{
	switch(variance)
	{
	case EASING_STYLE_LINEAR:	
		return (endValue-startValue) * (elapsedTime/totalTime) + startValue;
	case EASING_STYLE_SINE:
	{
		float factor = 1;
		switch(style)
		{
		case EASING_DIRECTION_IN:
			factor = 1 - cos(elapsedTime/totalTime * Math::piHalf());
			break;
		case EASING_DIRECTION_OUT:
			factor = sin(elapsedTime/totalTime * Math::piHalf());
			break;
		case EASING_DIRECTION_IN_OUT:
			factor =  -0.5 * (cos(Math::pi()*elapsedTime/totalTime) - 1);
			break;
		}
		return (endValue-startValue) * factor + startValue;
	}
	case EASING_STYLE_BACK:
	{
		float factor = 1;
		const float s = 1.70158;
		switch(style)
		{
			case EASING_DIRECTION_IN:
			{
				const float t = elapsedTime/totalTime;
				factor = t*t*((s + 1)*t - s);
				break;
			}
			case EASING_DIRECTION_OUT:
			{
				const float t = elapsedTime/totalTime-1;
				factor = t*t*((s+1)*t+s) + 1;
				break;
			}
			case EASING_DIRECTION_IN_OUT:
			{
				float t = elapsedTime / (totalTime*0.5);
				if(t < 1)
					factor = 0.5*t*t*(((s*1.525) + 1)*t - (s*1.525));
				else{
					t -= 2;
					factor = 0.5*(t*t*(((s*1.525)+1)*t+(s*.1525)) + 2);
				}
				break;
			}
		}
		return ( endValue-startValue) * factor + startValue;
	}
	case EASING_STYLE_QUAD:
	{
		float factor = 1;
		switch(style)
		{
			case EASING_DIRECTION_IN:
			{
				float t = elapsedTime/totalTime;
				factor = t*t;
				break;
			}
			case EASING_DIRECTION_OUT:
			{
				float t = elapsedTime/totalTime;
				factor = -t*(t-2);
				break;
			}
			case EASING_DIRECTION_IN_OUT:
			{
				float t = elapsedTime/(totalTime * 0.5);
				if (t < 1) 
					factor = 0.5*t*t;
				else
					factor = -0.5 * ((t-1)*(t-3) - 1);
				break;
			}
		}
		return (endValue-startValue)*factor + startValue;
	}
	case EASING_STYLE_QUART:
	{
		float factor = 1;
		switch(style){
			case EASING_DIRECTION_IN:
			{
				const float t = elapsedTime/totalTime;
				factor = pow(t, 4);
				break;
			}
			case EASING_DIRECTION_OUT:
			{
				const float t = elapsedTime/totalTime - 1;
				factor = -(pow(t, 4)-1);
				break;
			}
			case EASING_DIRECTION_IN_OUT:
			{
				const float t = elapsedTime/(totalTime * 0.5);
				if (t < 1) 
					factor = 0.5 * pow(t,4);
				else
					factor = -0.5 * (pow(t-2, 4) -2);
				break;
			}
		}
		return (endValue-startValue)*factor + startValue;
	}
	case EASING_STYLE_QUINT:
	{
		float factor = 1;
		switch(style){
			case EASING_DIRECTION_IN:
			{
				const float t = elapsedTime/totalTime;
				factor = pow(t,5);
				break;
			}
			case EASING_DIRECTION_OUT:
			{
				const float t = elapsedTime/totalTime - 1;
				factor = pow(t,5) + 1;
				break;
			}
			case EASING_DIRECTION_IN_OUT:
			{
				const float t = elapsedTime/(totalTime * 0.5);
				if(t < 1)
					factor = 0.5*pow(t,5);
				else
					factor = 0.5*(pow(t-2, 5) + 2);
				break;
			}
		}
		return (endValue-startValue)*factor + startValue;
	}
	case EASING_STYLE_BOUNCE:
	{
		switch(style){
			case EASING_DIRECTION_IN:
				return (endValue-startValue) - TweenInterpolate(EASING_DIRECTION_OUT, EASING_STYLE_BOUNCE, totalTime-elapsedTime, totalTime, UDim2(), endValue-startValue) + startValue;
			case EASING_DIRECTION_OUT:
			{
				const float timePercent = elapsedTime/totalTime;
				float factor = 1;
				if(timePercent < 1/2.75)
					factor = 7.5625*pow(timePercent,2);
				else if(timePercent < 2/2.75)
					factor = 7.5625*pow(timePercent-1.5/2.75, 2) + .75;
				else if(timePercent < 2.5/2.75)
					factor = 7.5625*pow(timePercent-2.25/2.75, 2) + .9375;
				else
					factor = 7.5625*pow(timePercent-2.625/2.75, 2) + .984375;
				return (endValue-startValue)*factor + startValue;
			}
			case EASING_DIRECTION_IN_OUT:
				if(elapsedTime < totalTime*0.5)
					return TweenInterpolate(EASING_DIRECTION_IN, EASING_STYLE_BOUNCE, elapsedTime*2, totalTime, UDim2(), endValue-startValue)*0.5 + startValue;
				else
					return TweenInterpolate(EASING_DIRECTION_OUT, EASING_STYLE_BOUNCE, elapsedTime*2-totalTime, totalTime, UDim2(), endValue-startValue)*0.5 + (endValue-startValue)*.5 + startValue;
			default:
				RBXASSERT(0);
				return UDim2();
		}
	}
	case EASING_STYLE_ELASTIC:
	{
		if(elapsedTime == 0)
			return startValue;
		float t = elapsedTime/totalTime;
		if(t >= 1)
			return endValue;

		float factor = 1;
		switch(style) {
			case EASING_DIRECTION_IN:
			{
				float p = totalTime * .3;
				float s = p / 4;
				t -= 1;
				factor = -(pow(2,10*t) * sin((t*totalTime-s)*(DFFlag::ElasticEasingUseTwoPi ? Math::twoPi() : Math::piHalf())/p));
				break;
			}
			case EASING_DIRECTION_OUT:
			{
				float p=totalTime*.3;
				float s = p/4;
				factor = 1 + pow(2,-10*t) * sin( (t*totalTime-s)*(DFFlag::ElasticEasingUseTwoPi ? Math::twoPi() : Math::piHalf())/p );
				break;
			}
			case EASING_DIRECTION_IN_OUT:
			{
				t = elapsedTime / (totalTime * 0.5);
				float p=totalTime*(.3*1.5);
				float s = p/4;

				if (t < 1) {
					t -= 1;
					factor = -.5 * pow(2,10*t) * sin( (t*totalTime-s)*(DFFlag::ElasticEasingUseTwoPi ? Math::twoPi() : Math::piHalf())/p );
				}
				else {
					t -= 1;
					factor = 1 + 0.5 * pow(2,-10*t) * sin( (t*totalTime-s)*(DFFlag::ElasticEasingUseTwoPi ? Math::twoPi() : Math::piHalf())/p );
				}
				break;
			}
		}
		return (endValue-startValue)*factor + startValue;
	}
	default:
		RBXASSERT(0);
		return UDim2();
	}
}

Vector2 GuiObject::getAbsolutePosition() const
{
    if (GuiService* guiService = RBX::ServiceProvider::find<GuiService>(this))
    {
        Vector4 guiInset = guiService->getGlobalGuiInset();
        return Vector2(absolutePosition.x - guiInset.x, absolutePosition.y - guiInset.y);
    }
    return absolutePosition;
}

void GuiObject::handleDrag(RBX::Vector2 mousePosition)
{	
	if(mousePosition != lastMousePosition)
	{
		Vector2 mouseDelta = mousePosition - lastMousePosition;
		setPosition(RBX::UDim2(position.x.scale,position.x.offset + mouseDelta.x, position.y.scale,position.y.offset + mouseDelta.y));
		lastMousePosition = mousePosition;
	}
}

//- void GuiObject::handleDragging(const UIEvent& uiEvent)
//- {
//- STUB(0x7d000186);
//- }

void GuiObject::handleDragBegin(Vector2 mousePosition)
{
	lastMousePosition = mousePosition;
}

bool GuiObject::descendantOfBillboardGui()
{
	Instance* parent = getParent();
	if(!parent)
		return false;
	else if( parent->fastDynamicCast<BillboardGui>() )
		return true;
	
	if(GuiObject* guiObject = parent->fastDynamicCast<GuiObject>())
		return guiObject->descendantOfBillboardGui();

	return false;
}

bool GuiObject::recalculateAbsolutePlacement(const Rect2D& parentViewport)
{
	STUB(0x7d0001c8);
	return bool();
}

void GuiObject::setRotation(float value)
{
	STUB(0x7d0001c7);
}

//- bool GuiObject::setAbsoluteRotation(const Rotation2D& value)
//- {
//- STUB(0x7d0001c6);
//- }

void GuiObject::setSelectionImageObject(GuiObject* value)
{
	STUB(0x7d0001c5);
}

void GuiObject::setSelectable(bool value)
{
	STUB(0x7d0001c4);
}

GuiObject* GuiObject::getNextSelectionUp() const
{
	STUB(0x7d0001c3);
	return 0;
}

void GuiObject::setNextSelectionUp(GuiObject* value)
{
	STUB(0x7d0001c2);
}

GuiObject* GuiObject::getNextSelectionDown() const
{
	STUB(0x7d0001c1);
	return 0;
}

void GuiObject::setNextSelectionDown(GuiObject* value)
{
	STUB(0x7d0001c0);
}

GuiObject* GuiObject::getNextSelectionLeft() const
{
	STUB(0x7d0001bf);
	return 0;
}

void GuiObject::setNextSelectionLeft(GuiObject* value)
{
	STUB(0x7d0001be);
}

GuiObject* GuiObject::getNextSelectionRight() const
{
	STUB(0x7d0001bd);
	return 0;
}

void GuiObject::setNextSelectionRight(GuiObject* value)
{
	STUB(0x7d0001bc);
}

// FUNCTION: PLAYER 0x007bd5c0
// FUNCTION: STUDIO 0x008d9f80
void GuiObject::onAncestorChanged(const AncestorChanged& uiEvent)
{
	Super::onAncestorChanged(uiEvent);

	if(!serverGuiObject && Network::Players::serverIsPresent(this,false)){
		setServerGuiObject();
	}

	checkForResize();
}

float GuiObject::getRenderBackgroundAlpha() const
{
	return G3D::clamp(1.0f - getBackgroundTransparency(), 0.0f, 1.0f);

}

Color4 GuiObject::getRenderBackgroundColor4() const
{
	return Color4(getBackgroundColor3(), getRenderBackgroundAlpha());
}

// STUB: STUDIO 0x008e5420
void GuiObject::render2d(Adorn* adorn)
{
	Rect2D rect;
	render2dImpl(adorn, getRenderBackgroundColor4(), rect);
	renderSelectionBox(adorn);
}

// The largest size from 8 to 48 at which the text fits the rectangle.
// STUB: STUDIO 0x008e1b50
float GuiObject::getScaledFontSize(const Rect2D& rect, const std::string& text, TextService::Font font, bool textWrap, float fontSize)
{
	if (TextService* textService = ServiceProvider::create<TextService>(this))
	{
		if (boost::shared_ptr<Typesetter> typesetter = textService->getTypesetter(font))
		{
			float best = 8.0f;
			float low = 8.0f;
			float high = 48.0f;
			do
			{
				const float middle = floor((high - low) * 0.5f) + low;
				bool fits = false;
				typesetter->measure(text, middle, textWrap ? rect.wh() : Vector2::zero(), reinterpret_cast<int>(&fits));		// the declaration calls this bool* an int
				if (fits && middle > best)
				{
					best = middle;
					low = middle + 1.0f;
				}
				else
					high = middle - 1.0f;
			}
			while (high >= best);
			return best;
		}
	}
	return fontSize;
}

// STUB: STUDIO 0x008e1d40
Vector2 GuiObject::render2dTextImpl(Adorn* adorn, const Rect2D& rect, const std::string& text, TextService::Font font,
	TextService::FontSize fontSize, const Color4& textColor, const Color4& textStrokeColor, bool textWrap, bool textScale,
	TextService::XAlignment xalign, TextService::YAlignment yalign)
{
	static const float sizes[] = { 8.0f, 9.0f, 10.0f, 11.0f, 12.0f, 14.0f, 18.0f, 24.0f, 36.0f, 48.0f };
	float size = sizes[fontSize];
	if (textScale)
		size = getScaledFontSize(rect, text, font, textWrap, size);

	Vector2 pos;
	switch (xalign)
	{
	case TextService::XALIGNMENT_LEFT: pos.x = rect.x0(); break;
	case TextService::XALIGNMENT_RIGHT: pos.x = rect.x1(); break;
	case TextService::XALIGNMENT_CENTER: pos.x = (rect.x1() + rect.x0()) * 0.5f; break;
	}
	switch (yalign)
	{
	case TextService::YALIGNMENT_TOP: pos.y = rect.y0(); break;
	case TextService::YALIGNMENT_CENTER: pos.y = (rect.y1() + rect.y0()) * 0.5f; break;
	case TextService::YALIGNMENT_BOTTOM: pos.y = rect.y1(); break;
	}

	Rect2D clippingRect = clipping ? rect : Rect2D::xyxy(-1, -1, -1, -1);
	if (GuiObject* clippingObject = firstAncestorClipping())
	{
		clippingRect = clippingObject->getClippedRect();
		if (clipping)
			clippingRect = clippingRect.intersect(rect);
	}
	return adorn->drawFont2D(text, pos, size, textColor, textStrokeColor, TextService::ToTextFont(font), TextService::ToTextXAlign(xalign),
		TextService::ToTextYAlign(yalign), textWrap ? rect.wh() : Vector2::zero(), clippingRect);
}

// FUNCTION: STUDIO 0x008e54d0
Vector2 GuiObject::render2dTextImpl(Adorn* adorn, const Color4& backgroundColor, const std::string& text, TextService::Font font,
	TextService::FontSize fontSize, const Color4& textColor, const Color4& textStrokeColor, bool textWrap, bool textScale,
	TextService::XAlignment xalign, TextService::YAlignment yalign)
{
	Rect2D rect;
	render2dImpl(adorn, backgroundColor, rect);
	return render2dTextImpl(adorn, rect, text, font, fontSize, textColor, textStrokeColor, textWrap, textScale, xalign, yalign);
}

//Common base that saves the rect for later use
// STUB: STUDIO 0x008e1760
void GuiObject::render2dImpl(	Adorn* adorn, 
								const Color4& _backgroundColor,
								Rect2D& rect)
{
	rect = getRect2D();
	if (_backgroundColor.a > 0.0f)
	{
		const int border = borderSizePixel;
		const Color4 color(borderColor, _backgroundColor.a);
		if (GuiObject* clippingObject = firstAncestorClipping())
		{
			adorn->rect2d(rect, clippingObject->getClippedRect(), _backgroundColor);
			if (border > 0)
				adorn->outlineRect2d(rect, border, color, clippingObject->getClippedRect());
		}
		else
		{
			adorn->rect2d(rect, _backgroundColor);
			if (border > 0)
				adorn->outlineRect2d(rect, border, color);
		}
	}
}

void GuiObject::renderSelectionFrame(Adorn* adorn, GuiObject* baseSelectionObject)
{
	STUB(0x7d0001ba);
}

void GuiObject::renderStudioSelectionBox(Adorn* adorn)
{
	STUB(0x7d0001b9);
}

void GuiObject::render2dScale9Impl2(Adorn* adorn,
                                    const TextureId& texId,
                                    GuiDrawImage& guiImageDraw,
                                    Rect2D& scaleRect,
                                    GuiObject* clippingObject,
                                    Color4& color,
									Rect2D* overrideRect,
									Rect2D* imageOffsetRect)
{
	STUB(0x7d0001b8);
}

//- Vector2 GuiObject::render2dTextImpl(	Adorn* adorn,
//- const Color4& _backgroundColor,
//- const std::string& _textName,
//- TextService::Font		_font,
//- TextService::FontSize _fontSizeEnum,
//- const Color4& _textColor,
//- const Color4& _textStrokeColor,
//- bool _textWrap,
//- bool _textScale,
//- TextService::XAlignment _xalignment,
//- TextService::YAlignment _yalignment)
//- {
//- STUB(0x7d0001ef);
//- }

//- float GuiObject::getFontSizeScale(bool _textScale, bool _textWrap, TextService::FontSize _fontSizeEnum, const Rect2D& rect)
//- {
//- STUB(0x7d0001ee);
//- }

//- float GuiObject::getScaledFontSize( const Rect2D&		rect,
//- const std::string&	_textName,
//- TextService::Font	_font,
//- bool				_textWrap,
//- float				_fontSize)
//- {
//- STUB(0x7d0001ed);
//- }

//- void GuiObject::fireGenericInputEvent(const UIEvent& uiEvent)
//- {
//- STUB(0x7d0001ec);
//- }

//- void GuiObject::fireGestureEvent(const UserInputService::Gesture& gesture, const shared_ptr<const RBX::Reflection::ValueArray>& touchPositions, const shared_ptr<const Reflection::Tuple>& args)
//- {
//- STUB(0x7d0001eb);
//- }

//- GuiResponse GuiObject::processGesture(const UserInputService::Gesture& gesture, const shared_ptr<const RBX::Reflection::ValueArray>& touchPositions, const shared_ptr<const Reflection::Tuple>& args)
//- {
//- STUB(0x7d0001ea);
//- }

//- GuiResponse GuiObject::processKeyEvent(const UIEvent& uiEvent)
//- {
//- STUB(0x7d0001e9);
//- }

//- GuiResponse GuiObject::processTouchEvent(const UIEvent& uiEvent)
//- {
//- STUB(0x7d0001e8);
//- }

//- GuiResponse GuiObject::processGamepadEvent(const UIEvent& uiEvent)
//- {
//- STUB(0x7d0001e7);
//- }

//- GuiResponse GuiObject::processMouseEventInternal(const UIEvent& uiEvent, bool fireEvents)
//- {
//- STUB(0x7d0001e6);
//- }

void GuiObject::draggingEnded(const shared_ptr<Instance>& uiEvent)
{
	STUB(0x7d00020a);
}

bool GuiObject::isCurrentlyVisible()
{
	// Huh? This line of code doesn't make sense to me:  -Erik
	// this code is used to see if this object is being rendered, so
	// if the object itself, or any of its parents are not not set to render
	// we should return false
	if(getVisible() == false)
		return false;

	Rect2D clippedRect = getRect2D();

	if (clippedRect.wh().length() > 0.0f)
	{
		if (GuiObject* clippingObject = firstAncestorClipping())
		{
			clippedRect = clippedRect.intersect(clippingObject->getClippedRect());
			if (clippedRect.wh() == Vector2::zero())
			{
				return false;
			}
		}

		if (GuiService* guiService = RBX::ServiceProvider::find<GuiService>(this))
		{
			Vector2 screenRes = guiService->getScreenResolution();
			if (!clippedRect.intersects(Rect2D::xywh(Vector2::zero() + guiService->getGlobalGuiInset().xy(),screenRes)))
				return false;
		}
	}

	if (GuiObject* parentGuiObject = Instance::fastDynamicCast<GuiObject>(getParent()))
		return parentGuiObject->isCurrentlyVisible();
	
	if (Instance::fastDynamicCast<RBX::ScreenGui>(getParent()))
		return true;
	
	return false;
}

bool GuiObject::isSelectedObject()
{
	if (GuiService* guiService = RBX::ServiceProvider::find<GuiService>(this))
	{
		if (GuiObject* selectedGuiObject = guiService->getSelectedGuiObject())
		{
			return selectedGuiObject == this;
		}
	}

	return false;
}

//- Rect2D GuiButton::getChildRect2D() const
//- {
//- STUB(0x7d000209);
//- }

//- void GuiButton::render2dButtonImpl(Adorn* adorn, Rect2D& rect)
//- {
//- STUB(0x7d000208);
//- }

//- GuiResponse GuiButton::processTouchEvent(const UIEvent& uiEvent)
//- {
//- STUB(0x7d00021e);
//- }

//- GuiResponse GuiButton::checkForSelectedObjectClick(const UIEvent& uiEvent)
//- {
//- STUB(0x7d00021d);
//- }

//- GuiResponse GuiButton::processKeyEvent(const UIEvent& uiEvent)
//- {
//- STUB(0x7d00021c);
//- }

//- GuiResponse GuiButton::processGamepadEvent(const UIEvent& uiEvent)
//- {
//- STUB(0x7d00021b);
//- }

//- GuiResponse GuiButton::processMouseEvent(const UIEvent& uiEvent)
//- {
//- STUB(0x7d00021a);
//- }
}
// --- end of 2016 members ---
