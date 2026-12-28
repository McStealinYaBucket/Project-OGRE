/* App/v8datamodel/JointInstance.cpp -- October 2013 (Joint* ctor only;
   the class is otherwise still a minimal shell -- see the header). */

#include "stdafx.h"

#include "V8DataModel/JointInstance.h"
#include "V8World/Joint.h"

namespace RBX {
	const char* const sJointInstance = "JointInstance";

	// mac: 0x40CE04.  Load-bearing prefix only (see header): store +132 and wire
	// the backref.  The part snapshots (+116/+124) are lifetime management
	// for DataModel-owned parts; harness parts are shared_ptr-held by the
	// test itself, so nothing dangles.
	// STUB: PLAYER 0x007fccd0
	// STUB: STUDIO 0x007a2e30
	JointInstance::JointInstance(Joint* joint)
		: joint(joint)
	{
		if (joint != NULL)
			joint->setJointOwner(this);
	}

	// mac: 0x40D3B2 / 0x40D3E8.
	shared_ptr<PartInstance> JointInstance::getPart0()
	{
		return weakPart0.lock();
	}
	shared_ptr<PartInstance> JointInstance::getPart1()
	{
		return weakPart1.lock();
	}

	// mac: 0x40C86C.
	shared_ptr<PartInstance> JointInstance::getPart0Dangerous() const
	{
		return weakPart0.lock();
	}

	// mac: 0x40CAE8 / 0x40CB42.
	const G3D::CoordinateFrame& JointInstance::getC0() const
	{
		return joint->getJointCoord0();
	}
	const G3D::CoordinateFrame& JointInstance::getC1() const
	{
		return joint->getJointCoord1();
	}
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/PartInstance.h"
namespace RBX {
// TODO: 2013 also binds (getter returns shared_ptr, which our getValue cannot convert): static Reflection::RefPropDescriptor<JointInstance, RBX::PartInstance> prop_Part0("Part0", "Data", &JointInstance::getPart0, &JointInstance::setPart0);
// TODO: 2013 also binds (getter returns shared_ptr, which our getValue cannot convert): static Reflection::RefPropDescriptor<JointInstance, RBX::PartInstance> prop_Part1("Part1", "Data", &JointInstance::getPart1, &JointInstance::setPart1);
// TODO: 2013 also binds (getter returns shared_ptr, which our getValue cannot convert): static Reflection::RefPropDescriptor<JointInstance, RBX::PartInstance> prop_part1("part1", "Data", &JointInstance::getPart1, &JointInstance::setPart1, Reflection::PropertyDescriptor::Attributes::deprecated(prop_Part1, Reflection::PropertyDescriptor::HIDDEN_SCRIPTING));
static Reflection::PropDescriptor<JointInstance, G3D::CoordinateFrame> prop_C0("C0", "Data", &JointInstance::getC0, &JointInstance::setC0);
static Reflection::PropDescriptor<JointInstance, G3D::CoordinateFrame> prop_C1("C1", "Data", &JointInstance::getC1, &JointInstance::setC1);

// STUB: PLAYER 0x007fc2c0
// STUB: STUDIO 0x007a23b0
void JointInstance::setPart0(RBX::PartInstance* value)
{
	STUB(0x7a23b0);
}

void JointInstance::setPart1(RBX::PartInstance* value)
{
	STUB(0x7f00004d);
}

// STUB: PLAYER 0x007faa00
// STUB: STUDIO 0x007a0710
void JointInstance::setC0(G3D::CoordinateFrame value)
{
	STUB(0x7a0710);
}

// STUB: PLAYER 0x007faa40
// STUB: STUDIO 0x007a0750
void JointInstance::setC1(G3D::CoordinateFrame value)
{
	STUB(0x7a0750);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {






}
