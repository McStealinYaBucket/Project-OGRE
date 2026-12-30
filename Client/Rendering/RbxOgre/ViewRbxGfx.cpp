#include "ViewRbxGfx.h"
#include "AdornRbxGfx.h"
#include "RbxGraphics.h"
#include "InterimSceneUpdater.h"

#include "FastLog.h"
#include "GfxBase/RenderStats.h"
#include "V8DataModel/DataModel.h"
#include "V8DataModel/OverlayDataModel.h"
#include "V8DataModel/Workspace.h"
#include "rbx/Debug.h"

#include <windows.h>
#include <mmsystem.h>

LOGGROUP(ViewRbxInit)
LOGGROUP(ViewRbxBase)

namespace RBX
{
	// FUNCTION: STUDIO 0x00515c70
	void ViewRbxGfx_InitModule()
	{
		class ViewRbxGfxFactory : public IViewBaseFactory
		{
		public:
			virtual ViewBase* Create(CRenderSettings::GraphicsMode mode, OSContext* context, CRenderSettings* renderSettings)
			{
				return new ViewRbxGfx(mode, context, renderSettings);
			}
		};

		static ViewRbxGfxFactory factory;
		ViewBase::RegisterFactory(CRenderSettings::Direct3D9, &factory);
		ViewBase::RegisterFactory(CRenderSettings::OpenGL, &factory);
	}

	// STUB: STUDIO 0x0051c650
	ViewRbxGfx::ViewRbxGfx(CRenderSettings::GraphicsMode mode, OSContext* context, CRenderSettings* renderSettings)
		: lightingValid(false)
		, skyboxValid(false)
		, skyboxSuppressed(false)
		, doScreenshot(false)
		, newWidth(0)
		, newHeight(0)
		, width(0)
		, height(0)
		, resizePending(false)
		, presentTime(0.0)
		, prepareTime(0.0)
	{
		timeBeginPeriod(1);

		visualEngine.reset(new Ogre::VisualEngine());
		visualEngine->initializeBase(mode != CRenderSettings::Direct3D9 ? Ogre::GraphicsAPI_GL : Ogre::GraphicsAPI_D3D9,
			reinterpret_cast<unsigned long>(context->hWnd), context->width, context->height, renderSettings, "ogre.log");

		width = newWidth = static_cast<short>(context->width);
		height = newHeight = static_cast<short>(context->height);
	}

	// STUB: STUDIO 0x0051e3f0
	ViewRbxGfx::~ViewRbxGfx()
	{
		adorn.reset();
		visualEngine.reset();
		timeEndPeriod(1);
	}

	// STUB: STUDIO 0x005149d0
	void ViewRbxGfx::initResources()
	{
		if (visualEngine->getState() != Ogre::VisualEngine::Full)
			visualEngine->initializeLoad(width, height);
	}

	void ViewRbxGfx::updateLighting()
	{
		lightingValid = true;
	}

	// STUB: STUDIO 0x00514220
	void ViewRbxGfx::invalidateLighting(bool updateSkybox)
	{
		lightingValid = false;
		if (updateSkybox)
			skyboxValid = false;
	}

	// STUB: STUDIO 0x0051ca00
	void ViewRbxGfx::bindWorkspace(boost::shared_ptr<RBX::DataModel> newDataModel)
	{
		if (dataModel == newDataModel)
			return;

		lightingValid = false;
		skyboxValid = false;
		if (dataModel)
		{
			adorn.reset();
			visualEngine->setView(NULL);
			visualEngine->getRenderWindow()->removeAllListeners();
		}

		dataModel = newDataModel;
		if (dataModel)
		{
			visualEngine->setView(this);
			adorn.reset(new AdornRbxGfx(visualEngine.get(), dataModel.get()));
		}
	}

	// STUB: STUDIO 0x0051bf40
	void ViewRbxGfx::bindOverlayDataModel(boost::shared_ptr<RBX::OverlayDataModel> newDataModel)
	{
		overlayDataModel = newDataModel;
	}

	// STUB: STUDIO 0x00514ab0
	void ViewRbxGfx::onResize(int cx, int cy)
	{
		newWidth = static_cast<short>(cx);
		newHeight = static_cast<short>(cy);
		resizePending = true;
		if (cy != 0 && visualEngine->getCamera())
			visualEngine->getCamera()->setAspectRatio(float(cx) / float(cy));
	}

	// STUB: STUDIO 0x00514bf0
	void ViewRbxGfx::preRender()
	{
		if (resizePending && newWidth > 0 && newHeight > 0)
		{
			width = newWidth;
			height = newHeight;
			resizePending = false;
			visualEngine->getRenderWindow()->windowMovedOrResized();
		}
	}

	// STUB: STUDIO 0x0051d440
	void ViewRbxGfx::renderPrepare(IMetric* metric)
	{
		if ((newWidth <= 0 && newHeight <= 0) || !dataModel)
			return;

		const double start = Time::nowFastSec();
		if (!lightingValid)
			updateLighting();
		if (Ogre::InterimSceneUpdater* updater = visualEngine->getSceneUpdater())
			updater->update();

		adorn->preSubmitPass();
		dataModel->renderPass3dAdorn(adorn.get());
		dataModel->renderPass2d(adorn.get(), metric);
		adorn->prepareRenderPass();
		prepareTime = (Time::nowFastSec() - start) * 1000.0;
	}

	// STUB: STUDIO 0x0051c0f0
	void ViewRbxGfx::renderPerform(double timeJobStart)
	{
		if (newWidth <= 0 && newHeight <= 0)
			return;

		visualEngine->getRoot()->renderOneFrame();
		presentTime = (Time::nowFastSec() - timeJobStart) * 1000.0;
	}

	void ViewRbxGfx::update()
	{
	}

	// STUB: STUDIO 0x00514f50
	void ViewRbxGfx::buildGui(bool buildInGameGui)
	{
		dataModel->startCoreScripts(adorn.get(), buildInGameGui);
	}

	void ViewRbxGfx::suppressSkybox()
	{
		skyboxSuppressed = true;
	}

	// STUB: STUDIO 0x00514be0
	Instance* ViewRbxGfx::getWorkspace()
	{
		return dataModel->getWorkspace();
	}

	// STUB: STUDIO 0x00514f80
	RenderStats& ViewRbxGfx::getRenderStats()
	{
		return *visualEngine->getRenderStats();
	}

	// STUB: STUDIO 0x0051c9e0
	DataModel* ViewRbxGfx::getDataModel()
	{
		return dataModel.get();
	}

	// STUB: STUDIO 0x0051c9f0
	OverlayDataModel* ViewRbxGfx::getOverlayDataModel()
	{
		return overlayDataModel.get();
	}

	void* ViewRbxGfx::getVisualEngine()
	{
		return visualEngine.get();
	}

	double ViewRbxGfx::getMetricValue(const std::string& s)
	{
		if (s == "Present Time")
			return presentTime;
		if (s == "Prepare Time")
			return prepareTime;
		return -1.0;
	}

	// STUB: STUDIO 0x00514250
	bool ViewRbxGfx::getAndClearDoScreenshot()
	{
		const bool result = doScreenshot;
		doScreenshot = false;
		return result;
	}
}
