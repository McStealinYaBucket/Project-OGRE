/* App/v8datamodel/SelectionPointLasso.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/SelectionPointLasso.h"

namespace RBX {
	const char* const sSelectionPointLasso = "SelectionPointLasso";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00939050
// STUB: STUDIO 0x009626d0
SelectionPointLasso::SelectionPointLasso() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<SelectionPointLasso, G3D::Vector3> prop_Point("Point", "Data", &SelectionPointLasso::getPoint, &SelectionPointLasso::setPoint);

// FUNCTION: PLAYER 0x00937d80
// FUNCTION: STUDIO 0x009611f0
G3D::Vector3 SelectionPointLasso::getPoint() const
{
	return point;
}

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

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
