#include "GfxBase/ViewBase.h"
#include "rbx/Debug.h"
#include "rbx/rbxTime.h"

namespace RBX {

// ViewRbxGfx.cpp's registration, called by name because the library is linked statically.
void ViewRbxGfx_InitModule();

static IViewBaseFactory* s_factories[5];	// GLOBAL: STUDIO 0x00f66958

static IViewBaseFactory** getFactory(CRenderSettings::GraphicsMode mode);

// The asserts keep their 2013 line numbers.
// FUNCTION: STUDIO 0x006c3e80
ViewBase* ViewBase::CreateView(CRenderSettings::GraphicsMode mode, OSContext* context, CRenderSettings* renderSettings)
{
	IViewBaseFactory** ppfactory = getFactory(mode);













	RBXASSERT(ppfactory && *ppfactory);
	if (ppfactory && *ppfactory)
		return (*ppfactory)->Create(mode, context, renderSettings);
	else
		return NULL;
}
// FUNCTION: STUDIO 0x006c3f40
void ViewBase::RegisterFactory(CRenderSettings::GraphicsMode mode, IViewBaseFactory* factory)
{
	IViewBaseFactory** ppfactory = getFactory(mode);






	RBXASSERT(ppfactory);
	if (ppfactory)
		*ppfactory = factory;
}

// FUNCTION: STUDIO 0x006c3f20
static IViewBaseFactory** getFactory(CRenderSettings::GraphicsMode mode)
{
	if ((unsigned int)mode < 5)
		return &s_factories[mode];
	else
		return NULL;
}

void ViewBase::InitPluginModules()
{
#ifdef OGRE_HAVE_VIEW	// set when Ogre's headers are there to build RbxOgre's view (CMakeLists.txt)
	ViewRbxGfx_InitModule();
#endif
}

void ViewBase::ShutdownPluginModules()
{
}

// FUNCTION: STUDIO 0x006c3fb0
void ViewBase::render(IMetric* metric, double timeJobStart)
{
	if (timeJobStart == 0.0)
		timeJobStart = Time::nowFastSec();
	renderPrepare(metric);
	renderPerform(timeJobStart);
}

} // namespace RBX
