/* Explosion.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */
#include "stdafx.h"

#include "V8DataModel/Explosion.h"
#include "V8DataModel/PVInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/ForceField.h"
#include "FastLog.h"
LOGGROUP(ISteppedLifetime)
#include "V8World/World.h"
#include "V8World/ContactManager.h"
#include "V8Tree/Service.h"
#include "V8Kernel/Constants.h"
#include "V8Kernel/Body.h"
//- #include "AppDraw/DrawPrimitives.h"
#include "Gui/Adorn.h"
#include "V8DataModel/TimerService.h"

#include "V8DataModel/MegaCluster.h" // for terrain damage
#include "Humanoid/Humanoid.h"
#include "reflection/enumconverter.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::PropDescriptor<Explosion, float> propBlastRadius("BlastRadius", "Data", &Explosion::getBlastRadius, &Explosion::setBlastRadius);
Reflection::BoundProp<float> Explosion::propBlastPressure("BlastPressure", "Data", &Explosion::blastPressure);
static Reflection::BoundProp<G3D::Vector3> propPosition("Position", "Data", &Explosion::position);
static Reflection::EnumPropDescriptor<Explosion, RBX::Explosion::ExplosionType> prop_ExplosionType("ExplosionType", "Data", &Explosion::getExplosionType, &Explosion::setExplosionType);
static Reflection::EventDesc<Explosion, void (boost::shared_ptr<RBX::Instance>, float)> event_Hit(&Explosion::hitSignal, "Hit", "part", "distance", Security::None);
}



namespace RBX {

const char* const sExplosion = "Explosion";


namespace Reflection {
	// FUNCTION: PLAYER 0x0091aa00
// FUNCTION: STUDIO 0x007f4170
template<>
EnumDesc<Explosion::ExplosionType>::EnumDesc()
	: EnumDescriptor("ExplosionType", typeid(Explosion::ExplosionType))
{
	addPair(Explosion::NO_EFFECT, "NoCraters");
	addPair(Explosion::NO_DEBRIS, "Craters");
	addPair(Explosion::WITH_DEBRIS, "CratersAndDebris");
}
}


// STUB: STUDIO 0x007f5b00
Explosion::Explosion()
	: position(Vector3::zero())
	, blastRadius(4.0f)
	, blastPressure(500000.0f)
	, explosionType(1)
{
	setName("Explosion");
	FASTLOG1(FLog::ISteppedLifetime, "Explosion created - %p", this);
}

// STUB: PLAYER 0x0091ad30
// STUB: STUDIO 0x007f44a0
Explosion::~Explosion()
{
	FASTLOG1(FLog::ISteppedLifetime, "Explosion destroyed - %p", this);
}

float Explosion::visualRadius() const			{return blastRadius;}

float Explosion::killRadius() const				{return 0.0f;}

float Explosion::blastMaxObjectRadius() const	{return blastRadius * 2.0f;}

float Explosion::killMaxObjectRadius() const	{return blastRadius;}

// FUNCTION: PLAYER 0x00919240
// FUNCTION: STUDIO 0x007f2900
void Explosion::setExplosionType(RBX::Explosion::ExplosionType value)
{
	if (explosionType != value)
	{
		explosionType = value;
		raisePropertyChanged(prop_ExplosionType);
	}
}

// FUNCTION: PLAYER 0x00919270
// FUNCTION: STUDIO 0x007f2930
void Explosion::setBlastRadius(float _blastRadius)
{
	float _set = G3D::clamp(_blastRadius, 0.0f, 100.0f);
	if (blastRadius != _set) {
		blastRadius = _set;
		raisePropertyChanged(propBlastRadius);
	}
}

void Explosion::setDestroyJoints(float _destroyJointRadiusPercent)
{
	STUB(0x7d00008e);
}

void Explosion::signalBlast(const std::vector<shared_ptr<PartInstance> >& parts)
{
	if (!hitSignal.empty()) {
		for (size_t i = 0; i < parts.size(); ++i) {
			Primitive* p = parts[i]->getPartPrimitive();
			if (p->getRadius() < blastMaxObjectRadius()) {
				const Vector3 delta(p->getCoordinateFrame().translation - position);
				hitSignal(parts[i], delta.magnitude());
			}
		}
	}
}

// STUB: PLAYER 0x00919460
void Explosion::doBlast(MegaClusterInstance* terrain, const std::vector<shared_ptr<PartInstance> >& parts)
{
	STUB(0x7d00008d);
}

void Explosion::doKill()
{
	if (this->killRadius() > 0.0f) {
		World* world = Workspace::getWorldIfInWorkspace(this);
		if (world)
		{
			G3D::Array<Primitive*> primitives;
			world->getContactManager()->getPrimitivesTouchingExtents(
											Extents::fromCenterRadius(position, killRadius()),
											NULL, 0,
											primitives);

			for (int i = 0; i < primitives.size(); ++i) {
				Primitive* p = primitives[i];
				if (p->getRadius() < killMaxObjectRadius()) {
					PartInstance* part = PartInstance::fromPrimitive(p);

					if (!ForceField::partInForceField(part)) {
						part->setParent(NULL);
					}
				}
			}
		}
	}
}

bool Explosion::askSetParent(const Instance* instance) const
{
	// Explosion can be a child anything
	return true;
}



// STUB: PLAYER 0x0091bde0
// STUB: STUDIO 0x007f5550
void Explosion::onStepped(const Stepped& event)
{

	if (blastRadius>0) {
		World* world = Workspace::getWorldIfInWorkspace(this);
		// Make sure the Explosion is still in the world
		if (world)
		{
			Extents blastExtents = Extents::fromCenterRadius(position, blastRadius);

			G3D::Array<Primitive*> primitives;
			world->getContactManager()->getPrimitivesTouchingExtents(blastExtents, NULL, 0, primitives);
			std::vector<shared_ptr<PartInstance> > parts;
			PartInstance::primitivesToParts(primitives, parts);

			signalBlast(parts);

			Workspace* myWorkspace = Workspace::getWorkspaceIfInWorkspace(this);

			MegaClusterInstance* terrainInstance = (MegaClusterInstance*)(myWorkspace->getTerrain());
			doBlast(terrainInstance, parts);
		}
	}

	doKill();

	// Remove myself from the world after a little while (need to wait to ensure explosion is drawn!)
	float lifeTime = 1.0f;
    
	if (blastRadius >= 1.0f)
		lifeTime -= (1.0f / blastRadius);

	TimerService* ts = ServiceProvider::create<TimerService>(this);
	if (ts)
		ts->delay(boost::bind(&Instance::setParent, shared_from(this), (Instance*)NULL), lifeTime);	
	else
		setParent(NULL);
}

void Explosion::render3dAdorn(Adorn* adorn) 
{
	adorn->setObjectToWorldMatrix(position);
	adorn->explosion(Sphere(Vector3::zero(), visualRadius()));
}


} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
//- float Explosion::getBlastRadius() const
//- {
//- STUB(0x7d00008a);
//- }

//- RBX::Explosion::ExplosionType Explosion::getExplosionType() const
//- {
//- STUB(0x7d000089);
//- }
}

#include "reflection/EnumConverter.h"
namespace RBX { namespace Reflection {

template<> EnumRegistrar<Explosion::ExplosionType> EnumRegistrar<Explosion::ExplosionType>::registrar(0);
template<> TypeRegistrar<Explosion::ExplosionType> TypeRegistrar<Explosion::ExplosionType>::registrar(0);
} }
