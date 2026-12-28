/* App/v8datamodel/BillboardGui.cpp -- October 2013 STUB -> adornee chain landed.
   Source of truth: symbolled Mach-O Studio binary (0.126.0.39503), EAs noted per function.
   Self-audit: setAdornee 0x283354 (700B incl. the unwinder coda) and
   getAdorneeDangerous 0x284D16 (56B) landed from raw asm.  DELTAS:
   (1) the raisePropertyDescriptor object in the binary sits at 0xFAFD38 whose
   storage reads as a relocated (unloaded) block in dbq24 -- the landed registers
   the named "Adornee" ref property with the landed RefPropDescriptor machinery
   (method pair per the setAdornee/getAdorneeDangerous mangles; category_Data
   carried from the landed corpus convention, category unread); (2) the
   setAdornee tail call rcx=this+0x60 -> IAdornable::shouldRenderSetDirty
   (0x828E16: *collector(+16) -> recomputeShouldRender) is PARKED -- the
   IAdornable subobject is unported and the call is render-side only;
   (3) C2 0x283B18 member defaults unpoured (render arcs era). */

#include "stdafx.h"

#include "V8DataModel/BillboardGui.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/PartInstance.h"
#include "Util/Object.h"
namespace RBX {
	const char* const sAdornmentGui = "BillboardGui";
}

using namespace RBX;

// "Adornee" ref property: the binary descriptor sits at 0xFAFD38 (raised from
// setAdornee 0x283559); its storage is a relocated block in dbq24 -- landed
// registers the named pair per the mangled method set.  DELTAs: category and
// attribute bits unread.
static Reflection::RefPropDescriptor<BillboardGui, Instance> prop_Adornee(
	"Adornee", category_Data, &BillboardGui::getAdorneeDangerous, &BillboardGui::setAdornee);

// BillboardGui::setRenderFunction 0x283DA0 (34B, mangle
// __ZN3RBX12BillboardGui17setRenderFunctionEN5boost8functionIFvPS0_PNS_5AdornEEEE):
// the by-value boost function body op= into the +0xC4 member (the
// binary's two-step = the GCC sret of an op= job -- the landed direct
// member assign bakes the same observable; the caller's temp-function
// clear() after the call = the GCC temp dtor tail, replaced by the
// natural C++ scope end here).  MSVC spelling note: the out-of-class
// definition sits at file scope, where the global-namespace ::Adorn
// (GfxBase/IAdornable.h:26 tree-convention fwd decl) and RBX::Adorn are
// both visible -- the parameter type is spelled RBX::Adorn to pin the
// class-space board (the mangle's PNS_5Adorn = RBX::Adorn).
void BillboardGui::setRenderFunction(boost::function<void (BillboardGui*, RBX::Adorn*)> renderFunction)
{
	this->renderFunction = renderFunction;
}

// BillboardGui::setAdornee 0x283354 (700B incl. the coda): mangle
// __ZN3RBX12BillboardGui10setAdorneeEPNS_8InstanceE.
//   mac: 0x283369  shared_ptr<Instance>(weak @+240, sp_nothrow) = the OLD adornee
//             lock probe; 0x283393 `cmp old.px, inst; jz ret` -- equal (incl.
//             both-null) returns with NO property raise.
//   mac: 0x28339E-3A3  the null-inst path jumps straight to the generic clear
//             (0x283517): *+240 = NULL + the weak count emptied; the model
//             and part slots are LEFT AS-IS on this path.
//   mac: 0x2833AC-C1  non-null inst: desc = *(shadow +12) = the cached Instance
//             descriptor read (landed getDescriptor()); isA(ModelInstance
//             desc) -> 0x2833D9 arm: shared_from<ModelInstance>(inst) ->
//             *+224 = px, weak_count(+228) op=(shared) -- landed weak
//             operator=(shared_ptr); then +232 px = NULL (0x283426) and the
//             +236 count emptied (0x283440 weak_count op=(empty)) landed
//             adorneePart.reset() (the inlined last-ref destroy dance at
//             mac: 0x283445-14 covers the old part ref).
//   mac: 0x28345F-F7  the Part arm: isA(PartInstance desc) -> shared_from
//             <PartInstance> -> *+232 = px, weak_count(+236) op=(shared);
//             then the +224 px = NULL (0x2834DA) and the +228 count emptied
//             (0x2834F4) -- landed adorneeModel.reset().
//   mac: 0x283517-4D  the generic arm ALWAYS runs (even the null-inst path):
//             shared_from<Instance>(inst) -> *+240 = px, weak_count(+244)
//             op=(shared); release of the arm temporaries is the landed
//             local shared dtor (none of these touch the member pair).
//   mac: 0x283559  raisePropertyChanged(the Adornee PropertyDescriptor);
//   mac: 0x28356E  (this+0x60) -> IAdornable::shouldRenderSetDirty() -- PARKED
//             (see the header DELTAs).
void BillboardGui::setAdornee(Instance* inst)
{
	shared_ptr<Instance> old = adornee.lock();

	if (old.get() == inst)
		return;

	if (inst != NULL)
	{
		if (inst->getDescriptor().isA(ModelInstance::classDescriptor()))
		{
			adorneeModel = shared_from(static_cast<ModelInstance*>(inst));
			adorneePart.reset();
		}
		else if (inst->getDescriptor().isA(PartInstance::classDescriptor()))
		{
			adorneePart = shared_from(static_cast<PartInstance*>(inst));
			adorneeModel.reset();
		}
	}
	// the null-inst path (0x28339E/0x2833A3 jz) skips BOTH probes: only the
	// generic arm below runs; the model and part slots are left as-is.

	adornee = shared_from(inst);

	raisePropertyChanged(prop_Adornee);
}

// BillboardGui::getAdorneeDangerous 0x284D16 (56B): landed inline in the
// header (the shared(weak +240, sp_nothrow) + px-return shape = lock() + .get()).

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "Network/Player.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "Util/UDim.h"
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::PropDescriptor<BillboardGui, G3D::Vector3> prop_studsOffset("StudsOffset", "Data", &BillboardGui::getStudsOffset, &BillboardGui::setStudsOffset);
static Reflection::PropDescriptor<BillboardGui, G3D::Vector3> prop_extentsOffset("ExtentsOffset", "Data", &BillboardGui::getExtentsOffset, &BillboardGui::setExtentsOffset);
static Reflection::PropDescriptor<BillboardGui, G3D::Vector2> prop_sizeOffset("SizeOffset", "Data", &BillboardGui::getSizeOffset, &BillboardGui::setSizeOffset);
static Reflection::PropDescriptor<BillboardGui, RBX::UDim2> prop_Size("Size", "Data", &BillboardGui::getSize, &BillboardGui::setSize);
static Reflection::PropDescriptor<BillboardGui, bool> prop_Enabled("Enabled", "Data", &BillboardGui::getEnabled, &BillboardGui::setEnabled);
static Reflection::PropDescriptor<BillboardGui, bool> prop_Active("Active", "Data", &BillboardGui::getActive, &BillboardGui::setActive);
static Reflection::PropDescriptor<BillboardGui, bool> prop_AlwaysOnTop("AlwaysOnTop", "Data", &BillboardGui::getAlwaysOnTop, &BillboardGui::setAlwaysOnTop);
static Reflection::RefPropDescriptor<BillboardGui, RBX::Instance> prop_LocalPlayerVisible("PlayerToHideFrom", "Data", &BillboardGui::getPlayerToHideFrom, &BillboardGui::setPlayerToHideFrom);

// STUB: PLAYER 0x0090ea30
// STUB: STUDIO 0x00938ef0
G3D::Vector3 BillboardGui::getStudsOffset() const
{
	STUB(0x938ef0);
	return G3D::Vector3();
}

// STUB: PLAYER 0x0090ea40
// STUB: STUDIO 0x00938f00
void BillboardGui::setStudsOffset(G3D::Vector3 value)
{
	STUB(0x938f00);
}

// STUB: PLAYER 0x0090eaa0
// STUB: STUDIO 0x00938f60
G3D::Vector3 BillboardGui::getExtentsOffset() const
{
	STUB(0x938f60);
	return G3D::Vector3();
}

// STUB: PLAYER 0x0090eab0
// STUB: STUDIO 0x00938f70
void BillboardGui::setExtentsOffset(G3D::Vector3 value)
{
	STUB(0x938f70);
}

// STUB: PLAYER 0x0090eb10
// STUB: STUDIO 0x00938fd0
G3D::Vector2 BillboardGui::getSizeOffset() const
{
	STUB(0x938fd0);
	return G3D::Vector2();
}

// STUB: PLAYER 0x0090eb20
// STUB: STUDIO 0x00938fe0
void BillboardGui::setSizeOffset(G3D::Vector2 value)
{
	STUB(0x938fe0);
}

// STUB: PLAYER 0x0090eb70
// STUB: STUDIO 0x00939030
RBX::UDim2 BillboardGui::getSize() const
{
	STUB(0x939030);
	return RBX::UDim2();
}

// STUB: PLAYER 0x0090eba0
// STUB: STUDIO 0x00939060
void BillboardGui::setSize(RBX::UDim2 value)
{
	STUB(0x939060);
}

bool BillboardGui::getEnabled() const
{
	STUB(0x7f000020);
	return bool();
}

// STUB: PLAYER 0x0090e8a0
// STUB: STUDIO 0x00938d20
void BillboardGui::setEnabled(bool value)
{
	STUB(0x938d20);
}

// STUB: PLAYER 0x0090e850
// STUB: STUDIO 0x00938ce0
bool BillboardGui::getActive() const
{
	STUB(0x938ce0);
	return bool();
}

// STUB: PLAYER 0x0090e8d0
// STUB: STUDIO 0x00938d50
void BillboardGui::setActive(bool value)
{
	STUB(0x938d50);
}

// STUB: PLAYER 0x0090ec30
// STUB: STUDIO 0x009390f0
bool BillboardGui::getAlwaysOnTop() const
{
	STUB(0x9390f0);
	return bool();
}

// STUB: PLAYER 0x0090ec40
// STUB: STUDIO 0x00939100
void BillboardGui::setAlwaysOnTop(bool value)
{
	STUB(0x939100);
}

// STUB: PLAYER 0x0090ef10
// STUB: STUDIO 0x009393d0
RBX::Instance* BillboardGui::getPlayerToHideFrom() const
{
	STUB(0x9393d0);
	return NULL;
}

// STUB: PLAYER 0x0090f300
// STUB: STUDIO 0x009397c0
void BillboardGui::setPlayerToHideFrom(RBX::Instance* value)
{
	STUB(0x9397c0);
}
}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX {
}
