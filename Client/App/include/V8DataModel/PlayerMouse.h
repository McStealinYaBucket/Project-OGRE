/* PlayerMouse.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2009 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "V8Tree/Instance.h"
#include "Util/ContentId.h"

#include "V8Datamodel/Mouse.h"
#include "V8Datamodel/Workspace.h"
namespace RBX {

	extern const char *const sPlayerMouse;

	class PlayerMouse : public DescribedNonCreatable<PlayerMouse, Mouse, sPlayerMouse>
	{
	private:
		typedef DescribedNonCreatable<PlayerMouse, Mouse, sPlayerMouse> Super;
	public:

		PlayerMouse();
		~PlayerMouse();

		TextureId getIcon() const;
		void setIcon(const TextureId& value);
	};

} // namespace
