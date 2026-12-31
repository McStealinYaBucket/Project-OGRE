/* GeometryPool.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"
#include "rbx/threadsafe.h"
#include "rbx/debug.h"
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/unordered_map.hpp>
namespace RBX {
		struct Vector3Comparer	{
			bool operator()(const Vector3& a, const Vector3& b) const {
				if (a.x<b.x)	return true;
				if (a.x>b.x)	return false;
				if (a.y<b.y)	return true;
				if (a.y>b.y)	return false;
				if (a.z<b.z)	return true;
				return false;
			}
			// boost::hash function
			std::size_t operator()(Vector3 const& v) const {
				size_t result = boost::hash<float>()(v.x);
				boost::hash_combine(result, v.y);
				boost::hash_combine(result, v.z);
				return result;
			}
		};		
		struct Vector3_2Ints {
			Vector3 vectPart;
			int	int1;
			int int2;
			bool operator==(const Vector3_2Ints& b) const { return vectPart==b.vectPart && int1==b.int1 && int2==b.int2; }
		};
		struct Vector3_2IntsComparer	{
			bool operator()(const Vector3_2Ints& a, const Vector3_2Ints& b) const {
				if (a.vectPart.x<b.vectPart.x)	return true;
				if (a.vectPart.x>b.vectPart.x)	return false;
				if (a.vectPart.y<b.vectPart.y)	return true;
				if (a.vectPart.y>b.vectPart.y)	return false;
				if (a.vectPart.z<b.vectPart.z)	return true;
				if (a.vectPart.z>b.vectPart.z)	return false;
				if (a.int1<b.int1)	return true;
				if (a.int1>b.int1)	return false;
				if (a.int2<b.int2)	return true;
				return false;
			}
			// boost::hash
			std::size_t operator()(Vector3_2Ints const& v) const {
				size_t result = Vector3Comparer()(v.vectPart);
				boost::hash_combine(result, v.int1);
				boost::hash_combine(result, v.int2);
				return result;
			}
		};	
		struct StringComparer	{
			bool operator()(const std::string& a, const std::string& b) const { return (a < b); }
		};		
		struct IntComparer	{
			bool operator()(const int& a, const int& b) const { return (a < b); }
		};	
		struct FloatComparer	{
			bool operator()(const float& a, const float& b) const { return (a < b); }
		};		
		template<class Key, class Value, typename Comparer> 
		class GeometryPool 
		{
		public:
			class Token;
		private:
			// one per key: the value, and how many tokens hold it
			class ValueCount
			{
			public:
				Value* value;
				int count;
				ValueCount(const Key& key) : count(0) { value = new Value(key); }
				~ValueCount()
				{
					RBXASSERT(count == 0);
					delete value;
				}
			};

			typedef std::map<Key, ValueCount*, Comparer> Map;

			class StaticData
			{
			public:
				Map map;
				rbx::spin_mutex mutex;
			};

			SAFE_STATIC(StaticData, staticData);

		public:
			// handed out through shared_ptr; the last copy gives the value back
			class Token
			{
				const Key key;
				ValueCount* const valueCount;
			public:
				Token(const Key& key, ValueCount* valueCount) : key(key), valueCount(valueCount) {}
				~Token() { GeometryPool::returnToken(key, valueCount); }
				Value* getValue() const { return valueCount->value; }
			};

			static void init() { staticData(); }

			static boost::shared_ptr<Token> getToken(const Key& key)
			{
				StaticData& d = staticData();
				rbx::spin_mutex::scoped_lock lock(d.mutex);
				ValueCount* valueCount = NULL;
				typename Map::iterator iter = d.map.find(key);
				if (iter != d.map.end())
					valueCount = iter->second;
				else
				{
					valueCount = new ValueCount(key);
					d.map[key] = valueCount;
				}
				valueCount->count++;
				return boost::shared_ptr<Token>(new Token(key, valueCount));
			}

			static void returnToken(const Key& key, ValueCount* valueCount)

















			{
				StaticData& d = staticData();
				rbx::spin_mutex::scoped_lock lock(d.mutex);
				valueCount->count--;
				if (valueCount->count == 0)
				{
					RBXASSERT(d.map.find(key)->second == valueCount);
					int ok = d.map.erase(key);
					RBXASSERT(ok == 1);
					delete valueCount;
				}
			}

			static int getSize()
			{
				StaticData& d = staticData();
				rbx::spin_mutex::scoped_lock lock(d.mutex);
				return d.map.size();
			}
		};

} // namespace RBX
