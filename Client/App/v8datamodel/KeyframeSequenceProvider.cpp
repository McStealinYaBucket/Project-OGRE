/* App/v8datamodel/KeyframeSequenceProvider.cpp — October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/KeyframeSequenceProvider.h"

namespace RBX {
	const char* const sKeyframeSequenceProvider = "KeyframeSequenceProvider";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x00840900
KeyframeSequenceProvider::KeyframeSequenceProvider() {}
}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/ContentId.h"
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<KeyframeSequenceProvider, RBX::ContentId(boost::shared_ptr<RBX::Instance>)> func_RegisterActiveKeyframeSequence(&KeyframeSequenceProvider::registerActiveKeyframeSequence, "RegisterActiveKeyframeSequence", "keyframeSequence", Security::None);
static Reflection::BoundFuncDesc<KeyframeSequenceProvider, RBX::ContentId(boost::shared_ptr<RBX::Instance>)> func_RegisterKeyframeSequence(&KeyframeSequenceProvider::registerKeyframeSequence, "RegisterKeyframeSequence", "keyframeSequence", Security::None);
static Reflection::BoundFuncDesc<KeyframeSequenceProvider, boost::shared_ptr<RBX::Instance>(RBX::ContentId)> func_GetKeyframeSequence(&KeyframeSequenceProvider::getKeyframeSequence, "GetKeyframeSequence", "assetId", Security::None);

// STUB: STUDIO 0x007fda10
RBX::ContentId KeyframeSequenceProvider::registerActiveKeyframeSequence(boost::shared_ptr<RBX::Instance> arg1)
{
	return RBX::ContentId();
}

// STUB: STUDIO 0x007fdb80
RBX::ContentId KeyframeSequenceProvider::registerKeyframeSequence(boost::shared_ptr<RBX::Instance> arg1)
{
	return RBX::ContentId();
}

// STUB: STUDIO 0x007ff050
boost::shared_ptr<RBX::Instance> KeyframeSequenceProvider::getKeyframeSequence(RBX::ContentId arg1)
{
	return boost::shared_ptr<RBX::Instance>();
}
}
