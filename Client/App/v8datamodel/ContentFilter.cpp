/* App/v8datamodel/ContentFilter.cpp — October 2013 STUB (sName + empty reflection).
   TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ContentFilter.h"

namespace RBX {
	const char* const sContentFilter = "ContentFilter";

	// GLOBAL: PLAYER 0x00b77cc0
	const unsigned ContentFilter::MAX_CONTENT_FILTER_SIZE = 1024;
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {
// STUB: PLAYER 0x0083d380
// STUB: STUDIO 0x0098f1d0
ContentFilter::ContentFilter()
	: DescribedNonCreatable<ContentFilter, Instance, sContentFilter, Reflection::ClassDescriptor::RUNTIME_LOCAL>("ContentFilter")
{
}
}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<ContentFilter, void(std::string)> func_setFilterUrl(&ContentFilter::setFilterUrl, "SetFilterUrl", "url", Security::LocalUser);
static Reflection::BoundFuncDesc<ContentFilter, void(int, int)> func_setFilterLimits(&ContentFilter::setFilterLimits, "SetFilterLimits", "outstandingRequests", "cacheSize", Security::LocalUser);

// STUB: PLAYER 0x0083aa40
// STUB: STUDIO 0x0098c760
void ContentFilter::setFilterUrl(std::string arg1)
{
	STUB(0x98c760);
}

// STUB: PLAYER 0x0083aa90
// STUB: STUDIO 0x0098c7b0
void ContentFilter::setFilterLimits(int arg1, int arg2)
{
	STUB(0x98c7b0);
}
}
