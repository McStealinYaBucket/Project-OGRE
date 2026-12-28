/* GfxBase/RenderCaps.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "V8Tree/Instance.h"
#include <string>
#include "GfxBase/RenderSettings.h"

namespace RBX { 

	class RenderCaps
	{
		size_t vidMemSize;
		std::string gfxCardName;
		bool texturePowerOf2Only;
		bool supportsGBuffer;

		unsigned int skinningBoneCount;
	public:
		RenderCaps(std::string gfxCardName, size_t vidMemSize );

		void setTexturePowerOf2Only(bool b) { texturePowerOf2Only = b; }
        void setSupportsGBuffer(bool b) { supportsGBuffer = b; }
		void setSkinningBoneCount(unsigned int v) { skinningBoneCount = v; }

		size_t getVidMemSize() const { return vidMemSize; }

		bool getTexturePowerOf2Only() const { return texturePowerOf2Only; }
		const std::string& getGfxCardName() const { return gfxCardName; }

		bool getSupportsGBuffer() const { return supportsGBuffer; }
		
		unsigned int getSkinningBoneCount() const { return skinningBoneCount; }
	};

}