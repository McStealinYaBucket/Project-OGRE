/* App/v8world/MechToAssemblyStage.cpp -- October 2013 (node bodies).
   C2 (batch220: news 0x28 AssemblyStage, uniform) / D2 (pattern: delete +8;
   D1 0x57E438 / D0 0x57E3EE per batch224). getStageType header-inline.
   onEdge pair: inherited IWorldStage base bodies (batch225 vtable proof).
   getKernel: inherited IStage::getKernel. */

#include "stdafx.h"

#include "V8World/MechToAssemblyStage.h"
#include "V8World/AssemblyStage.h"
#include "V8World/Assembly.h"
#include "V8World/World.h"
#include "V8World/MovingAssemblyStage.h"

namespace RBX {

	// Uniform 0x10 node C2 (batch220).
	MechToAssemblyStage::MechToAssemblyStage(IStage* upstreamArg, World* worldArg)
	{
		downstream = new AssemblyStage(this, worldArg);
		upstream = upstreamArg;
		world = worldArg;
	}

	// D0 0x00997240 (SYNTHETIC in MechToAssemblyStage.h)
	//
	MechToAssemblyStage::~MechToAssemblyStage()
	{
		// D2 pattern (uniform 0x10 node: delete +8; D1/D0 per batch224;
		// members: none).
		// downstream: deleted by ~IStage.
	}

	// mac: 0x57E83E (batch297: putInStage + downstream onFixedAssemblyRootAdded).
	void MechToAssemblyStage::onFixedAssemblyAdded(Assembly* assembly)
	{
		assembly->putInStage(this);
		static_cast<AssemblyStage*>(getDownstreamWS())->onFixedAssemblyRootAdded(assembly);
	}

	// The AssemblyStage halves (STUDIO 0x00a08590-0x00a08690) as file statics.
	static MovingAssemblyStage* movingStageOf(AssemblyStage* stage)
	{
		return static_cast<MovingAssemblyStage*>(stage->getDownstreamWS());
	}

	static void simulateChildAdded(AssemblyStage* stage, Assembly* a)
	{
		a->putInPipeline(stage);
		movingStageOf(stage)->onSimulateAssemblyAdded(a);
		stage->afterAssemblyAdded(a);
	}

	static void simulateChildRemoving(AssemblyStage* stage, Assembly* a)
	{
		stage->beforeAssemblyRemoving(a);
		movingStageOf(stage)->onSimulateAssemblyRemoving(a);
		a->removeFromPipeline(stage);
	}

	static void noSimulateChildAdded(AssemblyStage* stage, Assembly* a)
	{
		a->putInPipeline(stage);
		stage->afterAssemblyAdded(a);
	}

	static void noSimulateChildRemoving(AssemblyStage* stage, Assembly* a)
	{
		stage->beforeAssemblyRemoving(a);
		a->removeFromPipeline(stage);
	}

	// every assembly below the root, parents before children
	static void visitChildAssemblies(Assembly* a, void (*f)(AssemblyStage*, Assembly*), AssemblyStage* stage)
	{
		for (int i = 0; i < a->numChildren(); ++i)
		{
			Assembly* child = a->getTypedChild<Assembly>(i);
			f(stage, child);
			visitChildAssemblies(child, f, stage);
		}
	}

	// STUB: STUDIO 0x00a4a120
	void MechToAssemblyStage::onSimulateAssemblyRootAdded(Assembly* assembly)
	{
		assembly->putInStage(this);
		AssemblyStage* stage = static_cast<AssemblyStage*>(getDownstreamWS());
		assembly->putInStage(stage);
		movingStageOf(stage)->onSimulateAssemblyAdded(assembly);
		stage->afterAssemblyAdded(assembly);
		visitChildAssemblies(assembly, &simulateChildAdded, stage);
	}

	// STUB: STUDIO 0x00a4a180
	void MechToAssemblyStage::onNoSimulateAssemblyRootAdded(Assembly* assembly)
	{
		assembly->putInStage(this);
		AssemblyStage* stage = static_cast<AssemblyStage*>(getDownstreamWS());
		assembly->putInStage(stage);
		stage->afterAssemblyAdded(assembly);
		visitChildAssemblies(assembly, &noSimulateChildAdded, stage);
	}

	// STUB: STUDIO 0x00a4a150
	void MechToAssemblyStage::onSimulateAssemblyRootRemoving(Assembly* assembly)
	{
		AssemblyStage* stage = static_cast<AssemblyStage*>(getDownstreamWS());
		visitChildAssemblies(assembly, &simulateChildRemoving, stage);
		stage->beforeAssemblyRemoving(assembly);
		movingStageOf(stage)->onSimulateAssemblyRemoving(assembly);
		assembly->removeFromStage(stage);
		assembly->removeFromStage(this);
	}

	// STUB: STUDIO 0x00a4a1b0
	void MechToAssemblyStage::onNoSimulateAssemblyRootRemoving(Assembly* assembly)
	{
		AssemblyStage* stage = static_cast<AssemblyStage*>(getDownstreamWS());
		visitChildAssemblies(assembly, &noSimulateChildRemoving, stage);
		stage->beforeAssemblyRemoving(assembly);
		assembly->removeFromStage(stage);
		assembly->removeFromStage(this);
	}

	// STUB: STUDIO 0x00a4a020
	void MechToAssemblyStage::onFixedAssemblyRemoving(Assembly* assembly)
	{
		AssemblyStage* stage = static_cast<AssemblyStage*>(getDownstreamWS());
		stage->beforeAssemblyRemoving(assembly);
		assembly->removeFromStage(stage);
		assembly->removeFromStage(this);
	}

} // namespace RBX
