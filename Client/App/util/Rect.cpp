

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {

}

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Util/Rect.h"
#include "rbx/Debug.h"
#include "decomp.h"
namespace RBX {
// 0.0 to 1.0;

Rect::Location Rect::pointInBorder(const G3D::Vector2& point, 
									 float borderRatio)
{
	G3D::Vector2 delta = high * borderRatio;

	if (point.x < delta.x)				return LEFT;
	if (point.x > (high.x - delta.x))	return RIGHT;
	if (point.y < delta.y)				return TOP;
	if (point.y > (high.y - delta.y))	return BOTTOM;
	return NONE;
}
void Rect::unionWith(const Rect& other)
{
	low.x = G3D::min(low.x, other.low.x);
	low.y = G3D::min(low.y, other.low.y);
	high.x = G3D::max(high.x, other.high.x);
	high.y = G3D::max(high.y, other.high.y);
}
// FUNCTION: PLAYER 0x0072f220
// FUNCTION: STUDIO 0x008459f0
Vector2 Rect::positionPoint(Location xLocation, Location yLocation) const
{
	Vector2 answer = center();
	switch (xLocation)
	{
	case CENTER:	break;
	case LEFT:		answer.x = low.x; break;
	case RIGHT:		answer.x = high.x; break;
	default:		RBXASSERT(0);	break;
	}	

	switch (yLocation)
	{
	case CENTER:	break;
	case TOP:		answer.y = low.y; break;
	case BOTTOM:	answer.y = high.y; break;
	default:		RBXASSERT(0);	break;
	}	

	return answer;
}

// FUNCTION: PLAYER 0x0072f330
// FUNCTION: STUDIO 0x00845b00
Rect Rect::positionChild(const Rect& child, Location xLocation, Location yLocation) const
{
	Vector2 answer;
	Vector2 childSize = child.size();






















	switch (xLocation)
	{
		case LEFT:		answer.x = low.x; break;
		case CENTER:	answer.x = 0.5f * (high.x - childSize.x); break;
		case RIGHT:		answer.x = high.x - childSize.x; break;
		default:		RBXASSERT(0);	break;
	}	

	switch (yLocation)
	{
		case TOP:		answer.y = low.y; break;
		case CENTER:	answer.y = 0.5f * (high.y - childSize.y); break;
		case BOTTOM:	answer.y = high.y - childSize.y; break;
		default:		RBXASSERT(0);	break;
	}	
	return Rect(answer, answer + childSize);
}
}
// --- end of 2016 members ---
