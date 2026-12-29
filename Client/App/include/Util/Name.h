/* Util/Name.h — reconstructed for October 2013.
   Evidence: symbolled Studio 0.126 decompilation (F:\2013Decompile\exports\decomp\Util_Name_core.cpp.txt)
     - ctor 0x231AA2: Name { int* sortIndex at +0; std::string str at +4 } -> setOrderIndex()
     - setOrderIndex 0x231AF4: binary-insert into a global std::vector<Name*> "ordered",
       interlocked-incrementing the sortIndex of each skipped entry
       (asserts at App/util/Name.cpp lines 98, 103)
     - lookup 0x231CF8 / 0x231DEE: guarded unordered_map<string, Name*> find; falls back to nullName
     - getNullName 0x231DBC: call_once-guarded static
     - declare 0x23206A: find_node, upgrade_to_writer, insert new Name
     - size 0x232020 / approximateMemoryUsage 0x232000: map size / size<<6
   2013 divergence from 2016: uses tbb::queuing_rw_mutex for the map guard
   (2016 uses rbx::mutex); layout has int* sortIndex pointer (not inline atomic). */

#pragma once

#include <string>
#include <iosfwd>
#include "rbx/atomic.h"
#include "boost/utility.hpp"
#include <boost/unordered_map.hpp>
#include "boost/thread/once.hpp"

namespace RBX {

	// SIZE 0x20
	class Name
	{
	public:
		class NameMap;			// defined in Name.cpp
		static NameMap& map();

		// 2016-compat template declare: interned static Name per string literal.
		// The 2013 binary inlines this pattern at use sites (typed_holder::construct_func
		// and the Described classDescriptor singletons), so the semantics match.
		// FUNCTION: PLAYER 0x00480e90
		// FUNCTION: STUDIO 0x0043f250
		template<const char* const& sName>
		static const Name& doDeclare()
		{
			static const Name* n = declare(sName);
			return *n;
		}

		// 2013: a plain call_once target (callDoDeclare<sContentFilter> PLAYER 0x0062fc40 is a `jmp`
		// to doDeclare 0x0062e040).
		template<const char* const& sName>
		static void callDoDeclare()
		{
			doDeclare<sName>();
		}

		// Inlined at every className() site in 2013 (Creator::getClassName 0x004c8040,
		// NonFactoryProduct<Instance,sContentFilter>::isNullClassName 0x00632290): the NULL test,
		// then boost::call_once(&callDoDeclare<sName>, flag) (0x0040c2c0), then doDeclare.
		template<const char* const& sName>
		static const Name& declare()
		{
			if (sName == NULL)
				return getNullName();

			static boost::once_flag flag = BOOST_ONCE_INIT;
			boost::call_once(&callDoDeclare<sName>, flag);
			return doDeclare<sName>();
		}

		// 2013 layout (ctor PLAYER 0x006136c0, setOrderIndex 0x00613530; operator new 0x20
		// in declare 0x006138c0): an inline rbx::atomic<int> (its out-of-line ctor 0x004022d0
		// zeroes it and asserts 4-byte alignment), not the Mac reading's int*.
		rbx::atomic<int> sortIndex;	// 0x00: interlocked-incremented during setOrderIndex insertion

	public:
		std::string const str;	// 0x04: the string that is the text name

		static size_t size();							// 0x232020
		static size_t approximateMemoryUsage();			// 0x232000

		// Declaration and Query
		static const Name& getNullName();				// 0x231DBC
		static const Name* lookup(const char* const& name);	// PLAYER 0x00613be0 (by reference, like declare)
		static const Name* lookup(const std::string& name);	// 0x231DEE
		static const Name* declare(const char* const& name);	// 0x23206A (by reference: iOS name; getNullName's init 0x00613a70 passes &ptr)

		int getOrderIndex() const { return sortIndex; }

		// 2016-style conveniences (inlined at use sites in the 2013 binary)
		// Names are interned: == / != compare addresses (ServiceProvider::onChildAdded 0x006a9770 and
		// GuidItem::Registry::lookupByGuid 0x0055e030 cmp the getNullName() pointer; 2016 agrees).
		bool operator==(const Name& other) const { return this == &other; }
		bool operator==(const std::string& other) const { return str == other; }
		bool operator!=(const std::string& other) const { return str != other; }
		bool operator!=(const Name& other) const { return this != &other; }
		bool operator<(const Name& other) const { return sortIndex < other.sortIndex; }	// 2013: MemberDescriptorContainer::compare 0x00614cd0 is a signed cmp of [name+0]
		int compare(const std::string& other) const { return str.compare(other); }
		int compare(const Name& other) const { return sortIndex - other.sortIndex; }	// 2013: declare<T> 0x00617b70 subtracts [name+0]
		const std::string& toString() const { return str; }	// 2013: by reference (ReflectionMetadata lookups pass &name->str, no copy)
		const char* c_str() const { return str.c_str(); }
		// 2013: the null Name, compared by address (isNullClassName 0x00632290 compares className()
		// with a second getNullName() call).
		bool empty() const { return getNullName() == *this; }

		~Name();										// public: ContentId stores Name by value

	private:
		explicit Name(const char* const& name);		// 0x006136c0 (ret 4, dereferences the argument)

		void setOrderIndex();							// 0x231AF4
	};

	// PLAYER 0x006131f0 (tail jump to operator<<(ostream&, const string&)). Defined in Name.cpp.
	std::ostream& operator<<(std::ostream& stream, const Name& name);


	// An object that has a Name
	class RBXInterface INamed {
	public:
		virtual const Name& getName() const = 0;
	};

	// A template implementation of INamed
	template <class BaseClass, const char* const& sName>
	class Named : public BaseClass {
	public:

		// Constructors with different numbers of arguments
		Named() : BaseClass() {}
		template<typename Arg0>
		Named(Arg0 arg0) : BaseClass(arg0) {}
		template<typename Arg0, typename Arg1>
		Named(Arg0 arg0, Arg1 arg1) : BaseClass(arg0, arg1) {}
		template<typename Arg0, typename Arg1, typename Arg2>
		Named(Arg0 arg0, Arg1 arg1, Arg2 arg2) : BaseClass(arg0, arg1, arg2) {}
		template<typename Arg0, typename Arg1, typename Arg2, typename Arg3>
		Named(Arg0 arg0, Arg1 arg1, Arg2 arg2, Arg3 arg3) : BaseClass(arg0, arg1, arg2, arg3) {}

		static const Name& name() {
			return Name::declare<sName>();
		}
		virtual const Name& getName() const {
			return name();
		}
	};
} // namespace RBX
