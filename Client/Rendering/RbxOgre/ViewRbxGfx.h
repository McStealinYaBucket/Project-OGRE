#pragma once

#include "GfxBase/ViewBase.h"
#include "rbx/rbxTime.h"

#include <boost/scoped_ptr.hpp>
#include <boost/shared_ptr.hpp>

namespace Ogre
{
	class VisualEngine;
}

namespace RBX
{
	class AdornRbxGfx;

	// The 2013 class (STUDIO ctor 0x0051c650) also derives from IRenderHooks at 0x4 and Ogre::RenderSystem::Listener at 0x8 and
	// keeps an AdornRbxGfx, SSAO, frame time histories and a shader reloader. This one has what draws the scene.
	class ViewRbxGfx : public ViewBase
	{
	public:
		ViewRbxGfx(CRenderSettings::GraphicsMode mode, OSContext* context, CRenderSettings* renderSettings);
		virtual ~ViewRbxGfx();

		virtual void updateLighting();
		virtual void invalidateLighting(bool updateSkybox);
		virtual void initResources();
		virtual void bindWorkspace(boost::shared_ptr<RBX::DataModel> dataModel);
		virtual void bindOverlayDataModel(boost::shared_ptr<RBX::OverlayDataModel> dataModel);
		virtual bool needsPreRender() { return true; }
		virtual void preRender();
		virtual void renderPrepare(IMetric* metric);
		virtual void renderPerform(double timeJobStart);
		virtual void update();
		virtual void skipFrame() {}
		virtual void onResize(int cx, int cy);
		virtual void buildGui(bool buildInGameGui);
		virtual void suppressSkybox();
		virtual Instance* getWorkspace();
		virtual RenderStats& getRenderStats();
		virtual DataModel* getDataModel();
		virtual OverlayDataModel* getOverlayDataModel();
		virtual void* getVisualEngine();
		virtual double getMetricValue(const std::string& s);
		virtual bool getAndClearDoScreenshot();

	private:
		boost::shared_ptr<DataModel> dataModel;
		boost::shared_ptr<OverlayDataModel> overlayDataModel;
		bool lightingValid;
		bool skyboxValid;
		bool skyboxSuppressed;
		bool doScreenshot;
		short newWidth, newHeight;
		short width, height;
		bool resizePending;
		boost::scoped_ptr<Ogre::VisualEngine> visualEngine;
		boost::scoped_ptr<AdornRbxGfx> adorn;
		double presentTime;			// ms
		double prepareTime;			// ms
	};
}
