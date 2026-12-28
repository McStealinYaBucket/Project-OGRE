/* V8DataModel/Selection.h -- October 2013.
   Layout proven by Selection::Selection 0x0086b070 / 0x0079f000 and ~Selection 0x00869e20 / 0x0079dc50.
   2013 predates the later selectionChangedConnection member: the constructor connects selectionChanged
   and discards the non-scoped connection, keeping the object at 0x90 bytes. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "decomp.h"
#include <map>
#include <vector>

namespace RBX {

	class Selection;

	class SelectionChanged
	{
		friend class Selection;
	public:
		shared_ptr<Instance> const addedItem;
		shared_ptr<Instance> const removedItem;
	private:
		SelectionChanged(shared_ptr<Instance> added, shared_ptr<Instance> removed)
			: addedItem(added), removedItem(removed)
		{
		}
	};

	class RBXInterface ISelectionBase
	{
		friend class Selection;
	private:
		virtual void onSelectionChanged(const SelectionChanged& event) = 0;
	};

	extern const char* const sSelection;

	// SIZE 0x90
	class Selection
		: public DescribedNonCreatable<Selection, Instance, sSelection>
		, public Service
	{
	private:
		copy_on_write_ptr<Instances> selection;             // 0x64
		std::vector<ISelectionBase*> filteredSelections;   // 0x70
		typedef std::map<RBX::Instance*, rbx::signals::connection> Connections;
		Connections connections;                            // 0x7c

	public:
		rbx::signal<void(const SelectionChanged&)> selectionChanged; // 0x88
		rbx::signal<void()> luaSelectionChanged;                     // 0x8c

		Selection();
		~Selection();

		// FUNCTION: PLAYER 0x0070eb00
		// FUNCTION: STUDIO 0x00433740
		size_t size() const { return selection->size(); }

		shared_ptr<Instance> front() const { return selection->size() > 0 ? selection->front() : shared_ptr<Instance>(); }
		shared_ptr<Instance> back() const { return selection->size() > 0 ? selection->back() : shared_ptr<Instance>(); }

		// FUNCTION: PLAYER 0x006d7380
		Instances::const_iterator begin() const { return selection->begin(); }
		// FUNCTION: PLAYER 0x006d73e0
		Instances::const_iterator end() const { return selection->end(); }

		const copy_on_write_ptr<Instances>& getSelection() const { return selection; }
		shared_ptr<const Instances> getSelection2() { return selection.read(); }

		void toggleSelection(Instance* instance);
		void toggleSelection(const shared_ptr<Instance>& instance) { toggleSelection(instance.get()); }
		void addToSelection(Instance* instance);
		void addToSelection(const shared_ptr<Instance>& instance) { addToSelection(instance.get()); }
		void clearSelection();
		void setSelection(Instance* instance);
		void removeFromSelection(Instance* instance);
		void removeFromSelection(const shared_ptr<Instance>& instance) { removeFromSelection(instance.get()); }

		bool isSelected(const Instance* instance) const
		{
			return std::find(selection->begin(), selection->end(), shared_from(instance)) != selection->end();
		}

		void addFilteredSelection(ISelectionBase* fs);
		void removeFilteredSelection(ISelectionBase* fs);

		// vtable+0x70 (Debugable group): Selection's first own virtual.
		virtual void onAncestryChanged(Instance* instance);

	private:
		void raiseAdded(shared_ptr<Instance> instance);
		void raiseRemoved(shared_ptr<Instance> source);
		void connect(Instance* instance);
		void disconnect(Instance* instance);
		void propagateChangeSignalToLua(const RBX::SelectionChanged& event);

	public:
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> get_reflected();
		void set(boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> arg1);
	};

} // namespace RBX
