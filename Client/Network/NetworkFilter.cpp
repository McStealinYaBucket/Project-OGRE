// Network/NetworkFilter.cpp -- October 2013, partial (see NetworkFilter.h).

#include "NetworkFilter.h"
#include "V8DataModel/StarterGuiService.h"
#include "reflection/enumconverter.h"
#include "Network/API.h"

namespace RBX {
namespace Network {

// ICF-folded in 2013: PLAYER 0x0081c670 (Faces::Faces(int)),
// STUDIO 0x008ed840.
NetworkFilter::NetworkFilter(Replicator* replicator)
	: replicator(replicator)
{
}

// ICF-folded in 2013 with the engine `ret`: PLAYER 0x00528720,
// STUDIO 0x00606c90.
NetworkFilter::~NetworkFilter()
{
}

} // namespace Network

namespace Reflection {

// FUNCTION: STUDIO 0x0065d870
template<>
EnumDesc<Network::FilterResult>::EnumDesc()
	: EnumDescriptor("FilterResult", typeid(Network::FilterResult))
{
	addPair(Network::Reject, "Rejected");
	addPair(Network::Accept, "Accepted");
}

template<>
const Type& Type::getSingleton<Network::FilterResult>()
{
	return EnumDesc<Network::FilterResult>::singleton();
}

template<> EnumRegistrar<Network::FilterResult> EnumRegistrar<Network::FilterResult>::registrar(0);
template<> TypeRegistrar<Network::FilterResult> TypeRegistrar<Network::FilterResult>::registrar(0);

} // namespace Reflection
} // namespace RBX

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "network/Player.h"
#include "Replicator.h"
#include "humanoid/Humanoid.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/PlayerGui.h"
#include "v8datamodel/Hopper.h"
#include "v8datamodel/Teams.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/SkateboardPlatform.h"
#include "v8datamodel/Seat.h"

#include "Network/Players.h"
#include "decomp.h"
namespace RBX {
template<>
	bool StringConverter<Network::FilterResult>::convertToValue(const std::string& text, Network::FilterResult& value)
	{
		return Reflection::EnumDesc<Network::FilterResult>::singleton().convertToValue(text.c_str(),value);
	}
}
namespace RBX { namespace Network {
//- bool RBX::Network::NetworkFilter::filterChangedProperty( Instance* instance, const Reflection::PropertyDescriptor& desc, FilterResult& result )
//- {
//- STUB(0x7d0000b1);
//- }

//- bool RBX::Network::NetworkFilter::filterNew( Instance* instance, Instance* parent, FilterResult& result )
//- {
//- STUB(0x7d0000b0);
//- }

//- bool RBX::Network::NetworkFilter::filterDelete( Instance* instance, FilterResult& result )
//- {
//- STUB(0x7d0000af);
//- }

//- bool RBX::Network::NetworkFilter::filterParent( Instance* instance, Instance* parent, FilterResult& result )
//- {
//- STUB(0x7d0000ae);
//- }

//- bool RBX::Network::NetworkFilter::filterEvent( Instance* instance, const Reflection::EventDescriptor& desc, FilterResult& result )
//- {
//- STUB(0x7d0000ad);
//- }

//- StrictNetworkFilter::StrictNetworkFilter(Replicator* replicator)
//- {
//- STUB(0x7d000139);
//- }

//- void StrictNetworkFilter::onChildRemoved(Instance* removed, const Instance* oldParent)
//- {
//- STUB(0x7d0000ab);
//- }

//- FilterResult StrictNetworkFilter::filterChangedProperty(Instance* instance, const Reflection::PropertyDescriptor& desc)
//- {
//- STUB(0x7d0000aa);
//- }

//- FilterResult StrictNetworkFilter::filterParent(Instance* instance, Instance* newParent)
//- {
//- STUB(0x7d0000a9);
//- }

//- FilterResult StrictNetworkFilter::filterEvent(Instance* instance, const Reflection::EventDescriptor& desc)
//- {
//- STUB(0x7d0000a8);
//- }

//- FilterResult StrictNetworkFilter::filterNew(const Instance* instance, const Instance* parent)
//- {
//- STUB(0x7d0000a7);
//- }

//- FilterResult StrictNetworkFilter::filterDelete(const Instance* instance)
//- {
//- STUB(0x7d0000a6);
//- }

//- FilterResult StrictNetworkFilter::filterTerrainCellChange()
//- {
//- STUB(0x7d0000a5);
//- }
}}
// --- end of 2016 members ---
