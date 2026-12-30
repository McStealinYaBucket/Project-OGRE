/* Voxel/Serializer.h -- October 2013 reconstruction of the terrain replication codec, from the 2013
   bytes. Assert lines 68, 145 and 223 are the 2013 ones; member and constant names are ours.

   Per chunk run: 1 bit "new region" (then 1 bit "end of stream", region x:4 y:2 z:4), the cell's offset
   x:5 y:4 z:5, then 2-bit tags until the end tag: a single cell (material, cell), or a repeat of one of
   the last 8 values (3-bit history index, run length in 4-bit groups with a continue bit). */
#pragma once

#include "BitStream.h"
#include "Util/ClusterCellIterator.h"
#include "Util/FixedSizeCircularBuffer.h"
#include "Util/SpatialRegion.h"
#include "Voxel/Grid.h"
#include "Voxel/SerializerTypes.h"

namespace RBX {

namespace Voxel {

class Serializer
{
	static const unsigned char kSingleCellTag;            // STUDIO 0x00c392ae: 1
	static const unsigned char kRepeatTag;                // 0x00c392af: 2
	static const unsigned int kRegionXZBits;              // 0x00c392b0: 4
	static const unsigned int kRegionYBits;               // 0x00c392b4: 2
	static const unsigned char kEndOfRunTag;              // 0x00c392b8: 3
	static const unsigned int kHistoryIndexBits;          // 0x00c392bc: 3

	typedef FixedSizeCircularBuffer<unsigned int, 8> History;









public:
	template<class CellIterator, class Stream, class GridType, class Storage>
	void encodeFromPosition(const GridType* grid, Vector3int16& pos, const SpatialRegion::Id& id,
		const Region<Storage>& region, History& history, CellIterator& it, Stream* out) const
	{
		unsigned char cell = *reinterpret_cast<const unsigned char*>(&region.voxelAt(pos));
		unsigned char material = static_cast<unsigned char>(region.materialAt(pos));
		unsigned int value = (static_cast<unsigned int>(material) << 8) | cell;
		Vector3int16 unread(0, 0, 0);
		unsigned int index;
		if (!history.find(value, index))
		{
			out->WriteBits(&kSingleCellTag, 2, true);
			out->WriteBits(&material, 8, true);
			out->WriteBits(&cell, 8, true);
			history.push_front(value);
			CellIterator::nextCellInIterationOrder(pos, &pos);
		}
		else
		{
			unsigned int count = 1;
			Vector3int16 nextPos(0, 0, 0);
			CellIterator::nextCellInIterationOrder(pos, &nextPos);
			SpatialRegion::Id nextId = SpatialRegion::regionContainingVoxel(nextPos);
			unsigned int nextValue = cellValue(region, nextPos);
			while (nextId == id && it.chk(nextPos) && nextValue == value)
			{
				++count;
				it.pop(&unread);
				RBXASSERT(nextPos == unread);
				CellIterator::advance(nextPos, &nextPos);
				nextId = SpatialRegion::regionContainingVoxel(nextPos);
				nextValue = cellValue(region, nextPos);
			}
			pos = nextPos;
			out->WriteBits(&kRepeatTag, 2, true);
			unsigned char historyIndex = static_cast<unsigned char>(index);
			out->WriteBits(&historyIndex, kHistoryIndexBits, true);
			writeRunLength(*out, count);
		}
	}















	// Writes cells from the iterator until it runs out or the stream reaches maxBytes (-1: no limit).
	template<class CellIterator, class Stream, class GridType>
	void encodeCells(const GridType* grid, CellIterator& it, Stream* out, int maxBytes) const
	{
		History history;
		typename GridType::Region region;
		SpatialRegion::Id chunk(-1, -1, -1);
		while (it.size() > 0)
		{
			if (maxBytes != -1 && static_cast<int>(out->GetNumberOfBytesUsed()) >= maxBytes)
				break;
			Vector3int16 pos;
			it.pop(&pos);
			SpatialRegion::Id id = SpatialRegion::regionContainingVoxel(pos);
			Vector3int16 offset = SpatialRegion::voxelCoordinateRelativeToEnclosingRegion(pos);
			unsigned char changed = 0;
			if (id != chunk)
			{
				chunk = id;
				changed = 1;
				out->WriteBits(&changed, 1, true);
				unsigned char end = 0;
				out->WriteBits(&end, 1, true);
				unsigned char x = static_cast<unsigned char>(id.value().x);
				out->WriteBits(&x, kRegionXZBits, true);
				unsigned char y = static_cast<unsigned char>(id.value().y);
				out->WriteBits(&y, kRegionYBits, true);
				unsigned char z = static_cast<unsigned char>(id.value().z);
				out->WriteBits(&z, kRegionXZBits, true);
				Region3int16 extents = SpatialRegion::inclusiveVoxelExtentsOfRegion(id);
				region = grid->getRegion(extents.getMinPos(), extents.getMaxPos());
			}
			else
				out->WriteBits(&changed, 1, true);
			unsigned char x = static_cast<unsigned char>(offset.x);
			out->WriteBits(&x, 5, true);
			unsigned char y = static_cast<unsigned char>(offset.y);
			out->WriteBits(&y, 4, true);
			unsigned char z = static_cast<unsigned char>(offset.z);
			out->WriteBits(&z, 5, true);

			for (;;)
			{
				encodeFromPosition(grid, pos, id, region, history, it, out);
				if (!it.chk(pos) || SpatialRegion::regionContainingVoxel(pos) != id)
					break;
				if (maxBytes != -1 && static_cast<int>(out->GetNumberOfBytesUsed()) >= maxBytes)
					break;
				Vector3int16 unused;
				it.pop(&unused);
				RBXASSERT(unused == pos);
			}
			out->WriteBits(&kEndOfRunTag, 2, true);
		}
		unsigned char end = 0xff;
		out->WriteBits(&end, 2, true);
	}



















	// CellIterator only picks the cell order the sender walked.
	template<class CellIterator, class Stream, class Cluster>
	void decodeCells(Cluster* cluster, Stream& in, const ClusterUpdateFilter& filter) const
	{
		History history;
		SpatialRegion::Id chunk(-1, -1, -1);
		for (;;)
		{
			unsigned char changed;
			in.ReadBits(&changed, 1, true);
			if (changed)
			{
				unsigned char end = 0;
				in.ReadBits(&end, 1, true);
				if (end)
					return;
				unsigned char x, y, z;
				in.ReadBits(&x, kRegionXZBits, true);
				in.ReadBits(&y, kRegionYBits, true);
				in.ReadBits(&z, kRegionXZBits, true);
				chunk = SpatialRegion::Id(x, y, z);
			}
			Vector3int16 offset(0, 0, 0);
			unsigned char part;
			in.ReadBits(&part, 5, true);
			offset.x = part;
			in.ReadBits(&part, 4, true);
			offset.y = part;
			in.ReadBits(&part, 5, true);
			offset.z = part;
			Vector3int16 pos = SpatialRegion::globalVoxelCoordinateFromRegionAndRelativeCoordinate(chunk, offset);

			unsigned char tag;
			do
			{
				in.ReadBits(&tag, 2, true);
				if (tag == kSingleCellTag)
				{
					unsigned char material, cell;
					in.ReadBits(&material, 8, true);
					in.ReadBits(&cell, 8, true);
					history.push_front((static_cast<unsigned int>(material) << 8) | cell);
					setCell(cluster, filter, pos, *reinterpret_cast<const Cell*>(&cell),
						static_cast<CellMaterial>(material));
					CellIterator::advance(pos, &pos);
				}
				else if (tag == kRepeatTag)
				{
					unsigned char index;
					in.ReadBits(&index, kHistoryIndexBits, true);
					unsigned int count = 0;
					readRunLength(in, count);
					RBXASSERT(count > 0);
					unsigned int value = history[index];
					unsigned char cell = static_cast<unsigned char>(value);
					unsigned char material = static_cast<unsigned char>(value >> 8);
					do
					{
						setCell(cluster, filter, pos, *reinterpret_cast<const Cell*>(&cell),
							static_cast<CellMaterial>(material));
						CellIterator::advance(pos, &pos);
					} while (--count);
				}
			} while (tag != kEndOfRunTag);
		}
	}

private:
	template<class Storage>
	static unsigned int cellValue(const Region<Storage>& region, const Vector3int16& pos)
	{
		unsigned char cell = *reinterpret_cast<const unsigned char*>(&region.voxelAt(pos));
		return (static_cast<unsigned int>(region.materialAt(pos)) << 8) | cell;
	}

	// five bits at a time: four of the value, then whether more follow
	template<class Stream>
	static void writeRunLength(Stream& out, unsigned int value)
	{
		do
		{
			unsigned char group = value & 0xf;
			value >>= 4;
			if (value)
				group |= 0x10;
			out.WriteBits(&group, 5, true);
		} while (value);
	}

	template<class Stream>
	static __declspec(noinline) void readRunLength(Stream& in, unsigned int& value)
	{
		value = 0;
		unsigned int shift = 0;
		unsigned char group;
		do
		{
			group = 0;
			in.ReadBits(&group, 5, true);
			value |= static_cast<unsigned int>(group & 0xf) << shift;
			shift += 4;
		} while (group & 0x10);
	}

	template<class Cluster>
	static void setCell(Cluster* cluster, const ClusterUpdateFilter& filter, const Vector3int16& pos,
		const Cell& cell, CellMaterial material)
	{
		if (!(filter.enabled && filter.buffer->chk(pos)))
			setClusterCell(cluster, pos, cell, material);
	}
};

} // namespace Voxel
} // namespace RBX
