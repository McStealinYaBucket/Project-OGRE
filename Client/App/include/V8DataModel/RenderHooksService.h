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

	// The renderer registers these two; every hook is skipped while they are NULL.
	class RBXInterface IRenderWindowHooks
	{
	public:
		virtual void resizeWindow(int cx, int cy) = 0;		// vtable+0x00
	};

	class RBXInterface IRenderHooks
	{
	public:
		virtual void captureMetrics(struct RenderMetrics& metrics) = 0;	// vtable+0x00
		virtual void enableAdorns(bool enable) = 0;		// vtable+0x04
		virtual void printScene() = 0;						// vtable+0x08
	};

	struct RenderMetrics
	{
		double presentTime;		// 0x00
		double renderAve;		// 0x08
		double deltaAve;		// 0x10
		double gpuDelay;		// 0x18
		double renderConfMin;	// 0x20
		double renderConfMax;	// 0x28
		double renderStd;		// 0x30
	};

	class RenderHooksService
		: public DescribedNonCreatable<RenderHooksService, Instance, sRenderHooksService>
		, public Service
	{
	public:
		RenderHooksService();
	private:
		IRenderWindowHooks* windowHooks;			// 0x64
		IRenderHooks* renderHooks;					// 0x68
		RenderMetrics metrics;						// 0x70
	public:
		rbx::signal<void()> reloadShadersSignal;	// 0xa8
		rbx::signal<void(int)> enableQueueSignal;	// 0xac
		rbx::signal<void(int)> disableQueueSignal;	// 0xb0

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
