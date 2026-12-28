/* V8DataModel/Plugin.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Plugin, Instance> 0x6A25F4;
     sPlugin = "Plugin".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Plugin.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sPlugin;

	class Plugin
		: public DescribedCreatable<Plugin, Instance, sPlugin>
	{
	public:
		Plugin();
	private:
		char unk_60[0x1c];	// 2013 size 0x7c (create<Plugin>, PLAYER 0x67de40); fields not decompiled

	public:
		boost::shared_ptr<RBX::Instance> getMouseLua();
		void activate(bool arg1);
		boost::shared_ptr<RBX::Instance> createToolbar(std::string arg1);
	};

} // namespace RBX
