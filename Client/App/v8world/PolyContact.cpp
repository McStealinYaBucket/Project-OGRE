/* PolyContact.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "decomp.h"
#include "V8World/PolyContact.h"
#include "V8Kernel/PolyConnectors.h"
#include "V8Kernel/Kernel.h"
#include "V8World/Primitive.h"
namespace RBX {
// FUNCTION: PLAYER 0x009a5a70
// FUNCTION: STUDIO 0x00a5d520
PolyContact::~PolyContact()
{
	deleteConnectors(polyConnectors);
	RBXASSERT(polyConnectors.size() == 0);
}

ContactConnector* PolyContact::getConnector(int i)	
{
	return polyConnectors[i];
}

// FUNCTION: PLAYER 0x009a5b10
// FUNCTION: STUDIO 0x00a5d5c0
void PolyContact::deleteAllConnectors()
{
	deleteConnectors(polyConnectors);
}


// STUB: PLAYER 0x009a5800
// STUB: STUDIO 0x00a5d2b0
void PolyContact::deleteConnectors(ConnectorArray& deleteConnectors)
{
	removeAllConnectorsFromKernel();

	for (size_t i = 0; i < deleteConnectors.size(); ++i) {
		RBXASSERT(!deleteConnectors[i]->isInKernel());
		delete deleteConnectors[i];
	}
	deleteConnectors.fastClear();
}
void PolyContact::removeAllConnectorsFromKernel()
{
	Kernel* kernel = NULL;
	for (size_t i = 0; i < polyConnectors.size(); ++i) {
		if (polyConnectors[i]->isInKernel()) {
			kernel = kernel ? kernel : getKernel();		// small optimization - getKernel walks the IPipelines
			kernel->removeConnector(polyConnectors[i]);
		}
	}
}
void PolyContact::putAllConnectorsInKernel()
{
	Kernel* kernel = NULL;
	for (size_t i = 0; i < polyConnectors.size(); ++i) {
		if (!polyConnectors[i]->isInKernel() &&
			 polyConnectors[i]->getContactPoint().length < -ContactConnector::overlapGoal()) {
			kernel = kernel ? kernel : getKernel();		// small optimization - getKernel walks the IPipelines
			kernel->insertConnector(polyConnectors[i]);
		}
	}
}
// FUNCTION: PLAYER 0x009a5940
// FUNCTION: STUDIO 0x00a5d3f0
bool PolyContact::stepContact() 
{
	if (computeIsColliding(0.0f)) {
		if (inKernel()) {
			updateContactPoints();
			putAllConnectorsInKernel();
		}
		return true;
	}
	else {
		removeAllConnectorsFromKernel();
		return false;
	}
}
// FUNCTION: PLAYER 0x009a5c00
// FUNCTION: STUDIO 0x00a5d6b0
bool PolyContact::computeIsColliding(float overlapIgnored)
{
	if (Primitive::aaBoxCollide(*getPrimitive(0), *getPrimitive(1))) {
		updateClosestFeatures();
		if (polyConnectors.size() > 0) {
			float overlap = worstFeatureOverlap();
			if (overlap > overlapIgnored) {
				return true;
			}
		}
	}
	return false;
}
// FUNCTION: PLAYER 0x009a5b20
// FUNCTION: STUDIO 0x00a5d5d0
void PolyContact::updateClosestFeatures()
{
	ConnectorArray newConnectors;
	findClosestFeatures(newConnectors);
	matchClosestFeatures(newConnectors);	// new Connectors is now the deal!
	RBXASSERT(newConnectors.size() <= 8);

	deleteConnectors(polyConnectors);		// any remaining not matched

	polyConnectors = newConnectors;			// transfer over the pointers

	RBXASSERT(polyConnectors.size() <= 8);
}

// FUNCTION: PLAYER 0x009a55a0
// FUNCTION: STUDIO 0x00a5d050
float PolyContact::worstFeatureOverlap()
{
	float answer = -FLT_MAX;

#line 113
	RBXASSERT(polyConnectors.size() > 0);

	for (size_t i = 0; i < polyConnectors.size(); ++i)
		answer = std::max(answer, polyConnectors[i]->computeOverlap());

	return answer;
}

// TODO - turn optimizer back on here after fixed
void PolyContact::matchClosestFeatures(ConnectorArray& newConnectors)
{
	for (size_t i = 0; i < newConnectors.size(); ++i) {
		if (PolyConnector* match = matchClosestFeature(newConnectors[i])) {
			delete newConnectors[i];
			newConnectors.replace(i, match);
		}
	}
}

PolyConnector* PolyContact::matchClosestFeature(PolyConnector* newConnector)
{
	for (size_t i = 0; i < polyConnectors.size(); ++i) {
		PolyConnector* answer = polyConnectors[i];
		if (PolyConnector::match(answer, newConnector)) {
			polyConnectors.fastRemove(i);
			return answer;
		}
	}
	return NULL;
}

void PolyContact::updateContactPoints()
{
	for (size_t i = 0; i < polyConnectors.size(); ++i)
		polyConnectors[i]->updateContactPoint();
}

} // namespace