/* V8DataModel/ContentFilter.h — October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<ContentFilter> from DataModel::initializeContents
     0x2D3336; "ContentFilter" string in both 2013 PEs. No March 2016 counterpart
     (removed/renamed by 2016) — bases are inferred (Service, since it parents to the
     DataModel; NonCreatable like other providers).
   TODO: full decompile (filter-string machinery).
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ContentFilter.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sContentFilter;

	class ContentFilter
		: public DescribedNonCreatable<ContentFilter, Instance, sContentFilter, Reflection::ClassDescriptor::RUNTIME_LOCAL>
		, public Service
	{
	public:
		ContentFilter();

		// Read from memory by TextLabel::setText 0x006beeb0 (PLAYER 0x00b77cc0 = 1024), so it is
		// defined out of line in ContentFilter.cpp.
		static const unsigned MAX_CONTENT_FILTER_SIZE;
	private:
		char unk_64[0x3c];	// 2013 size 0xa0 (create<ContentFilter>, PLAYER 0x635df0, STUDIO 0x756260); fields not decompiled

	public:
		void setFilterUrl(std::string arg1);
		void setFilterLimits(int arg1, int arg2);
	};

} // namespace RBX
