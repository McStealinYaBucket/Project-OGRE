/* Copyright 2003-2006 ROBLOX Corporation, All Rights Reserved */

// Network/Streaming.h -- October 2013, partial. Included as "Streaming.h": PLAYER's __FILE__ for it is
// c:\buildagent\work\407e17641b466b38\client\network\Streaming.h (found next to its includer).
// Its line 49 holds RBXASSERT(iter != descToId.end()) in a descriptor-dictionary send (PLAYER
// 0x00573920, a ServerReplicator.obj copy); that template is not written yet, so nothing here may
// move onto line 49 with an assert until it is.

#pragma once

#include "BitStream.h"
#include "reflection/object.h"
#include "reflection/EnumConverter.h"
#include "reflection/property.h"
#include "Util/BrickColor.h"
#include "V8Tree/Instance.h"
#include "Util/Guid.h"
#include "Dictionary.h"
#include "Util/Math.h"
#include <map>
#include <vector>

namespace RBX {
namespace Network {

// ios: names and parameter lists (2013 has no enumSizeMSB parameter; 2016 added it).
void serializeEnum(const Reflection::EnumDescriptor* enumDesc, const Reflection::Variant& value, RakNet::BitStream& bitStream);
void deserializeEnum(const Reflection::EnumDescriptor* enumDesc, Reflection::Variant& result, RakNet::BitStream& bitStream);
void serializeEnumProperty(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);
void deserializeEnumProperty(Reflection::Property& property, RakNet::BitStream& bitStream);
void writeBrickVector(RakNet::BitStream& stream, const G3D::Vector3& value);
void readBrickVector(RakNet::BitStream& stream, G3D::Vector3& value);

} // namespace Network

RakNet::BitStream& operator<<(RakNet::BitStream& stream, bool value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, long value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const unsigned long long& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, int value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned int value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned char value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, float value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, double value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value);
class UDim; class UDim2; class Faces; class Axes; class BrickColor; class ContentId; class RbxRay;
RakNet::BitStream& operator<<(RakNet::BitStream& stream, short value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const RBX::ContentId& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const BrickColor& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const UDim& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const UDim2& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const RBX::RbxRay& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const Faces& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const Axes& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector2& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3int16& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector2int16& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::CoordinateFrame& value);
RakNet::BitStream& operator<<(RakNet::BitStream& stream, RBX::SystemAddress value);

// Reads one value or throws std::runtime_error; only the explicit specializations in Streaming.cpp exist.
template<class T>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, T& value);

namespace Network {

// One property's value, for the types that have a stream operator (iOS names).
template<class T>
void serialize(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream)
{
	RBX::operator<<(bitStream, property.getValue<T>());
}

template<class T>
void deserialize(Reflection::Property& property, RakNet::BitStream& bitStream)
{
	T value;
	RBX::operator>>(bitStream, value);
	if (property.getInstance())
		property.setValue(value);
}

template<> void serialize<RBX::ContentId>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);
template<> void deserialize<RBX::ContentId>(Reflection::Property& property, RakNet::BitStream& bitStream);
template<> void serialize<UDim>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);
template<> void deserialize<UDim>(Reflection::Property& property, RakNet::BitStream& bitStream);
template<> void serialize<UDim2>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);
template<> void deserialize<UDim2>(Reflection::Property& property, RakNet::BitStream& bitStream);
template<> void serialize<RBX::RbxRay>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);
template<> void deserialize<RBX::RbxRay>(Reflection::Property& property, RakNet::BitStream& bitStream);
template<> void serialize<Faces>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);
template<> void deserialize<Faces>(Reflection::Property& property, RakNet::BitStream& bitStream);
template<> void serialize<Axes>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);
template<> void deserialize<Axes>(Reflection::Property& property, RakNet::BitStream& bitStream);
template<> void serialize<BrickColor>(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);
template<> void deserialize<BrickColor>(Reflection::Property& property, RakNet::BitStream& bitStream);
void deserializeStringProperty(Reflection::Property& property, RakNet::BitStream& bitStream);

} // namespace Network

} // namespace RBX

namespace RBX {
namespace Network {

// RTTI: IdSerializer : Instance (vftable PLAYER 0x00b1d4dc, 31 slots: Instance's 29 plus setRefValue
// and setMaxGuidIndexBit). Layout from the ctor 0x005aafd0 and the implicit dtor 0x005a53a0; size
// 0x1094. 2013 has no serverScope and no waitItemsMutex (2016 added both), and holds the registry in
// a shared_ptr (iOS: shared_ptr<GuidItem<Instance>::Registry>), not an intrusive_ptr.
class IdSerializer : public Instance
{
	typedef Instance Super;

protected:
	SharedScopeDictionary scopeNames;                                  // 0x60
	shared_ptr<GuidItem<Instance>::Registry> guidRegistry;            // 0x107c

	// iOS: IdSerializer::WaitItem; 0xc bytes (_Destroy 0x0058ce50 releases +8).
	struct WaitItem
	{
		const Reflection::RefPropertyDescriptor* desc;
		shared_ptr<Instance> instance;
	};
	// iOS: std::map<Guid::Data, std::vector<WaitItem> > (node isnil at +0x25).
	typedef std::map<RBX::Guid::Data, std::vector<WaitItem> > WaitItemMap;
	WaitItemMap waitItems;                                             // 0x1084
	int guidIndexBits;                                                 // 0x1090 ctor 0x20; setMaxGuidIndexBit

	virtual void setRefValue(WaitItem& wi, Instance* instance);        // vtable+0x70

	// Drops the registry; a new provider's GuidRegistryService supplies it (create 0x00563c50).
	/*override*/ void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider); // vtable+0x20

public:
	IdSerializer();

	void deserializeId(RakNet::BitStream& stream, RBX::Guid::Data& id);
	bool deserializeInstanceRef(RakNet::BitStream& stream, Instance*& instance, RBX::Guid::Data& id);
	// iOS names; the two serializeId overloads and serializeIdWithoutDictionary are 2016's.
	void serializeId(RakNet::BitStream& stream, const Instance* instance);
	void serializeIdWithoutDictionary(RakNet::BitStream& stream, const Instance* instance);
	bool trySerializeId(RakNet::BitStream& stream, const Instance* instance);
	void deserializeIdWithoutDictionary(RakNet::BitStream& stream, RBX::Guid::Data& id);
	void serializeId(RakNet::BitStream& stream, const RBX::Guid::Data& id);

	// An instance's id taken before the write, for items that outlive it (2016 names).
	struct Id
	{
		bool valid;
		RBX::Guid::Data id;
	};
	Id extractId(const Instance* instance);
	void sendId(RakNet::BitStream& stream, const Id& id);
	bool canSerializeId(const Instance* instance);
	void serializeInstanceRef(const Instance* instance, RakNet::BitStream& bitStream);
	void resolvePendingReferences(Instance* instance, RBX::Guid::Data id);
	void addPendingRef(const Reflection::RefPropertyDescriptor* desc, boost::shared_ptr<Instance> instance, RBX::Guid::Data id);

	virtual void setMaxGuidIndexBit(int bits);                         // vtable+0x74
};

// Reads a bit-field without changing its value on failure; the 2013 copies take
// alignBitsToRight as a fourth argument with a default of true.
template<class T>
void readFastN(RakNet::BitStream& stream, T& value, int bits, bool alignBitsToRight = true)
{
	value = 0;
	stream.ReadBits((unsigned char*)&value, bits, alignBitsToRight);
}

// Reflection-descriptor dictionaries. The senders' ctors are explicit specializations in
// Streaming.cpp (PLAYER ClassDescriptor 0x005a9b30, PropertyDescriptor 0x005aa120, EventDescriptor
// 0x005aa1f0, Type 0x005a9be0). 2013 maps a descriptor straight to an int (node value 4 bytes,
// isnil at +0x15); 2016's IdContainer {id, outdated} does not exist yet.
template<class T>
class DescriptorSender
{
protected:
	std::map<const T*, int> descToId;                                  // 0x00
	int idBits;                                                        // 0x0c

	void visit(const T* desc)
	{
		descToId[desc] = descToId.size();
		idBits = Math::computeMSB(descToId.size()) + 1;
	}

public:
	DescriptorSender();

	// 2013's assert is on line 49 of this header; ours is lower.
	// STUB: PLAYER 0x00573920
	void send(RakNet::BitStream& stream, const T* value) const
	{
		typename std::map<const T*, int>::const_iterator iter = descToId.find(value);
		RBXASSERT(iter != descToId.end());
		unsigned int id;
		if (iter != descToId.end())
			id = iter->second;
		else
			id = 0xFFFFFFFF >> (32 - idBits);
		stream.WriteBits((const unsigned char*)&id, idBits);
	}
};

// The receiver's vector is zeroed inline by Replicator's ctor (0x005a5fc0); idBits is left unset.
template<class T>
class DescriptorReceiver
{
	std::vector<const T*> idToDesc;                                    // 0x00
	int idBits;                                                        // 0x10

public:
	unsigned int receive(RakNet::BitStream& stream, const T*& value, bool versionCheck) const
	{
		unsigned int id = 0;
		readFastN(stream, id, idBits);
		value = idToDesc.at(id);
		(void)versionCheck; // 2013 has no IdContainer::outdated flag.
		return id;
	}

	// ios: names. learnName is specialized per descriptor kind (Streaming.cpp).
	// TEMPLATE: STUDIO 0x00639100
	// RBX::Network::DescriptorReceiver<RBX::Reflection::ClassDescriptor>::learn
	// TEMPLATE: STUDIO 0x00639340
	// RBX::Network::DescriptorReceiver<RBX::Reflection::EventDescriptor>::learn
	// TEMPLATE: STUDIO 0x00639460
	// RBX::Network::DescriptorReceiver<RBX::Reflection::Type>::learn
	void learn(RakNet::BitStream& stream)
	{
		unsigned long count;
		RBX::operator>>(stream, count);
		idToDesc.resize(count);
		for (unsigned int i = 0; i < count; ++i)
		{
			int id;
			RBX::operator>>(stream, id);
			std::string name;
			RBX::operator>>(stream, name);
			learnName(name, id);
		}
		idBits = Math::computeMSB(idToDesc.size()) + 1;
	}

	void learnName(std::string s, int i);
};

// SIZE 0x28: Replicator's four dictionaries are 0x28 apart (ctor 0x005a5e70); boost::noncopyable
// after the two bases takes the last 4 bytes.
template<class T>
class DescriptorDictionary
	: public DescriptorSender<T>
	, public DescriptorReceiver<T>
	, boost::noncopyable
{
};

} // namespace Network
} // namespace RBX
