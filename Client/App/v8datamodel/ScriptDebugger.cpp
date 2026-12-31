/* App/v8datamodel/ScriptDebugger.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"

#include "V8DataModel/ScriptDebugger.h"
#include "V8DataModel/DebuggerBreakpoint.h"
#include "V8DataModel/DebuggerManager.h"
#include "V8DataModel/ScriptContext.h"
#include "script/LuaArguments.h"
#include "script/LuaVM.h"
#include "Util/StandardOut.h"

#include <boost/bind.hpp>

namespace RBX { namespace Scripting {
	const char* const sScriptDebugger = "ScriptDebugger";
} }

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

#include "V8DataModel/DataModel.h"
#include "V8DataModel/DebuggerWatch.h"
#include "rbx/DenseHashSet.h"
#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
#include "V8DataModel/Script.h"
#include "V8Tree/Instance.h"
namespace RBX { namespace Scripting {
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<RBX::Instance>(int)> func_SetBreakpoint(&ScriptDebugger::setBreakpoint_Reflection, "SetBreakpoint", "line", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetBreakpoints(&ScriptDebugger::getBreakpoints_Reflection, "GetBreakpoints", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<RBX::Instance>(std::string)> func_AddWatch(&ScriptDebugger::addWatch_Reflection, "AddWatch", "expression", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_GetWatches(&ScriptDebugger::getWatches_Reflection, "GetWatches", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, RBX::Reflection::Variant(boost::shared_ptr<RBX::Instance>)> func_GetValue(&ScriptDebugger::getWatchValue_Reflection, "GetWatchValue", "watch", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_Resume_dep(&ScriptDebugger::resume, "Resume", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_StepOver_dep(&ScriptDebugger::stepOver, "StepOver", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_StepInto_dep(&ScriptDebugger::stepInto, "StepIn", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void()> func_StepOut_dep(&ScriptDebugger::stepOut, "StepOut", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, boost::shared_ptr<std::vector<RBX::Reflection::Variant> const>()> func_GetStack(&ScriptDebugger::getStack_Reflection, "GetStack", Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void(std::string, RBX::Reflection::Variant, int)> func_SetLocal(&ScriptDebugger::setLocal, "SetLocal", "name", "value", "stackFrame", 0, Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void(std::string, RBX::Reflection::Variant, int)> func_SetUpvalue(&ScriptDebugger::setUpvalue, "SetUpvalue", "name", "value", "stackFrame", 0, Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, void(std::string, RBX::Reflection::Variant)> func_SetGlobal(&ScriptDebugger::setGlobal, "SetGlobal", "name", "value", Security::None);
static Reflection::RefPropDescriptor<ScriptDebugger, RBX::Script> prop_Script("Script", "Data", &ScriptDebugger::getScript, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<ScriptDebugger, std::string> prop_ScriptPath("ScriptPath", "Data", &ScriptDebugger::getScriptPath, &ScriptDebugger::setScriptPath, Reflection::PropertyDescriptor::STREAMING);
static Reflection::PropDescriptor<ScriptDebugger, bool> prop_IsDebugging("IsDebugging", "Data", &ScriptDebugger::isDebugging, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<ScriptDebugger, bool> prop_IsPaused("IsPaused", "Data", &ScriptDebugger::isPaused, NULL, Reflection::PropertyDescriptor::UI);
static Reflection::PropDescriptor<ScriptDebugger, int> prop_CurrentLine("CurrentLine", "Data", &ScriptDebugger::getCurrentLine, NULL, Reflection::PropertyDescriptor::UI);

static Reflection::BoundFuncDesc<ScriptDebugger, shared_ptr<const Reflection::ValueMap>(int)> func_GetLocals(&ScriptDebugger::getLocals, "GetLocals", "stackFrame", 0, Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, shared_ptr<const Reflection::ValueMap>(int)> func_GetUpvalues(&ScriptDebugger::getUpvalues, "GetUpvalues", "stackFrame", 0, Security::None);
static Reflection::BoundFuncDesc<ScriptDebugger, shared_ptr<const Reflection::ValueMap>()> func_GetGlobals(&ScriptDebugger::getGlobals, "GetGlobals", Security::None);
static Reflection::EventDesc<ScriptDebugger, void(int)> event_EncounteredBreak(&ScriptDebugger::encounteredBreak, "EncounteredBreak", "line", Security::None);
static Reflection::EventDesc<ScriptDebugger, void()> event_Resuming(&ScriptDebugger::resuming, "Resuming", Security::None);
static Reflection::EventDesc<ScriptDebugger, void(shared_ptr<Instance>)> event_BreakpointAdded(&ScriptDebugger::breakpointAdded, "BreakpointAdded", "breakpoint", Security::None);
static Reflection::EventDesc<ScriptDebugger, void(shared_ptr<Instance>)> event_BreakpointRemoved(&ScriptDebugger::breakpointRemoved, "BreakpointRemoved", "breakpoint", Security::None);
static Reflection::EventDesc<ScriptDebugger, void(shared_ptr<Instance>)> event_WatchAdded(&ScriptDebugger::watchAdded, "WatchAdded", "watch", Security::None);
static Reflection::EventDesc<ScriptDebugger, void(shared_ptr<Instance>)> event_WatchRemoved(&ScriptDebugger::watchRemoved, "WatchRemoved", "watch", Security::None);

static const char* const notPaused = "Cannot perform this operation unless the thread is paused";

// C functions raise call and return hooks too, but no line hooks: they don't count as frames
static bool isLuaFunction(const lua_Debug* ar)
{
	return strcmp(ar->what, "C") != 0;
}

class ScriptDebugger::StepInBreakpoint : public ScriptDebugger::ISpecialBreakpoint
{
public:
	// STUB: STUDIO 0x006ddf40
	virtual bool hitTest(lua_State* L, lua_Debug* ar)
	{
		return ar->event == LUA_HOOKLINE;
	}
};

class ScriptDebugger::PauseNowBreakpoint : public ScriptDebugger::ISpecialBreakpoint
{
public:
	// STUB: STUDIO 0x006ddc00
	virtual bool hitTest(lua_State* L, lua_Debug* ar)
	{
		return ar->event == LUA_HOOKLINE;
	}
};

class ScriptDebugger::StepOverBreakpoint : public ScriptDebugger::ISpecialBreakpoint
{
	int depth;		// 0x04
	bool started;	// 0x08, past the line it was stopped on
public:
	StepOverBreakpoint() : depth(0), started(false) {}

	// STUB: STUDIO 0x006dd410
	virtual bool hitTest(lua_State* L, lua_Debug* ar)
	{
		if (!started)
		{
			started = ar->event == LUA_HOOKLINE;
			return false;
		}
		if (depth == 0 && ar->event == LUA_HOOKLINE)
			return true;
		if (depth < 0)
			return ar->event == LUA_HOOKLINE;
		if (isLuaFunction(ar))
		{
			if (ar->event == LUA_HOOKRET)
				--depth;
			else if (ar->event == LUA_HOOKCALL)
				++depth;
		}
		return false;
	}
};

class ScriptDebugger::StepOutBreakpoint : public ScriptDebugger::ISpecialBreakpoint
{
	int depth;	// 0x04
	bool out;	// 0x08
public:
	StepOutBreakpoint() : depth(0), out(false) {}

	// STUB: STUDIO 0x006dd300
	virtual bool hitTest(lua_State* L, lua_Debug* ar)
	{
		if (out)
			return ar->event == LUA_HOOKLINE;

		RBXASSERT(depth >= 0);
		if (isLuaFunction(ar))
		{
			if (ar->event == LUA_HOOKRET)
				--depth;
			else if (ar->event == LUA_HOOKCALL)
				++depth;
		}
		RBXASSERT(depth >= -1);
		out = depth == -1;
		return false;
	}
};

static bool writeLocal(std::string name, Reflection::Variant value, int stackFrame, lua_State* L)
{
	lua_Debug ar;
	if (!lua_getstack(L, stackFrame, &ar))
		return false;
	for (int i = 1; const char* local = lua_getlocal(L, &ar, i); ++i)
	{
		lua_pop(L, 1);
		if (name == local)
		{
			Lua::LuaArguments::push(value, L);
			lua_setlocal(L, &ar, i);
			return true;
		}
	}
	return false;
}

static bool writeUpvalue(std::string name, Reflection::Variant value, int stackFrame, lua_State* L)
{
	lua_Debug ar;
	if (!lua_getstack(L, stackFrame, &ar) || !lua_getinfo(L, "f", &ar))
		return false;
	const int function = lua_gettop(L);
	for (int i = 1; const char* upvalue = lua_getupvalue(L, function, i); ++i)
	{
		lua_pop(L, 1);
		if (name == upvalue)
		{
			Lua::LuaArguments::push(value, L);
			lua_setupvalue(L, function, i);
			lua_settop(L, function - 1);
			return true;
		}
	}
	lua_settop(L, function - 1);
	return false;
}

static bool writeGlobal(std::string name, Reflection::Variant value, lua_State* L)
{
	Lua::LuaArguments::push(value, L);
	lua_setglobal(L, name.c_str());
	return true;
}

// STUB: STUDIO 0x006e1990
static Reflection::Variant readWatchValue(std::string expression, lua_State* L)
{
	const int top = lua_gettop(L);
	if (luaL_loadstring(L, ("return " + expression).c_str()) != 0 || lua_pcall(L, 0, 1, 0) != 0)
	{
		const std::string message = Lua::safe_lua_tostring(L, -1);
		lua_settop(L, top);
		throw std::runtime_error(message);
	}
	Reflection::Variant value;
	Lua::LuaArguments::get(L, -1, value, false);
	lua_settop(L, top);
	return value;
}

template<class Result>
void ScriptDebugger::callFromHook(lua_State* L, lua_Debug* ar, boost::function<Result(lua_State*, lua_Debug*)> function, Result& result, shared_ptr<std::string>& error)
{
	try
	{
		result = function(L, ar);
	}
	catch (std::exception& e)
	{
		error.reset(new std::string(e.what()));
	}
	RobloxExtraSpace::get(L)->yieldCaptured = true;
	pausedThread = Lua::WeakThreadRef(L);
	lua_yield(L, 0);
}

// Lua tells what a frame holds only from a hook: when the thread has yielded, it runs on to its next one
// STUB: STUDIO 0x006eb9a0
template<class Result>
Result ScriptDebugger::withPausedThread(boost::function<Result(lua_State*, lua_Debug*)> function)
{
	Lua::ThreadRef thread = pausedThread.lock();
	if (!thread.get())
		throw std::runtime_error(notPaused);

	if (pausedInfo)
		return function(thread, pausedInfo);

	Result result = Result();
	shared_ptr<std::string> error;
	RBXASSERT(!hookFunction);
	hookFunction = boost::bind(&ScriptDebugger::callFromHook<Result>, this, _1, _2, function, boost::ref(result), boost::ref(error));
	try
	{
		ScriptContext::getContext(thread)->resume(thread, 0);
	}
	catch (...)
	{
		hookFunction.clear();
		throw;
	}
	hookFunction.clear();

	if (error)
		throw std::runtime_error(*error);
	return result;
}

// STUB: STUDIO 0x006e3460
shared_ptr<DebuggerBreakpoint> ScriptDebugger::findBreakpoint(int line)
{
	Breakpoints::iterator iter = breakpoints.find(line);
	return iter != breakpoints.end() ? shared_from(iter->second) : shared_ptr<DebuggerBreakpoint>();
}

// STUB: STUDIO 0x006ea580
shared_ptr<DebuggerBreakpoint> ScriptDebugger::setBreakpoint(int line)
{
	shared_ptr<DebuggerBreakpoint> breakpoint = findBreakpoint(line);
	if (!breakpoint)
	{
		breakpoint = Creatable<Instance>::create<DebuggerBreakpoint>(line);
		breakpoint->setParent(this);
	}
	return breakpoint;
}

// STUB: STUDIO 0x006ec2e0
Reflection::Variant ScriptDebugger::getWatchValue(DebuggerWatch* watch)
{
	return withPausedThread<Reflection::Variant>(boost::bind(&readWatchValue, watch->expression, _1));
}

void ScriptDebugger::pause()
{
	specialBreakpoint.reset(new PauseNowBreakpoint());
}

// STUB: STUDIO 0x006e9740
ScriptDebugger::Stack ScriptDebugger::getStack()
{
	Lua::ThreadRef thread = pausedThread.lock();
	if (!thread.get())
		throw std::runtime_error(notPaused);
	return readStack(thread);
}

// STUB: STUDIO 0x006e94e0
ScriptDebugger::Stack ScriptDebugger::readStack(lua_State* L)
{
	Stack stack;
	lua_Debug ar;
	for (int frame = 0; lua_getstack(L, frame, &ar); ++frame)
	{
		int r = lua_getinfo(L, "nSlf", &ar);
		RBXASSERT(r);
		lua_pop(L, 1);

		StackEntry entry;
		entry.frame = frame;
		entry.currentline = ar.currentline;
		entry.linedefined = ar.linedefined;
		entry.lastlinedefined = ar.lastlinedefined;
		if (ar.name)
			entry.name = ar.name;
		if (ar.namewhat)
			entry.namewhat = ar.namewhat;
		if (ar.what)
			entry.what = ar.what;
		entry.source = ar.short_src;
		entry.script = getScriptForLuaState(L);
		stack.push_back(entry);
	}
	return stack;
}

// FUNCTION: STUDIO 0x006ec5a0
shared_ptr<const Reflection::ValueMap> ScriptDebugger::getLocals(int stackFrame)
{
	return withPausedThread<shared_ptr<const Reflection::ValueMap> >(boost::bind(&ScriptDebugger::readLocals, stackFrame, _1));
}

// FUNCTION: STUDIO 0x006ec5e0
shared_ptr<const Reflection::ValueMap> ScriptDebugger::getUpvalues(int stackFrame)
{
	return withPausedThread<shared_ptr<const Reflection::ValueMap> >(boost::bind(&ScriptDebugger::readUpvalues, stackFrame, _1));
}

// FUNCTION: STUDIO 0x006ec620
shared_ptr<const Reflection::ValueMap> ScriptDebugger::getGlobals()
{
	return withPausedThread<shared_ptr<const Reflection::ValueMap> >(boost::bind(&ScriptDebugger::readGlobals, _1));
}

// STUB: STUDIO 0x006eacc0
shared_ptr<const Reflection::ValueMap> ScriptDebugger::readLocals(int stackFrame, lua_State* L)
{
	shared_ptr<Reflection::ValueMap> result(new Reflection::ValueMap());
	lua_Debug ar;
	if (lua_getstack(L, stackFrame, &ar))
	{
		for (int i = 1; const char* name = lua_getlocal(L, &ar, i); ++i)
		{
			// Lua's own temporaries are named (*temporary) and the like
			if (name[0] != '(')
				Lua::LuaArguments::get(L, -1, (*result)[name], false);
			lua_pop(L, 1);
		}
	}
	return result;
}

// STUB: STUDIO 0x006eb130
shared_ptr<const Reflection::ValueMap> ScriptDebugger::readUpvalues(int stackFrame, lua_State* L)
{
	shared_ptr<Reflection::ValueMap> result(new Reflection::ValueMap());
	lua_Debug ar;
	if (lua_getstack(L, stackFrame, &ar) && lua_getinfo(L, "f", &ar))
	{
		const int function = lua_gettop(L);
		for (int i = 1; const char* name = lua_getupvalue(L, function, i); ++i)
		{
			Lua::LuaArguments::get(L, -1, (*result)[name], false);
			lua_pop(L, 1);
		}
		lua_pop(L, 1);
	}
	return result;
}

// STUB: STUDIO 0x006eaed0
shared_ptr<const Reflection::ValueMap> ScriptDebugger::readGlobals(lua_State* L)
{
	shared_ptr<Reflection::ValueMap> result(new Reflection::ValueMap());
	lua_pushvalue(L, LUA_GLOBALSINDEX);
	lua_pushnil(L);
	while (lua_next(L, -2) != 0)
	{
		if (lua_type(L, -2) == LUA_TSTRING)
			Lua::LuaArguments::get(L, -1, (*result)[lua_tostring(L, -2)], false);
		lua_pop(L, 1);
	}
	lua_pop(L, 1);
	return result;
}

// STUB: STUDIO 0x006e60d0
bool ScriptDebugger::askForbidChild(const Instance* instance) const
{
	return !Instance::fastDynamicCast<DebuggerWatch>(instance) && !Instance::fastDynamicCast<DebuggerBreakpoint>(instance);
}

// FUNCTION: STUDIO 0x006e6130
void ScriptDebugger::verifySetParent(const Instance* newParent) const
{
	if (newParent && !Instance::fastDynamicCast<DebuggerManager>(newParent))
		throw std::runtime_error("ScriptDebugger must be a child of DebuggerManager");
}

// STUB: STUDIO 0x006e63b0
void ScriptDebugger::onChildAdded(Instance* child)
{
	if (DebuggerBreakpoint* breakpoint = Instance::fastDynamicCast<DebuggerBreakpoint>(child))
	{
		RBXASSERT(breakpoint->getLine() > 0);
		breakpoints[breakpoint->getLine()] = breakpoint;
		breakpointAdded(shared_from(static_cast<Instance*>(breakpoint)));
	}
	if (DebuggerWatch* watch = Instance::fastDynamicCast<DebuggerWatch>(child))
	{
		watches.push_back(watch);
		watchAdded(shared_from(static_cast<Instance*>(watch)));
	}
}

// STUB: STUDIO 0x006e61c0
void ScriptDebugger::onChildRemoved(Instance* child)
{
	if (DebuggerBreakpoint* breakpoint = Instance::fastDynamicCast<DebuggerBreakpoint>(child))
	{
		breakpoints.erase(breakpoint->getLine());
		breakpointRemoved(shared_from(static_cast<Instance*>(breakpoint)));
	}
	if (DebuggerWatch* watch = Instance::fastDynamicCast<DebuggerWatch>(child))
	{
		watches.erase(std::remove(watches.begin(), watches.end(), watch), watches.end());
		watchRemoved(shared_from(static_cast<Instance*>(watch)));
	}
}

// STUB: STUDIO 0x006ecac0
void ScriptDebugger::setScript(Script* value)
{
	if (!value || script.get() == value)
		return;

	RBXASSERT(!script);
	if (script && script->threadNode)
		throw std::runtime_error("Cannot attach a debugger to a running script");

	scriptStartingConnection.disconnect();
	scriptStoppedConnection.disconnect();

	script = shared_from(value);
	scriptStartingConnection = value->starting.connect(boost::bind(&ScriptDebugger::onScriptStarting, this, _1));
	scriptStoppedConnection = value->stopped.connect(boost::bind(&ScriptDebugger::onScriptStopped, this));

	raisePropertyChanged(prop_ScriptPath);
	raisePropertyChanged(prop_Script);
}

// STUB: STUDIO 0x006ec410
void ScriptDebugger::onScriptStarting(lua_State* L)
{
	shared_ptr<DebuggerManager> manager = DebuggerManager::singleton();
	if (manager && manager->getEnabled())
	{
		specialBreakpoint.reset();
		rootThread = Lua::WeakThreadRef(L);
		lua_sethook(L, &ScriptDebugger::hook, LUA_MASKCALL | LUA_MASKRET | LUA_MASKLINE | LUA_MASKCOUNT, 1000);
	}
	else
		StandardOut::singleton()->printf(MESSAGE_WARNING, "Can't debug script %s because debugging is disabled", script->getName().c_str());
}

// STUB: STUDIO 0x006deb50
void ScriptDebugger::onScriptStopped()
{
	rootThread.reset();
	pausedThread.reset();
	specialBreakpoint.reset();
	currentLine = 0;
}

// STUB: STUDIO 0x006e7a50
shared_ptr<Script> ScriptDebugger::getScriptForLuaState(lua_State* L)
{
	lua_getfenv(L, LUA_GLOBALSINDEX);
	const int top = lua_gettop(L);
	lua_getfield(L, LUA_GLOBALSINDEX, "script");

	Reflection::Variant value;
	Lua::LuaArguments::get(L, -1, value, false);
	lua_settop(L, top - 1);

	if (value.isType<shared_ptr<Instance> >())
		return Instance::fastSharedDynamicCast<Script>(value.get<shared_ptr<Instance> >());
	return shared_ptr<Script>();
}

// STUB: STUDIO 0x006e9fc0
ScriptDebugger* ScriptDebugger::findDebugger(lua_State* L)
{
	shared_ptr<Script> script = getScriptForLuaState(L);
	return script ? DebuggerManager::singleton()->findDebugger(script.get()) : NULL;
}

// STUB: STUDIO 0x006ec350
void ScriptDebugger::hook(lua_State* L, lua_Debug* ar)
{
	if (ar->event == LUA_HOOKCOUNT)
	{
		ScriptContext::hook(L, ar);
		return;
	}

	if (ScriptDebugger* debugger = findDebugger(L))
	{
		shared_ptr<ScriptDebugger> keep = shared_from(debugger);
		debugger->onHook(L, ar);
	}
}

// STUB: STUDIO 0x006eab30
void ScriptDebugger::onHook(lua_State* L, lua_Debug* ar)
{
	lua_getinfo(L, "Sn", ar);

	if (hookFunction)
	{
		hookFunction(L, ar);
		return;
	}

	// Another thread of the script while one is paused
	{
		Lua::ThreadRef paused = pausedThread.lock();
		if (paused.get() && paused.get() != L)
			return;
	}

	if (specialBreakpoint)
	{
		if (ignoreDebuggerBreaks && dynamic_cast<StepInBreakpoint*>(specialBreakpoint.get()))
			specialBreakpoint.reset(new StepOverBreakpoint());

		if (specialBreakpoint->hitTest(L, ar))
		{
			specialBreakpoint.reset();
			debuggerBreak(L, ar);
			return;
		}
	}

	if (ar->event == LUA_HOOKLINE)
		onLineHook(L, ar);
}

// STUB: STUDIO 0x006ea2f0
void ScriptDebugger::onLineHook(lua_State* L, lua_Debug* ar)
{
	// The line it stopped on raises its hook again when it runs on
	if (currentLine > 0)
	{
		lua_getinfo(L, "lS", ar);
		StandardOut::singleton()->printf(MESSAGE_INFO, "Resuming: %s line %d", ar->short_src, ar->currentline);
		currentLine = 0;
		return;
	}

	shared_ptr<DebuggerBreakpoint> breakpoint;
	shared_ptr<Script> running = getScriptForLuaState(L);
	if (running && running != script)
	{
		if (ScriptDebugger* debugger = DebuggerManager::singleton()->findDebugger(running.get()))
			breakpoint = debugger->findBreakpoint(ar->currentline);
	}
	else
		breakpoint = findBreakpoint(ar->currentline);

	if (breakpoint && shouldBreak(breakpoint.get(), L))
		debuggerBreak(L, ar);
}

// STUB: STUDIO 0x006df4f0
bool ScriptDebugger::shouldBreak(DebuggerBreakpoint* breakpoint, lua_State* L)
{
	if (!breakpoint->isEnabled)
		return false;
	if (breakpoint->condition.empty())
		return true;

	lua_State* thread = lua_newthread(L);
	if (luaL_loadstring(thread, ("return " + breakpoint->condition).c_str()) != 0)
	{
		const std::string message = Lua::safe_lua_tostring(thread, -1);
		StandardOut::singleton()->printf(MESSAGE_ERROR, "Breakpoint %d condition syntax error: %s", breakpoint->getLine(), message.c_str());
		lua_pop(thread, 1);
		lua_pop(L, 1);
		return false;
	}

	if (int error = lua_pcall(thread, 0, 1, 0))
	{
		StandardOut::singleton()->printf(MESSAGE_ERROR, "Breakpoint %d condition runtime error: %d %s", breakpoint->getLine(), error, lua_tostring(thread, -1));
		lua_pop(thread, 1);
		lua_pop(L, 1);
		return false;
	}

	const bool result = lua_toboolean(thread, -1) != 0;
	lua_pop(thread, 1);
	lua_pop(L, 1);
	return result;
}

// STUB: STUDIO 0x006e3fe0
void ScriptDebugger::debuggerBreak(lua_State* L, lua_Debug* ar)
{
	if (ignoreDebuggerBreaks)
	{
		StandardOut::singleton()->print(MESSAGE_WARNING, "Breakpoints are not supported for the executed script code");
		return;
	}

	lua_getinfo(L, "lS", ar);
	switch (ar->event)
	{
	case LUA_HOOKLINE:
		currentLine = ar->currentline;
		break;
	case LUA_HOOKCALL:
		currentLine = ar->linedefined;
		break;
	case LUA_HOOKRET:
	case LUA_HOOKTAILRET:
		currentLine = ar->lastlinedefined;
		break;
	}
	RBXASSERT(currentLine > 0);

	StandardOut::singleton()->printf(MESSAGE_INFO, "Encountered breakpoint: %s line %d", ar->short_src, currentLine);

	RBXASSERT(pausedThread.empty());
	pausedThread = Lua::WeakThreadRef(L);
	pausedInfo = ar;
	encounteredBreak(currentLine);
	pausedInfo = NULL;

	if (pausedThread.empty())
	{
		StandardOut::singleton()->printf(MESSAGE_INFO, "Resuming: %s line %d", ar->short_src, ar->currentline);
		resuming();
		currentLine = 0;
		return;
	}

	RBXASSERT(!RobloxExtraSpace::get(L)->yieldCaptured);
	RobloxExtraSpace::get(L)->yieldCaptured = true;
	lua_yield(L, 0);
}

// FUNCTION: PLAYER 0x0089d250
// FUNCTION: STUDIO 0x006eb440
boost::shared_ptr<RBX::Instance> ScriptDebugger::setBreakpoint_Reflection(int arg1)
{
	return setBreakpoint(arg1);
}

// STUB: PLAYER 0x00899500
// STUB: STUDIO 0x006e76f0
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> ScriptDebugger::getBreakpoints_Reflection()
{
	shared_ptr<Instances> result(new Instances());
	for (Breakpoints::iterator iter = breakpoints.begin(); iter != breakpoints.end(); ++iter)
		result->push_back(shared_from(static_cast<Instance*>(iter->second)));
	return result;
}

// STUB: PLAYER 0x0089c030
// STUB: STUDIO 0x006ea220
boost::shared_ptr<RBX::Instance> ScriptDebugger::addWatch_Reflection(std::string arg1)
{
	shared_ptr<DebuggerWatch> watch = Creatable<Instance>::create<DebuggerWatch>();
	watch->expression = arg1;
	watch->setParent(this);
	return watch;
}

// STUB: PLAYER 0x008996c0
// STUB: STUDIO 0x006e78b0
boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> ScriptDebugger::getWatches_Reflection()
{
	shared_ptr<Instances> result(new Instances());
	for (Watches::iterator iter = watches.begin(); iter != watches.end(); ++iter)
		result->push_back(shared_from(static_cast<Instance*>(*iter)));
	return result;
}

// STUB: PLAYER 0x0089e7d0
// STUB: STUDIO 0x006ec9c0
RBX::Reflection::Variant ScriptDebugger::getWatchValue_Reflection(boost::shared_ptr<RBX::Instance> arg1)
{
	return getWatchValue(Instance::fastDynamicCast<DebuggerWatch>(arg1.get()));
}

// STUB: PLAYER 0x008968d0
// STUB: STUDIO 0x006e4370
void ScriptDebugger::resume()
{
	Lua::WeakThreadRef thread(pausedThread);
	Lua::ThreadRef ref = pausedThread.lock();
	if (!ref.get())
		throw std::runtime_error("Unable to resume");

	pausedThread.reset();
	resuming();

	// Resumed from inside the encounteredBreak event, the thread has not yielded yet
	if (!pausedInfo)
		ScriptContext::getContext(ref)->resume(ref, 0);
}

// FUNCTION: PLAYER 0x00896b70
// FUNCTION: STUDIO 0x006e4610
void ScriptDebugger::stepOver()
{
	if (pausedThread.empty())
		throw std::runtime_error("Can't step while running");
	specialBreakpoint.reset(new StepOverBreakpoint());
	resume();
}

// STUB: PLAYER 0x008969f0
// STUB: STUDIO 0x006e4490
void ScriptDebugger::stepInto()
{
	if (pausedThread.empty())
		throw std::runtime_error("Can't step while running");
	specialBreakpoint.reset(new StepInBreakpoint());
	resume();
}

// FUNCTION: PLAYER 0x00896ab0
// FUNCTION: STUDIO 0x006e4550
void ScriptDebugger::stepOut()
{
	if (pausedThread.empty())
		throw std::runtime_error("Can't step while running");
	specialBreakpoint.reset(new StepOutBreakpoint());
	resume();
}

// STUB: PLAYER 0x0089d300
// STUB: STUDIO 0x006eb4f0
boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> ScriptDebugger::getStack_Reflection()
{
	const Stack stack = getStack();
	shared_ptr<Reflection::ValueArray> result(new Reflection::ValueArray());
	for (Stack::const_iterator iter = stack.begin(); iter != stack.end(); ++iter)
	{
		shared_ptr<Reflection::ValueMap> entry(new Reflection::ValueMap());
		(*entry)["Frame"] = iter->frame;
		(*entry)["Name"] = iter->name;
		(*entry)["NameWhat"] = iter->namewhat;
		(*entry)["What"] = iter->what;
		(*entry)["Source"] = iter->source;
		(*entry)["CurrentLine"] = iter->currentline;
		(*entry)["LineDefined"] = iter->linedefined;
		(*entry)["LastLineDefined"] = iter->lastlinedefined;
		(*entry)["Script"] = shared_ptr<Instance>(iter->script.lock());
		result->push_back(shared_ptr<const Reflection::ValueMap>(entry));
	}
	return result;
}

// STUB: PLAYER 0x0089e480
// STUB: STUDIO 0x006ec670
void ScriptDebugger::setLocal(std::string arg1, RBX::Reflection::Variant arg2, int arg3)
{
	if (!withPausedThread<bool>(boost::bind(&writeLocal, arg1, arg2, arg3, _1)))
		throw std::runtime_error("Unable to set local");
}

// STUB: PLAYER 0x0089e5a0
// STUB: STUDIO 0x006ec790
void ScriptDebugger::setUpvalue(std::string arg1, RBX::Reflection::Variant arg2, int arg3)
{
	if (!withPausedThread<bool>(boost::bind(&writeUpvalue, arg1, arg2, arg3, _1)))
		throw std::runtime_error("Unable to set upvalue");
}

// STUB: PLAYER 0x0089e6c0
// STUB: STUDIO 0x006ec8b0
void ScriptDebugger::setGlobal(std::string arg1, RBX::Reflection::Variant arg2)
{
	if (!withPausedThread<bool>(boost::bind(&writeGlobal, arg1, arg2, _1)))
		throw std::runtime_error("Unable to set global");
}

RBX::Script* ScriptDebugger::getScript() const
{
	return script.get();
}

// STUB: PLAYER 0x00894dc0
// STUB: STUDIO 0x006e2520
std::string ScriptDebugger::getScriptPath() const
{
	if (!script)
		return "";

	// The names from below the DataModel down
	std::string path = script->getName();
	for (const Instance* parent = script->getParent(); parent && parent->getParent(); parent = parent->getParent())
		path = parent->getName() + "." + path;
	return path;
}

// STUB: PLAYER 0x0089eab0
// STUB: STUDIO 0x006ecca0
void ScriptDebugger::setScriptPath(std::string value)
{
	STUB(0x6ecca0);
}

// FUNCTION: PLAYER 0x00890680
// FUNCTION: STUDIO 0x004964d0
bool ScriptDebugger::isDebugging() const
{
	return !rootThread.empty();
}

// FUNCTION: PLAYER 0x008906b0
// FUNCTION: STUDIO 0x00496500
bool ScriptDebugger::isPaused() const
{
	return !pausedThread.empty();
}

// FUNCTION: PLAYER 0x0088fa00
// FUNCTION: STUDIO 0x00496530
int ScriptDebugger::getCurrentLine() const
{
	return currentLine;
}
}}

// 2013 has these too (named by the iOS build; bodies start from the 2016 source).
namespace RBX { namespace Scripting {
// FUNCTION: PLAYER 0x0088ff40
// FUNCTION: STUDIO 0x006dd710
void ScriptDebugger::verifyAddChild(const Instance* newChild) const
{
	if (!askForbidChild(newChild))
		return;

	throw std::runtime_error("Only DebuggerWatch and DebuggerBreakpoint can be children of ScriptDebugger");
}

















}}
