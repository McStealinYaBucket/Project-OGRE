/* V8DataModel/Light.h -- October 2013: Light, PointLight and SpotLight. SurfaceLight and Shadows do not exist yet.
   Layout: Light's setters (STUDIO 0x007d6470, 0x007d6570) and the range/angle setters 0x007d65c0..0x007d66a0. */

#pragma once

#include "V8Tree/Instance.h"
#include "V8DataModel/Effect.h"
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

namespace RBX {

	extern const char* const sLight;
	class Light
		: public DescribedNonCreatable<Light, Instance, sLight>
		, public Effect                         // +0x60
	{
	public:
		explicit Light(const char* name);
		virtual ~Light();

		bool getEnabled() const { return enabled; }
		void setEnabled(bool value);
		G3D::Color3 getColor() const { return color; }
		void setColor(G3D::Color3 value);
		float getBrightness() const { return brightness; }
		void setBrightness(float value);

		static Reflection::PropDescriptor<Light, bool> prop_Enabled;
		static Reflection::PropDescriptor<Light, G3D::Color3> prop_Color;
		static Reflection::PropDescriptor<Light, float> prop_Brightness;

	protected:
		/*override*/ bool askSetParent(const Instance* parent) const;
		/*override*/ bool askAddChild(const Instance* instance) const;

	private:
		bool enabled;                           // +0x64
		G3D::Color3 color;                      // +0x68
		float brightness;                       // +0x74
	};

	extern const char* const sPointLight;
	class PointLight
		: public DescribedCreatable<PointLight, Light, sPointLight>
	{
	public:
		PointLight();
		virtual ~PointLight();

		float getRange() const { return range; }
		void setRange(float value);

		static Reflection::PropDescriptor<PointLight, float> prop_Range;

	private:
		float range;                            // +0x78
	};

	extern const char* const sSpotLight;
	class SpotLight
		: public DescribedCreatable<SpotLight, Light, sSpotLight>
	{
	public:
		SpotLight();
		virtual ~SpotLight();

		float getRange() const { return range; }
		void setRange(float value);
		float getAngle() const { return angle; }
		void setAngle(float value);
		NormalId getFace() const { return face; }
		void setFace(NormalId value);

		static Reflection::PropDescriptor<SpotLight, float> prop_Range;
		static Reflection::PropDescriptor<SpotLight, float> prop_Angle;
		static Reflection::EnumPropDescriptor<SpotLight, NormalId> prop_Face;

	private:
		float range;                            // +0x78
		float angle;                            // +0x7c
		NormalId face;                          // +0x80
	};

} // namespace RBX
