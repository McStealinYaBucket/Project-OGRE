/* TextureContentProvider.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8DataModel/CacheableContentProvider.h"

namespace RBX {

	extern const char* const sTextureContentProvider;

	class TextureContentProvider
		: public DescribedNonCreatable<TextureContentProvider, CacheableContentProvider, sTextureContentProvider, Reflection::ClassDescriptor::RUNTIME_LOCAL>
	{
	public:
		TextureContentProvider();
	};

} // namespace RBX
