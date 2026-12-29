/* BillboardGui.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "V8DataModel/BillboardGui.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Filters.h"
#include "v8world/ContactManager.h"
#include "v8world/World.h"
#include "Gui/AdornBillboarder.h"
#include "V8DataModel/UserInputService.h"
#include "Gui/ViewportBillboarder.h"
#include "V8DataModel/Workspace.h"
//- #include "GfxBase/ViewportBillboarder.h"
#include "GfxBase/AdornBillboarder.h"
//- #include "GfxBase/AdornBillboarder2D.h"
//- #include "GfxBase/AdornSurface.h"
#include "Network/Player.h"
#include "Network/Players.h"
#include "V8DataModel/ModelInstance.h"
#include "Util/Object.h"
#include "decomp.h"
#include "Util/UDim.h"
#include "V8Tree/Instance.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::RefPropDescriptor<BillboardGui, Instance> prop_Adornee(
	"Adornee", category_Data, &BillboardGui::getAdorneeDangerous, &BillboardGui::setAdornee);
static Reflection::PropDescriptor<BillboardGui, G3D::Vector3> prop_studsOffset("StudsOffset", "Data", &BillboardGui::getStudsOffset, &BillboardGui::setStudsOffset);
static Reflection::PropDescriptor<BillboardGui, G3D::Vector3> prop_extentsOffset("ExtentsOffset", "Data", &BillboardGui::getExtentsOffset, &BillboardGui::setExtentsOffset);
static Reflection::PropDescriptor<BillboardGui, G3D::Vector2> prop_sizeOffset("SizeOffset", "Data", &BillboardGui::getSizeOffset, &BillboardGui::setSizeOffset);
static Reflection::PropDescriptor<BillboardGui, RBX::UDim2> prop_Size("Size", "Data", &BillboardGui::getSize, &BillboardGui::setSize);
static Reflection::PropDescriptor<BillboardGui, bool> prop_Enabled("Enabled", "Data", &BillboardGui::getEnabled, &BillboardGui::setEnabled);
static Reflection::PropDescriptor<BillboardGui, bool> prop_Active("Active", "Data", &BillboardGui::getActive, &BillboardGui::setActive);
static Reflection::PropDescriptor<BillboardGui, bool> prop_AlwaysOnTop("AlwaysOnTop", "Data", &BillboardGui::getAlwaysOnTop, &BillboardGui::setAlwaysOnTop);
static Reflection::RefPropDescriptor<BillboardGui, RBX::Instance> prop_LocalPlayerVisible("PlayerToHideFrom", "Data", &BillboardGui::getPlayerToHideFrom, &BillboardGui::setPlayerToHideFrom);
}


namespace RBX {
	const char* const sAdornmentGui = "BillboardGui";

	const float kBillboardGuiPixelsPerStudInVR = 20;

    static bool getBillboardFrame(const Camera* camera, const CoordinateFrame& cameraCFrame, const Vector3& partSize, const CoordinateFrame& partCFrame, const Vector3& partExtentRelativeOffset, const Vector3& partStudsOffset, const Vector2& billboardSizeRelativeOffset, const UDim2& billboardSize, bool vr, CoordinateFrame& result, Rect2D& viewport)
    {
		Extents localExtents = Extents::fromCenterCorner(Vector3(), partSize / 2);
		Extents cameraSpaceExtents = localExtents.toWorldSpace(cameraCFrame.inverse() * partCFrame);

        Vector3 relativeOffsetInCameraSpace = (partExtentRelativeOffset + Vector3::one()) * 0.5f * cameraSpaceExtents.size() + cameraSpaceExtents.min();
        Vector3 billboardCenterInCameraSpace = relativeOffsetInCameraSpace + partStudsOffset;

        Vector3 billboardCenterInWorldSpace = cameraCFrame.pointToWorldSpace(billboardCenterInCameraSpace);
    
        float pixelsPerStud = 1;
        
        if (vr)
        {
			pixelsPerStud = kBillboardGuiPixelsPerStudInVR;
		}
		else
		{
            Vector3 billboardCenterInCameraSpace = camera->project(billboardCenterInWorldSpace);

			if (billboardCenterInCameraSpace.z <= 0 || billboardCenterInCameraSpace.z > 1000)
                return false;

			pixelsPerStud = billboardCenterInCameraSpace.z;
        }

        float studsPerPixel = 1.f / pixelsPerStud;   // undo the perspective effect of finding extents in screenspace.

        //  -1 : to UI coordinates (0,0 upper left, )
        Vector2 billboardSizeInStuds = (billboardSize * Vector2(pixelsPerStud, pixelsPerStud)) * studsPerPixel;
        viewport = Rect2D(billboardSizeInStuds * pixelsPerStud);

        Vector2 UIToCameraSpaceScaler(billboardSizeInStuds / viewport.wh());

        billboardCenterInCameraSpace += Vector3(billboardSizeRelativeOffset * billboardSizeInStuds, 0);

        CoordinateFrame desiredModelView;
        desiredModelView.translation = billboardCenterInCameraSpace - Vector3(billboardSizeInStuds.x * 0.5f, billboardSizeInStuds.y * -0.5f, 0); 
        desiredModelView.rotation.set(UIToCameraSpaceScaler.x, 0,0,0,UIToCameraSpaceScaler.y, 0,0,0, 1);

    	result = cameraCFrame * desiredModelView;
        return true;
    }

	// This is Moeller–Trumbore ray-triangle intersection algorithm, adapted for quads
	// The only difference with quads is the barycentric coordinate boundary check.
	static bool rayQuad(const Vector3& raySource, const Vector3& rayDir, const Vector3& v0, const Vector3& v1, const Vector3& v2, float& t, float& u, float& v)
	{
		Vector3 edge1 = v1 - v0;
		Vector3 edge2 = v2 - v0;
		Vector3 P = rayDir.cross(edge2);

		float det = edge1.dot(P);

		if (det <= 0)
			return false;

		Vector3 T = raySource - v0;
		Vector3 Q = T.cross(edge1);

		t = edge2.dot(Q) / det;
		u = T.dot(P) / det;
		v = rayDir.dot(Q) / det;

		return t >= 0 && u >= 0 && u <= 1 && v >= 0 && v <= 1;
	}
    
    static bool getBillboardHit(Workspace* workspace, const Vector2& pos, const RbxRay& ray, const Vector2& viewport, const CoordinateFrame& projectionFrame, bool alwaysOnTop, Vector2& result)
    {
        Vector3 v0 = projectionFrame.pointToWorldSpace(Vector3(0, 0, 0));
        Vector3 v1 = projectionFrame.pointToWorldSpace(Vector3(0, -viewport.y, 0));
        Vector3 v2 = projectionFrame.pointToWorldSpace(Vector3(viewport.x, 0, 0));
        
        float t, u, v;
		if (!rayQuad(ray.origin(), ray.direction(), v0, v1, v2, t, u, v))
			return false;
        
		result.x = v * viewport.x;
		result.y = u * viewport.y;

        if (alwaysOnTop)
            return true;

        RbxRay searchRay = RbxRay::fromOriginAndDirection(ray.origin(), ray.direction() * 2048);

        FilterInvisibleNonColliding filter; // invisible & non-colliding parts don't block mouse-clicks

        Vector3 hitPoint;
        if (workspace->getWorld()->getContactManager()->getHit(searchRay, NULL, &filter, hitPoint) == NULL)
            return true;
        
        float wt = ray.direction().dot(hitPoint - ray.origin());
        
        return (t < wt);
    }

	// STUB: STUDIO 0x0093a8a0
	BillboardGui::BillboardGui()
		: DescribedCreatable<BillboardGui, GuiLayerCollector, sAdornmentGui>("BillboardGui")
		, alwaysOnTop(false)
		, enabled(true)
		, active(false)
		, visibleAndValid(false)
	{
		viewportBillboarder.reset(new ViewportBillboarder());
	}
	
	void BillboardGui::setRenderFunction(boost::function<void(BillboardGui*, Adorn*)> func) 
	{
	STUB(0x7d00007c);
}

	bool BillboardGui::askSetParent(const Instance* instance) const
	{
		return (Instance::fastDynamicCast<GuiBase2d>(instance) == NULL);
	}

    void BillboardGui::onHeartbeat(const Heartbeat& event)
    {
	STUB(0x7d00007b);
}

	bool BillboardGui::shouldRender3dSortedAdorn() const
	{
		const shared_ptr<Instance> part(getPart());
		if (enabled && part)
			// only render if part is still in DataModel
			return DataModel::get(part.get()) ? true : false;
		else
			return false;
	}

	boost::shared_ptr<Instance> BillboardGui::getPart() const
	{
		boost::shared_ptr<Instance> part = adornee.lock();
		if(!part)
		{
			// if no adornee specified, use parent if it is a partInstance.
			// allows for easy insertion of billboard guis in the world that replicate and show for everyone.
			part = shared_from(const_cast<Instance*>(getParent()));
		}

		return part;
	}

	Vector3 BillboardGui::render3dSortedPosition() const
	{
		boost::shared_ptr<Instance> part = getPart();

        CoordinateFrame cframe;
        Vector3 size;
        calcAdornPlacement(part.get(), cframe, size);

        return cframe.translation;
	}

	void BillboardGui::render3dSortedAdorn(Adorn* adorn)
	{
	STUB(0x7d00007a);
}

	//- GuiResponse BillboardGui::process(const UIEvent& uiEvent)
//- {
//- STUB(0x7d0001ba);
//- }

    bool BillboardGui::canProcessMeAndDescendants() const
    {
        return false;
    }

	// STUB: PLAYER 0x0090f300
// STUB: STUDIO 0x009397c0
void BillboardGui::setPlayerToHideFrom(Instance* value)
	{
		if (value && !fastDynamicCast<RBX::Network::Player>(value))
			throw std::runtime_error("HideFromPlayer can only be of type Player");

		if (playerToHideFrom.lock().get() != value)
		{
			playerToHideFrom = shared_from(value);
			raisePropertyChanged(prop_LocalPlayerVisible);
			shouldRenderSetDirty();
		}
	}

	// STUB: PLAYER 0x0090e8a0
// STUB: STUDIO 0x00938d20
void BillboardGui::setEnabled(bool value)
	{
		if (enabled != value)
		{
			enabled = value;
			raisePropertyChanged(prop_Enabled);
			shouldRenderSetDirty();
		}
	}

	// STUB: PLAYER 0x0090e8d0
// STUB: STUDIO 0x00938d50
void BillboardGui::setActive(bool value)
	{
		if (active != value)
		{
			active = value;
			raisePropertyChanged(prop_Active);
		}
	}

	void BillboardGui::setAdornee(Instance* value)
	{
	STUB(0x7d000078);
}

	// FUNCTION: PLAYER 0x0090e900
	// FUNCTION: STUDIO 0x00938d80
	void BillboardGui::onAncestorChanged(const AncestorChanged& uiEvent)
	{
		Super::onAncestorChanged(uiEvent);
		shouldRenderSetDirty();
	}

	// STUB: PLAYER 0x0090ea30
// STUB: STUDIO 0x00938ef0
const Vector3& BillboardGui::getStudsOffset() const 
	{ 
		return partStudsOffset;
	}

	// STUB: PLAYER 0x0090ea40
// STUB: STUDIO 0x00938f00
void BillboardGui::setStudsOffset(const Vector3& value)
	{
		if (partStudsOffset != value)
        {
			partStudsOffset = value;
			raisePropertyChanged(prop_studsOffset);
		}
	}

	// STUB: PLAYER 0x0090eaa0
// STUB: STUDIO 0x00938f60
const Vector3& BillboardGui::getExtentsOffset() const 
	{ 
		return partExtentRelativeOffset;
	}

	// STUB: PLAYER 0x0090eab0
// STUB: STUDIO 0x00938f70
void BillboardGui::setExtentsOffset(const Vector3& value)
	{
		if (partExtentRelativeOffset != value)
        {
			partExtentRelativeOffset = value;
			raisePropertyChanged(prop_extentsOffset);
		}
	}

	// STUB: PLAYER 0x0090eb10
// STUB: STUDIO 0x00938fd0
const Vector2& BillboardGui::getSizeOffset() const 
	{ 
		return billboardSizeRelativeOffset;
	}

	// STUB: PLAYER 0x0090eb20
// STUB: STUDIO 0x00938fe0
void BillboardGui::setSizeOffset(const Vector2& value)
	{
		if (billboardSizeRelativeOffset != value)
        {
			billboardSizeRelativeOffset = value;
			raisePropertyChanged(prop_sizeOffset);
		}
	}

	// STUB: PLAYER 0x0090eb70
// STUB: STUDIO 0x00939030
UDim2 BillboardGui::getSize() const 
	{ 
		return billboardSize;
	}

	// STUB: PLAYER 0x0090eba0
// STUB: STUDIO 0x00939060
void BillboardGui::setSize(UDim2 value)
	{
		if (billboardSize != value)
        {
			billboardSize = value;
			raisePropertyChanged(prop_Size);
		}
	}

	// STUB: PLAYER 0x0090ec30
// STUB: STUDIO 0x009390f0
bool BillboardGui::getAlwaysOnTop() const 
	{ 
		return alwaysOnTop;
	}

	// STUB: PLAYER 0x0090ec40
// STUB: STUDIO 0x00939100
void BillboardGui::setAlwaysOnTop(bool value)
	{
		if (alwaysOnTop != value)
        {
			alwaysOnTop = value;
			raisePropertyChanged(prop_AlwaysOnTop);
		}
	}

    void BillboardGui::calcAdornPlacement(Instance* part, CoordinateFrame& cframe, Vector3& size) const
    {
        if (PartInstance* thePart = fastDynamicCast<PartInstance>(part))
        {
            cframe = thePart->calcRenderingCoordinateFrame();
            size = thePart->getPartSizeXml();
        }
        else if (ModelInstance* theModel = fastDynamicCast<ModelInstance>(part) )
        {
            cframe = theModel->calculateModelCFrame();
            size = theModel->calculateModelSize();
        }
        else
        {
            cframe = CoordinateFrame();
		    size = Vector3(0, 0, 0);
        }
    }
}

// Ours only (not in the 2016 file)
namespace RBX {
//- bool BillboardGui::getEnabled() const
//- {
//- STUB(0x7f000020);
//- return bool();
//- }

// STUB: PLAYER 0x0090e850
// STUB: STUDIO 0x00938ce0
//- bool BillboardGui::getActive() const
//- {
//- STUB(0x938ce0);
//- return bool();
//- }

// STUB: PLAYER 0x0090ef10
// STUB: STUDIO 0x009393d0
//- RBX::Instance* BillboardGui::getPlayerToHideFrom() const
//- {
//- STUB(0x9393d0);
//- return NULL;
//- }
}
