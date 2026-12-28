/* LuaDragger.h -- October 2013 STUB. Bases, class name and functionality are from the 2013 RTTI and class
   registration (STUDIO); the behaviour is not decompiled. */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sLuaDragger;

	class LuaDragger
		: public DescribedCreatable<LuaDragger, Instance, sLuaDragger>
	{
	public:
		LuaDragger();

	public:
		void mouseDownPublic(boost::shared_ptr<RBX::Instance> arg1, G3D::Vector3 arg2, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> arg3);
		void mouseMove(RBX::RbxRay arg1);
		void mouseUp();
		void axisRotate(G3D::Vector3::Axis arg1);
	};

} // namespace RBX
