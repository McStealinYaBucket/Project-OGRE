/* Decal.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "Util/G3DCore.h"

#include "V8dataModel/FaceInstance.h"
#include "decomp.h"
#include "V8Tree/instance.h"
#include "Util/ContentId.h"

namespace RBX {

	extern const char* const sDecal;
	class Decal : public DescribedCreatable<Decal, FaceInstance, sDecal>
	{
		TextureId texture;
		float specular;
		float shiny;
		float transparency;

	public:
		Decal(void);

		static const Reflection::PropDescriptor<Decal, TextureId> prop_Texture;
		const TextureId& getTexture() const { return texture; }
		void setTexture(TextureId value);

		static const Reflection::PropDescriptor<Decal, float> prop_Specular;
		float getSpecular() const { return specular; }
		void setSpecular(float value);

		static const Reflection::PropDescriptor<Decal, float> prop_Shiny;
		float getShiny() const { return shiny; }
		void setShiny(float value);

		static const Reflection::PropDescriptor<Decal, float> prop_Transparency;
		float getTransparencyUi() const;
		float getTransparency() const { return transparency; }
		void setTransparency(float value);

		static const Reflection::PropDescriptor<Decal, float> prop_LocalTransparencyModifier;
		float getLocalTransparencyModifier() const {
	STUB(0x7d000004);
	return float();
}
		void setLocalTransparencyModifier(float value);

	};

	extern const char* const sDecalTexture;
	class DecalTexture : public DescribedCreatable<DecalTexture, Decal, sDecalTexture>
	{
		G3D::Vector2 studsPerTile;
	public:
		DecalTexture(void);

		const G3D::Vector2& getStudsPerTile() {
			return studsPerTile;
		}

		static const Reflection::PropDescriptor<DecalTexture, float> prop_StudsPerTileU;
		float getStudsPerTileU() const { return studsPerTile.x; }
		void setStudsPerTileU(float value);

		static const Reflection::PropDescriptor<DecalTexture, float> prop_StudsPerTileV;
		float getStudsPerTileV() const { return studsPerTile.y; }
		void setStudsPerTileV(float value);
	};

}
