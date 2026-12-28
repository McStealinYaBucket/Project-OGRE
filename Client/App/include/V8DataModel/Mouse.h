/* V8DataModel/Mouse.h -- October 2013 STUB (minimal shell).
   Evidence: NonFactoryProduct<Mouse, Instance> 0x43B128; abstract (no creator by design);
     sMouse = "Mouse".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Mouse.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8DataModel/PVInstance.h"
#include "V8DataModel/PartInstance.h"

namespace RBX {

	extern const char* const sMouse;

	class Mouse
		: public DescribedNonCreatable<Mouse, Instance, sMouse>
	{
	public:
		Mouse() {}

	public:
		G3D::CoordinateFrame getHit() const;
		G3D::CoordinateFrame getOrigin() const;
		RBX::RbxRay getUnitRay() const;
		RBX::PVInstance* getTargetFilterUnsafe() const;
		void setTargetFilter(RBX::PVInstance* value);
		RBX::PartInstance* getTarget() const;
		RBX::NormalId getTargetSurface() const;
		int getX() const;
		int getY() const;
		int getViewSizeX() const;
		int getViewSizeY() const;
		RBX::TextureId getIcon() const;
		void setIcon(RBX::TextureId value);
	};

} // namespace RBX
