#pragma once

#include <Ogre.h>
#include <boost/scoped_ptr.hpp>
#include <string>

namespace RBX
{
	class CRenderSettings;
	class DataModel;
	class RenderStats;
	class ViewBase;
}

namespace Ogre
{
	enum GraphicsAPI
	{
		GraphicsAPI_D3D9 = 0,
		GraphicsAPI_GL = 1
	};

	class InterimSceneUpdater;

	// Owns the Ogre root, window, scene and camera. The 2013 class is 0xac bytes (STUDIO ctor 0x0052dfa0) and also owns the
	// light grid, texture compositor, font factory and frame rate manager, none of which exist here yet: its scene
	// manager is Ogre's default one, not RbxSceneManager.
	class VisualEngine
	{
	public:
		enum State { None, Base, Full };

		VisualEngine();
		virtual ~VisualEngine();

		void initializeBase(GraphicsAPI api, unsigned long windowHandle, int width, int height, RBX::CRenderSettings* settings, const std::string& logPath);
		void initializeLoad(int width, int height);
		void setView(RBX::ViewBase* view);

		State getState() const { return mState; }
		Root* getRoot() const { return mRoot; }
		SceneManager* getSceneManager() const { return mSceneManager; }
		Camera* getCamera() const { return mCamera; }
		RenderWindow* getRenderWindow() const { return mRenderWindow; }
		Viewport* getViewport() const { return mViewport; }
		RBX::RenderStats* getRenderStats() const { return mRenderStats.get(); }
		InterimSceneUpdater* getSceneUpdater() const { return mSceneUpdater; }

	private:
		void setupScene(int width, int height);

		State mState;
		Root* mRoot;
		SceneManager* mSceneManager;
		Camera* mCamera;
		RenderWindow* mRenderWindow;
		Viewport* mViewport;
		RBX::CRenderSettings* mSettings;
		boost::scoped_ptr<RBX::RenderStats> mRenderStats;
		InterimSceneUpdater* mSceneUpdater;
	};
}
