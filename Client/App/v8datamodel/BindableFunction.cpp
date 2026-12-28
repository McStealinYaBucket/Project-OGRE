/* App/v8datamodel/BindableFunction.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/BindableFunction.h"

namespace RBX {
	const char* const sBindableFunction = "BindableFunction";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0078b660
// STUB: STUDIO 0x00739d60
BindableFunction::BindableFunction()
	: DescribedCreatable<BindableFunction, Instance, sBindableFunction>("Function")
{
}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundYieldFuncDesc<BindableFunction, boost::shared_ptr<const RBX::Reflection::Tuple>(boost::shared_ptr<const RBX::Reflection::Tuple>)> func_Invoke(&BindableFunction::invoke, "Invoke", "arguments", Security::None);

// STUB: PLAYER 0x0093c110
// STUB: STUDIO 0x0096a4e0
void BindableFunction::invoke(boost::shared_ptr<const RBX::Reflection::Tuple> arg1, boost::function<void(boost::shared_ptr<const RBX::Reflection::Tuple>)> resumeFunction, boost::function<void(std::string)> errorFunction)
{
	STUB(0x96a4e0);
}
}
