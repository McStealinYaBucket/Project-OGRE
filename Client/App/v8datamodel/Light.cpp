/* App/v8datamodel/Light.cpp -- October 2013: Light, PointLight, SpotLight.
   Descriptors in the order of their dynamic initializers (STUDIO 0x00b23d00..0x00b23ee0). */

#include "stdafx.h"

#include "V8DataModel/Light.h"
#include "V8DataModel/PartInstance.h"

namespace RBX {

const char* const sLight = "Light";
const char* const sPointLight = "PointLight";
const char* const sSpotLight = "SpotLight";

REFLECTION_BEGIN();
Reflection::PropDescriptor<Light, bool> Light::prop_Enabled("Enabled", category_Appearance, &Light::getEnabled, &Light::setEnabled);
Reflection::PropDescriptor<Light, G3D::Color3> Light::prop_Color("Color", category_Appearance, &Light::getColor, &Light::setColor);
Reflection::PropDescriptor<Light, float> Light::prop_Brightness("Brightness", category_Appearance, &Light::getBrightness, &Light::setBrightness);

Reflection::PropDescriptor<PointLight, float> PointLight::prop_Range("Range", category_Appearance, &PointLight::getRange, &PointLight::setRange);

Reflection::PropDescriptor<SpotLight, float> SpotLight::prop_Range("Range", category_Appearance, &SpotLight::getRange, &SpotLight::setRange);
Reflection::PropDescriptor<SpotLight, float> SpotLight::prop_Angle("Angle", category_Appearance, &SpotLight::getAngle, &SpotLight::setAngle);
Reflection::EnumPropDescriptor<SpotLight, NormalId> SpotLight::prop_Face("Face", category_Appearance, &SpotLight::getFace, &SpotLight::setFace);
REFLECTION_END();

Light::Light(const char* name)
	: DescribedNonCreatable<Light, Instance, sLight>(name)
	, enabled(true)
	, color(G3D::Color3::white())
	, brightness(1.0f)
{
}

Light::~Light()
{
}

void Light::setEnabled(bool value)
{
	if (value != enabled)
	{
		enabled = value;
		raisePropertyChanged(prop_Enabled);
	}
}

void Light::setColor(G3D::Color3 value)
{
	if (color != value)
	{
		color = value;
		raisePropertyChanged(prop_Color);
	}
}

void Light::setBrightness(float value)
{
	value = std::max(value, 0.0f);
	if (brightness != value)
	{
		brightness = value;
		raisePropertyChanged(prop_Brightness);
	}
}

// FUNCTION: STUDIO 0x007d75c0
bool Light::askSetParent(const Instance* parent) const
{
	return Instance::isA<PartInstance>(parent);
}

bool Light::askAddChild(const Instance* instance) const
{
	return true;
}

PointLight::PointLight()
	: DescribedCreatable<PointLight, Light, sPointLight>("PointLight")
	, range(8.0f)
{
}

PointLight::~PointLight()
{
}

// Range is limited to what the renderer handles.
void PointLight::setRange(float value)
{
	value = std::min(std::max(value, 0.0f), 60.0f);
	if (range != value)
	{
		range = value;
		raisePropertyChanged(prop_Range);
	}
}

SpotLight::SpotLight()
	: DescribedCreatable<SpotLight, Light, sSpotLight>("SpotLight")
	, range(16.0f)
	, angle(90.0f)
	, face(NORM_Z_NEG)
{
}

SpotLight::~SpotLight()
{
}

void SpotLight::setRange(float value)
{
	value = std::min(std::max(value, 0.0f), 60.0f);
	if (range != value)
	{
		range = value;
		raisePropertyChanged(prop_Range);
	}
}

void SpotLight::setAngle(float value)
{
	value = std::min(std::max(value, 0.0f), 180.0f);
	if (angle != value)
	{
		angle = value;
		raisePropertyChanged(prop_Angle);
	}
}

void SpotLight::setFace(NormalId value)
{
	if (face != value)
	{
		face = value;
		raisePropertyChanged(prop_Face);
	}
}





} // namespace RBX
