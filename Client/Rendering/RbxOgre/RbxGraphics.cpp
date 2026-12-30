#include "RbxGraphics.h"
#include "InterimSceneUpdater.h"

#include "GfxBase/RenderSettings.h"
#include "GfxBase/RenderStats.h"
#include "GfxBase/ViewBase.h"
#include "rbx/Debug.h"

#include <stdexcept>
#include <stdio.h>

namespace Ogre
{
	// Ogre allows one Root a process; every view shares it (2013: RootManager, 0x0052d960).
	static Root* createRoot(GraphicsAPI api, const std::string& logPath)
	{
		if (Root* root = Root::getSingletonPtr())
			return root;

		Root* root = new Root("", "", logPath);
		root->loadPlugin(api == GraphicsAPI_D3D9 ? "RenderSystem_Direct3D9" : "RenderSystem_GL");

		const RenderSystemList& renderers = root->getAvailableRenderers();
		if (renderers.empty())
			throw std::runtime_error("No render system");

		RenderSystem* renderSystem = renderers.front();
		renderSystem->setConfigOption("Full Screen", "No");
		root->setRenderSystem(renderSystem);
		root->initialise(false);
		return root;
	}

	VisualEngine::VisualEngine()
		: mState(None)
		, mRoot(NULL)
		, mSceneManager(NULL)
		, mCamera(NULL)
		, mRenderWindow(NULL)
		, mViewport(NULL)
		, mSettings(NULL)
		, mRenderStats(new RBX::RenderStats())
		, mSceneUpdater(NULL)
	{
	}

	VisualEngine::~VisualEngine()
	{
		setView(NULL);
		if (mSceneManager)
			mRoot->destroySceneManager(mSceneManager);
		if (mRenderWindow)
		{
			// The first window owns the device, so it only lets go of its viewports and stays.
			mRenderWindow->removeAllViewports();
			mRenderWindow->setActive(false);
		}
	}

	void VisualEngine::initializeBase(GraphicsAPI api, unsigned long windowHandle, int width, int height, RBX::CRenderSettings* settings, const std::string& logPath)
	{
		mSettings = settings;

		RBXASSERT(!mRoot);
		RBXASSERT(mState == None);

		mRoot = createRoot(api, logPath);

		static int windowCount = 0;
		char name[8];
		_snprintf(name, sizeof(name), "win%d", ++windowCount);

		NameValuePairList params;
		if (windowHandle)
			params["externalWindowHandle"] = StringConverter::toString(windowHandle);
		params["left"] = StringConverter::toString(0);
		params["top"] = StringConverter::toString(0);

		mRenderWindow = mRoot->createRenderWindow(name, width, height, false, &params);
		mRenderWindow->setAutoUpdated(true);
		mState = Base;
	}

	void VisualEngine::setupScene(int width, int height)
	{
		static int sceneCount = 0;
		mSceneManager = mRoot->createSceneManager("DefaultSceneManager", "s" + StringConverter::toString(++sceneCount));

		mCamera = mSceneManager->createCamera("Camera");
		mCamera->setNearClipDistance(0.5f);
		mCamera->setFarClipDistance(10000.0f);
		if (height > 0)
			mCamera->setAspectRatio(float(width) / float(height));

		mViewport = mRenderWindow->addViewport(mCamera);
		mSceneManager->setAmbientLight(ColourValue(0.5f, 0.5f, 0.5f));
		mSceneManager->setShadowTechnique(SHADOWTYPE_NONE);
	}

	void VisualEngine::initializeLoad(int width, int height)
	{
		RBXASSERT(mState == Base);

		static bool resourcesLoaded = false;
		if (!resourcesLoaded)
		{
			resourcesLoaded = true;
			ResourceGroupManager::getSingleton().initialiseAllResourceGroups();
		}
		setupScene(width, height);
		mState = Full;
	}

	void VisualEngine::setView(RBX::ViewBase* view)
	{
		delete mSceneUpdater;
		mSceneUpdater = NULL;

		if (view)
		{
			RBXASSERT(mState == Full);
			mSceneUpdater = new InterimSceneUpdater(this, view->getDataModel());
		}
	}
}
