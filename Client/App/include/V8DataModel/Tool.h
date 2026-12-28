/* V8DataModel/Tool.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Tool, BackpackItem> 0x4DAB1C;
     sTool = "Tool" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Tool.h */

#pragma once

#include "V8DataModel/BackpackItem.h"

namespace RBX {

	extern const char* const sTool;

	class Tool
		: public DescribedCreatable<Tool, BackpackItem, sTool>
	{
	public:
		Tool() {}

	public:
		G3D::CoordinateFrame getGrip() const;
		void setGrip(G3D::CoordinateFrame value);
		G3D::Vector3 getGripPos() const;
		void setGripPos(G3D::Vector3 value);
		G3D::Vector3 getGripForward() const;
		void setGripForward(G3D::Vector3 value);
		G3D::Vector3 getGripUp() const;
		void setGripUp(G3D::Vector3 value);
		G3D::Vector3 getGripRight() const;
		void setGripRight(G3D::Vector3 value);
		std::string getToolTip() const;
		void setToolTip(std::string value);
		bool isDroppable() const;
		void setDroppable(bool value);
	public:
		void upTo_InWorkspace();
		void onEvent_AddedBackend(shared_ptr<Instance> child);
	};

} // namespace RBX
