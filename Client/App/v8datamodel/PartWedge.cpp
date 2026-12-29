/* App/v8datamodel/PartWedge.cpp — October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/PartWedge.h"
#include "V8World/Primitive.h"

namespace RBX {
namespace PART {
	const char* const sWedge = "WedgePart";

	Wedge::Wedge()
	{
		Instance::setName("Wedge");
		getPartPrimitive()->setGeometryType(Geometry::GEOMETRY_WEDGE);
	}
}
}

using namespace RBX;
using namespace RBX::PART;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}
