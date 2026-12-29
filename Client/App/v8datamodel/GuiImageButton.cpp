/* App/v8datamodel/GuiImageButton.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "V8DataModel/GuiImageButton.h"

namespace RBX {
	const char* const sGuiImageButton = "ImageButton";
}

using namespace RBX;

REFLECTION_BEGIN();
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::PropDescriptor<GuiImageButton, RBX::TextureId> prop_Image("Image", "Data", &GuiImageButton::getImage, &GuiImageButton::setImage);

}
