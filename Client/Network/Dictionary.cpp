// Network/Dictionary.cpp -- October 2013: the string dictionaries. get's assert sits on its 2013 line (83).
// The receivers' setDefault is out of line: inline in the header VC9 inlines it, and
// ReceiverDictionary<std::string>::receive (0x005a8aa0) differs.

#include "Dictionary.h"
#include "V8Tree/Instance.h"
#include "reflection/property.h"
#include "decomp.h"
#include "Util/BinaryString.h"
#include <boost/functional/hash/hash.hpp>

namespace RBX {
namespace Network {

using namespace Reflection;

template<>
bool SenderDictionary<std::string>::isDefaultValue(const std::string& value) { return value.empty(); }

// FUNCTION: PLAYER 0x005d8b90
// FUNCTION: STUDIO 0x0066cb70
void SenderDictionary<const RBX::Name*>::send(RakNet::BitStream& stream, const RBX::Name* value)
{
	if (isDefaultValue(value->toString()))
	{
		unsigned char id = 0;
		stream.WriteBits(&id, 8);
		return;
	}

	std::pair<Dictionary::iterator, bool> pair = dictionary.insert(Dictionary::value_type(value, nextIndex));
	if (!pair.second)
	{
		unsigned char id = pair.first->second;
		stream.WriteBits(&id, 8);
	}
	else
	{
		dictionary.erase(items[nextIndex]);
		items[nextIndex] = const_cast<RBX::Name*>(value);
		unsigned char id = nextIndex | 0x80;
		stream.WriteBits(&id, 8);
		RBX::operator<<(stream, value->toString());
		nextIndex %= (DICTIONARY_SIZE - 1);
		++nextIndex;
	}
}

// FUNCTION: PLAYER 0x005d80c0
// FUNCTION: STUDIO 0x0066bfb0
template<>
void ReceiverDictionary<std::string>::setDefault(std::string& value) { value.clear(); }

void ReceiverStringDictionary::setDefault(std::string& value) { value.clear(); }

// FUNCTION: PLAYER 0x005d8330
// FUNCTION: STUDIO 0x0066c2b0
void ReceiverStringDictionary::learn(unsigned char id, const std::string& value)
{
	dictionary[id] = value;
	if (protection)
	{
		if (!hashTable.get())
			hashTable.reset(new std::size_t[DICTIONARY_SIZE]);
		boost::hash<std::string> stringHash;
		hashTable.get()[id] = stringHash(std::string("a") + value + std::string("s"));
	}
}

// FUNCTION: PLAYER 0x005d84c0
// FUNCTION: STUDIO 0x0066c440
bool ReceiverStringDictionary::get(unsigned char id, std::string& value)
{
	value = dictionary[id];
	if (protection)
	{






		RBXASSERT(hashTable.get());
		boost::hash<std::string> stringHash;
		if (stringHash(std::string("a") + value + std::string("s")) != hashTable.get()[id])
		{
			// The stored string was changed in memory.
			value.clear();
			return false;
		}
	}
	return true;
}

// FUNCTION: PLAYER 0x005d8b00
// FUNCTION: STUDIO 0x0066cae0
void SharedStringDictionary::serializeString(const std::string& stringValue, RakNet::BitStream& bitStream)
{
	SenderDictionary<std::string>::send(bitStream, stringValue);
}

// FUNCTION: PLAYER 0x005d8b20
// FUNCTION: STUDIO 0x0066cb00
void SharedStringDictionary::serializeString(const ConstProperty& property, RakNet::BitStream& bitStream)
{
	const PropertyDescriptor& desc = property.getDescriptor();
	std::string value = desc.getStringValue(property.getInstance());
	serializeString(value, bitStream);
}

// FUNCTION: PLAYER 0x005d8230
// FUNCTION: STUDIO 0x0066c210
void SharedStringDictionary::deserializeString(std::string& valueString, RakNet::BitStream& bitStream)
{
	ReceiverDictionary<std::string>::receive(bitStream, valueString);
}

// FUNCTION: PLAYER 0x005d8250
// FUNCTION: STUDIO 0x0066c230
void SharedStringDictionary::deserializeString(Property& property, RakNet::BitStream& bitStream)
{
	std::string value;
	deserializeString(value, bitStream);

	if (property.getInstance())
	{
		const PropertyDescriptor& desc = property.getDescriptor();
		desc.setStringValue(property.getInstance(), value);
	}
}

// FUNCTION: PLAYER 0x005d8c80
// FUNCTION: STUDIO 0x0066cc60
SharedStringProtectedDictionary::SharedStringProtectedDictionary(bool protection)
	: ReceiverStringDictionary(protection)
{
}

// The two serializeString bodies fold with SharedStringDictionary's.
void SharedStringProtectedDictionary::serializeString(const std::string& stringValue, RakNet::BitStream& bitStream)
{
	SenderDictionary<std::string>::send(bitStream, stringValue);
}

void SharedStringProtectedDictionary::serializeString(const ConstProperty& property, RakNet::BitStream& bitStream)
{
	const PropertyDescriptor& desc = property.getDescriptor();
	std::string value = desc.getStringValue(property.getInstance());
	serializeString(value, bitStream);
}

// FUNCTION: PLAYER 0x005d86f0
// FUNCTION: STUDIO 0x0066c670
bool SharedStringProtectedDictionary::deserializeString(std::string& valueString, RakNet::BitStream& bitStream)
{
	return ReceiverStringDictionary::receive(bitStream, valueString);
}

// FUNCTION: PLAYER 0x005d8710
// FUNCTION: STUDIO 0x0066c690
bool SharedStringProtectedDictionary::deserializeString(Property& property, RakNet::BitStream& bitStream)
{
	std::string value;
	if (!deserializeString(value, bitStream))
		return false;

	if (property.getInstance())
	{
		const PropertyDescriptor& desc = property.getDescriptor();
		desc.setStringValue(property.getInstance(), value);
	}
	return true;
}

} // namespace Network
} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::Network::SharedStringDictionary, 0x1c10);
DECOMP_SIZE_ASSERT(RBX::Network::SharedStringProtectedDictionary, 0x1c18);

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "stringcompressor.h"
#include "streaming.h"
#include "util/RobloxGoogleAnalytics.h"
#include "decomp.h"
namespace RBX { namespace Network {
//- template<>
//- bool SenderDictionary<std::string>::isDefaultValue(const std::string& value)
//- {
//- STUB(0x7d000064);
//- }

//- void SenderDictionary<const RBX::Name*>::send(RakNet::BitStream& stream, const RBX::Name* value)
//- {
//- STUB(0x7d000063);
//- return 0;
//- }

//- template<>
//- void ReceiverDictionary<std::string>::setDefault(std::string& value)
//- {
//- STUB(0x7d000062);
//- }

//- void SharedBinaryStringDictionary::serializeString(const BinaryString& stringValue, RakNet::BitStream &bitStream)
//- {
//- STUB(0x7d000061);
//- }

//- void SharedBinaryStringDictionary::deserializeString(BinaryString& valueString, RakNet::BitStream &bitStream)
//- {
//- STUB(0x7d000060);
//- }
}}
// --- end of 2016 members ---
