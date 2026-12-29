/* BillboardGui.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "Util/G3DCore.h"
#include "Util/HeartbeatInstance.h"
#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

#include "V8DataModel/GuiBase2d.h"
#include "decomp.h"
#include "Util/UDim.h"
#include "util/SteppedInstance.h"
#include "V8DataModel/GuiLayerCollector.h"
#include "V8DataModel/ModelInstance.h"
#include "V8DataModel/PartInstance.h"

namespace RBX {
	class PartInstance;
	class ViewportBillboarder;

	extern const char* const sAdornmentGui;
	
	//A core window on which other windows are created
	//Ugh: this component is also a "PartAdornment", but we can't easily derive from both Adornment and GuiBase2d, resolve later.
	class BillboardGui
        : public DescribedCreatable<BillboardGui, GuiLayerCollector, sAdornmentGui>
        , public HeartbeatInstance
	{
	private:
		typedef DescribedCreatable<BillboardGui, GuiLayerCollector, sAdornmentGui> Super;
		std::auto_ptr<ViewportBillboarder> viewportBillboarder;
	public:
		BillboardGui();

		/////////////////////////////////////////////////////////////
		// Instance
		//
		/*override*/ bool askSetParent(const Instance* instance) const;

		/*override*/ bool processMeAndDescendants() const {return false;}

		const Instance*		getAdornee() const				{ return adornee.lock().get(); }
		Instance*			getAdornee()					{ return adornee.lock().get(); }
		void				setAdornee(Instance* value);
		Instance*			getAdorneeDangerous() const		{ return adornee.lock().get(); }

		const Vector3& getStudsOffset() const;
		void setStudsOffset(const Vector3& value);

		const Vector3& getExtentsOffset() const;
		void setExtentsOffset(const Vector3& value);

		const Vector2& getSizeOffset() const;
		void setSizeOffset(const Vector2& value);

		UDim2 getSize() const;
		void setSize(UDim2 value);

		bool getAlwaysOnTop() const;
		void setAlwaysOnTop(bool value);
		
		bool getActive() const { return active; }
		void setActive(bool value);

		bool getEnabled() const { return enabled; }
		void setEnabled(bool value);
		
		void setRenderFunction(boost::function<void(BillboardGui*, Adorn*)> func);

		Instance* getPlayerToHideFrom() const {
	STUB(0x7d000003);
	return 0;
}
		void setPlayerToHideFrom(Instance* value);
	private:
		boost::shared_ptr<Instance> getPart() const;


        // reflected state
        Vector3 partExtentRelativeOffset;
        Vector3 partStudsOffset;
        Vector2 billboardSizeRelativeOffset;
        UDim2 billboardSize;
        
        bool alwaysOnTop;
		bool enabled;
		bool active;
        
        // dynamic state
        bool visibleAndValid;
	public:
        const Rect2D& getViewport() const { return viewport; }
	private:
        Rect2D viewport;
        
        // reflected state
		boost::weak_ptr<Instance> adornee;

		////////////////////////////////////////////////////////////////////////////////////
		// 
		// Instance
		/*override*/ void onAncestorChanged(const AncestorChanged& uiEvent);
		/*override*/ void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider) {
			Super::onServiceProvider(oldProvider, newProvider);
            onServiceProviderHeartbeatInstance(oldProvider, newProvider);
		}

		////////////////////////////////////////////////////////////////////////////////////
		// 
		// IAdornable
		/*override*/ bool shouldRender3dSortedAdorn() const;
		/*override*/ void render3dSortedAdorn(Adorn* adorn);
		/*override*/ Vector3 render3dSortedPosition() const;
		/*override*/ bool isVisible(const Rect2D& rect) const { return true; }

		////////////////////////////////////////////////////////////////////////////////////
		// 
		// GuiTarget
		/*override*/ bool canProcessMeAndDescendants() const;
		//- /*override*/ GuiResponse process(const UIEvent& uiEvent);
		
        // IStepped
		virtual void onHeartbeat(const Heartbeat& event);

        void calcAdornPlacement(Instance* part, CoordinateFrame& cframe, Vector3& size) const;

	private:
		boost::weak_ptr<Instance> playerToHideFrom;
	};
}

// Template copies 2013 emitted for this class (kept from the earlier waves).
// clang-format off
// TEMPLATE: PLAYER 0x0090e920
// ??1?$FactoryProduct@VBillboardGui@RBX@@VGuiLayerCollector@2@$E?sAdornmentGui@2@3QBDBVInstance@2@@RBX@@MAE@XZ
// TEMPLATE: PLAYER 0x0090ecd0
// ??$getset@P8BillboardGui@RBX@@BEPAVInstance@2@XZP812@AEXPAV32@@Z@?$PropDescriptor@VBillboardGui@RBX@@PAVInstance@2@@Reflection@RBX@@SA?AV?$auto_ptr@VGetSet@?$TypedPropertyDescriptor@PAVInstance@RBX@@@Reflection@RBX@@@std@@P8BillboardGui@2@BEPAVInstance@2@XZP852@AEXPAV62@@Z@Z
// clang-format on
