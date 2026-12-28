/* V8DataModel/MegaCluster.h — October 2013 STUB (voxel terrain shell).
   Evidence: Workspace::createTerrain 0x514E84 creates MegaClusterInstance via
     Creatable<Instance>::create + setAndLockParent when the terrain slot
     (Workspace+110) is null; asserts "terrain" (Workspace.cpp).
     Binary hierarchy: DescribedCreatable<MegaClusterInstance, PartInstance, sMegaCluster, Reflection::ClassDescriptor::PERSISTENT_HIDDEN> (see FactoryProduct/Creator EAs in handoff).
     TRUE parent is PartInstance — Instance stands in directly until the
     v8datamodel physics-part chain (PVInstance etc.) is reconstructed.
   TODO: full decompile (voxel grid, encode/decode, cell scripts).
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/MegaCluster.h */

#pragma once

#include "V8DataModel/PartInstance.h"
#include "Util/Region3int16.h"
#include "reflection/Type.h"

namespace RBX {

	extern const char* const sMegaCluster;

	class MegaClusterInstance
		: public DescribedCreatable<MegaClusterInstance, PartInstance, sMegaCluster, Reflection::ClassDescriptor::PERSISTENT_HIDDEN>
		// Restored TRUE parent (was Instance standing in; binary:
		// DescribedCreatable<MegaClusterInstance, PartInstance, sMegaCluster, Reflection::ClassDescriptor::PERSISTENT_HIDDEN>).
	{
	public:
		MegaClusterInstance() {}

	public:
		std::string getClusterGridV2() const;
		void setClusterGridV2(std::string value);
		RBX::Region3int16 getMaxExtents() const;
		boost::shared_ptr<const RBX::Reflection::Tuple> getCell(int arg1, int arg2, int arg3);
		boost::shared_ptr<const RBX::Reflection::Tuple> getWaterCell(int arg1, int arg2, int arg3);
		bool autowedgeCell(int arg1, int arg2, int arg3);
		void autowedgeCells(RBX::Region3int16 arg1);
		G3D::Vector3 cellCornerToWorld(int arg1, int arg2, int arg3);
		G3D::Vector3 cellCenterToWorld(int arg1, int arg2, int arg3);
		G3D::Vector3 worldToCellPreferSolid(G3D::Vector3 arg1);
		G3D::Vector3 worldToCellPreferEmpty(G3D::Vector3 arg1);
		G3D::Vector3 worldToCell(G3D::Vector3 arg1);
		void clear();
		int countCells();
	};

} // namespace RBX
