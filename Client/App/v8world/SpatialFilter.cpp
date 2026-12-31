/* App/v8world/SpatialFilter.cpp -- October 2013 (spatial filter node; mac C2 0x5A1F06, D2 batch223).
   onEdge pair and getKernel are inherited. */
#include "stdafx.h"

#include "V8World/SpatialFilter.h"
#include "V8World/MechToAssemblyStage.h"
#include "V8World/Mechanism.h"
#include "V8World/SendPhysics.h"
#include "V8World/World.h"
#include "V8World/Primitive.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/Humanoid.h"
#include "Util/SystemAddress.h"

namespace RBX {
	// mac: 0x5A1F06 (361B, batch220).
	// FUNCTION: PLAYER 0x008e4e20
	// FUNCTION: STUDIO 0x009cffd0
	SpatialFilter::SpatialFilter(IStage* upstream, World* world)
		: IWorldStage(upstream, new MechToAssemblyStage(this, world), world)
		, mode(1)
		, phase(-1)
		, flags(0xffff)
	{
	}
	SpatialFilter::~SpatialFilter()
	{
		for (int i = 0; i < 4; ++i)
			RBXASSERT(assemblies[i].empty());
		// downstream: deleted by ~IStage.
	}





	// mac: 0x5A2212 (batch297).
	// FUNCTION: PLAYER 0x008e47b0
	// FUNCTION: STUDIO 0x009cf960
	void SpatialFilter::changePhase(MoveInstructions& mi)
	{
		RBXASSERT(mi.to != mi.from);  // :43
		RBXASSERT(mi.a->getFilterPhase() == mi.from);  // :44

		if (mi.from < Assembly::NUM_PHASES)
		{
			int num = (int)assemblies[mi.from].erase(mi.a);
			RBXASSERT(num == 1);  // :49
		}

		mi.a->setFilterPhase(mi.to);
		moveInto(mi);

		if (mi.to < Assembly::NUM_PHASES)
		{
			bool ok = assemblies[mi.to].insert(mi.a).second;
			RBXASSERT(ok);  // :58
		}
	}








	// mac: 0x5A23E0 (batch297: direct phase comparisons -- 2013 has no
	// sendingPhase/simulatingPhase out-of-lines; :86/:90/:94 +
	// :106/:110/:114 downstream asserts).
	// STUB: PLAYER 0x008e3c70
	// STUB: STUDIO 0x009cf2e0
	void SpatialFilter::moveInto(MoveInstructions& mi)
	{
		if (mi.from == Assembly::NoSim_Send)
		{
			getWorld()->getSendPhysics()->onMovingAssemblyRootRemoving(mi.a);
		}
		if (mi.from > Assembly::NoSim_Send)
		{
			if (mi.from - Assembly::NoSim_Send > 1)
			{
				if (mi.from == Assembly::Fixed)
				{
					RBXASSERT(mi.a->downstreamOfStage(this));  // :94
					getMechToAssemblyStage()->onFixedAssemblyRemoving(mi.a);
				}
			}
			else {
				RBXASSERT(mi.a->downstreamOfStage(this));  // :90
				getMechToAssemblyStage()->onNoSimulateAssemblyRootRemoving(mi.a);
			}
		}
		else {
			RBXASSERT(mi.a->downstreamOfStage(this));  // :86
			getMechToAssemblyStage()->onSimulateAssemblyRootRemoving(mi.a);
		}
		if (mi.to == Assembly::NoSim_Send) {
			getWorld()->getSendPhysics()->onMovingAssemblyRootAdded(mi.a);
		}
		if (mi.to > Assembly::NoSim_Send) {
			if (mi.to - Assembly::NoSim_Send > 1) {
				if (mi.to == Assembly::Fixed) {
					getMechToAssemblyStage()->onFixedAssemblyAdded(mi.a);
					RBXASSERT(mi.a->downstreamOfStage(this));  // :114
				}
			}
			else
			{
				getMechToAssemblyStage()->onNoSimulateAssemblyRootAdded(mi.a);
				RBXASSERT(mi.a->downstreamOfStage(this));  // :110
			}
		}
		else
		{
			getMechToAssemblyStage()->onSimulateAssemblyRootAdded(mi.a);
			RBXASSERT(mi.a->downstreamOfStage(this));  // :106
		}
	}

	// 2016 shape (binary addresses downstream +8 directly).
	MechToAssemblyStage* SpatialFilter::getMechToAssemblyStage()
	{
		return static_cast<MechToAssemblyStage*>(downstream);
	}

	// NetworkOwner values, as the 2013 function statics hold them.
	static SystemAddress serverAddress()			{ return SystemAddress(1, 0); }
	static SystemAddress serverUnassignedAddress()	{ return SystemAddress(1, 1); }

	// The 6 bytes at +0x14 (phase/flags in the header) are the filter's network address.
#define FILTER_ADDRESS (*reinterpret_cast<const SystemAddress*>(&phase))

	// STUB: STUDIO 0x009cf050
	bool SpatialFilter::isNotClientAddress(Assembly* a)
	{
		RBXASSERT(FILTER_ADDRESS == serverAddress());
		const SystemAddress owner = a->getAssemblyPrimitive()->getNetworkOwner();
		const bool isClient = owner != serverAddress() && owner != SystemAddress() && owner != serverUnassignedAddress();
		return !isClient;
	}

	static void updateNetworkSleeping(Assembly* a)
	{
		const int state = a->getAssemblyState();
		a->getAssemblyPrimitive()->setNetworkIsSleeping(state == 4 || state == 5);
	}

	static bool isCharacterAssembly(Assembly* a)
	{
		PartInstance* part = PartInstance::fromPrimitive(a->getAssemblyPrimitive());
		if (part == NULL)
			return false;
		ModelInstance* model = Instance::fastDynamicCast<ModelInstance>(part->getParent());
		return model != NULL && Humanoid::modelIsCharacter(model) != NULL;
	}

	// inside the radius (with 5 percent slack) and no other point clearly closer
	static bool regionContains(const Region2::WeightedPoint& center, const G3D::Array<Region2::WeightedPoint>& points, const G3D::Vector2& pos, float fuzz)
	{
		const float dCenter = (pos - center.point).squaredLength();
		const float reach = center.radius * fuzz;
		if (!(reach * reach > dCenter))
			return false;
		const float slack = (fuzz - 1.0f) * center.radius;
		for (int i = 0; i < points.size(); ++i)
		{
			if (center.point != points[i].point)
			{
				const float dOther = (pos - points[i].point).squaredLength();
				if (dCenter > dOther && dCenter - dOther > slack * slack)
					return false;
			}
		}
		return true;
	}

	// STUB: STUDIO 0x009cf1b0
	Assembly::FilterPhase SpatialFilter::filterAssembly(Assembly* assembly, bool simulating)
	{
		switch (mode)
		{
		case 0:
		case 2:
			return static_cast<Assembly::FilterPhase>(0);
		case 1:
			return static_cast<Assembly::FilterPhase>(3);
		case 3:
			if (assembly->getAssemblyPrimitive()->getNetworkOwner() == FILTER_ADDRESS)
			{
				if (simulating)
					updateNetworkSleeping(assembly);
				return static_cast<Assembly::FilterPhase>(0);
			}
			if (!isCharacterAssembly(assembly)
				&& regionContains(center, points, assembly->getAssemblyPrimitive()->getCoordinateFrame().translation.xz(), 1.05f)
				&& assembly->getAssemblyPrimitive()->getNetworkOwner() != serverUnassignedAddress())
			{
				return static_cast<Assembly::FilterPhase>(1);
			}
			return static_cast<Assembly::FilterPhase>(3);
		case 4:
			if (isNotClientAddress(assembly))
			{
				if (simulating)
					updateNetworkSleeping(assembly);
				return static_cast<Assembly::FilterPhase>(0);
			}
			return static_cast<Assembly::FilterPhase>(assembly->getAssemblyPrimitive()->getNetworkIsSleeping() ? 3 : 2);
		default:
			RBXASSERT(0);
			return static_cast<Assembly::FilterPhase>(3);
		}
	}

#undef FILTER_ADDRESS

	// STUB: STUDIO 0x009cfad0
	void SpatialFilter::filterAssemblies()
	{
		RBXASSERT((mode == 3) || (mode == 4));

		toMove.fastClear();

		for (int i = 0; i < 4; ++i)
		{
			for (AssemblySet::iterator it = assemblies[i].begin(); it != assemblies[i].end(); ++it)
			{
				Assembly* a = *it;
				RBXASSERT(a->getFilterPhase() == i);
				Assembly::FilterPhase to = filterAssembly(a, true);
				if (to != i)
					toMove.append(MoveInstructions(a, static_cast<Assembly::FilterPhase>(i), to));
			}
		}

		for (int i = 0; i < toMove.size(); ++i)
			changePhase(toMove[i]);
	}

	// FUNCTION: STUDIO 0x009cfd20
	void SpatialFilter::filterStep()
	{
		switch (mode)
		{
		case 0:
		case 2:
			moveAll(static_cast<Assembly::FilterPhase>(0));
			break;
		case 1:
			moveAll(static_cast<Assembly::FilterPhase>(3));
			break;
		default:
			filterAssemblies();
		}
	}



















































































































































	// mac: 0x5A2EEE (batch297: :279/:280 asserts + putInPipeline +
	// changePhase(NOT_ASSIGNED -> filterAssembly)). The filter
	// half queues behind SendPhysics (see filterAssembly stub).
	// STUB: PLAYER 0x008e4ba0
	// STUB: STUDIO 0x009cfd50
	void SpatialFilter::onMovingAssemblyRootAdded(Assembly* a)
	{
		RBXASSERT(Mechanism::isMovingAssemblyRoot(a));
		RBXASSERT(!a->computeIsGrounded());
		a->putInPipeline(this);
		MoveInstructions mi(a, Assembly::NOT_ASSIGNED,
			filterAssembly(a, false));
		changePhase(mi);
	}


	// mac: 0x5A2FF8 (batch297: :295/:296 asserts + putInPipeline +
	// changePhase(NOT_ASSIGNED -> Fixed)).
	// FUNCTION: PLAYER 0x008e4c80
	// STUB: STUDIO 0x009cfe30
	void SpatialFilter::onFixedAssemblyRootAdded(Assembly* a)
	{
		RBXASSERT(!Mechanism::isMovingAssemblyRoot(a));
		RBXASSERT(a->computeIsGrounded());
		a->putInPipeline(this);
		MoveInstructions mi(a, Assembly::NOT_ASSIGNED, Assembly::Fixed);
		changePhase(mi);
	}
















	// Out of the current phase set, then out of the pipeline.
	// STUB: STUDIO 0x009cff10
	void SpatialFilter::onAssemblyRootRemoving(Assembly* a)
	{
		if (a->inPipeline())
		{
			MoveInstructions mi(a, static_cast<Assembly::FilterPhase>(a->getFilterPhase()), Assembly::NOT_ASSIGNED);
			changePhase(mi);
			a->removeFromPipeline(this);
		}
		else
		{
			RBXASSERT(a->getFilterPhase() == Assembly::NOT_ASSIGNED);
		}
	}


} // namespace RBX

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {



// STUB: PLAYER 0x008e4aa0
// STUB: STUDIO 0x009cfc50
void SpatialFilter::moveAll(Assembly::FilterPhase destination)
{
	toMove.fastClear();

	for (int i = 0; i < Assembly::NUM_PHASES; ++i) {
		if (i != destination) {
			AssemblySet& workingSet = assemblies[i];
			for (AssemblySet::iterator it = workingSet.begin(); it != workingSet.end(); ++it)
			{
				Assembly* a = *it;
				toMove.append(MoveInstructions(a, static_cast<Assembly::FilterPhase>(i), destination));
			}
		}
	}

	for (int i = 0; i < toMove.size(); ++i) {
		changePhase(toMove[i]);
	}
}

}
