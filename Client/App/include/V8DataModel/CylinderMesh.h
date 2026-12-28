/* CylinderMesh.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
/* Copyright 2003-2007 ROBLOX Corporation, All Rights Reserved */

#pragma once
#include "V8Tree/Instance.h"

#include "BevelMesh.h"

namespace RBX
{
	extern const char* const sCylinderMesh;
	class CylinderMesh 
		: public DescribedCreatable<CylinderMesh, BevelMesh, sCylinderMesh>
	{
	public:
		CylinderMesh(){}
	};
}