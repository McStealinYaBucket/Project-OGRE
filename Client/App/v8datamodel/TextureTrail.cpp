/* TextureTrail.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "V8DataModel/TextureTrail.h"

#include "Gui/Adorn.h"
//- #include "GfxBase/TextureProxyBase.h"
#include "rbx/rbxTime.h"
#include "reflection/reflection.h"
#include "Util/ContentId.h"
#include "V8DataModel/Camera.h"
#include "V8DataModel/GuiBase3d.h"
#include "V8DataModel/PartInstance.h"
#include "V8DataModel/Workspace.h"
#include "V8Tree/Service.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::RefPropDescriptor<TextureTrail, RBX::PartInstance> prop_From("From", "Data", &TextureTrail::getFrom, &TextureTrail::setFrom, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::RefPropDescriptor<TextureTrail, RBX::PartInstance> prop_To("To", "Data", &TextureTrail::getTo, &TextureTrail::setTo, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::PropDescriptor<TextureTrail, RBX::TextureId> prop_Texture("Texture", "Appearance", &TextureTrail::getTexture, &TextureTrail::setTexture, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::PropDescriptor<TextureTrail, G3D::Vector2> prop_TextureSize("TextureSize", "Appearance", &TextureTrail::getTextureSize, &TextureTrail::setTextureSize, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::PropDescriptor<TextureTrail, float> prop_Velocity("Velocity", "Data", &TextureTrail::getVelocity, &TextureTrail::setVelocity, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::PropDescriptor<TextureTrail, float> prop_StudsBetweenTextures("StudsBetweenTextures", "Data", &TextureTrail::getStudsBetweenTextures, &TextureTrail::setStudsBetweenTextures, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
static Reflection::PropDescriptor<TextureTrail, float> prop_CycleOffset("CycleOffset", "Data", &TextureTrail::getCycleOffset, &TextureTrail::setCycleOffset, Reflection::PropertyDescriptor::STANDARD, Security::RobloxPlace);
}

namespace RBX {

const char* const sTextureTrail = "TextureTrail";








// FUNCTION: PLAYER 0x0093a1e0
// FUNCTION: STUDIO 0x00963730
TextureTrail::TextureTrail()
	: DescribedCreatable<TextureTrail, GuiBase3d, sTextureTrail>(sTextureTrail),
	textureSize(1, 1),
	velocity(2.0f),
	studsBetweenTextures(4.0f),
	cycleOffset(0.0f)
{
}

// STUB: PLAYER 0x00939b50
// FUNCTION: STUDIO 0x00963060
void TextureTrail::setFrom(PartInstance* value) {
	setPartInstance(from, value, prop_From);
}

PartInstance* TextureTrail::getFrom() const {
	return from.lock().get();
}

// FUNCTION: PLAYER 0x00939b70
// FUNCTION: STUDIO 0x00963080
void TextureTrail::setTo(PartInstance* value) {
	setPartInstance(to, value, prop_To);
}

PartInstance* TextureTrail::getTo() const {
	return to.lock().get();
}

void TextureTrail::setTexture(TextureId texture) {
	this->texture = texture;
}

TextureId TextureTrail::getTexture() const {
	return texture;
}

void TextureTrail::setTextureSize(Vector2 textureSize) {
	this->textureSize.x = textureSize.x;
	this->textureSize.y = textureSize.y;
}

Vector2 TextureTrail::getTextureSize() const {
	return textureSize;
}

void TextureTrail::setVelocity(float velocity) {
	this->velocity = velocity;
}

float TextureTrail::getVelocity() const {
	return velocity;
}

void TextureTrail::setStudsBetweenTextures(float spacing) {
	this->studsBetweenTextures = spacing;
}

float TextureTrail::getStudsBetweenTextures() const {
	return studsBetweenTextures;
}

void TextureTrail::setCycleOffset(float cycleOffset) {
	this->cycleOffset = cycleOffset;
}

float TextureTrail::getCycleOffset() const {
	return cycleOffset;
}

void TextureTrail::render3dAdorn(Adorn *adorn) {
	STUB(0x7d000155);
}

void TextureTrail::renderInternal(
		const Workspace* workspace, const Camera* camera,
		const Vector3& fromPosition, const Vector3& toPosition,
		const TextureId& texture, std::string context, const Vector2& textureSize,
		float velocity, float studsBetweenTextures, float cycleOffset,
		const Color4& color, Adorn* adorn) {
	STUB(0x7d000154);
}

void TextureTrail::setPartInstance(weak_ptr<PartInstance>& data,
		PartInstance* newValue, const PartProp& prop) {
	if(data.lock().get() != newValue){
		data = shared_from(newValue);
		raisePropertyChanged(prop);
	}
}

bool TextureTrail::getPosition(const weak_ptr<PartInstance>& dataSource,
		Vector3* out) {
	PartInstance* dataPtr = dataSource.lock().get();
	if (dataPtr) {
		(*out) = dataPtr->getTranslationUi();
		return true;
	}
	return false;
}

}
