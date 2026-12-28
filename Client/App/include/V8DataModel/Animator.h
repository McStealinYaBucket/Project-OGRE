/* Animator.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"
#include "Util/IStepped.h"

namespace RBX {

	extern const char* const sAnimator;

	class Animator
		: public DescribedNonCreatable<Animator, Instance, sAnimator>
		, public IStepped
	{
	public:
		Animator();
		/*override*/ void onStepped(const Stepped& event) {}

	public:
		boost::shared_ptr<RBX::Instance> loadAnimation(boost::shared_ptr<RBX::Instance> arg1);
	public:
		bool askAddChild(const Instance* instance) const;
	};

} // namespace RBX
