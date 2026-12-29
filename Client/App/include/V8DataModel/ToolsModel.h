/* ToolsModel.h -- October 2013, from the 2013 bytes (STUDIO 0x00a4a2c0..0x00a4aa20). */

#pragma once

#include "V8Tree/Instance.h"
#include "V8DataModel/MouseCommand.h"

namespace RBX {

	// Acts on the topmost model under the mouse
	class ModelTool : public MouseCommand
	{
	private:
		typedef MouseCommand Super;

	protected:
		shared_ptr<Instance> topInstance;	// 0x40
		/*override*/ void onMouseHover(const UIEvent& uiEvent);
		/*override*/ void render3dAdorn(Adorn* adorn);

	public:
		ModelTool(Workspace* workspace);
		~ModelTool();
	};

	extern const char* const sAnchorTool;
	class AnchorTool : public Named<ModelTool, sAnchorTool>
	{
	private:
		bool allAnchored;	// 0x48
		/*override*/ void onMouseHover(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseUp(const UIEvent& uiEvent) {return shared_from(this);}
		/*override*/ const std::string getCursorName() const;
	public:
		AnchorTool(Workspace* workspace) : Named<ModelTool, sAnchorTool>(workspace), allAnchored(false) {}
	};

	extern const char* const sLockTool;
	class LockTool : public Named<ModelTool, sLockTool>
	{
	private:
		/*override*/ shared_ptr<MouseCommand> onMouseDown(const UIEvent& uiEvent);
		/*override*/ shared_ptr<MouseCommand> onMouseUp(const UIEvent& uiEvent) {return shared_from(this);}
		/*override*/ const std::string getCursorName() const;
	public:
		LockTool(Workspace* workspace) : Named<ModelTool, sLockTool>(workspace) {}
	};

} // namespace RBX
