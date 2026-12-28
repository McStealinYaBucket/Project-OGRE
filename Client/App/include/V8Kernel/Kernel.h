/* V8Kernel/Kernel.h -- October 2013 (pipeline terminal, 0x30).
   Evidence: C2 0x52A20E (296B: +4 upstream / +8 downstream 0 [terminal] /
     +12 0 / +16 inStepCode false / +20..+32 zero / +36 news 0xB0 KernelData /
     +40/+44 news 0xA01C CodeProfilers + numKernels++) / D2 (batch221b:
     :41 !inStepCode + delete KernelData + profiler deletes + delete +8) /
     getStageType 0x52E950 -> 15 / getKernel 0x52E95A returns this
     (batches 213/218/221b/222).
   Vtable proof (batch225 @0xEED8C0): [2]D1 [3]D0 [4]getStageType
   [5]getKernel -- Kernel : IStage directly (no onEdge slots; [6][7] zero).
   Members +20/+24/+28/+32 (C2 zero, untouched by D2): identity queued
   with the stepper flow (section 123+); modeled as ints.
   Profiler DELTA (StepJoints precedent): binary news 2x CodeProfiler
   ("Kernel Bodies"/"Kernel Connectors"); module absent, always NULL.
   Original file: Client/App/include/V8Kernel/Kernel.h (path inferred) */

#pragma once
#include "V8Tree/Instance.h"

#include "V8Kernel/IStage.h"
#include "decomp.h"
#include "G3D/Vector3.h"
#include "Util/Profiling.h"
#include "boost/scoped_ptr.hpp"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {

	class KernelData;
	class Point;
	class Body;
	class Connector;
	// SIZE 0x30 (World ctor: new(0x30) at 0x00998e2d, then Kernel(IStage*) 0x00831590)
	class Kernel : public IStage
	{
	public:
		Kernel(IStage* upstream);
		virtual ~Kernel();

		// mac: 0x52E950 (10B): KERNEL_STAGE.
		// FUNCTION: PLAYER 0x0082f750
		// FUNCTION: STUDIO 0x009a1d00
		virtual StageType getStageType() const { return KERNEL_STAGE; }
		// mac: 0x52E95A (8B): returns this (terminal).
		// FUNCTION: PLAYER 0x0079f710
		// FUNCTION: STUDIO 0x007748a0
		virtual Kernel* getKernel() { return this; }

		static int numKernels;

		// mac: 0x52A7F4 (batch244: :98 !inStepCode + :60/:61 IndexArray
		// protocol into data->points; removePoint/deletePoint queue with
		// the point-removal body).
		// 2013 (PLAYER 0x008309d0) searches the points for a same-body/offset duplicate first and returns
		// the point kept (the 2013 :98 assert sits after the search loop).
		Point* insertPoint(Point* point);
		// PLAYER 0x00831820 (:146).
		Point* newPointLocal(Body* body, const G3D::Vector3& localPos);
		// PLAYER 0x00832430 (:185): preStep + stepWorld, or preStepThrottled + stepWorldThrottled.
		void step(bool throttling, int numThreads);
		void preStep();				// PLAYER 0x008318e0
		void preStepThrottled();	// PLAYER 0x0082ebc0
		// 0x52Axxx (batch222: :77 root-dt assert + KernelData::insertBody;
		// the +12 max-count maintenance is skipped (binary repurposes
		// Kernel+12 as a counter; ours stays NULL-world, unread -- loud
		// DELTA, queued with the stepper stats).
		void insertBody(Body* body);
		// (batch222: :88 !inStepCode + :90 dt-consistency arms +
		// KernelData::removeBody).
		void removeBody(Body* body);
		// mac: 0x52A9AE (batch249: :110 !inStepCode + fastRemove by index).
		void removePoint(Point* point);
		// (batch244: post-dec equals 1 releases the last owner, then
		// removePoint + delete).
		void deletePoint(Point* point);
		// (batch222: :104 !inStepCode + delegate; returns the kind).
		void insertConnector(Connector* connector);
		// (batch222: :116 !inStepCode + delegate).
		void removeConnector(Connector* connector);
		// 2016 shapes (first-party; stepWorldThrottled validates each
		// realtime connector before solving; EAs queued).
		bool validateConnector(Connector* connector) const;
		bool validateConnectorBody(Body* body) const;
		// mac: 0x52BBDA / 0x52B058 (batch298: kernel stepping loops).
		void stepWorld();
		void stepWorldThrottled();

		// Array-size counters (batch222: direct data->list.size() reads).
		int numFreeFallBodies() const;
		int numRealTimeBodies() const;
		int numJointBodies() const;
		int numContactBodies() const;
		int numLeafBodies() const;
		// Sum of secondPass + realTime + joint + contact (humanoid
		// excluded -- disasm-pinned data offsets +116/+132/+148/+164).
		int numConnectors() const;
		int numJointConnectors() const;

	private:
		int maxBodies;        // +12 (C2 0 after the vptr store; src2016 name)
		bool inStepCode;      // +16 (C2 false; D2 :41 assert).
		int numLastIterations;    // +20 (stepWorld impulse stats).
		int numOfMaxIterations;   // +24 (stepWorld impulse stats).
		float error;              // +28 (stepWorld impulse stats).
		float maxError;           // +32 (stepWorld impulse stats).
		KernelData* data;     // +36 (C2 news 0xB0).
		boost::scoped_ptr<Profiling::CodeProfiler> profilingKernelBodies;		// +40 ("Kernel Bodies")
		boost::scoped_ptr<Profiling::CodeProfiler> profilingKernelConnectors;	// +44 ("Kernel Connectors")

		friend class World;	// World::loadProfilers reads the two profilers
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		bool validateBody(Body* b);
		void stepWorldFunnyPhysics(int worldStepId);
		void stepFunnyPhysics(const Vector3& move);
		void stepFunnyPhysicsBody(Body* b, const Vector3& move);
		Point* searchForDuplicatePoint(Point* tempPoint);
		Point* newPoint(class Body* _body, const Vector3& worldPos);
		void report();
		static void reportMemorySizes();
		float connectorSpringEnergy() const;
		float bodyPotentialEnergy()  const;
		float bodyKineticEnergy()  const;
		float totalEnergy()  const {
			return connectorSpringEnergy() + bodyPotentialEnergy() + bodyKineticEnergy();
			}
		float totalKineticEnergy()  const {
			return connectorSpringEnergy() + bodyKineticEnergy();
			}
		int numBodies() const			{return numFreeFallBodies() + numRealTimeBodies() + numJointBodies() + numContactBodies();}
		int numBodiesMax() const		{return maxBodies;}
		int numPoints()	const;
		int numHumanoidConnectors() const;
		int numRealTimeConnectors() const;
		int numSecondPassConnectors() const;
		int numBuoyancyConnectors() const;
		int numContactConnectors() const;
		inline int numIterations() const {return numLastIterations;}
		inline int numMaxIterations() const {return numOfMaxIterations;}
		inline float getSolverError() const {return error;}
		inline float getMaxSolverError() const {return maxError;}
		int fakeDeceptiveSolverIterations() const;
		int fakeDeceptiveMatrixSize() const;
		void setUsingPGSSolver(bool pgsOn) {
	STUB(0x7d000090);
}
		bool getUsingPGSSolver() const {
	STUB(0x7d00008f);
	return bool();
}
		void dumpLog( bool enable ) {
	STUB(0x7d00008e);
}
	// --- end of 2016 members ---
	};

} // namespace RBX
