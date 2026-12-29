/* GfxBase/ViewBase.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "V8Tree/Instance.h"

#include <boost/shared_ptr.hpp>
#include <boost/function.hpp>

#include "rbx/Declarations.h"
#include "GfxBase/RenderSettings.h"

namespace RBX {

class DataModel;
class OverlayDataModel;
class ViewBase;
class FrameRateManager;
class CRenderSettings;
class RenderStats;
class RBXInterface IMetric;
class Instance;

enum ExporterFormat
{
	ExporterFormat_Obj,
	ExporterFormat_NumFormats
};

enum ExporterSaveType
{
	ExporterSaveType_Everything,
	ExporterSaveType_Selection,
	ExporterSaveType_NumSaveTypes
};

struct OSContext
{
	void* hWnd;
	int width;
	int height;
    
	//insert OS specific stuff here.
	OSContext()
		: hWnd(0)
		, width(640)
		, height(480)
	{
	}

};

class IViewBaseFactory
{
public:
	virtual ViewBase* Create(CRenderSettings::GraphicsMode mode, 
		OSContext* context, CRenderSettings* renderSettings) = 0;
};

class ViewBase
{
	friend class Visit;

public:
	static ViewBase* CreateView(CRenderSettings::GraphicsMode mode,
		OSContext* context, CRenderSettings* renderSettings);

	static void RegisterFactory(CRenderSettings::GraphicsMode mode,
		IViewBaseFactory* factory);

	// need this because we are statically linking.
	static void InitPluginModules();

	// it is bad form to need this. phase out please.
	static void ShutdownPluginModules();

	// Slot order from both 2013 vftables (STUDIO ViewBase 0x00bb695c, ViewRbxGfx 0x00bb81bc). Names marked ? are ours.
	virtual void updateLighting() = 0;														// 0x00
	virtual void invalidateLighting(bool updateSkybox) = 0;									// 0x04
	virtual void initResources() = 0;														// 0x08
	virtual void bindWorkspace(boost::shared_ptr<RBX::DataModel> dataModel) = 0;			// 0x0c
	virtual void bindOverlayDataModel(boost::shared_ptr<RBX::OverlayDataModel> dataModel) = 0;	// 0x10
	virtual bool needsPreRender() { return false; }											// 0x14 ?
	virtual void preRender() {}																// 0x18
	virtual void render(IMetric* metric, double timeJobStart);								// 0x1c
	virtual void renderPrepare(IMetric* metric) = 0;										// 0x20
	virtual void renderPerform(double timeJobStart) = 0;									// 0x24
	virtual void update() = 0;																// 0x28
	virtual void skipFrame() = 0;															// 0x2c ? (minimized or hidden)
	virtual void onResize(int cx, int cy) = 0;												// 0x30
	virtual void buildGui(bool buildInGameGui = true) = 0;									// 0x34
	virtual void startFrame() {}															// 0x38
	virtual void renderThumb() {}															// 0x3c
	virtual void writeRTToFile(const std::string& filePath) {}								// 0x40
	virtual void writeRTToBuffer(unsigned char* data, int width, int height, int bpp) {}	// 0x44
	virtual void suppressSkybox() = 0;														// 0x48
	virtual Instance* getWorkspace() = 0;													// 0x4c
	virtual RenderStats& getRenderStats() = 0;												// 0x50
	virtual DataModel* getDataModel() = 0;													// 0x54
	virtual OverlayDataModel* getOverlayDataModel() = 0;									// 0x58
	virtual void* getVisualEngine() = 0;													// 0x5c ?
	// use for pulling debug info only, please.
	virtual FrameRateManager* getFrameRateManager() { return 0; }							// 0x60
	virtual double getMetricValue(const std::string& s) { return -1; }						// 0x64
	virtual bool unk68() { return false; }													// 0x68
	virtual void unk6c(int) {}																// 0x6c
	virtual bool getAndClearDoScreenshot() = 0;												// 0x70

	virtual ~ViewBase() {}																	// 0x74
};

}  // namespace RBX
