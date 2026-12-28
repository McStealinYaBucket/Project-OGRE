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

#include "V8DataModel/ContentProvider.h"
#include "V8DataModel/KeyframeSequence.h"
#include "v8xml/SerializerBinary.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/ContentId.h"
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<KeyframeSequenceProvider, RBX::ContentId(boost::shared_ptr<RBX::Instance>)> func_setActiveKeyframeSequence(&KeyframeSequenceProvider::registerActiveKeyframeSequence, "RegisterActiveKeyframeSequence", "keyframeSequence", Security::None);
static Reflection::BoundFuncDesc<KeyframeSequenceProvider, RBX::ContentId(boost::shared_ptr<RBX::Instance>)> func_setKeyframeSequence(&KeyframeSequenceProvider::registerKeyframeSequence, "RegisterKeyframeSequence", "keyframeSequence", Security::None);
static Reflection::BoundFuncDesc<KeyframeSequenceProvider, boost::shared_ptr<RBX::Instance>(RBX::ContentId)> func_getKeyframeSequence(&KeyframeSequenceProvider::getKeyframeSequenceLua, "GetKeyframeSequence", "assetId", Security::None);

// STUB: PLAYER 0x0083f5b0
// STUB: STUDIO 0x007fda10
RBX::ContentId KeyframeSequenceProvider::registerActiveKeyframeSequence(boost::shared_ptr<RBX::Instance> arg1)
{
	STUB(0x7fda10);
	return RBX::ContentId();
}

// STUB: PLAYER 0x0083f720
// STUB: STUDIO 0x007fdb80
RBX::ContentId KeyframeSequenceProvider::registerKeyframeSequence(boost::shared_ptr<RBX::Instance> arg1)
{
	STUB(0x7fdb80);
	return RBX::ContentId();
}

// STUB: PLAYER 0x00840a90
// STUB: STUDIO 0x007ff050
boost::shared_ptr<RBX::Instance> KeyframeSequenceProvider::getKeyframeSequenceLua(RBX::ContentId arg1)
{
	STUB(0x7ff050);
	return boost::shared_ptr<RBX::Instance>();
}
}
