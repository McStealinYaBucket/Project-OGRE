/* Copyright 2003-2006 ROBLOX Corporation, All Rights Reserved */

// Network/Streaming.cpp -- October 2013, partial (the .obj spans PLAYER 0x005a6670-0x005aab90+).
// Written from the 2013 bytes; asserts sit on their 2013 lines (39 41 50 51 59 60 70 71, 1107).
// 2013 differs from 2016 here: no enumSizeMSB parameter and no serializeEnumIndex helper (each
// function writes or reads the bits itself), read failures throw std::runtime_error (2016:
// network_stream_exception), and deserializeEnum asserts the index instead of clamping it.

#include "Streaming.h"
#include "StringCompressor.h"
#include "RbxFormat.h"
#include "Util/Math.h"
#include "Util/Quaternion.h"

#include <stdexcept>
#include <malloc.h>
#include "decomp.h"
#include "Util/standardout.h"
#include "FastLog.h"
SYNCHRONIZED_FASTFLAG(DisableGuidStringCompression) SYNCHRONIZED_FASTFLAG(AllowPhysicsPacketCompression)
#define MAX_STRING_SIZE 200000

namespace RBX {

using namespace Reflection;

namespace Network {

// The bits written are getEnumCountMSB()+1 wide; the index is read back into an int.
// serializeEnum writes the Item's value (+0x14), not its index (+0x18, EnumDesc::addPair 0x008217f0),
// although the name and assert say index: PLAYER 0x005a66cd reads [item+0x14].



// STUB: PLAYER 0x005a6670
// STUB: STUDIO 0x006160f0
void serializeEnum(const EnumDescriptor* enumDesc, const Variant& value, RakNet::BitStream& bitStream)
{
	const EnumDescriptor::Item* item = enumDesc->lookup(value);
	RBXASSERT(item);
	size_t valueIndex = item->value;
	RBXASSERT(valueIndex < enumDesc->getEnumCount());
	bitStream.WriteBits((const unsigned char*)&valueIndex, enumDesc->getEnumCountMSB() + 1);
}
// STUB: PLAYER 0x005a6730
// STUB: STUDIO 0x006161b0
void deserializeEnum(const EnumDescriptor* enumDesc, Variant& result, RakNet::BitStream& bitStream)
{
	int value = 0;
	if (!bitStream.ReadBits((unsigned char*)&value, enumDesc->getEnumCountMSB() + 1)) throw std::runtime_error("deserializeEnum failed");
	RBXASSERT(value>=0);
	RBXASSERT(value<(int)enumDesc->getEnumCount());
	if (!enumDesc->convertToValue(value, result)) throw std::runtime_error("deserializeEnum conversion failed");
}
// STUB: PLAYER 0x005a68a0
// STUB: STUDIO 0x00616320
void serializeEnumProperty(const ConstProperty& property, RakNet::BitStream& bitStream)
{
	const EnumPropertyDescriptor& enumDesc = static_cast<const EnumPropertyDescriptor&>(property.getDescriptor()); int value = (int)enumDesc.getIndexValue(property.getInstance());
	RBXASSERT(value>=0);
	RBXASSERT(value<(int)enumDesc.enumDescriptor.getEnumCount());
	bitStream.WriteBits((const unsigned char*)&value, enumDesc.enumDescriptor.getEnumCountMSB() + 1);
}
// STUB: PLAYER 0x005a6960
// STUB: STUDIO 0x006163e0
void deserializeEnumProperty(Property& property, RakNet::BitStream& bitStream)
{
	const EnumPropertyDescriptor& enumDesc = static_cast<const EnumPropertyDescriptor&>(property.getDescriptor());
	int value = 0;
	if (!bitStream.ReadBits((unsigned char*)&value, enumDesc.enumDescriptor.getEnumCountMSB() + 1)) throw std::runtime_error("deserializeEnumProperty failed");
	RBXASSERT(value>=0);
	RBXASSERT(value<(int)enumDesc.enumDescriptor.getEnumCount());
	if (property.getInstance())
		enumDesc.setIndexValue(property.getInstance(), value);
}

} // namespace Network

// The BitStream readers and writers (ios: RBX::operator>><T> and RBX::operator<<). Each reader has
// its own failure message, so each is an explicit specialization; RakNet::Time and size_t are the
// messages' spelling (iOS: unsigned long long and unsigned long). The 4-byte writers (int, long,
// unsigned int, float) have one body: PLAYER keeps it at 0x005a71f0 before >>long, STUDIO at
// 0x00616f90 before >>int, so those two carry the markers. iOS has no operator<<(char); the 8-bit
// writer at 0x005a74f0 is taken as its unsigned char.

// FUNCTION: PLAYER 0x005a6a90
// FUNCTION: STUDIO 0x00616510
RakNet::BitStream& operator<<(RakNet::BitStream& stream, bool value)
{
	stream.Write(value);
	return stream;
}

// FUNCTION: PLAYER 0x005a6ab0
// FUNCTION: STUDIO 0x00616530
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, bool& value)
{
	if (!stream.Read(value))
		throw std::runtime_error("BitStream >> bool failed");
	return stream;
}

// FUNCTION: PLAYER 0x005a6ee0
// FUNCTION: STUDIO 0x00616aa0
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, BrickColor& value)
{
	// 6 bits: an index into the 64-colour 2013 palette (colorPalette() is PLAYER 0x00791f80).
	int index = 0;
	if (!stream.ReadBits((unsigned char*)&index, 6))
		throw std::runtime_error("BitStream >> BrickColor failed");
	value = BrickColor::colorPalette()[index];
	return stream;
}

// FUNCTION: PLAYER 0x005a71f0
// FUNCTION: STUDIO 0x00616f90
RakNet::BitStream& operator<<(RakNet::BitStream& stream, long value)
{
	stream.Write(value);
	return stream;
}

// FUNCTION: PLAYER 0x005a7250
// FUNCTION: STUDIO 0x00616e70
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, long& value)
{
	if (!stream.Read(value))
		throw std::runtime_error("BitStream >> long failed");
	return stream;
}

// FUNCTION: PLAYER 0x005a72d0
// FUNCTION: STUDIO 0x00616ef0
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const unsigned long long& value)
{
	stream.Write(value);
	return stream;
}

// FUNCTION: PLAYER 0x005a72f0
// FUNCTION: STUDIO 0x00616f10
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned long long& value)
{
	if (!stream.Read(value))
		throw std::runtime_error("BitStream >> RakNet::Time failed");
	return stream;
}

// FUNCTION: STUDIO 0x00616f90
RakNet::BitStream& operator<<(RakNet::BitStream& stream, int value)
{
	stream.Write(value);
	return stream;
}

// FUNCTION: PLAYER 0x005a7370
// FUNCTION: STUDIO 0x00616ff0
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, int& value)
{
	if (!stream.Read(value))
		throw std::runtime_error("BitStream >> int failed");
	return stream;
}

RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned int value)
{
	stream.Write(value);
	return stream;
}

// FUNCTION: PLAYER 0x005a73f0
// FUNCTION: STUDIO 0x00617070
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, size_t& value)
{
	if (!stream.Read(value))
		throw std::runtime_error("BitStream >> size_t failed");
	return stream;
}

// FUNCTION: PLAYER 0x005a7470
// FUNCTION: STUDIO 0x006170f0
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, char& value)
{
	if (!stream.Read(value))
		throw std::runtime_error("BitStream >> char failed");
	return stream;
}

// FUNCTION: PLAYER 0x005a74f0
// FUNCTION: STUDIO 0x00617170
RakNet::BitStream& operator<<(RakNet::BitStream& stream, unsigned char value)
{
	stream.Write(value);
	return stream;
}

// FUNCTION: PLAYER 0x005a7510
// FUNCTION: STUDIO 0x00617190
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, unsigned char& value)
{
	if (!stream.Read(value))
		throw std::runtime_error("BitStream >> unsigned char failed");
	return stream;
}

RakNet::BitStream& operator<<(RakNet::BitStream& stream, float value)
{
	stream.Write(value);
	return stream;
}

// FUNCTION: PLAYER 0x005a7590
// FUNCTION: STUDIO 0x00617210
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, float& value)
{
	if (!stream.Read(value))
		throw std::runtime_error("BitStream >> float failed");
	return stream;
}

// FUNCTION: PLAYER 0x005a7610
// FUNCTION: STUDIO 0x00617290
RakNet::BitStream& operator<<(RakNet::BitStream& stream, double value)
{
	stream.Write(value);
	return stream;
}

// FUNCTION: PLAYER 0x005a7670
// FUNCTION: STUDIO 0x006172f0
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, double& value)
{
	if (!stream.Read(value))
		throw std::runtime_error("BitStream >> double failed");
	return stream;
}

// FUNCTION: PLAYER 0x005a76f0
// FUNCTION: STUDIO 0x00617370
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value)
{
	uint32_t size = static_cast<uint32_t>(value.size());
	if (size > MAX_STRING_SIZE)
		throw RBX::runtime_error("BitStream string write: String too long: %d", size);
	stream.Write(size);
	RakNet::StringCompressor::Instance()->EncodeString(value.c_str(), static_cast<int>(size + 1), &stream);
	return stream;
}

// FUNCTION: PLAYER 0x005a77a0
// FUNCTION: STUDIO 0x00617420
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, std::string& value)
{
	uint32_t size;
	if (!stream.Read(size))
		throw std::runtime_error("BitStream >> std::string: failed to read length");
	if (size > MAX_STRING_SIZE)
		throw std::runtime_error("BitStream >> std::string: Bad string length");
	char* buffer = (char*)alloca(size + 1);
	RakNet::StringCompressor::Instance()->DecodeString(buffer, static_cast<int>(size + 1), &stream);
	value = buffer;
	return stream;
}

namespace Network {

// FUNCTION: PLAYER 0x005a7bd0
// FUNCTION: STUDIO 0x00617850
void readBrickVector(RakNet::BitStream& stream, G3D::Vector3& value)
{
	// Qualified calls: our staged RakNet still declares RakNet::operator>>/<< templates, which 2016's
	// BitStream.h (and so presumably 2013's) has under "#if 0"; plain stream >> x is ambiguous here.
	bool isBrickLocation;
	RBX::operator>>(stream, isBrickLocation);
	if (isBrickLocation)
	{
		short x = 0;
		unsigned short y = 0;
		short z = 0;
		if (!stream.ReadBits((unsigned char*)&x, 11))
			throw std::runtime_error("readBrickVector x failed");
		if (!stream.ReadBits((unsigned char*)&y, 11))
			throw std::runtime_error("readBrickVector y failed");
		if (!stream.ReadBits((unsigned char*)&z, 11))
			throw std::runtime_error("readBrickVector z failed");

		// Fill in the sign bits:
		if (x & 0x0400) x |= 0xFC00;
		if (z & 0x0400) z |= 0xFC00;

		value.x = float(x) / 2;
		value.y = float(y) / 10;
		value.z = float(z) / 2;
	}
	else
	{
		RBX::operator>>(stream, value.x);
		RBX::operator>>(stream, value.y);
		RBX::operator>>(stream, value.z);
	}
}

} // namespace Network

// No throw: the result of Read is ignored. Code identical (88.9%): 2013 calls Read<unsigned short> 0x005a7080, with
// Read<short> ICF-folded into it; our link keeps a separate Read<short>, so the call does not pair.
// FUNCTION: PLAYER 0x005a8030
// FUNCTION: STUDIO 0x00617cb0
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, short& value)
{
	stream.Read(value);
	return stream;
}

// FUNCTION: PLAYER 0x005a82b0
// FUNCTION: STUDIO 0x00617f30
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::CoordinateFrame& value)
{
	Network::readBrickVector(stream, value.translation);

	bool isAxisAligned;
	RBX::operator>>(stream, isAxisAligned);
	if (isAxisAligned)
	{
		int orientId = 0;
		if (!stream.ReadBits((unsigned char*)&orientId, 6))
			throw std::runtime_error("BitStream >> CoordinateFrame orientId failed");
		Math::idToMatrix3(orientId, value.rotation);
	}
	else
	{
		Quaternion q;
		stream.ReadFloat16(q.w, -1.0f, 1.0f);
		stream.ReadFloat16(q.x, -1.0f, 1.0f);
		stream.ReadFloat16(q.y, -1.0f, 1.0f);
		stream.ReadFloat16(q.z, -1.0f, 1.0f);
		q.toRotationMatrix(value.rotation);
		Math::orthonormalizeIfNecessary(value.rotation);
	}
	return stream;
}

} // namespace RBX

#include "GuidRegistryService.h"
#include "reflection/Event.h"
#include "reflection/Type.h"

namespace RBX {
namespace Network {

DECOMP_SIZE_ASSERT(IdSerializer, 0x1094);
DECOMP_SIZE_ASSERT(SharedScopeDictionary, 0x101c);

// FUNCTION: PLAYER 0x005a6c70
// FUNCTION: STUDIO 0x006166f0
void IdSerializer::setMaxGuidIndexBit(int bits)
{
	guidIndexBits = (bits >= 1 && bits <= 14) ? 24 : 32;
}

// FUNCTION: PLAYER 0x005a6f70
// FUNCTION: STUDIO 0x00616b30
void IdSerializer::setRefValue(WaitItem& wi, Instance* instance)
{
	wi.desc->setRefValue(wi.instance.get(), instance);
}

// FUNCTION: PLAYER 0x005a8bd0
// FUNCTION: STUDIO 0x00618890
void SharedScopeDictionary::receive(RakNet::BitStream& stream, RBX::Guid::Scope& scope)
{
	std::string name;
	ReceiverDictionary<std::string>::receive(stream, name);
	scope.set(name);
}

// FUNCTION: PLAYER 0x005a8ce0
// FUNCTION: STUDIO 0x006189a0
void IdSerializer::deserializeId(RakNet::BitStream& stream, RBX::Guid::Data& id)
{
	scopeNames.receive(stream, id.scope);
	if (!id.scope.isNull())
	{
		id.index = 0;
		if (!stream.ReadBits((unsigned char*)&id.index, guidIndexBits))
			throw std::runtime_error("BitStream >> RBX::Guid::Data failed");
	}
	else
		id.index = 0;
}

// deserializeInstanceRef's assert stays on its 2013 line (1107), so the operators below use up its padding.
} // namespace Network
} // namespace RBX
#include "Util/UDim.h"
#include "Util/Faces.h"
#include "Util/Axes.h"
#include "Util/BrickColor.h"
#include "Util/ContentId.h"
#include "RbxG3D/RbxRay.h"
#include <algorithm>
#include <boost/bind.hpp>
namespace RBX {

// FUNCTION: PLAYER 0x005a6b40
// FUNCTION: STUDIO 0x006165c0
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const BrickColor& value)
{
	// The nearest palette entry, so an off-palette color is rounded.
	size_t i = value.getClosestPaletteIndex();
	stream.WriteBits((const unsigned char*)&i, 6);
	return stream;
}

// FUNCTION: PLAYER 0x005a7890
// FUNCTION: STUDIO 0x00617510
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const RBX::ContentId& value)
{
	RBX::operator<<(stream, value.toString());
	return stream;
}

// FUNCTION: PLAYER 0x005a78b0
// FUNCTION: STUDIO 0x00617530
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, RBX::ContentId& value)
{
	std::string text;
	RBX::operator>>(stream, text);
	value = ContentId(text);
	return stream;
}

// FUNCTION: PLAYER 0x005a7950
// FUNCTION: STUDIO 0x006175d0
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const UDim& value)
{
	stream.Write(value.scale);
	stream.Write((int)value.offset);
	return stream;
}

// FUNCTION: PLAYER 0x005a79e0
// FUNCTION: STUDIO 0x00617660
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const UDim2& value)
{
	RBX::operator<<(stream, value.x);
	RBX::operator<<(stream, value.y);
	return stream;
}

// FUNCTION: PLAYER 0x005a7a10
// FUNCTION: STUDIO 0x00617690
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const Faces& value)
{
	stream.Write(value.normalIdMask);
	return stream;
}

// Folded with Faces's.
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const Axes& value)
{
	stream.Write(value.axisMask);
	return stream;
}

// FUNCTION: PLAYER 0x005a7a70
// FUNCTION: STUDIO 0x006176f0
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Color3& value)
{
	stream.Write(value.r);
	stream.Write(value.g);
	stream.Write(value.b);
	return stream;
}

namespace Network {

// FUNCTION: PLAYER 0x005a6b70
// FUNCTION: STUDIO 0x006165f0
inline bool brickEq(float a, float b)
{
	return (a == b) || (fabs(a - b) <= 0.0005f);
}

// Whether v fits readBrickVector's three 11-bit integers exactly: halves in x and z, tenths in y.
// FUNCTION: PLAYER 0x005a6ba0
// FUNCTION: STUDIO 0x00616620
static bool isBrickLocation(const G3D::Vector3& v, short& x, unsigned short& y, short& z)
{
	if (v.x >= 512.0f)
		return false;
	if (v.x <= -512.0f)
		return false;
	if (v.z >= 512.0f)
		return false;
	if (v.z <= -512.0f)
		return false;
	if (v.y >= 204.8f)
		return false;
	if (v.y < 0)
		return false;

	float dx(2 * v.x);
	x = short(dx);
	if (float(x) != dx)
		return false;

	float dz(2 * v.z);
	z = short(dz);
	if (float(z) != dz)
		return false;

	float dy(10 * v.y);
	y = (unsigned short)dy;
	if (!brickEq(y, dy))
		return false;

	return true;
}

// FUNCTION: PLAYER 0x005a7b30
// FUNCTION: STUDIO 0x006177b0
void writeBrickVector(RakNet::BitStream& stream, const G3D::Vector3& value)
{
	short x;
	unsigned short y;
	short z;
	if (isBrickLocation(value, x, y, z))
	{
		RBX::operator<<(stream, true);
		stream.WriteBits((const unsigned char*)&x, 11);
		stream.WriteBits((const unsigned char*)&y, 11);
		stream.WriteBits((const unsigned char*)&z, 11);
	}
	else
	{
		RBX::operator<<(stream, false);
		RBX::operator<<(stream, value.x);
		RBX::operator<<(stream, value.y);
		RBX::operator<<(stream, value.z);
	}
}

} // namespace Network

// FUNCTION: PLAYER 0x005a7dc0
// FUNCTION: STUDIO 0x00617a40
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector2& value)
{
	RBX::operator<<(stream, value.x);
	RBX::operator<<(stream, value.y);
	return stream;
}

// FUNCTION: PLAYER 0x005a7df0
// FUNCTION: STUDIO 0x00617a70
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Vector2& value)
{
	RBX::operator>>(stream, value.x);
	RBX::operator>>(stream, value.y);
	return stream;
}

// FUNCTION: PLAYER 0x005a7f60
// FUNCTION: STUDIO 0x00617be0
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3& value)
{
	RBX::operator<<(stream, value.x);
	RBX::operator<<(stream, value.y);
	RBX::operator<<(stream, value.z);
	return stream;
}

// FUNCTION: PLAYER 0x005a7fa0
// FUNCTION: STUDIO 0x00617c20
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Vector3& value)
{
	RBX::operator>>(stream, value.x);
	RBX::operator>>(stream, value.y);
	RBX::operator>>(stream, value.z);
	return stream;
}

// FUNCTION: PLAYER 0x005a7fd0
// FUNCTION: STUDIO 0x00617c50
RakNet::BitStream& operator<<(RakNet::BitStream& stream, short value)
{
	stream.Write(value);
	return stream;
}

// FUNCTION: PLAYER 0x005a8050
// FUNCTION: STUDIO 0x00617cd0
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector3int16& value)
{
	RBX::operator<<(stream, value.x);
	RBX::operator<<(stream, value.y);
	RBX::operator<<(stream, value.z);
	return stream;
}

// FUNCTION: PLAYER 0x005a8090
// FUNCTION: STUDIO 0x00617d10
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Vector3int16& value)
{
	RBX::operator>>(stream, value.x);
	RBX::operator>>(stream, value.y);
	RBX::operator>>(stream, value.z);
	return stream;
}

// FUNCTION: PLAYER 0x005a80c0
// FUNCTION: STUDIO 0x00617d40
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::Vector2int16& value)
{
	RBX::operator<<(stream, value.x);
	RBX::operator<<(stream, value.y);
	return stream;
}

// FUNCTION: PLAYER 0x005a80f0
// FUNCTION: STUDIO 0x00617d70
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Vector2int16& value)
{
	RBX::operator>>(stream, value.x);
	RBX::operator>>(stream, value.y);
	return stream;
}

namespace Network {
static void rationalize(G3D::CoordinateFrame& value)
{
	if (!value.translation.isFinite())
		value.translation = G3D::Vector3(0, -1e6, 0);
	else
		value.translation = G3D::clamp(G3D::Vector3(-1e6, -1e6, -1e6), value.translation, G3D::Vector3(1e6, 1e6, 1e6));
}
} // namespace Network

// FUNCTION: PLAYER 0x005a8120
// FUNCTION: STUDIO 0x00617da0
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const G3D::CoordinateFrame& value)
{
	G3D::CoordinateFrame cf = value;
	Network::rationalize(cf);
	Network::writeBrickVector(stream, cf.translation);

	const bool isAxisAligned = Math::isAxisAligned(cf.rotation);
	RBX::operator<<(stream, isAxisAligned);
	if (isAxisAligned)
	{
		const int orientId = Math::getOrientId(cf.rotation);
		stream.WriteBits((const unsigned char*)&orientId, 6);
	}
	else
	{
		Quaternion q(cf.rotation);
		stream.WriteFloat16(q.w, -1.0f, 1.0f);
		stream.WriteFloat16(q.x, -1.0f, 1.0f);
		stream.WriteFloat16(q.y, -1.0f, 1.0f);
		stream.WriteFloat16(q.z, -1.0f, 1.0f);
	}
	return stream;
}

// FUNCTION: PLAYER 0x005a8430
// FUNCTION: STUDIO 0x006180b0
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, UDim& value)
{
	RBX::operator>>(stream, value.scale);
	int offset;
	RBX::operator>>(stream, offset);
	value.offset = offset;
	return stream;
}

// FUNCTION: PLAYER 0x005a8460
// FUNCTION: STUDIO 0x006180e0
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, UDim2& value)
{
	RBX::operator>>(stream, value.x);
	RBX::operator>>(stream, value.y);
	return stream;
}

// FUNCTION: PLAYER 0x005a84b0
// FUNCTION: STUDIO 0x00618130
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, RbxRay& value)
{
	RBX::operator>>(stream, const_cast<G3D::Vector3&>(value.origin()));
	RBX::operator>>(stream, const_cast<G3D::Vector3&>(value.direction()));
	return stream;
}

// FUNCTION: PLAYER 0x005a8500
// FUNCTION: STUDIO 0x00618180
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, Faces& value)
{
	RBX::operator>>(stream, value.normalIdMask);
	return stream;
}

// Folded with Faces's.
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, Axes& value)
{
	RBX::operator>>(stream, value.axisMask);
	return stream;
}

// Folded with Vector3's.
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, G3D::Color3& value)
{
	RBX::operator>>(stream, value.r);
	RBX::operator>>(stream, value.g);
	RBX::operator>>(stream, value.b);
	return stream;
}

// FUNCTION: PLAYER 0x005a8520
// FUNCTION: STUDIO 0x006181a0
RakNet::BitStream& operator<<(RakNet::BitStream& stream, RBX::SystemAddress value)
{
	RBX::operator<<(stream, value.binaryAddress);
	stream.Write(value.port);
	return stream;
}

// FUNCTION: PLAYER 0x005a8580
// FUNCTION: STUDIO 0x00618200
template<>
RakNet::BitStream& operator>>(RakNet::BitStream& stream, RBX::SystemAddress& value)
{
	RBX::operator>>(stream, value.binaryAddress);
	stream.Read(value.port);
	return stream;
}

// FUNCTION: PLAYER 0x005a8c70
// FUNCTION: STUDIO 0x00618930
RakNet::BitStream& operator<<(RakNet::BitStream& stream, const RBX::RbxRay& value)
{
	RBX::operator<<(stream, value.origin());
	RBX::operator<<(stream, value.direction());
	return stream;
}

namespace Network {

// FUNCTION: PLAYER 0x005a85b0
// FUNCTION: STUDIO 0x00618230
template<>
void serialize<RBX::ContentId>(const ConstProperty& property, RakNet::BitStream& bitStream)
{
	RBX::operator<<(bitStream, property.getStringValue());
}

// FUNCTION: PLAYER 0x005a8610
// FUNCTION: STUDIO 0x00618290
template<>
void deserialize<RBX::ContentId>(Property& property, RakNet::BitStream& bitStream)
{
	std::string value;
	RBX::operator>>(bitStream, value);
	if (property.getInstance())
		property.setStringValue(value);
}

// Folded with deserialize<ContentId>.
void deserializeStringProperty(Property& property, RakNet::BitStream& bitStream)
{
	std::string value;
	RBX::operator>>(bitStream, value);
	if (property.getInstance())
		property.setStringValue(value);
}

// FUNCTION: PLAYER 0x005a9460
// FUNCTION: STUDIO 0x00619120
template<>
void serialize<UDim>(const ConstProperty& property, RakNet::BitStream& bitStream)
{
	RBX::operator<<(bitStream, property.getValue<UDim>());
}

// FUNCTION: PLAYER 0x005a9480
// FUNCTION: STUDIO 0x00619140
template<>
void deserialize<UDim>(Property& property, RakNet::BitStream& bitStream)
{
	UDim value;
	RBX::operator>>(bitStream, value);
	if (property.getInstance())
		property.setValue(value);
}

// FUNCTION: PLAYER 0x005a94e0
// FUNCTION: STUDIO 0x006191a0
template<>
void serialize<UDim2>(const ConstProperty& property, RakNet::BitStream& bitStream)
{
	RBX::operator<<(bitStream, property.getValue<UDim2>());
}

// FUNCTION: PLAYER 0x005a9520
// FUNCTION: STUDIO 0x006191e0
template<>
void deserialize<UDim2>(Property& property, RakNet::BitStream& bitStream)
{
	UDim2 value;
	RBX::operator>>(bitStream, value);
	if (property.getInstance())
		property.setValue(value);
}

// FUNCTION: PLAYER 0x005a95b0
// FUNCTION: STUDIO 0x00619270
template<>
void serialize<RBX::RbxRay>(const ConstProperty& property, RakNet::BitStream& bitStream)
{
	RBX::operator<<(bitStream, property.getValue<RBX::RbxRay>());
}

// FUNCTION: PLAYER 0x005a9600
// FUNCTION: STUDIO 0x006192c0
template<>
void deserialize<RBX::RbxRay>(Property& property, RakNet::BitStream& bitStream)
{
	RBX::RbxRay value;
	RBX::operator>>(bitStream, value);
	if (property.getInstance())
		property.setValue(value);
}

// FUNCTION: PLAYER 0x005a96d0
// FUNCTION: STUDIO 0x00619390
template<>
void serialize<Faces>(const ConstProperty& property, RakNet::BitStream& bitStream)
{
	RBX::operator<<(bitStream, property.getValue<Faces>());
}

// FUNCTION: PLAYER 0x005a96f0
// FUNCTION: STUDIO 0x006193b0
template<>
void deserialize<Faces>(Property& property, RakNet::BitStream& bitStream)
{
	Faces value;
	RBX::operator>>(bitStream, value);
	if (property.getInstance())
		property.setValue(value);
}

// FUNCTION: PLAYER 0x005a9730
// FUNCTION: STUDIO 0x006193f0
template<>
void serialize<Axes>(const ConstProperty& property, RakNet::BitStream& bitStream)
{
	RBX::operator<<(bitStream, property.getValue<Axes>());
}

// FUNCTION: PLAYER 0x005a9750
// FUNCTION: STUDIO 0x00619410
template<>
void deserialize<Axes>(Property& property, RakNet::BitStream& bitStream)
{
	Axes value;
	RBX::operator>>(bitStream, value);
	if (property.getInstance())
		property.setValue(value);
}

// FUNCTION: PLAYER 0x005a9790
// FUNCTION: STUDIO 0x00619450
template<>
void serialize<BrickColor>(const ConstProperty& property, RakNet::BitStream& bitStream)
{
	RBX::operator<<(bitStream, property.getValue<BrickColor>());
}

// FUNCTION: PLAYER 0x005a97d0
// FUNCTION: STUDIO 0x00619490
template<>
void deserialize<BrickColor>(Property& property, RakNet::BitStream& bitStream)
{
	BrickColor value;
	RBX::operator>>(bitStream, value);
	if (property.getInstance())
		property.setValue(value);
}

// FUNCTION: PLAYER 0x005aa430
// FUNCTION: STUDIO 0x0061a2f0
void IdSerializer::serializeId(RakNet::BitStream& stream, const Instance* instance)
{
	if (instance)
	{
		guidRegistry->registerGuid(instance);
		RBX::Guid::Data id;
		instance->getGuid().extract(id);
		scopeNames.send(stream, id.scope);
		stream.WriteBits((const unsigned char*)&id.index, guidIndexBits);
	}
	else
	{
		unsigned char id = 0;
		stream.WriteBits(&id, 8);
	}
}

// FUNCTION: PLAYER 0x005aa4b0
// FUNCTION: STUDIO 0x0061a370
void IdSerializer::serializeIdWithoutDictionary(RakNet::BitStream& stream, const Instance* instance)
{
	if (instance)
	{
		guidRegistry->registerGuid(instance);
		RBX::Guid::Data id;
		instance->getGuid().extract(id);
		if (SFFlag::getDisableGuidStringCompression())
		{
			RakNet::RakString scope = id.scope.getName()->c_str();
			stream.Write(scope);
		}
		else
			RBX::operator<<(stream, id.scope.getName()->toString());
		stream.WriteBits((const unsigned char*)&id.index, guidIndexBits);
	}
	else if (SFFlag::getDisableGuidStringCompression())
		stream.Write(RakNet::RakString());
	else
		RBX::operator<<(stream, std::string());
}

// FUNCTION: PLAYER 0x005a86f0
// FUNCTION: STUDIO 0x00618370
void IdSerializer::deserializeIdWithoutDictionary(RakNet::BitStream& stream, RBX::Guid::Data& id)
{
	if (SFFlag::getDisableGuidStringCompression())
	{
		RakNet::RakString scope;
		stream.Read(scope);
		id.scope.set(scope.C_String());
	}
	else
	{
		std::string scope;
		RBX::operator>>(stream, scope);
		id.scope.set(scope);
	}
	if (!id.scope.isNull())
	{
		id.index = 0;
		if (!stream.ReadBits((unsigned char*)&id.index, guidIndexBits))
			throw std::runtime_error("BitStream >> RBX::Guid::Data failed");
	}
	else
		id.index = 0;
}

// FUNCTION: PLAYER 0x005a6c90
// FUNCTION: STUDIO 0x00616710
void IdSerializer::serializeId(RakNet::BitStream& stream, const RBX::Guid::Data& id)
{
	scopeNames.send(stream, id.scope);
	stream.WriteBits((const unsigned char*)&id.index, guidIndexBits);
}

// STUB: PLAYER 0x005aa3f0
IdSerializer::Id IdSerializer::extractId(const Instance* instance)
{
	Id result;
	if (instance)
	{
		guidRegistry->registerGuid(instance);
		instance->getGuid().extract(result.id);
		result.valid = true;
	}
	else
		result.valid = false;
	return result;
}

// FUNCTION: PLAYER 0x005a8690
// FUNCTION: STUDIO 0x00618310
void IdSerializer::sendId(RakNet::BitStream& stream, const Id& id)
{
	if (id.valid)
		serializeId(stream, id.id);
	else
	{
		unsigned char zero = 0;
		stream.WriteBits(&zero, 8);
	}
}

// FUNCTION: PLAYER 0x005aa380
// FUNCTION: STUDIO 0x0061a240
bool IdSerializer::canSerializeId(const Instance* instance)
{
	if (instance)
	{
		guidRegistry->registerGuid(instance);
		RBX::Guid::Data id;
		instance->getGuid().extract(id);
		return scopeNames.canSend(id.scope);
	}
	return false;
}

// FUNCTION: PLAYER 0x005aa610
// FUNCTION: STUDIO 0x0061a4d0
void IdSerializer::serializeInstanceRef(const Instance* instance, RakNet::BitStream& bitStream)
{
	serializeId(bitStream, instance);
}

// FUNCTION: PLAYER 0x005aad50
// FUNCTION: STUDIO 0x0061af80
void IdSerializer::resolvePendingReferences(Instance* instance, RBX::Guid::Data id)
{
	WaitItemMap::iterator iter = waitItems.find(id);
	if (iter != waitItems.end())
	{
		std::for_each(iter->second.begin(), iter->second.end(), boost::bind(&IdSerializer::setRefValue, this, _1, instance));
		waitItems.erase(iter);
	}
}

// FUNCTION: PLAYER 0x005aaee0
// FUNCTION: STUDIO 0x0061b1e0
void IdSerializer::addPendingRef(const Reflection::RefPropertyDescriptor* desc, boost::shared_ptr<Instance> instance, RBX::Guid::Data id)
{
	WaitItem item = { desc, instance };
	waitItems[id].push_back(item);
}

// FUNCTION: PLAYER 0x005aa770
// FUNCTION: STUDIO 0x0061a630
bool IdSerializer::trySerializeId(RakNet::BitStream& stream, const Instance* instance)
{
	if (instance)
	{
		guidRegistry->registerGuid(instance);
		RBX::Guid::Data id;
		instance->getGuid().extract(id);
		if (!scopeNames.trySend(stream, id.scope))
			return false;
		stream.WriteBits((const unsigned char*)&id.index, guidIndexBits);
		return true;
	}
	else
	{
		unsigned char id = 0;
		stream.WriteBits(&id, 8);
		return true;
	}
}


















// STUB: PLAYER 0x005aaa30
// STUB: STUDIO 0x0061aa20
bool IdSerializer::deserializeInstanceRef(RakNet::BitStream& stream, Instance*& instance, RBX::Guid::Data& id)
{
	deserializeId(stream, id);
	bool answer = guidRegistry->lookupByGuid(id, instance);
	RBXASSERT(!instance || !ServiceProvider::findServiceProvider(instance) ||
		(ServiceProvider::findServiceProvider(instance) == ServiceProvider::findServiceProvider(this)));
	return answer;
}

// FUNCTION: PLAYER 0x005a9b30
// FUNCTION: STUDIO 0x006198a0
template<>
DescriptorSender<ClassDescriptor>::DescriptorSender()
{
	ClassDescriptor::ClassDescriptors::const_iterator iter = ClassDescriptor::all_begin();
	ClassDescriptor::ClassDescriptors::const_iterator end = ClassDescriptor::all_end();
	while (iter != end)
	{
		visit(*iter);
		++iter;
	}
}

// FUNCTION: PLAYER 0x005a9be0
// FUNCTION: STUDIO 0x00619950
template<>
DescriptorSender<Type>::DescriptorSender()
{
	const std::vector<const Type*>& types = Type::getAllTypes();
	for (size_t i = 0; i < types.size(); ++i)
		visit(types[i]);
}

// FUNCTION: PLAYER 0x005aa120
// FUNCTION: STUDIO 0x00619f10
template<>
DescriptorSender<PropertyDescriptor>::DescriptorSender()
{
	MemberDescriptorContainer<PropertyDescriptor>::Collection::const_iterator iter = MemberDescriptorContainer<PropertyDescriptor>::all_begin();
	MemberDescriptorContainer<PropertyDescriptor>::Collection::const_iterator end = MemberDescriptorContainer<PropertyDescriptor>::all_end();
	while (iter != end)
	{
		visit(*iter);
		++iter;
	}
}

// FUNCTION: PLAYER 0x005aa1f0
// FUNCTION: STUDIO 0x00619fe0
template<>
DescriptorSender<EventDescriptor>::DescriptorSender()
{
	MemberDescriptorContainer<EventDescriptor>::Collection::const_iterator iter = MemberDescriptorContainer<EventDescriptor>::all_begin();
	MemberDescriptorContainer<EventDescriptor>::Collection::const_iterator end = MemberDescriptorContainer<EventDescriptor>::all_end();
	while (iter != end)
	{
		visit(*iter);
		++iter;
	}
}

// FUNCTION: PLAYER 0x005aaa00
// FUNCTION: STUDIO 0x0061a8c0
void IdSerializer::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	guidRegistry.reset();
	if (newProvider)
		guidRegistry = ServiceProvider::create<GuidRegistryService>(newProvider)->registry;
}

// FUNCTION: PLAYER 0x005aafd0
// FUNCTION: STUDIO 0x0061b2d0
IdSerializer::IdSerializer()
	: guidIndexBits(32)
{
}

} // namespace Network
} // namespace RBX

// Fast variables 2013 registers from this object (initializers from PLAYER 0x00a61db0, STUDIO 0x00b0f630).
#include "FastLog.h"
SYNCHRONIZED_FASTFLAGVARIABLE(AllowPhysicsPacketCompression, false)
SYNCHRONIZED_FASTFLAGVARIABLE(DisableGuidStringCompression, false)
DYNAMIC_FASTFLAGVARIABLE(AllowHeavyCompression, true)
DYNAMIC_FASTINTVARIABLE(PhysicsCompressionSizeFilter, 50)

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Util/BinaryString.h"
#include "Util/SystemAddress.h"
#include "Util/NormalId.h"
#include "Reflection/EnumConverter.h"
#include "util/StreamRegion.h"
#include <boost/algorithm/string.hpp>
#include "Replicator.h"
#include "util/VarInt.h"
#include "v8datamodel/NumberSequence.h"


#include "decomp.h"
namespace RBX { namespace Network {
//- template<class T>
//- void DescriptorSender<T>::visit(const T* desc)
//- {
//- STUB(0x7d0000c8);
//- }

//- template<>
//- std::string DescriptorSender<ClassDescriptor>::teachName(const ClassDescriptor* t) const
//- {
//- STUB(0x7d0000c7);
//- }

//- template<>
//- void DescriptorReceiver<ClassDescriptor>::learnName(std::string s, int i, uint32_t checksum)
//- {
//- STUB(0x7d000108);
//- }

//- template<>
//- DescriptorSender<ClassDescriptor>::DescriptorSender()
//- {
//- STUB(0x7d000148);
//- }
}}
// --- end of 2016 members ---

// Terrain codec constants (Voxel/Serializer.h); defined apart from the codec so that it loads them.
#include "Voxel/Serializer.h"

namespace RBX {
namespace Voxel {
const unsigned char Serializer::kSingleCellTag = 1;
const unsigned char Serializer::kRepeatTag = 2;
const unsigned int Serializer::kRegionXZBits = 4;
const unsigned int Serializer::kRegionYBits = 2;
const unsigned char Serializer::kEndOfRunTag = 3;
const unsigned int Serializer::kHistoryIndexBits = 3;
#ifdef OGRE_TARGET_STUDIO
const int LegacyClusterStorage::kXOffsetMultiplier = 1;
const int LegacyClusterStorage::kYOffsetMultiplier = 0x40000;
const int LegacyClusterStorage::kZOffsetMultiplier = 512;
#endif
} // namespace Voxel
} // namespace RBX

namespace RBX { namespace Network {

// FUNCTION: STUDIO 0x006184e0
template<>
void DescriptorReceiver<Reflection::ClassDescriptor>::learnName(std::string s, int i)
{
	const Name* name = Name::lookup(s);
	for (Reflection::ClassDescriptor::ClassDescriptors::const_iterator iter = Reflection::ClassDescriptor::all_begin();
		iter != Reflection::ClassDescriptor::all_end(); ++iter)
	{
		if (&(*iter)->name == name)
		{
			idToDesc[i] = *iter;
			return;
		}
	}
	StandardOut::singleton()->printf(MESSAGE_WARNING, "ClassDescriptor failed to learn %s", s.c_str());
	idToDesc[i] = NULL;
}

// FUNCTION: STUDIO 0x00618600
template<>
void DescriptorReceiver<Reflection::Type>::learnName(std::string s, int i)
{
	const Name* name = Name::lookup(s);
	const std::vector<const Reflection::Type*>& types = Reflection::Type::getAllTypes();
	for (size_t j = 0; j < types.size(); ++j)
	{
		if (&types[j]->name == name)
		{
			idToDesc[i] = types[j];
			return;
		}
	}
	StandardOut::singleton()->printf(MESSAGE_WARNING, "Type failed to learn %s", s.c_str());
	idToDesc[i] = NULL;
}

}}
