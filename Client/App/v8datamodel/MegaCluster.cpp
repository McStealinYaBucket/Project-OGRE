/* MegaCluster.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/MegaCluster.h"

#include "G3D/CollisionDetection.h"
#include "Reflection/Reflection.h"
#include "util/Region3int16.h"
#include "V8DataModel/RunService.h"
#include "FastLog.h"
LOGGROUP(MegaClusterDecodeStream)
LOGGROUP(MegaClusterInit)
#include "rbx/DenseHashSet.h"
#include "V8DataModel/ContentProvider.h"
#include "Voxel/Grid.Chunk.h"
#include "Voxel/Region.h"
#include "util/stringbuffer.h"
#include "V8DataModel/Workspace.h"
#include "V8World/Primitive.h"
#include "V8World/MegaClusterPoly.h"
//- #include "V8World/SmoothClusterGeometry.h"
#include "V8World/TerrainPartition.h"
#include "V8World/World.h"
#include "V8World/ContactManager.h"
#include "Voxel/CellChangeListener.h"
#include "V8DataModel/TerrainRegion.h"
#include "Network/Players.h"
#include "v8datamodel/ChangeHistory.h"

//- #include "Voxel2/Grid.h"
//- #include "Voxel2/MaterialTable.h"
//- #include "Voxel2/Mesher.h"
//- #include "Voxel2/Conversion.h"

#include "script/LuaArguments.h"
#include "FastLog.h"
#include "decomp.h"
#include "decomp.h"
#include "FastLog.h"

// More descriptors read from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<MegaClusterInstance, void(int, int, int, Voxel::CellMaterial, Voxel::CellBlock, Voxel::CellOrientation)> func_SetCell(&MegaClusterInstance::setCellScript, "SetCell", "x", "y", "z", "material", "block", "orientation", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, void(Region3int16, Voxel::CellMaterial, Voxel::CellBlock, Voxel::CellOrientation)> func_SetCells(&MegaClusterInstance::setCellsScript, "SetCells", "region", "material", "block", "orientation", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, void(int, int, int, Voxel::WaterCellForce, Voxel::WaterCellDirection)> func_SetWaterCell(&MegaClusterInstance::setWaterCellScript, "SetWaterCell", "x", "y", "z", "force", "direction", Security::None);
}

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<MegaClusterInstance, Vector3(int, int, int)> func_CellCornerToWorld(&MegaClusterInstance::cellCornerToWorldScript, "CellCornerToWorld", "x", "y", "z", Security::None);
}
FASTFLAGVARIABLE(TerrainCrashWhenCellListenerBehavesBadly, true)
LOGVARIABLE(TerrainCellListener, 0)

// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<MegaClusterInstance, std::string> prop_ClusterGridV2("ClusterGridV2", "Data", &MegaClusterInstance::getClusterGridV2, &MegaClusterInstance::setClusterGridV2, Reflection::PropertyDescriptor::CLUSTER);
static Reflection::PropDescriptor<MegaClusterInstance, RBX::Region3int16> prop_MaxExtents("MaxExtents", "Data", &MegaClusterInstance::getMaxExtents, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::BoundFuncDesc<MegaClusterInstance, boost::shared_ptr<const RBX::Reflection::Tuple>(int, int, int)> func_GetCell(&MegaClusterInstance::getCell, "GetCell", "x", "y", "z", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, boost::shared_ptr<const RBX::Reflection::Tuple>(int, int, int)> func_GetWaterCell(&MegaClusterInstance::getWaterCell, "GetWaterCell", "x", "y", "z", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, bool(int, int, int)> func_AutowedgeCell(&MegaClusterInstance::autowedgeCell, "AutowedgeCell", "x", "y", "z", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, void(RBX::Region3int16)> func_AutowedgeCells(&MegaClusterInstance::autowedgeCells, "AutowedgeCells", "region", Security::None);
//- static Reflection::BoundFuncDesc<MegaClusterInstance, G3D::Vector3(int, int, int)> func_CellCornerToWorld(&MegaClusterInstance::cellCornerToWorld, "CellCornerToWorld", "x", "y", "z", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, G3D::Vector3(int, int, int)> func_CellCenterToWorld(&MegaClusterInstance::cellCenterToWorld, "CellCenterToWorld", "x", "y", "z", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, G3D::Vector3(G3D::Vector3)> func_WorldToCellPreferSolid(&MegaClusterInstance::worldToCellPreferSolid, "WorldToCellPreferSolid", "position", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, G3D::Vector3(G3D::Vector3)> func_WorldToCellPreferEmpty(&MegaClusterInstance::worldToCellPreferEmpty, "WorldToCellPreferEmpty", "position", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, G3D::Vector3(G3D::Vector3)> func_WorldToCell(&MegaClusterInstance::worldToCell, "WorldToCell", "position", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, void()> func_Clear(&MegaClusterInstance::clear, "Clear", Security::None);
static Reflection::BoundFuncDesc<MegaClusterInstance, int()> func_CountCells(&MegaClusterInstance::countCells, "CountCells", Security::None);
}



namespace RBX
{
using namespace Voxel;

const Vector3int16 kLegacyChunkCount(16, 4, 16);
const Vector3int16 kLegacyChunkOffset(8, 0, 8);

static const ContentId kSmoothTerrainMaterials("rbxasset://terrain/materials.json");

namespace Reflection
{
	//- template<> Reflection::EnumDesc<CellMaterial>::EnumDesc()
//- :RBX::Reflection::EnumDescriptor("CellMaterial")
//- {
//- STUB(0x7d00023c);
//- }
	template<>
	CellMaterial& Variant::convert<CellMaterial>(void)
	{
		return genericConvert<CellMaterial>();
	}

	//- template<> Reflection::EnumDesc<CellBlock>::EnumDesc()
//- :RBX::Reflection::EnumDescriptor("CellBlock")
//- {
//- STUB(0x7d00023b);
//- }
	template<>
	CellBlock& Variant::convert<CellBlock>(void)
	{
		return genericConvert<CellBlock>();
	}

	//- template<> Reflection::EnumDesc<CellOrientation>::EnumDesc()
//- :RBX::Reflection::EnumDescriptor("CellOrientation")
//- {
//- STUB(0x7d00023a);
//- }
	template<>
	CellOrientation& Variant::convert<CellOrientation>(void)
	{
		return genericConvert<CellOrientation>();
	}

	//- template<> Reflection::EnumDesc<WaterCellForce>::EnumDesc()
//- :RBX::Reflection::EnumDescriptor("WaterForce")
//- {
//- STUB(0x7d000239);
//- }
	template<>
	WaterCellForce& Variant::convert<WaterCellForce>(void)
	{
		return genericConvert<WaterCellForce>();
	}

	//- template<> Reflection::EnumDesc<WaterCellDirection>::EnumDesc()
//- :RBX::Reflection::EnumDescriptor("WaterDirection")
//- {
//- STUB(0x7d000238);
//- }
	template<>
	WaterCellDirection& Variant::convert<WaterCellDirection>(void)
	{
		return genericConvert<WaterCellDirection>();
	}
}

template<>
bool RBX::StringConverter<CellMaterial>::convertToValue(const std::string& text, CellMaterial& value)
{
	return Reflection::EnumDesc<CellMaterial>::singleton().convertToValue(text.c_str(),value);
}
template<>
bool RBX::StringConverter<CellBlock>::convertToValue(const std::string& text, CellBlock& value)
{
	return Reflection::EnumDesc<CellBlock>::singleton().convertToValue(text.c_str(),value);
}
template<>
bool RBX::StringConverter<CellOrientation>::convertToValue(const std::string& text, CellOrientation& value)
{
	return Reflection::EnumDesc<CellOrientation>::singleton().convertToValue(text.c_str(),value);
}
template<>
bool RBX::StringConverter<WaterCellForce>::convertToValue(const std::string& text, WaterCellForce& value)
{
	return Reflection::EnumDesc<WaterCellForce>::singleton().convertToValue(text.c_str(),value);
}
template<>
bool RBX::StringConverter<WaterCellDirection>::convertToValue(const std::string& text, WaterCellDirection& value)
{
	return Reflection::EnumDesc<WaterCellDirection>::singleton().convertToValue(text.c_str(),value);
}


// these defaults should all correspond with char cell = 0
const CellMaterial MegaClusterInstance::kDefaultMaterial = CELL_MATERIAL_Deprecated_Empty;
const CellBlock MegaClusterInstance::kDefaultBlock = CELL_BLOCK_Solid;
const CellOrientation MegaClusterInstance::kDefaultOrientation = CELL_ORIENTATION_NegZ;

const char* const sMegaCluster = "Terrain";

using namespace Reflection;

// LUA property reflections




// LUA function reflections



	






// Properties to make read-only with constant return values
const bool MegaClusterInstance::kConstArchivable = true;
const BrickColor MegaClusterInstance::kConstBrickColor = BrickColor();
const bool MegaClusterInstance::kConstCanCollide = true;
const float MegaClusterInstance::kConstElasticity(0.3f);
const float MegaClusterInstance::kConstFriction(0.5f);
const bool MegaClusterInstance::kConstLocked = true;
const PartMaterial MegaClusterInstance::kConstMaterial(PLASTIC_MATERIAL);


const std::string MegaClusterInstance::kConstName("Terrain");
const float MegaClusterInstance::kConstReflectance = 0;
const Vector3 MegaClusterInstance::kConstRotVelocity(0, 0, 0);
const float MegaClusterInstance::kConstTransparency = 0;
const Vector3 MegaClusterInstance::kConstVelocity(0, 0, 0);

// Member methods
void MegaClusterInstance::destroyJoints() {
	// Cannot throw as long as this extends PartInstance because other
	// property updates trigger destroyJoints().
}

// FUNCTION: PLAYER 0x0075f240
// FUNCTION: STUDIO 0x008619a0
shared_ptr<Instance> MegaClusterInstance::luaClone() {
	throw std::runtime_error("Cannot Clone() Terrain");
}

// FUNCTION: PLAYER 0x0075f2b0
// FUNCTION: STUDIO 0x00861a10
void MegaClusterInstance::destroy() {
	throw std::runtime_error("Cannot Destroy() Terrain");
}

void MegaClusterInstance::join() {
	// Cannot throw as long as this extends PartInstance because other
	// property updates trigger join().
}

// FUNCTION: PLAYER 0x0075f320
// FUNCTION: STUDIO 0x00861a80
bool MegaClusterInstance::resize(NormalId normalId, int deltaAmount) {
	throw std::runtime_error("Cannot Resize() Terrain");
}

shared_ptr<const Instances> MegaClusterInstance::getTouchingParts()
{
	throw RBX::runtime_error("GetTouchingParts is not a valid member of Terrain");
}

MegaClusterInstance::MegaClusterInstance()
    : clusterCoordinateFrame(Vector3(-2.0f, 126.0f, -2.0f))
	, smoothReplicate(-1)
    , waterColor(0.05f, 0.33f, 0.36f)
    , waterTransparency(0.3f)
    , waterWaveSize(0.15f)
    , waterWaveSpeed(10.f)
	, voxelGrid(new Voxel::Grid())
{
	// Partial: STUDIO 0x0086aa30 makes a TerrainPartition(this, 6, 2) itself; here MegaClusterPoly owns the partition, as in 2016.
	FASTLOG1(FLog::MegaClusterInit, "MegaCluster created - %p", this);
	setName("Terrain");
	PartInstance::setPartSizeXml(Vector3(2044.0f, 252.0f, 2044.0f));
	PartInstance::setAnchored(true);
	getPartPrimitive()->setGeometryType(Geometry::GEOMETRY_MEGACLUSTER);
	PartInstance::setPartLocked(true);
	Voxel::initBlockOrientationFaceMap();
}

// STUB: PLAYER 0x00767c40
// STUB: STUDIO 0x0086a760
MegaClusterInstance::~MegaClusterInstance()
{
	FASTLOG1(FLog::MegaClusterInit, "MegaCluster destroyed - %p", this);

	Workspace* parentWorkspace = dynamic_cast<Workspace*>( this->getParent() );
	if( parentWorkspace ) parentWorkspace->setTerrain( NULL );

    // This makes sure we delete physics geometry before voxel grid
    getPartPrimitive()->setGeometryType(Geometry::GEOMETRY_BLOCK);
}

// FUNCTION: PLAYER 0x0075f390
// FUNCTION: STUDIO 0x00861af0
void MegaClusterInstance::setAnchored(bool value)
{
	// Mega Clusters are ALWAYS anchored
	Super::setAnchored( true );
}

// STUB: PLAYER 0x0075fd30
// STUB: STUDIO 0x008624e0
void MegaClusterInstance::setPartSizeXml(const Vector3& rbxSize)  
{
	// do nothing. this property should be essentially read only
}

// STUB: PLAYER 0x0075fd60
// STUB: STUDIO 0x00862510
void MegaClusterInstance::setPartSizeUi(const Vector3& rbxSize)
{
	// do nothing. this property should be essentially read only
}

void MegaClusterInstance::setTranslationUi(const Vector3& set)
{
	// do nothing. this property should be essentially read only
}

// FUNCTION: PLAYER 0x0075f3a0
// FUNCTION: STUDIO 0x00861b00
void MegaClusterInstance::setCoordinateFrame(const CoordinateFrame& value)
{
	// Disregard any input coordinate frame. Instead, send a fixed cluster
	// coordinate frame
	PartInstance::setCoordinateFrame(clusterCoordinateFrame);
}

// STUB: PLAYER 0x00765cd0
// STUB: STUDIO 0x00868830
void MegaClusterInstance::verifySetParent(const Instance* instance) const
{
	Super::verifySetParent(instance);

	const Workspace* workspace = instance != NULL ?
		instance->fastDynamicCast<Workspace>() : NULL;
	if( instance != NULL && ((workspace == NULL) || (workspace->getTerrain() != NULL)) ){
		throw RBX::runtime_error("Unable to change Terrain's parent. Workspace already has Terrain");
	}

	if (instance)
		const_cast<MegaClusterInstance*>(this)->initialize();
}

void MegaClusterInstance::initialize()
{
	if (!voxelGrid)
		voxelGrid.reset(new Voxel::Grid());
}

PartType MegaClusterInstance::getPartType() const
{
	return MEGACLUSTER_PART;
	//return BLOCK_PART;
}

bool MegaClusterInstance::isAllocated() const
{
	return voxelGrid.get() != NULL;
}

// FUNCTION: PLAYER 0x0075f4d0
// FUNCTION: STUDIO 0x00861c30
void MegaClusterInstance::onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider)
{
	Super::onServiceProvider(oldProvider, newProvider);
	FASTLOG2(FLog::MegaClusterInit, "onServiceProvider, oldProvider: %p, new parent: %p", oldProvider, newProvider);

	if(newProvider == NULL && oldProvider != NULL)
	{
		Workspace* workspace = Workspace::findWorkspace(oldProvider);
		if(workspace->getTerrain() == this)
		{
			FASTLOG(FLog::MegaClusterInit, "onServiceProvider: Clearing terrain instance");
			workspace->setTerrain(NULL);
		}
	}
}

// STUB: PLAYER 0x0075f550
// STUB: STUDIO 0x00861cb0
void MegaClusterInstance::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);

	FASTLOG1(FLog::MegaClusterInit, "Ancestor change, new parent: %p", event.newParent);
	if(event.newParent == NULL)
	{
		return;
	}

	Workspace* workspace = Workspace::findWorkspace(event.newParent);
	
	if(!workspace->getTerrain())
	{
		FASTLOG(FLog::MegaClusterInit, "No terrain yet - it's going go be me!");
		workspace->setTerrain(this);		
	}
	else if( workspace->getTerrain() != this )
	{
		FASTLOG(FLog::MegaClusterInit, "Terrain already exists - replace the existing one with this one");
		workspace->setTerrain(this);		
	}
}

shared_ptr<const Reflection::Tuple> MegaClusterInstance::getCellScript(int x, int y, int z)
{
	const Vector3int16 pos(x, y, z);
	const Cell cell = voxelGrid->getCell(pos);

	shared_ptr<Reflection::Tuple> result(new Reflection::Tuple(3));
	if (cell.solid.getBlock() == CELL_BLOCK_Empty)
	{
		const CellMaterial material = voxelGrid->getWaterCell(pos).isEmpty() ? CELL_MATERIAL_Deprecated_Empty : CELL_MATERIAL_Water;
		result->values[0] = material;
		result->values[1] = CELL_BLOCK_Solid;
		result->values[2] = CELL_ORIENTATION_NegZ;
	}
	else
	{
		result->values[0] = voxelGrid->getCellMaterial(pos);
		result->values[1] = cell.solid.getBlock();
		result->values[2] = cell.solid.getOrientation();
	}
	return result;
}

void MegaClusterInstance::setCellsScript(Region3int16 region, CellMaterial material, CellBlock block, CellOrientation orientation )
{
	const Vector3int16 minPos = region.getMinPos();
	const Vector3int16 maxPos = region.getMaxPos();
	for (int y = minPos.y; y <= maxPos.y; ++y)
		for (int z = minPos.z; z <= maxPos.z; ++z)
			for (int x = minPos.x; x <= maxPos.x; ++x)
				setCellScript(x, y, z, material, block, orientation);
}

bool MegaClusterInstance::autoWedgeCellScript(int scriptX, int scriptY, int scriptZ)
{
	return autowedgeCell(scriptX, scriptY, scriptZ);
}

void MegaClusterInstance::autoWedgeCellsScript(Region3int16 region)
{
	autowedgeCells(region);
}

void MegaClusterInstance::autoWedgeCellsInternal(Region3int16 region)
{
	Vector3int16 minPos = region.getMinPos();
	Vector3int16 maxPos = region.getMaxPos();
	autoWedgeCellsScript(Region3int16(minPos, maxPos));
}

// STUB: PLAYER 0x00760680
// STUB: STUDIO 0x00862ba0
Surface MegaClusterInstance::getSurface(const RbxRay& gridRay, int& surfaceId)
{
    Geometry* geometry = getPrimitive(this)->getGeometry();

	Vector3 notUsed1;
	CoordinateFrame notUsed2;
	if (static_cast<MegaClusterPoly*>(const_cast<Geometry*>(static_cast<const Geometry*>(geometry)))->hitTestTerrain(gridRay, notUsed1, surfaceId, notUsed2))
		return Surface(this, NormalId(surfaceId));
	else
		return Surface();
}




















































































































































































































































template<class Stream> void writeCountValue(Stream& s, unsigned count)
{
	RBXASSERT(count <= 0xffff);
	if(count < 255)
	{
		s << ((unsigned char)count);
	}
	else
	{
		s << (unsigned char)255;
		s << (unsigned char)(count >> 8);
		s << (unsigned char)(count & 0xff);
	}
}
template<class Stream> unsigned readCountValue(Stream& s) {
	unsigned char count;
	s >> count;
	if(count < 255) {
		return count;
	}
	else {
		unsigned char hi, lo;
		s >> hi;
		s >> lo;
		return (hi << 8) | lo;
	}
}
template <class Stream> void writeInt16(Stream& s, short value) {
    unsigned char v0 = value;
    unsigned char v1 = value >> 8;
    s << v0;
    s << v1;
}
template <class Stream> short readInt16(Stream& s) {
    unsigned char v0, v1;
    s >> v0;
    s >> v1;
    return v0 | (v1 << 8);
}
template <class Stream> void MegaClusterInstance::decodeChunkDataFromStreamV1_Deprecated(const Vector3int16& chunkPos, Stream& encodedData) {
	Vector3int16 cellInChunkIndex = Vector3int16( 0, 0, 0 );
	while( cellInChunkIndex.y < Voxel::kY_CHUNK_SIZE ) {
		unsigned char value;
		unsigned count;
		encodedData >> value;
		count = readCountValue(encodedData);
		RBXASSERT(count > 0);

		for( unsigned i = 0; i < count; ++i )
		{
			Vector3int16 cellPos = 
				Vector3int16( chunkPos.x * Voxel::kXZ_CHUNK_SIZE, 
				chunkPos.y * Voxel::kY_CHUNK_SIZE, 
				chunkPos.z * Voxel::kXZ_CHUNK_SIZE );
			cellPos += cellInChunkIndex;

			setCellInternalV1_Deprecated( cellPos, value );
			incrementCellInChunkIndex( cellInChunkIndex );

			// validate we're not trying to process into other chunks
			if (cellInChunkIndex.y >= Voxel::kY_CHUNK_SIZE)
				return;
		}
	}
}

template <class Stream> void MegaClusterInstance::decodeChunkDataFromStream(Voxel::Grid& grid, const Vector3int16& chunkPos, Stream& encodedData)
{
	FASTLOG3(FLog::MegaClusterDecodeStream,
		"Decode chunk pos (%d,%d,%d)", chunkPos.x, chunkPos.y, chunkPos.z);
		
	std::vector<unsigned char> cells(Voxel::kXZ_CHUNK_SIZE * Voxel::kXZ_CHUNK_SIZE * Voxel::kY_CHUNK_SIZE);
	std::vector<unsigned char> materials(Voxel::kXZ_CHUNK_SIZE * Voxel::kXZ_CHUNK_SIZE * Voxel::kY_CHUNK_SIZE);
	
	// Read cell data
	unsigned int totalCells = 0;
	
	while (totalCells < cells.size())
	{
		unsigned char value;
		unsigned count;

		encodedData >> value;

		count = std::min(readCountValue(encodedData), static_cast<unsigned>(cells.size() - totalCells));
		RBXASSERT(count > 0);
		
		memset(&cells[totalCells], value, count);
		
		totalCells += count;
	}

	// Read material data
	unsigned int totalMaterials = 0;
	
	while (totalMaterials < materials.size())
	{
		unsigned char value;
		unsigned count;

		encodedData >> value;

		count = std::min(readCountValue(encodedData), static_cast<unsigned>(materials.size() - totalMaterials));
		RBXASSERT(count > 0);
		
		memset(&materials[totalMaterials], value, count);
		
		totalMaterials += count;
	}
	
	// Set all cells
	Region3int16 region = SpatialRegion::inclusiveVoxelExtentsOfRegion(SpatialRegion::Id(chunkPos));
	Vector3int16 startLocation = region.getMinPos();
	unsigned int offset = 0;
	
	bool chunkWasEmpty =
		grid.getRegion(region.getMinPos(), region.getMaxPos()).isGuaranteedAllEmpty();
	
	for (int y = 0; y < Voxel::kY_CHUNK_SIZE; ++y)
	{
		for (int z = 0; z < Voxel::kXZ_CHUNK_SIZE; ++z)
		{
			for (int x = 0; x < Voxel::kXZ_CHUNK_SIZE; ++x)
			{
				Cell cell = Voxel::Cell::readUnsignedCharFromFile(cells[offset]);
				
				// We only need to set non-empty cells if the chunk was empty before we started
				if (!(chunkWasEmpty && cell.isEmpty()))
					grid.setCell(startLocation + Vector3int16(x, y, z), cell, static_cast<Voxel::CellMaterial>(materials[offset]));
				
				offset++;
			}
		}
	}
}

template<class Stream> void MegaClusterInstance::encodeChunkDataIntoStream( const Voxel::Grid::Region& chunk, Stream& s )
{
	if (chunk.isGuaranteedAllEmpty())
	{
		s << Voxel::Cell::convertToUnsignedCharForFile(Voxel::Constants::kUniqueEmptyCellRepresentation);
		writeCountValue(s, Voxel::kXZ_CHUNK_SIZE * Voxel::kY_CHUNK_SIZE * Voxel::kXZ_CHUNK_SIZE);
		
		s << static_cast<unsigned char>(Voxel::CELL_MATERIAL_Water);
		writeCountValue(s, Voxel::kXZ_CHUNK_SIZE * Voxel::kY_CHUNK_SIZE * Voxel::kXZ_CHUNK_SIZE);
		
		return;
	}
	
	unsigned char value = 0;
	int count = 0;

	for (Voxel::Grid::Region::iterator it = chunk.begin(); it != chunk.end(); ++it)
	{
		unsigned char temp = Voxel::Cell::convertToUnsignedCharForFile(it.getCellAtCurrentLocation());

		if( value != temp && count != 0 )
		{
			s << value;
			writeCountValue(s, count);
			count = 0;
		}

		value = temp;
		count++;
	}

	// encode the final value/count pair
	RBXASSERT( count > 0 );
	
	s << value;
	writeCountValue(s, count);

	// Next try to encode new material byte
	value = 0;
	count = 0;

	for (Voxel::Grid::Region::iterator it = chunk.begin(); it != chunk.end(); ++it)
	{
		Voxel::CellMaterial temp = it.getMaterialAtCurrentLocation();

		// 0xffff should fit entire chunk if necessary
		if( value != temp && count != 0 )
		{
			s << value;
			writeCountValue(s, count);
			count = 0;
		}

		value = temp;
		count++;
	}

	// encode the final value/count pair
	RBXASSERT(count > 0);

	s << value;
	writeCountValue(s, count);
}

void MegaClusterInstance::incrementCellInChunkIndex( Vector3int16& index ) const
{
	index.x++;
	if( index.x >= kXZ_CHUNK_SIZE ) 
	{
		index.x = 0;
		index.z++;
	}

	if( index.z >= kXZ_CHUNK_SIZE )
	{
		index.z = 0;
		index.y++;
	}
}

void MegaClusterInstance::setPackagedClusterGridV1(const std::string& clusterData)
{
	if (clusterData.empty())
        return;

	initializeGridMega();

	// iterate over all chunks and decode them
	Vector3int16 numChunks = kLegacyChunkCount;
    Vector3int16 chunkPosOffset = kLegacyChunkOffset;

	StringReadBuffer stream(clusterData);

	for (int i = 0; i < numChunks.x; ++i)
		for (int j = 0; j < numChunks.y; ++j)
			for (int k = 0; k < numChunks.z; ++k)
			{
				decodeChunkDataFromStreamV1_Deprecated(Vector3int16(i, j, k) - chunkPosOffset, stream);
				if (stream.eof())
					return;
			}
}

void MegaClusterInstance::setPackagedClusterGridV2(const std::string& clusterData)
{
	if (clusterData.empty())
        return;

	initializeGridMega();

	// iterate over all chunks and decode them
	Vector3int16 numChunks = kLegacyChunkCount;
    Vector3int16 chunkPosOffset = kLegacyChunkOffset;

	StringReadBuffer stream(clusterData);

	for (int i = 0; i < numChunks.x; ++i)
		for (int j = 0; j < numChunks.y; ++j)
			for (int k = 0; k < numChunks.z; ++k)
			{
				decodeChunkDataFromStream(*voxelGrid, Vector3int16(i, j, k) - chunkPosOffset, stream);
					
                if (stream.eof())
                    return;
			}
}

void MegaClusterInstance::setPackagedClusterGridV3(const BinaryString& clusterData)
{
	if (clusterData.value().empty())
        return;

	initializeGridMega();

    deserializeGridV3(*voxelGrid, clusterData);
}

BinaryString MegaClusterInstance::getPackagedClusteredGridV3() const
{
    if (voxelGrid)
		return serializeGridV3(*voxelGrid);
    else
        return BinaryString();
}

void MegaClusterInstance::setPackagedSmoothGrid(const BinaryString& clusterData)
{
	STUB(0x7d000191);
}

BinaryString MegaClusterInstance::getPackagedSmoothGrid() const
{
	STUB(0x7d000190);
	return BinaryString();
}

BinaryString MegaClusterInstance::serializeGridV3(const Voxel::Grid& grid)
{
    if (grid.getNonEmptyCellCount() == 0)
        return BinaryString();
    
	StringWriteBuffer encodedData;

	// iterate over chunks
    std::vector<SpatialRegion::Id> chunks = grid.getNonEmptyChunks();

    for (size_t i = 0; i < chunks.size(); ++i)
    {
        SpatialRegion::Id id = chunks[i];

        Region3int16 region = SpatialRegion::inclusiveVoxelExtentsOfRegion(id);
        Voxel::Grid::Region chunk = grid.getRegion(region.getMinPos(), region.getMaxPos());

        writeInt16(encodedData, id.value().x);
        writeInt16(encodedData, id.value().y);
        writeInt16(encodedData, id.value().z);

        encodeChunkDataIntoStream(chunk, encodedData);
	}
	
	return BinaryString(encodedData.str());
}

void MegaClusterInstance::deserializeGridV3(Voxel::Grid& grid, const BinaryString& data)
{
	if (data.value().empty())
        return;

	StringReadBuffer stream(data.value());

    do
    {
        short chunkX = readInt16(stream);
        short chunkY = readInt16(stream);
        short chunkZ = readInt16(stream);

        decodeChunkDataFromStream(grid, Vector3int16(chunkX, chunkY, chunkZ), stream);
    }
    while (!stream.eof());
}

// 2013 keeps cells either in its own grid or, when FFlag::VoxelGridInsideMegaCluster is on, in a Voxel::Grid. Ours only has the
// second, so each of these is the flag's branch of the 2013 function.
// STUB: STUDIO 0x00863c50
Cell MegaClusterInstance::getCellInternal(const Vector3int16& pos) const
{
	return voxelGrid->getCell(pos);
}

// STUB: STUDIO 0x00864120
Cell MegaClusterInstance::getWaterCellInternal(const Vector3int16& pos) const
{
	return voxelGrid->getWaterCell(pos);
}

// STUB: STUDIO 0x00865600
void MegaClusterInstance::setCellInternal(const Vector3int16& pos, const Cell& newCell, const CellMaterial& material, bool)
{
	voxelGrid->setCell(pos, newCell, material);
}

// STUB: STUDIO 0x00865580
void MegaClusterInstance::connectListener(CellChangeListener* listener)
{
	voxelGrid->connectListener(listener);
}

// cells a side
Vector3int16 MegaClusterInstance::getUnk00861d50() const
{
	return Vector3int16(511, 63, 511);
}

void MegaClusterInstance::setCellInternalV1_Deprecated(
		const Vector3int16& pos, const unsigned char& inputCell) {
	Cell cell;
	CellMaterial material = getCellMaterial_Deprecated(inputCell);
	if (material == CELL_MATERIAL_Deprecated_Empty) {
		cell = Constants::kUniqueEmptyCellRepresentation;
		material = CELL_MATERIAL_Water;
	} else {
		Cell tmp = Cell::readUnsignedCharFromFile(inputCell);
		cell.solid.setBlock(tmp.solid.getBlock());
		cell.solid.setOrientation(tmp.solid.getOrientation());
	}

	voxelGrid->setCell(pos, cell, material);
}

shared_ptr<const Reflection::Tuple> MegaClusterInstance::getWaterCellScript(int x, int y, int z)
{
	const Cell water = voxelGrid->getWaterCell(Vector3int16(x, y, z));

	shared_ptr<Reflection::Tuple> result(new Reflection::Tuple(3));
	if (water.isEmpty())
	{
		result->values[0] = false;
		result->values[1] = WATER_CELL_FORCE_None;
		result->values[2] = WATER_CELL_DIRECTION_NegX;
	}
	else
	{
		result->values[0] = true;
		result->values[1] = water.water.getForce();
		result->values[2] = water.water.getDirection();
	}
	return result;
}

void MegaClusterInstance::setWaterCellScript( int x, int y, int z, WaterCellForce force, WaterCellDirection direction )
{
	const Vector3int16 pos(x, y, z);
	if (!getMaxExtents().contains(pos))
		return;

	Cell cell;
	cell.solid.setBlock(CELL_BLOCK_Empty);
	cell.water.setForceAndDirection(force, direction);
	voxelGrid->setCell(pos, cell, CELL_MATERIAL_Water);
}

void MegaClusterInstance::setCellScript(int x, int y, int z, CellMaterial material, CellBlock block, CellOrientation orientation )
{
	const Vector3int16 pos(x, y, z);
	if (!getMaxExtents().contains(pos))
		return;

	Cell cell;
	if (material == CELL_MATERIAL_Deprecated_Empty)
	{
		cell = Constants::kUniqueEmptyCellRepresentation;
		material = CELL_MATERIAL_Water;
	}
	else if (material == CELL_MATERIAL_Water)
	{
		setWaterCellScript(x, y, z, WATER_CELL_FORCE_None, WATER_CELL_DIRECTION_NegX);
		return;
	}
	else
	{
		cell.solid.setBlock(block);
		cell.solid.setOrientation(orientation);
	}
	voxelGrid->setCell(pos, cell, material);
}

bool MovePosition(Vector3int16& pos, FaceDirection dir)
{
	switch(dir)
	{
	case PlusX:
		pos.x += 1;
		return true;
	case PlusZ:
		pos.z += 1;
		return true;
	case MinusX:
		if(pos.x == 0)
			return false;
		pos.x -= 1;
		return true;
	case MinusZ:
		if(pos.z == 0)
			return false;
		pos.z -= 1;
		return true;
	case PlusY:
		pos.y += 1;
		return true;
	case MinusY:
		if(pos.y == 0)
			return false;
		pos.y -= 1;		
		return true;
    default:
        break;
	}

	return false;
}

Vector3 MegaClusterInstance::worldToCellPreferSolidScript(Vector3 worldPos )
{
	Vector3int16 result = worldToCellWithPreference( worldPos, true );
	return Vector3( result.x, result.y, result.z );
}

Vector3 MegaClusterInstance::worldToCellPreferEmptyScript(Vector3 worldPos )
{
	Vector3int16 result = worldToCellWithPreference( worldPos, false );
	return Vector3( result.x, result.y, result.z );
}

Vector3 MegaClusterInstance::worldToCellScript(Vector3 worldPos )
{
    Vector3int16 result = Voxel::worldToCell_floor(worldPos);
	return Vector3( result.x, result.y, result.z );
}

bool MegaClusterInstance::isCellIdealForPreference(
		const Vector3int16& location, const Cell cell,
		bool preferSolid) const {
	Cell tmpCell = voxelGrid->getCell(location);
	return
		((preferSolid && cell.solid.getBlock() != CELL_BLOCK_Empty) ||
		(!preferSolid && tmpCell.isEmpty()));
}

bool MegaClusterInstance::isCellAcceptablePreferenceWaterAlternative(
		const Vector3int16& location, const Cell cell,
		bool preferSolid) const {
	Cell waterCell = voxelGrid->getWaterCell(location);
	bool hasWater = !waterCell.isEmpty();
	return
		((preferSolid && hasWater) ||
		(!preferSolid && hasWater && cell.solid.getBlock() == CELL_BLOCK_Empty));
}

struct WorldToCellCandidate
{
	Vector3int16 pos;
	float distance;

	WorldToCellCandidate()
	{
		distance = 0;
	}

	WorldToCellCandidate(const Vector3& worldPos, int ox, int oy, int oz)
	{
		Vector3int16 center = Voxel::worldToCell_floor(worldPos);

		pos = center + Vector3int16(ox, oy, oz);
		distance = (worldPos - Voxel::cellToWorld_center(pos)).squaredLength();
	}

	bool operator<(const WorldToCellCandidate& other) const
	{
		return distance < other.distance;
	}

	//- static bool isValid(const Voxel2::Cell& cell, bool preferSolid)
//- {
//- STUB(0x7d00022f);
//- return bool();
//- }
};

Vector3int16 MegaClusterInstance::worldToCellWithPreference(const Vector3& worldPos, bool preferSolid)
{
	const Vector3int16 center = Voxel::worldToCell_floor(worldPos);
	if (isCellIdealForPreference(center, voxelGrid->getCell(center), preferSolid))
		return center;

	// Nearest neighbour first
	std::vector<WorldToCellCandidate> candidates;
	candidates.reserve(27);
	for (int x = -1; x <= 1; ++x)
		for (int y = -1; y <= 1; ++y)
			for (int z = -1; z <= 1; ++z)
				candidates.push_back(WorldToCellCandidate(worldPos, x, y, z));
	std::sort(candidates.begin(), candidates.end());

	for (size_t i = 0; i < candidates.size(); ++i)
		if (isCellIdealForPreference(candidates[i].pos, voxelGrid->getCell(candidates[i].pos), preferSolid))
			return candidates[i].pos;
	for (size_t i = 0; i < candidates.size(); ++i)
		if (isCellAcceptablePreferenceWaterAlternative(candidates[i].pos, voxelGrid->getCell(candidates[i].pos), preferSolid))
			return candidates[i].pos;
	return center;
}

inline Vector3int16 floorToInt(const Vector3& vec)
{
	return Vector3int16((G3D::int16)floor(vec.x), (G3D::int16)floor(vec.y), (G3D::int16)floor(vec.z));
}

Vector3 MegaClusterInstance::cellCornerToWorld( const Vector3int16& v ) const
{
    return Voxel::cellToWorld_smallestCorner(v);
}

Vector3 MegaClusterInstance::cellCenterToWorldScript( int x, int y, int z )
{
	return cellCornerToWorldScript( x, y, z ) +  Vector3(2,2,2);
}

// STUB: PLAYER 0x0075f840
// STUB: STUDIO 0x00865b30
void MegaClusterInstance::clear()
{
	const std::vector<SpatialRegion::Id> chunks = voxelGrid->getNonEmptyChunks();
	for (size_t i = 0; i < chunks.size(); ++i)
	{
		const Region3int16 region = SpatialRegion::inclusiveVoxelExtentsOfRegion(chunks[i]);
		const Vector3int16 minPos = region.getMinPos();
		const Vector3int16 maxPos = region.getMaxPos();
		for (int y = minPos.y; y <= maxPos.y; ++y)
			for (int z = minPos.z; z <= maxPos.z; ++z)
				for (int x = minPos.x; x <= maxPos.x; ++x)
					voxelGrid->setCell(Vector3int16(x, y, z), Constants::kUniqueEmptyCellRepresentation, CELL_MATERIAL_Water);
	}
}

int MegaClusterInstance::countCellsScript()
{
	return getNonEmptyCellCount();
}

// STUB: PLAYER 0x0075f8f0
// STUB: STUDIO 0x00861e10
const Region3int16 MegaClusterInstance::getMaxExtents() const
{
    return Voxel::getTerrainExtentsInCells();
}

void MegaClusterInstance::render3dSelect(Adorn* adorn, SelectState selectState)
{
	// do nothing. we don't want to render the selection box
}

Extents MegaClusterInstance::cellToWorldExtents( const Vector3int16& cellpos )
{
    return Extents::fromCenterRadius(Voxel::cellToWorld_center(cellpos), kHALF_CELL);
}

Extents MegaClusterInstance::computeExtentsWorld() const
{
	return PartInstance::computeExtentsWorld();
}

shared_ptr<Instance> MegaClusterInstance::copyRegion(Region3int16 region)
{
	STUB(0x7d00022e);
	return shared_ptr<Instance>();
}

void MegaClusterInstance::pasteRegion(shared_ptr<Instance> region, Vector3int16 corner, bool pasteEmptyCells)
{
	STUB(0x7d00022d);
}

void MegaClusterInstance::reloadMaterialTable()
{
	STUB(0x7d00022c);
}

Voxel::Grid* MegaClusterInstance::getVoxelGrid()
{
    RBXASSERT(voxelGrid);

	return voxelGrid.get();
}

void MegaClusterInstance::setSmoothReplicate(int value)
{
	STUB(0x7d00022b);
}

unsigned int MegaClusterInstance::getNonEmptyCellCount() const
{
	return voxelGrid ? voxelGrid->getNonEmptyCellCount() : 0;
}

void MegaClusterInstance::convertToSmooth()
{
	STUB(0x7d000229);
}

void MegaClusterInstance::initializeGridMega()
{
	initialize();
}

void MegaClusterInstance::initializeGridSmooth()
{
	STUB(0x7d000227);
}

//- static Voxel2::Region getRegionAtResolution(const Region3& region, float resolution)
//- {
//- STUB(0x7d0002a4);
//- return Voxel2::Region();
//- }

//- static Voxel2::Region getRegionFromExtents(const Vector3& min, const Vector3& max)
//- {
//- STUB(0x7d0002a3);
//- return Voxel2::Region();
//- }

template <typename K, typename V, size_t N> struct FixedSizeCache
{
	K keys[N];
	V values[N];
	size_t next;

	FixedSizeCache(K invalid): next(0)
	{
		for (size_t i = 0; i < N; ++i)
			keys[i] = invalid;
	}

	std::pair<bool, size_t> insert(K key)
	{
		for (size_t i = 0; i < N; ++i)
			if (keys[i] == key)
				return std::make_pair(false, i);

		size_t index = next;

        keys[index] = key;

		next = (next + 1) % N;

		return std::make_pair(true, index);
	}

	size_t size() const
	{
		return N;
	}
};

int MegaClusterInstance::readVoxels(lua_State* L)
{
	STUB(0x7d000226);
	return int();
}

static bool isArray(lua_State* L, int index, int size)
{
	return lua_istable(L, index) && lua_objlen(L, index) == size;
}

int MegaClusterInstance::writeVoxels(lua_State* L)
{
	STUB(0x7d000225);
	return int();
}

void MegaClusterInstance::fillRegion(Region3 region, float resolution, PartMaterial material)
{
	STUB(0x7d00026c);
}

void MegaClusterInstance::fillBlock(CoordinateFrame cframe, Vector3 size, PartMaterial material)
{
	STUB(0x7d00026b);
}

void MegaClusterInstance::fillBall(Vector3 center, float radius, PartMaterial material)
{
	fillBallInternal(center, radius, material, /* skipWater= */ false);
}

void MegaClusterInstance::fillBallInternal(Vector3 center, float radius, PartMaterial material, bool skipWater)
{
	STUB(0x7d00026a);
}
void MegaClusterInstance::validateApi()
{
	STUB(0x7d000269);
}

void MegaClusterInstance::validateApiSmooth()
{
	STUB(0x7d000268);
}

void MegaClusterInstance::setWaterColor(const Color3& value)
{
	STUB(0x7d000267);
}

void MegaClusterInstance::setWaterTransparency(float value)
{
	STUB(0x7d000266);
}

void MegaClusterInstance::setWaterWaveSize(float value)
{
	STUB(0x7d000265);
}

void MegaClusterInstance::setWaterWaveSpeed(float value)
{
	STUB(0x7d000264);
}

} //namespace

// Ours only (not in the 2016 file)
namespace RBX {
// STUB: PLAYER 0x007628c0
// STUB: STUDIO 0x008649c0
std::string MegaClusterInstance::getClusterGridV2() const
{
	if (getNonEmptyCellCount() == 0)
		return "";

	StringWriteBuffer stream;
	for (int i = 0; i < kLegacyChunkCount.x; ++i)
		for (int j = 0; j < kLegacyChunkCount.y; ++j)
			for (int k = 0; k < kLegacyChunkCount.z; ++k)
			{
				const SpatialRegion::Id id(Vector3int16(i, j, k) - kLegacyChunkOffset);
				const Region3int16 region = SpatialRegion::inclusiveVoxelExtentsOfRegion(id);
				encodeChunkDataIntoStream(voxelGrid->getRegion(region.getMinPos(), region.getMaxPos()), stream);
			}
	return stream.str();
}

// STUB: PLAYER 0x00764030
// STUB: STUDIO 0x00866a90
void MegaClusterInstance::setClusterGridV2(std::string value)
{
	FASTLOG1(FLog::MegaClusterInit, "Loading from packaged data, size: %u", value.size());
	if (value.size() > 0)
		setPackagedClusterGridV2(value);
}

// STUB: PLAYER 0x007650e0
// STUB: STUDIO 0x00867c40
boost::shared_ptr<const RBX::Reflection::Tuple> MegaClusterInstance::getCell(int arg1, int arg2, int arg3)
{
	return getCellScript(arg1, arg2, arg3);
}

// STUB: PLAYER 0x00765390
// STUB: STUDIO 0x00867f00
boost::shared_ptr<const RBX::Reflection::Tuple> MegaClusterInstance::getWaterCell(int arg1, int arg2, int arg3)
{
	return getWaterCellScript(arg1, arg2, arg3);
}

static bool isSolidCell(const Voxel::Grid& grid, const Vector3int16& pos, int dx, int dy, int dz)
{
	return grid.getCell(pos + Vector3int16(dx, dy, dz)).solid.getBlock() != CELL_BLOCK_Empty;
}

// STUB: PLAYER 0x0075fe40
// STUB: STUDIO 0x00866080
bool MegaClusterInstance::autowedgeCell(int arg1, int arg2, int arg3)
{
	const Vector3int16 pos(arg1, arg2, arg3);
	Cell cell = voxelGrid->getCell(pos);
	if (cell.solid.getBlock() == CELL_BLOCK_Empty)
		return false;
	const CellMaterial material = voxelGrid->getCellMaterial(pos);

	const bool below = isSolidCell(*voxelGrid, pos, 0, -1, 0);
	const bool above = isSolidCell(*voxelGrid, pos, 0, 1, 0);

	// Sides run -X, +Z, +X, -Z; corner i lies between sides i-1 and i.
	static const int kSide[4][2] = { {-1, 0}, {0, 1}, {1, 0}, {0, -1} };
	static const int kCorner[4][2] = { {-1, -1}, {-1, 1}, {1, 1}, {1, -1} };
	bool side[4], corner[4], sideAbove[4], cornerAbove[4];
	int sides = 0, corners = 0;
	for (int i = 0; i < 4; ++i)
	{
		side[i] = isSolidCell(*voxelGrid, pos, kSide[i][0], 0, kSide[i][1]);
		corner[i] = isSolidCell(*voxelGrid, pos, kCorner[i][0], 0, kCorner[i][1]);
		sideAbove[i] = isSolidCell(*voxelGrid, pos, kSide[i][0], 1, kSide[i][1]);
		cornerAbove[i] = isSolidCell(*voxelGrid, pos, kCorner[i][0], 1, kCorner[i][1]);
		sides += side[i];
		corners += corner[i];
	}

	CellBlock block = CELL_BLOCK_Solid;
	int orientation = 0;

	if (!above)
	{
		if (sides == 1 && below)
		{
			for (int i = 0; i < 4 && block == CELL_BLOCK_Solid; ++i)
				if (side[i])
				{
					block = CELL_BLOCK_VerticalWedge;
					orientation = i + 1;
				}
		}
		else if (sides == 3)
		{
			for (int i = 0; i < 4 && block == CELL_BLOCK_Solid; ++i)
				if (side[i] && corner[(i + 1) & 3] && side[(i + 1) & 3] && corner[(i + 2) & 3] && side[(i + 2) & 3])
				{
					block = CELL_BLOCK_VerticalWedge;
					orientation = i + 2;
				}
		}

		for (int i = 0; i < 4 && block == CELL_BLOCK_Solid; ++i)
		{
			const int next = (i + 1) & 3, across = (i + 2) & 3, last = (i + 3) & 3;
			if (!side[i] || !corner[next] || !side[next])
				continue;
			if (sides == 2 || (sides == 3 && (corner[last] || (side[across] && corner[across]) || (side[last] && corner[i]))))
			{
				block = CELL_BLOCK_CornerWedge;
				orientation = i + 2;
			}
		}
	}

	if (block == CELL_BLOCK_Solid)
	{
		if (sides == 3)
		{
			if (above && corners > 1)
				for (int i = 0; i < 4 && block == CELL_BLOCK_Solid; ++i)
				{
					if ((corner[i] && cornerAbove[i]) || (side[(i + 3) & 3] && side[i]))
						continue;
					if (!sideAbove[i] && sideAbove[(i + 1) & 3] && sideAbove[(i + 2) & 3] && !sideAbove[(i + 3) & 3])
					{
						block = CELL_BLOCK_InverseCornerWedge;
						orientation = i + 3;
					}
				}
		}
		else if (sides == 4)
		{
			if (corners == 3)
				for (int i = 0; i < 4 && block == CELL_BLOCK_Solid; ++i)
				{
					if (corner[i])
						continue;
					if (!above || (!sideAbove[i] && sideAbove[(i + 1) & 3] && cornerAbove[(i + 2) & 3] && sideAbove[(i + 2) & 3] && !sideAbove[(i + 3) & 3]))
					{
						block = CELL_BLOCK_InverseCornerWedge;
						orientation = i + 3;
					}
				}
		}
		else if (sides == 2 && corners < 4)
		{
			for (int i = 0; i < 4 && block == CELL_BLOCK_Solid; ++i)
			{
				const int next = (i + 1) & 3;
				if (side[i] || side[next])
					continue;
				if (!above || (!sideAbove[i] && !sideAbove[next] && sideAbove[(i + 2) & 3] && sideAbove[(i + 3) & 3]))
				{
					block = CELL_BLOCK_HorizontalWedge;
					orientation = i;
				}
			}
		}
	}

	cell.solid.setBlock(block);
	cell.solid.setOrientation(static_cast<CellOrientation>(orientation & 3));
	voxelGrid->setCell(pos, cell, material);
	return block != CELL_BLOCK_Solid;
}

// STUB: PLAYER 0x00760500
// STUB: STUDIO 0x00866790
void MegaClusterInstance::autowedgeCells(RBX::Region3int16 arg1)
{
	const Vector3int16 minPos = arg1.getMinPos();
	const Vector3int16 maxPos = arg1.getMaxPos();
	for (int y = maxPos.y; y >= minPos.y; --y)
		for (int z = maxPos.z; z >= minPos.z; --z)
			for (int x = maxPos.x; x >= minPos.x; --x)
				autowedgeCell(x, y, z);
}

// STUB: PLAYER 0x00761630
// STUB: STUDIO 0x00863c00
//- G3D::Vector3 MegaClusterInstance::cellCornerToWorld(int arg1, int arg2, int arg3)
//- {
//- STUB(0x863c00);
//- return G3D::Vector3();
//- }

// STUB: PLAYER 0x00761b80
// STUB: STUDIO 0x00863db0
G3D::Vector3 MegaClusterInstance::cellCenterToWorld(int arg1, int arg2, int arg3)
{
	return cellCenterToWorldScript(arg1, arg2, arg3);
}

// STUB: PLAYER 0x00762170
// STUB: STUDIO 0x00864f40
G3D::Vector3 MegaClusterInstance::worldToCellPreferSolid(G3D::Vector3 arg1)
{
	return worldToCellPreferSolidScript(arg1);
}

// STUB: PLAYER 0x007621f0
// STUB: STUDIO 0x00864fc0
G3D::Vector3 MegaClusterInstance::worldToCellPreferEmpty(G3D::Vector3 arg1)
{
	return worldToCellPreferEmptyScript(arg1);
}

// STUB: PLAYER 0x00761680
// STUB: STUDIO 0x00863d20
G3D::Vector3 MegaClusterInstance::worldToCell(G3D::Vector3 arg1)
{
	return worldToCellScript(arg1);
}

// STUB: PLAYER 0x0075f8e0
// STUB: STUDIO 0x00861e00
int MegaClusterInstance::countCells()
{
	return countCellsScript();
}
}
