/* App/v8kernel/Connector.cpp -- October 2013 (connector base).
   Body: computeCanThrottle 0x526464 (batch257). */

#include "stdafx.h"
#include "V8Kernel/Point.h"
#include "Util/Math.h"

#include "V8Kernel/Connector.h"
#include "V8Kernel/Body.h"

namespace RBX {

	// mac: 0x526464 (batch257: getBody(0/1) via vtbl+28, AND of Body+56).
	// FUNCTION: PLAYER 0x008b9d80
	// FUNCTION: STUDIO 0x009c3ad0
	bool Connector::computeCanThrottle()
	{
		return (getBody(body0)->getCanThrottle() && getBody(body1)->getCanThrottle());


	}

} // namespace RBX

namespace RBX {

inline void PointToPointBreakConnector::forceToPoints(const G3D::Vector3& force)
{
	point0->force += -force;
	point1->force += force;
}

// FUNCTION: PLAYER 0x008b9db0
// FUNCTION: STUDIO 0x009c3b00
Body* PointToPointBreakConnector::getBody(BodyIndex id)
{
	return id == body0 ? point0->getBody() : point1->getBody();
}

// FUNCTION: PLAYER 0x008b9f90
// FUNCTION: STUDIO 0x009c3ce0
float PointToPointBreakConnector::potentialEnergy()
{
	const float length = (point1->worldPos - point0->worldPos).length();
	return length * k * length * 0.5f;
}

// STUB: PLAYER 0x008ba260
// STUB: STUDIO 0x009c3fb0
void PointToPointBreakConnector::computeForce(bool throttling)
{
	G3D::Vector3 force = -k * (point1->worldPos - point0->worldPos);

	forceToPoints(force);

	broken = fabsf(force.x) + fabsf(force.y) + fabsf(force.z) > breakForce;
}

// FUNCTION: PLAYER 0x008ba360
// FUNCTION: STUDIO 0x009c40b0
void NormalBreakConnector::computeForce(bool throttling)
{
	G3D::Vector3 normal = Math::getWorldNormal(normalIdBody0, point0->body->getCoordinateFrameFast());
	G3D::Vector3 force = -k * (point1->worldPos - point0->worldPos);

	forceToPoints(force);

	broken = -force.dot(normal) > breakForce;
}

} // namespace RBX
