/* App/v8datamodel/GuiImageButton.cpp -- October 2013 STUB. TODO: full decompile. */

#include "stdafx.h"
#include "V8DataModel/ContentIdProperty.h"

#include "V8DataModel/GuiImageButton.h"
#include "V8Tree/Verb.h"
#include "Gui/Adorn.h"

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

namespace RBX {

	// 2013 also remaps the image by the ImageRect properties; this class has no storage for them yet.
	// STUB: STUDIO 0x00852190
	void GuiImageButton::render2d(Adorn* adorn)
	{
		G3D::Rect2D rect;
		render2dButtonImpl(adorn, rect);

		const undefined4 state = getWidgetState();
		if (verb && verb->isSelected())
			setWidgetState(2);

		G3D::Vector2 imageSize(0.0f, 0.0f);
		if (drawImage.setImage(adorn, image, imageState, &imageSize))
		{
			G3D::Vector2 texul(0.0f, 0.0f);
			G3D::Vector2 texbr(0.0f, 0.0f);
			drawImage.computeUV(texul, texbr, G3D::Vector2(0.0f, 0.0f), G3D::Vector2(0.0f, 0.0f), imageSize);
			if (verb)
				setActiveFlag(verb->isEnabled());
			GuiObject* clippingObject = firstAncestorClipping();
			if (!clippingObject)
				drawImage.render2d(adorn, getActive(), Rect(rect), texul, texbr, getWidgetState(), selected);
			else
				drawImage.render2d(adorn, true, Rect(rect), Rect(clippingObject->getClippedRect()), texul, texbr, 0, false);
		}
		renderSelectionBox(adorn);
		setWidgetState(state);
	}

} // namespace RBX
