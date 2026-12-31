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
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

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
		// STUB: STUDIO 0x00433740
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
		void setSelection(shared_ptr<const Instances> instances)
		{
			clearSelection();
			if (instances)
				for (Instances::const_iterator it = instances->begin(); it != instances->end(); ++it)
					addToSelection(it->get());
		}
		// FUNCTION: STUDIO 0x0042acd0
		template<class Iterator>
		void setSelection(Iterator begin, Iterator end)
		{
			clearSelection();
			for (; begin != end; ++begin)
				addToSelection(begin->get());
		}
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
	public:	// --- 2016 members 2013 code calls (wave 25; no data, no new virtual slots) ---
		bool instanceCanLiveInSelection(Instance* instance);
	// --- end of 2016 members ---
	};


	// 2016 text (wave 25)
	extern const char* const sFilteredSelection;
	template<class C>
	class FilteredSelection
		: public NonFactoryProduct<Instance,sFilteredSelection>
		// TODO: Add a notifier?
		, public Service
		, public ISelectionBase
	{
	private:
		typedef NonFactoryProduct<Instance,sFilteredSelection> Super;

	public:
		typedef std::vector<C*> CollectionType;
	private:
		shared_ptr<Selection> rootSelection;
		CollectionType filteredSelection;
	public:
		FilteredSelection() {
			setName("FilteredSelection");
		}
		~FilteredSelection() {
			if (rootSelection!=NULL)
				rootSelection->removeFilteredSelection(this);
		}

		// Returns the generic Selection service
		Selection* getSelection() {
			RBXASSERT(rootSelection!=NULL);
			return rootSelection.get();
		}

		const CollectionType& items() const { return filteredSelection; }
		inline size_t size() const { return filteredSelection.size(); }
		inline C* front() { return size()>0 ? filteredSelection.front() : NULL; }
		inline const C* front() const { return size()>0 ? filteredSelection.front() : NULL; }
		inline C* back() { return size()>0 ? filteredSelection.back() : NULL; }
		inline const C* back() const { return size()>0 ? filteredSelection.back() : NULL; }

		typename CollectionType::const_iterator begin() const { return filteredSelection.begin(); }
		typename CollectionType::const_iterator end() const { return filteredSelection.end(); }

		template<class _Fn1>
		inline void for_each(_Fn1 _Func) {
			std::for_each(filteredSelection.begin(), filteredSelection.end(), _Func);
		}

		template<class _Pr> 
		inline C* find_if(_Pr _Pred) {
			typename CollectionType::iterator iter = std::find_if(filteredSelection.begin(), filteredSelection.end(), _Pred);
			if (iter!=end())
				return *iter;
			else
				return NULL;
		}

		
		// These convenience functions pass through to the generic Selection. This means
		// that functions like "clearSelection" clears EVERYTHING, even selected
		// items that are not of type C
		void clearSelection()
		{
			getSelection()->clearSelection();
		}
		template<class _InIt>
		void addToSelection(_InIt _First, _InIt _Last)
		{
			getSelection()->addToSelection(_First, _Last);
		}
		template<class _InIt>
		void removeFromSelection(_InIt _First, _InIt _Last)
		{
			getSelection()->removeFromSelection(_First, _Last);
		}
		void addToSelection(C* c)
		{
			getSelection()->addToSelection(c);
		}
		void setSelection(C* c)
		{
			getSelection()->setSelection(c);
		}

		template<class _InIt>
		void setSelection(_InIt _First, _InIt _Last)
		{
			getSelection()->setSelection(_First, _Last);
		}

		
	protected:
		/*override*/ virtual void onAncestorChanged(const AncestorChanged& event);
		/*implement*/ virtual void onSelectionChanged(const SelectionChanged& event)
		{
			// If an item was added to the selection, add it to ours if it is of the right type
			C* c = dynamic_cast<C*>(event.addedItem.get());
			if (c!=NULL)
				filteredSelection.push_back(c);

			// If an item was removed from the selection, remove it from ours
			if (event.removedItem!=NULL)
			{
				typename CollectionType::iterator it = std::find( filteredSelection.begin(), filteredSelection.end(), event.removedItem.get() );
				if (it != filteredSelection.end())
					filteredSelection.erase(it);
			}

		}

	};

	template<class C>
	void FilteredSelection<C>::onAncestorChanged(const AncestorChanged& event)
	{
		Super::onAncestorChanged(event);

		if (!rootSelection)
		{
			rootSelection = shared_from(ServiceProvider::create<Selection>(event.newParent));
			if (rootSelection)
			{
				for (Instances::const_iterator it = rootSelection->begin(); it != rootSelection->end(); ++it)
				{
					if (C* c = dynamic_cast<C*>(it->get()))
						filteredSelection.push_back(c);
				}
				rootSelection->addFilteredSelection(this);
			}
		}
	}

} // namespace RBX
