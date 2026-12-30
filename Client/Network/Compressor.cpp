/* Copyright 2003-2008 ROBLOX Corporation, All Rights Reserved */
// Network/Compressor.cpp -- October 2013, partial. Asserts on their 2013 lines (56 writeRotation,
// 103 writeTranslation, 156 readRotation, 201 readTranslation). writeRotation (PLAYER 0x005f3ef0) is at the end of the file; readRotation (0x005ed9b0) is not written yet: readRotation's HEAVILY_COMPRESSED case tests an FFlag (getter 0x005a6660) and then calls a static reader at 0x005ed8a0 ("Failed to read rotation quaternion"), which 2016 does not have. The boost iostreams gzip bodies between them come from a compression helper in this .obj that is not identified yet. Address order is VC9's (callees first): readCompressionType 0x005ece30, readRotation, writeTranslation 0x005ee1d0, readTranslation 0x005ee3d0, ..., writeRotation 0x005f3ef0.
#include "Compressor.h"
#include "Streaming.h"
#include <stdexcept>
using namespace RBX;
using namespace RBX::Network;
enum
{
	translationBits0 = 15,
	translationBits1 = 14,
	translationBits2 = 15
};
// GLOBAL: PLAYER 0x00b26b90
// GLOBAL: STUDIO 0x00bdea60
static const float translationMin[] = { -1024, -512, -1024 };
// GLOBAL: PLAYER 0x00b26b9c
// GLOBAL: STUDIO 0x00bdea6c
static const float translationMax[] = { 1024, 512, 1024 };











































// FUNCTION: PLAYER 0x005ee1d0
// FUNCTION: STUDIO 0x00686400
void Compressor::writeTranslation(RakNet::BitStream& bitStream, const Vector3& translation, CompressionType compressionType)
{
	if ((compressionType == Compressor::HEAVILY_COMPRESSED) && !canHeavilyCompressTranslation(translation)) {
		compressionType = Compressor::RAKNET_COMPRESSED;
	}
	writeCompressionType(bitStream, compressionType);
	switch (compressionType)
	{
	case Compressor::UNCOMPRESSED:
		{
			RBX::operator<<(bitStream, translation.x);
			RBX::operator<<(bitStream, translation.y);
			RBX::operator<<(bitStream, translation.z);
			break;
		}
	case Compressor::RAKNET_COMPRESSED:
		{
			bitStream.WriteVector(translation.x, translation.y, translation.z);
			break;
		}
	case Compressor::HEAVILY_COMPRESSED:
		{
			// p = (p_i - min)*shift/(max-min)
			unsigned short x = (unsigned short)((translation.x - translationMin[0])*(1 << translationBits0)/(translationMax[0]-translationMin[0]));
			unsigned short y = (unsigned short)((translation.y - translationMin[1])*(1 << translationBits1)/(translationMax[1]-translationMin[1]));
			unsigned short z = (unsigned short)((translation.z - translationMin[2])*(1 << translationBits2)/(translationMax[2]-translationMin[2]));
			// Check for overflow (underflow shouldn't be possible)
			if (x >= 1 << translationBits0) x = 0xFFFF;
			if (y >= 1 << translationBits1) y = 0xFFFF;
			if (z >= 1 << translationBits2) z = 0xFFFF;
			bitStream.WriteBits((const unsigned char*) &x, translationBits0);
			bitStream.WriteBits((const unsigned char*) &y, translationBits1);
			bitStream.WriteBits((const unsigned char*) &z, translationBits2);
			break;
		}
	default:
		{
			RBXASSERT(0);
		}
	}
}
bool Compressor::canHeavilyCompressTranslation(const Vector3& translation)
{
	return !(	translation.x>translationMax[0] || translation.x<translationMin[0] ||
				translation.y>translationMax[1] || translation.y<translationMin[1] ||
				translation.z>translationMax[2] || translation.z<translationMin[2]	);
}



















































// FUNCTION: PLAYER 0x005ee3d0
// FUNCTION: STUDIO 0x00686600
void Compressor::readTranslation(RakNet::BitStream& bitStream, Vector3& translation)
{
	CompressionType compressionType = readCompressionType(bitStream);
	switch (compressionType)
	{
	case UNCOMPRESSED:
		{
			RBX::operator>>(bitStream, translation.x);
			RBX::operator>>(bitStream, translation.y);
			RBX::operator>>(bitStream, translation.z);
			break;
		}
	case RAKNET_COMPRESSED:
		{
			if (!bitStream.ReadVector(translation.x, translation.y, translation.z))
				throw std::runtime_error("Compressor::readTranslation failed reading vector");
			break;
		}
	case HEAVILY_COMPRESSED:
		{
			unsigned short x,y,z = 0;
			if (!bitStream.ReadBits((unsigned char*) &x, translationBits0))
				throw std::runtime_error("Compressor::readTranslation failed reading x");
			if (!bitStream.ReadBits((unsigned char*) &y, translationBits1))
				throw std::runtime_error("Compressor::readTranslation failed reading y");
			if (!bitStream.ReadBits((unsigned char*) &z, translationBits2))
				throw std::runtime_error("Compressor::readTranslation failed reading z");
			// p_i = p/shift * (max-min) + min
			translation.x = (float)x * (1.0f/(1 << translationBits0) * (translationMax[0]-translationMin[0])) + translationMin[0];
			translation.y = (float)y * (1.0f/(1 << translationBits1) * (translationMax[1]-translationMin[1])) + translationMin[1];
			translation.z = (float)z * (1.0f/(1 << translationBits2) * (translationMax[2]-translationMin[2])) + translationMin[2];
			break;
		}
	default:
		{
			RBXASSERT(0);
		}
	}
}

void Compressor::writeCompressionType(RakNet::BitStream& bitStream, CompressionType compressionType)
{
	unsigned short temp = compressionType;
	bitStream.WriteBits((const unsigned char*) &temp, 2);
}

// FUNCTION: PLAYER 0x005ece30
// FUNCTION: STUDIO 0x00684e60
Compressor::CompressionType Compressor::readCompressionType(RakNet::BitStream& bitStream)
{
	unsigned short temp = 0;
	if (!bitStream.ReadBits((unsigned char*) &temp, 2))
		throw std::runtime_error("Compressor::readTranslation failed reading compressionType");

	CompressionType answer = static_cast<CompressionType>(temp);
	return answer;
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Network {

}}

#include "Util/Quaternion.h"
#include "V8DataModel/NetworkSettings.h"
#include "FastLog.h"
#include "BitStream.h"
SYNCHRONIZED_FASTFLAG(AllowPhysicsPacketCompression)
DYNAMIC_FASTFLAG(AllowHeavyCompression)
using namespace RBX;
using namespace RBX::Network;

// One quaternion component as a sign bit and an 8 or 16 bit magnitude.
// STUB: STUDIO 0x00676780
static void writeQuaternionComponent(bool lowPrecision, const float& value, RakNet::BitStream& bitStream)
{
	const float bias = lowPrecision ? 0.5f / 255.0f : 0.5f / 65535.0f;
	if (0.0f > value)
		bitStream.Write1();
	else
		bitStream.Write0();
	float magnitude = fabsf(value);
	float clamped = magnitude > 1.0f ? 1.0f : magnitude;
	if (lowPrecision)
	{
		unsigned char bits = static_cast<unsigned char>((clamped + bias) * 255.0f);
		bitStream.WriteBits(&bits, 8, true);
	}
	else
	{
		unsigned short bits = static_cast<unsigned short>((clamped + bias) * 32767.0f);
		bitStream.Write(bits);
	}
}

// STUB: STUDIO 0x00685860
static void writeHeavyQuaternion(bool lowPrecision, const float& w, const float& x, const float& y, const float& z, RakNet::BitStream& bitStream)
{
	if (lowPrecision)
		bitStream.Write1();
	else
		bitStream.Write0();
	if (0.0f > w)
		bitStream.Write1();
	else
		bitStream.Write0();
	writeQuaternionComponent(lowPrecision, x, bitStream);
	writeQuaternionComponent(lowPrecision, y, bitStream);
	writeQuaternionComponent(lowPrecision, z, bitStream);
}

// STUB: PLAYER 0x005f3ef0
// STUB: STUDIO 0x0068c520
void Compressor::writeRotation(RakNet::BitStream& bitStream, const Matrix3& rotation, CompressionType compressionType)
{
	writeCompressionType(bitStream, compressionType);

	Quaternion q(rotation);
	q.normalize();

	switch (compressionType)
	{
	case Compressor::UNCOMPRESSED:
		{
			RBX::operator<<(bitStream, q.x);
			RBX::operator<<(bitStream, q.y);
			RBX::operator<<(bitStream, q.z);
			RBX::operator<<(bitStream, q.w);
			break;
		}
	case Compressor::RAKNET_COMPRESSED:
		{
			bitStream.WriteNormQuat(q.w, q.x, q.y, q.z);
			break;
		}
	case Compressor::HEAVILY_COMPRESSED:
		{
			if (SFFlag::getAllowPhysicsPacketCompression())
			{
				bool lowPrecision = DFFlag::AllowHeavyCompression && NetworkSettings::singleton().m_unk0xc8;
				writeHeavyQuaternion(lowPrecision, q.w, q.x, q.y, q.z, bitStream);
			}
			else
				bitStream.WriteNormQuat(q.w, q.x, q.y, q.z);
			break;
		}
	default:
#line 56
		RBXASSERT(0);
		break;
	}
}

