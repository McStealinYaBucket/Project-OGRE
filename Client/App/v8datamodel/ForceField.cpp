/* ForceField.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"
#include "V8DataModel/ForceField.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "Gui/Adorn.h"
#include "AppDraw/Draw.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers
namespace RBX {
}
FASTFLAG(RenderNewParticles2Enable);
namespace RBX {
const char* const sForceField = "ForceField";
// STUB: PLAYER 0x0075d910
// STUB: STUDIO 0x0089c270
ForceField::ForceField() : cycle(0)
{
	setName("ForceField");
	if( !false )
	{
		invertCycle = cycles()/2;
	}
	else
	{
		startTime = Time::now<Time::Fast>();
	}	
}
// FUNCTION: PLAYER 0x0075db60
// FUNCTION: STUDIO 0x0089c4c0
bool ForceField::askSetParent(const Instance* instance) const
{
	return (!Instance::fastDynamicCast<Workspace>(instance));
}
bool containsForceField(Instance* instance)
{
	for (size_t i = 0; i < instance->numChildren(); ++i)
	{
		Instance* child = instance->getChild(i);
		if (Instance::fastDynamicCast<ForceField>(child)) {
			return true;
		}
	}
	return false;
}
bool ancestorContainsForceField(Instance* instance)
{
	RBXASSERT(instance);
	if (containsForceField(instance)) {
		return true;
	}
	else {
		if (Instance* parent = instance->getParent()) {
			if (!Instance::fastDynamicCast<Workspace>(parent)) {		// bail out at workspace level to prevent going through all workspace children
				return ancestorContainsForceField(parent);
			}
		}
		return false;
	}
}

bool ForceField::partInForceField(PartInstance* part)
{
	return ancestorContainsForceField(part);
}

void renderForceField(shared_ptr<RBX::Instance> descendant, Adorn* adorn, int cycle, int invertCycle)
{
	PartInstance *part = Instance::fastDynamicCast<PartInstance>(descendant.get());
	if (part && part->getLocalTransparencyModifier() < 0.99f )  // don't render it for bricks too close to camera
	{
		int max = ForceField::cycles();
		int half = max / 2;

		int value = cycle < half ? cycle : max - cycle;
		int invertVal = invertCycle < half ? invertCycle : max - invertCycle;

		float percent =	static_cast<float>(value) / static_cast<float>(half);
		float invertPercent = static_cast<float>(invertVal) / static_cast<float>(max);

		Vector3 pos = part->calcRenderingCoordinateFrame().translation;
		adorn->setObjectToWorldMatrix(pos);
		adorn->sphere(Sphere(Vector3::zero(),part->getPartSizeXml().magnitude()),
			RBX::Color4(0,51.0f/255.0f,204.0f/255.0f,(percent * 0.6f)) * .8f);
		adorn->sphere(Sphere(Vector3::zero(),part->getPartSizeXml().magnitude()* largeSize),
			RBX::Color4(0,invertPercent,1.0f - invertPercent,((invertPercent) * 0.45f)) * .8f);
	}
}


// STUB: PLAYER 0x0075dc50
// STUB: STUDIO 0x0089c5b0
void ForceField::render3dAdorn(Adorn* adorn) 
{
    

	Instance* parent = this->getParent();
	if(!torso.get())
		torso = shared_from(Instance::fastDynamicCast<PartInstance>(this->getParent()->findFirstChildByName2("Torso",true).get()));

	RBXASSERT(!Instance::fastDynamicCast<Workspace>(parent));

	if (!parent->fastDynamicCast<Workspace>() && torso.get())		// Second Hack
	{
		if( !false )
		{
			cycle = (cycle + 1) % cycles();
			invertCycle = (invertCycle + 1) % cycles();
		}
		else
		{
			const Time now = Time::now<Time::Fast>();
			double offset = (now-startTime).seconds() * 60.0;
			offset -= ::floor( offset );

			int cycle = (int)(offset * cycles());
			int invertCycle = cycle + cycles()/2;
			if( invertCycle > cycles() )
			{
				invertCycle -= cycles();
			}
		}

		renderForceField(torso,adorn,cycle,invertCycle);
	}	
}


} // namespace
