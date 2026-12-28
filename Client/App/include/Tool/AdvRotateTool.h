/* AdvRotateTool.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2005 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "Util/G3DCore.h"
#include "V8Tree/Instance.h"
#include "Util/NormalId.h"

#include "Tool/AdvMoveTool.h"

namespace RBX {

	extern const char* const sAdvRotateTool;
	class AdvRotateTool : public Named<AdvMoveToolBase, sAdvRotateTool>
	{
	private:
		typedef Named<AdvMoveToolBase, sAdvRotateTool> Super;
		
        int getNormalMask() const;

        mutable NormalId    mOverHandleNormalId;

    protected:

        virtual Color3 getHandleColor() const {return Color3::green();}
		virtual HandleType getDragType() const {return HANDLE_ROTATE;}		
        virtual bool getLocalSpaceMode() const;
		virtual bool getOverHandle(const UIEvent& uiEvent, Vector3& hitPointWorld, NormalId& normalId) const;
        
	public:
		AdvRotateTool(Workspace* workspace) : 
            Named<AdvMoveToolBase, sAdvRotateTool>(workspace),
            mOverHandleNormalId(NORM_UNDEFINED)
		{}

		/*override*/ shared_ptr<MouseCommand> isSticky() const {return Creatable<MouseCommand>::create<AdvRotateTool>(workspace);}
		/*override*/ void render2d(Adorn* adorn);
		/*override*/ void render3dAdorn(Adorn* adorn);

	};



} // namespace RBX
