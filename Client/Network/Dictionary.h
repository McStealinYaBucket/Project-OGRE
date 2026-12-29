/* Network/Dictionary.h -- October 2013. trySend's asserts sit on their 2013 lines (133, 134).
   Evidence: its ctor PLAYER 0x005aa320 (SenderDictionary ctor 0x005aa0b0, then a 128 x std::string
   eh-vector ctor at +0x21c) and dtor 0x00599140 (the strings, then the unordered_map's delete_nodes
   0x00892af0). iOS 10-29 names SenderDictionary<RBX::Name const*> and ReceiverDictionary<std::string>.
   Shape: 2016's Network/Dictionary.h without its BinaryString dictionary. */

#pragma once

#include "rbx/Debug.h"
#include "Util/SystemAddress.h"
#include "Util/Guid.h"
#include <boost/unordered_map.hpp>
#include <map>
#include <memory>
#include <string>
#include "boost/noncopyable.hpp"

#include "BitStream.h"

namespace RBX {
	class Name;
	namespace Reflection { class ConstProperty; class Property; }
	template<class T> RakNet::BitStream& operator>>(RakNet::BitStream& stream, T& value);	// Streaming.cpp specializes it
	RakNet::BitStream& operator<<(RakNet::BitStream& stream, const std::string& value);

namespace Network {

	// 128 entries: 0x200 bytes of items, 0xe00 bytes of strings.
	#define DICTIONARY_SIZE 128

	// Up to 127 items; sending one again costs its 8-bit index. Index 0 is the default value, and the
	// slots are reused in order once they run out. The receiver keeps the same table.
	template<class T>
	class SenderDictionary
	{
		typedef std::map<T, unsigned char> Dictionary;
		Dictionary dictionary;                  // std::string's: 0x0
		T items[DICTIONARY_SIZE];               // 0xc
		int nextIndex;                          // 0xe0c
		static bool isDefaultValue(const T& value);
	public:
		// FUNCTION: PLAYER 0x00592be0
		// FUNCTION: STUDIO 0x00638fc0
		SenderDictionary()
			: nextIndex(1)
		{
		}

		void send(RakNet::BitStream& stream, const T& value)
		{
			if (isDefaultValue(value))
			{
				unsigned char id = 0;
				stream.WriteBits(&id, 8);
				return;
			}

			std::pair<typename Dictionary::iterator, bool> pair = dictionary.insert(typename Dictionary::value_type(value, nextIndex));
			if (!pair.second)
			{
				unsigned char id = pair.first->second;
				stream.WriteBits(&id, 8);
			}
			else
			{
				dictionary.erase(items[nextIndex]);
				items[nextIndex] = value;

				// The top bit marks a new item, whose value follows.
				unsigned char id = nextIndex | 0x80;
				stream.WriteBits(&id, 8);
				RBX::operator<<(stream, value);

				nextIndex %= (DICTIONARY_SIZE - 1);
				++nextIndex;
			}
		}
	};

	// Ctor 0x005aa0b0: the inline unordered_map ctor (11 buckets from the prime list, mlf 1.0f),
	// items left uninitialized, nextIndex = 1.
	template<>
	class SenderDictionary<const RBX::Name*>
	{
		typedef boost::unordered_map<const RBX::Name*, unsigned char> Dictionary;
		Dictionary dictionary;                  // 0x0
		RBX::Name* items[DICTIONARY_SIZE];      // 0x18
		int nextIndex;                          // 0x218
		static bool isDefaultValue(const std::string& value) { return value.empty(); }
	public:
		SenderDictionary()
			: nextIndex(1)
		{
		}
		void send(RakNet::BitStream& stream, const RBX::Name* value);

		// Sends the index of a name the receiver already knows; false (and nothing written) otherwise.
		// FUNCTION: PLAYER 0x005a98d0
		// FUNCTION: STUDIO 0x00619620
		bool trySend(RakNet::BitStream& stream, const RBX::Name* value)
		{
			if (isDefaultValue(value->toString()))
			{
				unsigned char id = 0;
				stream.WriteBits(&id, 8);
				return true;
			}

			Dictionary::const_iterator iter = dictionary.find(value);
			if (iter == dictionary.end())
				return false;




















			unsigned char id = iter->second;
			RBXASSERT((id & 0x80) == 0);
			RBXASSERT((id & 0x7F) < DICTIONARY_SIZE);
			stream.WriteBits(&id, 8);
			return true;
		}
		bool canSend(const RBX::Name* value)
		{
			Dictionary::const_iterator iter = dictionary.find(value);
			return iter != dictionary.end();
		}
	};

	template<class T>
	class ReceiverDictionary
	{
		T dictionary[DICTIONARY_SIZE];
		static void setDefault(T& value);	// out of line in Dictionary.obj (std::string's PLAYER 0x005d80c0)
	public:
		void learn(unsigned char id, const T& value) { dictionary[id] = value; }
		bool get(unsigned char id, T& value) { value = dictionary[id]; return true; }
		// FUNCTION: PLAYER 0x005a8aa0
		// FUNCTION: STUDIO 0x00618720
		bool receive(RakNet::BitStream& stream, T& value)
		{
			unsigned char id;
			stream.ReadBits(&id, 8);
			if (id == 0)
			{
				setDefault(value);
				return true;
			}
			else if (id & 0x80)
			{
				// Not in the dictionary yet: the item follows.
				RBX::operator>>(stream, value);
				learn(id & 0x7F, value);
				return true;
			}
			else
				return get(id, value);
		}
	};

	// SIZE 0x810 for SystemAddress (Replicator+0x2290, ctor 0x00591720: the sender's ctor 0x0058f1c0, then the
	// receiver's 128 default addresses inline).
	template<class T>
	class SharedDictionary
		: public SenderDictionary<T>
		, public ReceiverDictionary<T>
	{
	};

	// IdSerializer's scope-name dictionary (sender of Name pointers, receiver of strings), size 0x101c.
	// 2016 spells it SharedDictionary<Guid::Scope> with one parameter for both halves; 2013's halves
	// differ, so the name is a placeholder until a symbol names it.
	class SharedScopeDictionary
		: public SenderDictionary<const RBX::Name*>
		, public ReceiverDictionary<std::string>
	{
	public:
		// IdSerializer::deserializeId 0x005a8ce0 reads a scope through it (2016: SharedDictionary::receive).
		void receive(RakNet::BitStream& stream, RBX::Guid::Scope& scope);
	};

	// A receiver that can guard each string with a salted hash. iOS 10-29 names it.
	class ReceiverStringDictionary
	{
		std::string dictionary[DICTIONARY_SIZE]; // 0x0
		std::auto_ptr<std::size_t> hashTable;    // 0xe00
		bool protection;                         // 0xe04
		static void setDefault(std::string& value);
	public:
		ReceiverStringDictionary(bool protection)
			: protection(protection)
		{
		}
		void learn(unsigned char id, const std::string& value);
		bool get(unsigned char id, std::string& value);

		// FUNCTION: PLAYER 0x005d8680
		// FUNCTION: STUDIO 0x0066c600
		template<class T>
		bool receive(RakNet::BitStream& stream, T& value)
		{
			unsigned char id;
			stream.ReadBits(&id, 8);
			if (id == 0)
			{
				setDefault(value);
				return true;
			}
			else if (id & 0x80)
			{
				RBX::operator>>(stream, value);
				learn(id & 0x7F, value);
				return true;
			}
			else
				return get(id, value);
		}
	};

	// Replicator's string dictionaries (2016 names; the receiver is at +0xe10 in both).
	class SharedStringDictionary
		: public SenderDictionary<std::string>
		, public ReceiverDictionary<std::string>
		, boost::noncopyable
	{
	public:
		void serializeString(const std::string& value, RakNet::BitStream& bitStream);
		void serializeString(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);
		void deserializeString(std::string& value, RakNet::BitStream& bitStream);
		void deserializeString(Reflection::Property& property, RakNet::BitStream& bitStream);
	};

	class SharedStringProtectedDictionary
		: public SenderDictionary<std::string>
		, public ReceiverStringDictionary
		, boost::noncopyable
	{
	public:
		SharedStringProtectedDictionary(bool protection);
		void serializeString(const std::string& value, RakNet::BitStream& bitStream);
		void serializeString(const Reflection::ConstProperty& property, RakNet::BitStream& bitStream);
		bool deserializeString(std::string& value, RakNet::BitStream& bitStream);
		bool deserializeString(Reflection::Property& property, RakNet::BitStream& bitStream);
	};

} // namespace Network
} // namespace RBX
