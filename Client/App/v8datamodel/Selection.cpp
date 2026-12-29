/* App/v8datamodel/Selection.cpp -- October 2013; no later instanceCanLiveInSelection checks. */
#include "stdafx.h"
#include "V8DataModel/Selection.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/DataModel.h"
#include "decomp.h"

// Descriptors read from the 2013 initializers
namespace RBX {
static Reflection::EventDesc<Selection, void()> event_SelectionChanged(&Selection::luaSelectionChanged, "SelectionChanged", Security::None);
}
namespace RBX { const char* const sSelection = "Selection"; }
using namespace RBX;
REFLECTION_BEGIN(); REFLECTION_END();
namespace RBX { RBX_REGISTER_CLASS(RBX::Selection); }
namespace RBX {

// FUNCTION: PLAYER 0x0086b070
// FUNCTION: STUDIO 0x0079f000
Selection::Selection()
	: selection(Instances())
{
	setName("Selection");
	selectionChanged.connect(boost::bind(&Selection::propagateChangeSignalToLua, this, _1));
}
// STUB: PLAYER 0x00869e20
// STUB: STUDIO 0x0079dc50
Selection::~Selection()
{
	RBXASSERT(size()==0);
	RBXASSERT(connections.empty());
}

// FUNCTION: PLAYER 0x00869b60
// FUNCTION: STUDIO 0x0079d990
void Selection::connect(Instance* instance)
{
	RBXASSERT_SLOW(connections.find(instance) == connections.end());
	connections[instance] = instance->ancestryChangedSignal.connect(boost::bind(&Selection::onAncestryChanged, this, instance));
}

// STUB: PLAYER 0x00868d20
// STUB: STUDIO 0x0079d1b0
void Selection::disconnect(Instance* instance) {
	// The map owns one ancestry connection per selected instance.
	// erase() follows disconnect(), matching the 2013 call order.
	// Its assert belongs on Selection.cpp:42 in both targets.
	RBXASSERT(connections.find(instance)!=connections.end());
	Connections::iterator iter = connections.find(instance); iter->second.disconnect(); connections.erase(iter);
}

// FUNCTION: PLAYER 0x00869c00
// FUNCTION: STUDIO 0x0079da30
void Selection::propagateChangeSignalToLua(const RBX::SelectionChanged& event) { luaSelectionChanged(); }

// STUB: PLAYER 0x00869ff0
// STUB: STUDIO 0x0079de20
void Selection::toggleSelection(Instance* instance)
{
	RBXASSERT(DataModel::get(this)->write_requested);
	shared_ptr<Instance> shared = shared_from(instance);

	shared_ptr<Instances> sel = selection.write();
	Instances::iterator it = std::find(sel->begin(), sel->end(), shared);
	if (it == sel->end())
	{
		sel->push_back(shared);
		connect(instance);
		raiseAdded(shared);
	}
	else
	{
		sel->erase(it);
		disconnect(instance);
		raiseRemoved(shared);
	}
}
// STUB: PLAYER 0x0086a1d0
// STUB: STUDIO 0x0079e000
void Selection::addToSelection(Instance* instance) {
	RBXASSERT(!DataModel::get(this) || DataModel::get(this)->write_requested);
	shared_ptr<Instance> shared = shared_from(instance);

	RBXASSERT(instance!=NULL);
	shared_ptr<Instances> sel = selection.write();
	Instances::const_iterator it = std::find(sel->begin(), sel->end(), shared);
	if (it == sel->end())
	{
		sel->push_back(shared);
		connect(shared.get());
		raiseAdded(shared);
	} }
// STUB: PLAYER 0x0086a3c0
// STUB: STUDIO 0x0079e1f0
void Selection::clearSelection() {
	RBXASSERT(!DataModel::get(this) || DataModel::get(this)->write_requested);
	while (selection->size() > 0)
	{
		shared_ptr<Instance> instance = selection->back();
		selection.write()->pop_back();
		disconnect(instance.get());
		raiseRemoved(instance);
	}
}

void Selection::addFilteredSelection(ISelectionBase* fs) { filteredSelections.push_back(fs); }

void Selection::removeFilteredSelection(ISelectionBase* fs)
{
	filteredSelections.erase(std::find(filteredSelections.begin(), filteredSelections.end(), fs));
}
// FUNCTION: PLAYER 0x00869c10
// FUNCTION: STUDIO 0x0079da40
void Selection::raiseAdded(shared_ptr<Instance> instance)
{
	SelectionChanged event(instance, shared_ptr<Instance>());
	for (std::vector<ISelectionBase*>::iterator iter = filteredSelections.begin(); iter != filteredSelections.end(); ++iter)
		(*iter)->onSelectionChanged(event);
	selectionChanged(boost::cref(event));
}

// FUNCTION: PLAYER 0x00869d10
// FUNCTION: STUDIO 0x0079db40
void Selection::raiseRemoved(shared_ptr<Instance> source)
{
	SelectionChanged event(shared_ptr<Instance>(), source);
	for (std::vector<ISelectionBase*>::iterator iter = filteredSelections.begin(); iter != filteredSelections.end(); ++iter)
		(*iter)->onSelectionChanged(event);
	selectionChanged(boost::cref(event));
}

// STUB: PLAYER 0x0086a5c0
// STUB: STUDIO 0x0079e3f0
void Selection::setSelection(Instance* instance)
{
	RBXASSERT(DataModel::get(this)->write_requested);
	shared_ptr<Instance> inst = shared_from(instance);

	while (selection->size() > 0)
	{
		shared_ptr<Instance> item = selection->back();
		if (item == inst)
		{
			if (selection->size() == 1)
				return;

			shared_ptr<Instances> sel = selection.write();
			sel->back() = sel->front();
			sel->front() = item;
		}
		else
		{
			selection.write()->pop_back();
			disconnect(item.get());
			raiseRemoved(item);
		}
	}

	if (inst)
	{
		selection.write()->push_back(inst);
		connect(inst.get());
		raiseAdded(inst);
	}
}

// setSelection intentionally takes a fresh write() for each removal:
// raiseRemoved() may run arbitrary signal handlers and change the vector.
// The selected item is moved to the front when it already exists.
// If it is the only selected item, the function returns immediately.
// Otherwise every other item is removed and notified in reverse order.
// A null input simply empties the selection and fires no add notification.
// A non-null input is appended after the removals, connected, and raised.
// Unlike the later source, 2013 performs no instanceCanLiveInSelection
// check here or in toggleSelection/addToSelection.  The direct 2013
// call sequence at 0x0086a5c0 confirms the final `if (inst)` has no
// additional root-ancestor predicate.  These thirteen comment lines
// also preserve the original removeFromSelection assert positions
// at lines 178 and 179 without using #line directives.
// STUB: PLAYER 0x0086aa30
// STUB: STUDIO 0x0079e860
void Selection::removeFromSelection(Instance* instance)
{
	RBXASSERT(!DataModel::get(this) || DataModel::get(this)->write_requested);
	RBXASSERT(instance!=NULL);

	shared_ptr<Instances> sel = selection.write();
	Instances::iterator iter = std::find(sel->begin(), sel->end(), shared_from(instance));
	if (iter != sel->end())
	{
		shared_ptr<Instance> nonConst = *iter;
		sel->erase(iter);
		disconnect(instance);
		raiseRemoved(nonConst);
	}
}

// FUNCTION: PLAYER 0x0086adb0
// FUNCTION: STUDIO 0x0079ebe0
void Selection::onAncestryChanged(Instance* instance)
{
	if (instance->getRootAncestor() != getRootAncestor())
		removeFromSelection(instance);
}

} // namespace RBX

DECOMP_SIZE_ASSERT(RBX::Selection, 0x90);

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8Tree/Instance.h"
namespace RBX {
static Reflection::BoundFuncDesc<Selection, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_getSelection(&Selection::get_reflected, "Get", Security::LocalUser);
static Reflection::BoundFuncDesc<Selection, void(boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>)> func_setSelection(&Selection::set, "Set", "selection", Security::LocalUser);

boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> Selection::get_reflected()
{
	STUB(0x7f0000bf);
	return boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>();
}

// STUB: PLAYER 0x0086afd0
// STUB: STUDIO 0x0079ef60
void Selection::set(boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> arg1)
{
	clearSelection();
	for (std::vector<boost::shared_ptr<RBX::Instance> >::const_iterator i = arg1->begin(); i != arg1->end(); ++i)
		addToSelection(i->get());
}
}


// Joins the generic Selection of the new provider and takes over what is selected there.
namespace RBX {
template<class C>
void FilteredSelection<C>::onAncestorChanged(const AncestorChanged& event)
{
	Super::onAncestorChanged(event);

	Selection* selection = event.newParent ? ServiceProvider::create<Selection>(event.newParent) : NULL;
	if (selection == rootSelection.get())
		return;

	if (rootSelection)
		rootSelection->removeFilteredSelection(this);
	filteredSelection.clear();
	rootSelection = shared_from(selection);
	if (rootSelection)
		rootSelection->addFilteredSelection(this);
}

template class FilteredSelection<Instance>;
template class FilteredSelection<PVInstance>;
template class FilteredSelection<PartInstance>;
}
