/* SelectionLasso.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/SelectionLasso.h"
#include "Humanoid/Humanoid.h"
#include "V8DataModel/PartInstance.h"
#include "Gui/Adorn.h"
#include "decomp.h"
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/SelectionPartLasso.h"
#include "decomp.h"
#include "V8DataModel/SelectionPointLasso.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::RefPropDescriptor<SelectionLasso, RBX::Humanoid> prop_Humanoid("Humanoid", "Data", &SelectionLasso::getHumanoidDangerous, &SelectionLasso::setHumanoid);
static Reflection::RefPropDescriptor<SelectionPartLasso, RBX::PartInstance> prop_Part("Part", "Data", &SelectionPartLasso::getPartDangerous, &SelectionPartLasso::setPart);
static Reflection::PropDescriptor<SelectionPointLasso, G3D::Vector3> prop_Point("Point", "Data", &SelectionPointLasso::getPoint, &SelectionPointLasso::setPoint);
}

namespace RBX {

const char* const  sSelectionLasso = "SelectionLasso";


SelectionLasso::SelectionLasso(const char* name)
	:DescribedNonCreatable<SelectionLasso, GuiBase3d, sSelectionLasso>(name)
{}


// FUNCTION: PLAYER 0x00938500
// STUB: STUDIO 0x00961a30
void SelectionLasso::setHumanoid(Humanoid* value)
{
	if(humanoid.lock().get() != value){
		humanoid = shared_from(value);
		raisePropertyChanged(prop_Humanoid);
		shouldRenderSetDirty();
	}
}

bool SelectionLasso::shouldRender3dAdorn() const
{
	return Super::shouldRender3dAdorn() && (humanoid.lock());
}

bool SelectionLasso::getHumanoidPosition(Vector3& output) const
{
	if(shared_ptr<Humanoid> safeHumanoid = humanoid.lock()){
		if(PartInstance* torso = safeHumanoid->getTorsoSlow()){
			output = torso->getTranslationUi();
			return true;
		}
	}
	return false;	
}
void SelectionLasso::render3dAdorn(Adorn* adorn)
{
	STUB(0x7d000135);
}



const char* const  sSelectionPartLasso = "SelectionPartLasso";



// FUNCTION: PLAYER 0x00938f30
// FUNCTION: STUDIO 0x009625b0
SelectionPartLasso::SelectionPartLasso()
	:DescribedCreatable<SelectionPartLasso, SelectionLasso, sSelectionPartLasso>(sSelectionPartLasso)
{}

// FUNCTION: PLAYER 0x00938600
// FUNCTION: STUDIO 0x00961b30
void SelectionPartLasso::setPart(PartInstance* value)
{
	if(part.lock().get() != value){
		part = shared_from(value);
		raisePropertyChanged(prop_Part);
		shouldRenderSetDirty();
	}
}

bool SelectionPartLasso::shouldRender3dAdorn() const
{
	if(!part.lock())
		return false;

	return Super::shouldRender3dAdorn();
}


// FUNCTION: PLAYER 0x00938360
// FUNCTION: STUDIO 0x00961890
bool SelectionPartLasso::getPosition(Vector3& output) const
{
	if(shared_ptr<PartInstance> safePart = part.lock()){
		output = safePart->getTranslationUi();
		return true;
	}
	return false;
}

const char* const  sSelectionPointLasso = "SelectionPointLasso";


// FUNCTION: PLAYER 0x00939050
// FUNCTION: STUDIO 0x009626d0
SelectionPointLasso::SelectionPointLasso()
	:DescribedCreatable<SelectionPointLasso, SelectionLasso, sSelectionPointLasso>(sSelectionPointLasso)
{}

// FUNCTION: PLAYER 0x00937db0
// FUNCTION: STUDIO 0x00961220
void SelectionPointLasso::setPoint(G3D::Vector3 value)
{
	if(point != value)
	{
		point = value;
		raisePropertyChanged(prop_Point);
	}
}

}

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::Humanoid* SelectionLasso::getHumanoidDangerous() const
//- {
//- STUB(0x7f0000ba);
//- return NULL;
//- }

//- RBX::PartInstance* SelectionPartLasso::getPartDangerous() const
//- {
//- STUB(0x7f0000c0);
//- return NULL;
//- }

// FUNCTION: PLAYER 0x00937d80
// STUB: STUDIO 0x009611f0
//- G3D::Vector3 SelectionPointLasso::getPoint() const
//- {
//- STUB(0x7d000116);
//- }
}
