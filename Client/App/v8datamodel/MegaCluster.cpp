/* App/v8datamodel/MegaCluster.cpp — October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/MegaCluster.h"

namespace RBX {
	const char* const sMegaCluster = "Terrain";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// Fast variables 2013 registers from this object (initializers from PLAYER 0x00a74440, STUDIO 0x00b29ea0).
#include "FastLog.h"
FASTFLAGVARIABLE(TerrainCrashWhenCellListenerBehavesBadly, true)
LOGVARIABLE(TerrainCellListener, 0)

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/Region3int16.h"
namespace RBX {
static Reflection::PropDescriptor<MegaClusterInstance, std::string> prop_ClusterGridV2("ClusterGridV2", "Data", &MegaClusterInstance::getClusterGridV2, &MegaClusterInstance::setClusterGridV2, Reflection::PropertyDescriptor::CLUSTER);
static Reflection::PropDescriptor<MegaClusterInstance, RBX::Region3int16> prop_MaxExtents("MaxExtents", "Data", &MegaClusterInstance::getMaxExtents, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::BoundFuncDesc<MegaClusterInstance, boost::shared_ptr<const RBX::Reflection::Tuple>(int, int, int)> func_GetCell(&MegaClusterInstance::getCell, "GetCell", "x", "y", "z", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, boost::shared_ptr<const RBX::Reflection::Tuple>(int, int, int)> func_GetWaterCell(&MegaClusterInstance::getWaterCell, "GetWaterCell", "x", "y", "z", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, bool(int, int, int)> func_AutowedgeCell(&MegaClusterInstance::autowedgeCell, "AutowedgeCell", "x", "y", "z", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, void(RBX::Region3int16)> func_AutowedgeCells(&MegaClusterInstance::autowedgeCells, "AutowedgeCells", "region", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, G3D::Vector3(int, int, int)> func_CellCornerToWorld(&MegaClusterInstance::cellCornerToWorld, "CellCornerToWorld", "x", "y", "z", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, G3D::Vector3(int, int, int)> func_CellCenterToWorld(&MegaClusterInstance::cellCenterToWorld, "CellCenterToWorld", "x", "y", "z", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, G3D::Vector3(G3D::Vector3)> func_WorldToCellPreferSolid(&MegaClusterInstance::worldToCellPreferSolid, "WorldToCellPreferSolid", "position", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, G3D::Vector3(G3D::Vector3)> func_WorldToCellPreferEmpty(&MegaClusterInstance::worldToCellPreferEmpty, "WorldToCellPreferEmpty", "position", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, G3D::Vector3(G3D::Vector3)> func_WorldToCell(&MegaClusterInstance::worldToCell, "WorldToCell", "position", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, void()> func_Clear(&MegaClusterInstance::clear, "Clear", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, int()> func_CountCells(&MegaClusterInstance::countCells, "CountCells", Security::None);

// STUB: PLAYER 0x007628c0
// STUB: STUDIO 0x008649c0
std::string MegaClusterInstance::getClusterGridV2() const
{
	STUB(0x8649c0);
	return std::string();
}

// STUB: PLAYER 0x00764030
// STUB: STUDIO 0x00866a90
void MegaClusterInstance::setClusterGridV2(std::string value)
{
	STUB(0x866a90);
}

// STUB: PLAYER 0x0075f8f0
// STUB: STUDIO 0x00861e10
RBX::Region3int16 MegaClusterInstance::getMaxExtents() const
{
	STUB(0x861e10);
	return RBX::Region3int16();
}

// STUB: PLAYER 0x007650e0
// STUB: STUDIO 0x00867c40
boost::shared_ptr<const RBX::Reflection::Tuple> MegaClusterInstance::getCell(int arg1, int arg2, int arg3)
{
	STUB(0x867c40);
	return boost::shared_ptr<const RBX::Reflection::Tuple>();
}

// STUB: PLAYER 0x00765390
// STUB: STUDIO 0x00867f00
boost::shared_ptr<const RBX::Reflection::Tuple> MegaClusterInstance::getWaterCell(int arg1, int arg2, int arg3)
{
	STUB(0x867f00);
	return boost::shared_ptr<const RBX::Reflection::Tuple>();
}

// STUB: PLAYER 0x0075fe40
// STUB: STUDIO 0x00866080
bool MegaClusterInstance::autowedgeCell(int arg1, int arg2, int arg3)
{
	STUB(0x866080);
	return bool();
}

// STUB: PLAYER 0x00760500
// STUB: STUDIO 0x00866790
void MegaClusterInstance::autowedgeCells(RBX::Region3int16 arg1)
{
	STUB(0x866790);
}

// STUB: PLAYER 0x00761630
// STUB: STUDIO 0x00863c00
G3D::Vector3 MegaClusterInstance::cellCornerToWorld(int arg1, int arg2, int arg3)
{
	STUB(0x863c00);
	return G3D::Vector3();
}

// STUB: PLAYER 0x00761b80
// STUB: STUDIO 0x00863db0
G3D::Vector3 MegaClusterInstance::cellCenterToWorld(int arg1, int arg2, int arg3)
{
	STUB(0x863db0);
	return G3D::Vector3();
}

// STUB: PLAYER 0x00762170
// STUB: STUDIO 0x00864f40
G3D::Vector3 MegaClusterInstance::worldToCellPreferSolid(G3D::Vector3 arg1)
{
	STUB(0x864f40);
	return G3D::Vector3();
}

// STUB: PLAYER 0x007621f0
// STUB: STUDIO 0x00864fc0
G3D::Vector3 MegaClusterInstance::worldToCellPreferEmpty(G3D::Vector3 arg1)
{
	STUB(0x864fc0);
	return G3D::Vector3();
}

// STUB: PLAYER 0x00761680
// STUB: STUDIO 0x00863d20
G3D::Vector3 MegaClusterInstance::worldToCell(G3D::Vector3 arg1)
{
	STUB(0x863d20);
	return G3D::Vector3();
}

// STUB: PLAYER 0x0075f840
// STUB: STUDIO 0x00865b30
void MegaClusterInstance::clear()
{
	STUB(0x865b30);
}

// STUB: PLAYER 0x0075f8e0
// STUB: STUDIO 0x00861e00
int MegaClusterInstance::countCells()
{
	STUB(0x861e00);
	return int();
}
}
