/* V8DataModel/ScriptDebugger.h -- October 2013 STUB (minimal shell).
   Evidence: SIMPLIFIED FactoryProduct<Scripting::ScriptDebugger, Instance> 0x178F80 (flattened from Scripting ns);
     sScriptDebugger = "ScriptDebugger".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/ScriptDebugger.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8DataModel/Script.h"
#include "reflection/Type.h"

#include "script/ThreadRef.h"

#include <boost/scoped_ptr.hpp>
#include <boost/unordered_map.hpp>

struct lua_Debug;

namespace RBX { namespace Scripting {
	class DebuggerBreakpoint;
	class DebuggerWatch;
	extern const char* const sScriptDebugger;

	class ScriptDebugger
		: public DescribedCreatable<ScriptDebugger, Instance, sScriptDebugger, Reflection::ClassDescriptor::PERSISTENT_HIDDEN, (Security::Permissions)2>
	{
	public:
		ScriptDebugger() : pausedInfo(NULL), currentLine(0), ignoreDebuggerBreaks(false) {}
	public:
		boost::shared_ptr<RBX::Instance> setBreakpoint_Reflection(int arg1);
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getBreakpoints_Reflection();
		boost::shared_ptr<RBX::Instance> addWatch_Reflection(std::string arg1);
		boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> getWatches_Reflection();
		RBX::Reflection::Variant getWatchValue_Reflection(boost::shared_ptr<RBX::Instance> arg1);
		void resume();
		void stepOver();
		void stepInto();
		void stepOut();
		boost::shared_ptr<std::vector<RBX::Reflection::Variant> const> getStack_Reflection();
		void setLocal(std::string arg1, RBX::Reflection::Variant arg2, int arg3);
		void setUpvalue(std::string arg1, RBX::Reflection::Variant arg2, int arg3);
		void setGlobal(std::string arg1, RBX::Reflection::Variant arg2);
		RBX::Script* getScript() const;
		std::string getScriptPath() const;
		void setScriptPath(std::string value);
		bool isDebugging() const;
		bool isPaused() const;
		int getCurrentLine() const;
		// inline reads seen in DebuggerClient (STUDIO 0x00498000)
		const boost::unordered_map<int, DebuggerBreakpoint*>& getBreakpointMap() const { return breakpoints; }
		const std::vector<DebuggerWatch*>& getWatchList() const { return watches; }
	public:
		void verifyAddChild(const Instance* newChild) const;
		bool askForbidChild(const Instance* instance) const;
		void verifySetParent(const Instance* newParent) const;
		void onChildAdded(Instance* child);
		void onChildRemoved(Instance* child);

		struct StackEntry
		{
			int frame;
			std::string name;
			std::string namewhat;
			std::string what;
			std::string source;
			int currentline;
			int linedefined;
			int lastlinedefined;
			weak_ptr<Script> script;
		};
		typedef std::vector<StackEntry> Stack;

		shared_ptr<DebuggerBreakpoint> findBreakpoint(int line);
		shared_ptr<DebuggerBreakpoint> setBreakpoint(int line);
		Reflection::Variant getWatchValue(DebuggerWatch* watch);
		Stack getStack();
		shared_ptr<const Reflection::ValueMap> getLocals(int stackFrame);
		shared_ptr<const Reflection::ValueMap> getUpvalues(int stackFrame);
		shared_ptr<const Reflection::ValueMap> getGlobals();
		void setScript(Script* value);
		void pause();

		static void hook(lua_State* L, lua_Debug* ar);
		static shared_ptr<Script> getScriptForLuaState(lua_State* L);

	private:
		// What a step or a pause waits for
		class ISpecialBreakpoint
		{
		public:
			virtual ~ISpecialBreakpoint() {}
			virtual bool hitTest(lua_State* L, lua_Debug* ar) = 0;
		};
		class StepInBreakpoint;
		class StepOverBreakpoint;
		class StepOutBreakpoint;
		class PauseNowBreakpoint;

		typedef boost::unordered_map<int, DebuggerBreakpoint*> Breakpoints;
		typedef std::vector<DebuggerWatch*> Watches;
		typedef boost::function<void(lua_State*, lua_Debug*)> HookFunction;

		Breakpoints breakpoints;							// 0x60
		Watches watches;									// 0x78
		boost::scoped_ptr<ISpecialBreakpoint> specialBreakpoint;	// 0x88
		shared_ptr<Script> script;							// 0x8c
		rbx::signals::scoped_connection scriptStartingConnection;	// 0x94
		rbx::signals::scoped_connection scriptStoppedConnection;	// 0x98
		Lua::WeakThreadRef rootThread;						// 0x9c
		HookFunction hookFunction;							// 0xb8
		Lua::WeakThreadRef pausedThread;					// 0xd8
		lua_Debug* pausedInfo;								// 0xf4, set while encounteredBreak is being raised
		int currentLine;									// 0xf8
		bool ignoreDebuggerBreaks;							// 0xfc

		static ScriptDebugger* findDebugger(lua_State* L);
		void onHook(lua_State* L, lua_Debug* ar);
		void onLineHook(lua_State* L, lua_Debug* ar);
		void onScriptStarting(lua_State* L);
		void onScriptStopped();
		void debuggerBreak(lua_State* L, lua_Debug* ar);
		static bool shouldBreak(DebuggerBreakpoint* breakpoint, lua_State* L);
		void step(ISpecialBreakpoint* breakpoint);

		static Stack readStack(lua_State* L);
		static shared_ptr<const Reflection::ValueMap> readLocals(int stackFrame, lua_State* L);
		static shared_ptr<const Reflection::ValueMap> readUpvalues(int stackFrame, lua_State* L);
		static shared_ptr<const Reflection::ValueMap> readGlobals(lua_State* L);

		template<class Result>
		Result withPausedThread(boost::function<Result(lua_State*, lua_Debug*)> function);
		template<class Result>
		void callFromHook(lua_State* L, lua_Debug* ar, boost::function<Result(lua_State*, lua_Debug*)> function, Result& result, shared_ptr<std::string>& error);

	public:
		rbx::signal<void(int)> encounteredBreak;						// 0x100
		rbx::signal<void()> resuming;									// 0x104
		rbx::signal<void(shared_ptr<Instance>)> breakpointAdded;		// 0x108
		rbx::signal<void(shared_ptr<Instance>)> breakpointRemoved;		// 0x10c
		rbx::signal<void(shared_ptr<Instance>)> watchAdded;				// 0x110
		rbx::signal<void(shared_ptr<Instance>)> watchRemoved;			// 0x114
	};

}} // namespace RBX::Scripting
