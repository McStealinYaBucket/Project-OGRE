/* App/v8world/AssemblyHistory.cpp -- October 2013 (assembly motion history).
   wakeUp from the 2013 bytes; the ctor and dtor (an Average<PhysicsCoord> of samples) are still STUBs. */

#include "stdafx.h"

#include "V8World/AssemblyHistory.h"
#include "V8World/Assembly.h"
#include "V8World/Primitive.h"
#include "V8Kernel/Body.h"
#include "Util/Quaternion.h"
#include "decomp.h"

namespace RBX {

	// FUNCTION: PLAYER 0x0095d500
	// FUNCTION: STUDIO 0x00a22d30
	void AssemblyHistory::wakeUp()
	{
		wakeCounter = 15;
	}

	// FUNCTION: PLAYER 0x0095e330
	// FUNCTION: STUDIO 0x00a23b60
	AssemblyHistory::~AssemblyHistory()
	{

	}

	// where the assembly is: its centre of mass, and its rotation scaled by its radius so a turn counts as far as its rim moves
	// STUB: STUDIO 0x00a22e20
	static PhysicsCoord getAssemblyPhysicsCoord(Assembly* assembly)
	{
		Body* body = assembly->getAssemblyPrimitive()->getBody();
		const G3D::Vector3 pos(body->getBranchCofmPos());
		const Quaternion q(body->getCoordinateFrame().rotation);
		const float radius = assembly->computeAssemblyMaxRadius();
		PhysicsCoord coord;
		coord.m_unk0x0[0] = pos.x;
		coord.m_unk0x0[1] = pos.y;
		coord.m_unk0x0[2] = pos.z;
		coord.m_unk0x0[3] = q.x * radius;
		coord.m_unk0x0[4] = q.y * radius;
		coord.m_unk0x0[5] = q.z * radius;
		coord.m_unk0x0[6] = q.w * radius;
		return coord;
	}

	// STUB: PLAYER 0x0095e450
	// STUB: STUDIO 0x00a23c80
	AssemblyHistory::AssemblyHistory(Assembly* assembly)
		: average(15, getAssemblyPhysicsCoord(assembly))
		, m_unk0x18(0)
		, wakeCounter(15)
	{
	}

	// Average<PhysicsCoord> has no reader yet; this is its 2013 layout (Util/Average.h).
	struct HistorySamples
	{
		size_t samples;
		size_t tag;
		std::vector<PhysicsCoord> history;
	};

	// largest squared distance of a sample from the mean of all samples
	static float maxDeviationSquared(const Average<PhysicsCoord>& average)
	{
		const HistorySamples& data = reinterpret_cast<const HistorySamples&>(average);

		float mean[7] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
		for (size_t i = 0; i < data.samples; ++i)
			for (int k = 0; k < 7; ++k)
				mean[k] += data.history[i].m_unk0x0[k];
		const float scale = 1.0f / data.samples;
		for (int k = 0; k < 7; ++k)
			mean[k] *= scale;

		float result = 0.0f;
		for (size_t i = 0; i < data.samples; ++i)
		{
			float d = 0.0f;
			for (int k = 0; k < 7; ++k)
			{
				const float delta = data.history[i].m_unk0x0[k] - mean[k];
				d += delta * delta;
			}
			if (d > result)
				result = d;
		}
		return result;
	}

	// Every eighth call takes a sample; asleep once 15 samples in a row stay close together.
	// STUB: STUDIO 0x00a23700
	bool AssemblyHistory::sampleAndNotMoving(Assembly* assembly)
	{
		if (++m_unk0x18 == 8)
		{
			m_unk0x18 = 0;
			wakeCounter = std::max(0, wakeCounter - 1);
			HistorySamples& data = reinterpret_cast<HistorySamples&>(average);
			data.history[data.tag] = getAssemblyPhysicsCoord(assembly);
			data.tag = (data.tag + 1) % data.samples;
		}
		return wakeCounter == 0 && maxDeviationSquared(average) < 0.01f;
	}

	// STUB: STUDIO 0x00a236e0
	bool AssemblyHistory::preventNeighborSleep()
	{
		return maxDeviationSquared(average) > 0.02f;
	}

} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::AssemblyHistory, 0x20);
