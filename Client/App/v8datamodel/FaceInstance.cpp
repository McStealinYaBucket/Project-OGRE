/* FaceInstance.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/FaceInstance.h"
#include "V8DataModel/PartInstance.h"
#include "AppDraw/DrawAdorn.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::EnumPropDescriptor<FaceInstance, RBX::NormalId> prop_Face("Face", "Data", &FaceInstance::getFace, &FaceInstance::setFace);
}

using namespace RBX;

const char *const RBX::sFaceInstance = "FaceInstance";

FaceInstance::FaceInstance(void)
	:face(NORM_Z_NEG)
{
}

bool FaceInstance::askSetParent(const Instance* instance) const
{
	return Instance::fastDynamicCast<PartInstance>(instance)!=NULL;
}

// FUNCTION: PLAYER 0x0075b760
// FUNCTION: STUDIO 0x0089a540
void FaceInstance::setFace(NormalId value) 
{
	if (this->face != value)
	{
		this->face = value; 
		this->raisePropertyChanged(RBX::prop_Face);
	}
}

// IAdornable
void FaceInstance::render3dSelect(Adorn* adorn, SelectState selectState)
{
	IAdornable::render3dAdorn(adorn);

	if (PartInstance* parentPart = Instance::fastDynamicCast<PartInstance>(getParent()))
	{
		DrawAdorn::partSurface(
			parentPart->getPart(), 
			face,
			adorn);
	}
}

// Ours only (not in the 2016 file)
namespace RBX {
//- RBX::NormalId FaceInstance::getFace() const
//- {
//- STUB(0x7f000057);
//- return RBX::NormalId();
//- }
}
