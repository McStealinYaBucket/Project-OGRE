/* V8DataModel/RenderHooksService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<RenderHooksService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "RenderHooksService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/RenderHooksService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sRenderHooksService;

	class RenderHooksService
		: public DescribedNonCreatable<RenderHooksService, Instance, sRenderHooksService>
		, public Service
	{
	public:
		RenderHooksService();
	private:
		char unk_64[0x54];	// 2013 size 0xb8 (create<RenderHooksService>, PLAYER 0x636170, STUDIO 0x7564e0); fields not decompiled

	public:
		void reloadShaders();
		void enableQueue(int arg1);
		void disableQueue(int arg1);
		void captureMetrics();
		void resizeWindow(int arg1, int arg2);
		double getPresentTime();
		double getGPUDelay();
		double getRenderAve();
		double getRenderConfMin();
		double getRenderConfMax();
		double getRenderStd();
		double getDeltaAve();
		void enableAdorns(bool arg1);
		void printScene();
	};

} // namespace RBX
