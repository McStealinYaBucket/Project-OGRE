/* Toolbar.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sToolbar;

	class Toolbar
		: public DescribedCreatable<Toolbar, Instance, sToolbar>
	{
	public:
		Toolbar();

	public:
		boost::shared_ptr<RBX::Instance> createButton(std::string arg1, std::string arg2, std::string arg3);
	};

} // namespace RBX
