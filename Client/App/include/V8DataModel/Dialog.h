/* V8DataModel/Dialog.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<DialogRoot, Instance> 0x32F6B0 (Creator 0x331DEC); sDialogRoot="Dialog";
     sDialogRoot = "Dialog".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Dialog.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sDialogRoot;

	class DialogRoot
		: public DescribedCreatable<DialogRoot, Instance, sDialogRoot>
	{
	public:
		// Names and values: EnumDesc ctor STUDIO 0x0093fec0.
		enum DialogTone { NEUTRAL_DIALOG_TONE = 0, FRIENDLY_DIALOG_TONE = 1, ENEMY_DIALOG_TONE = 2 };
		// Names and values: EnumDesc ctor STUDIO 0x0093fda0.
		enum DialogPurpose { QUEST_DIALOG_PURPOSE = 0, HELP_DIALOG_PURPOSE = 1, SHOP_DIALOG_PURPOSE = 2 };
		DialogRoot() {}

	public:
		std::string getInitialPrompt() const;
		void setInitialPrompt(std::string value);
		RBX::DialogRoot::DialogPurpose getDialogPurpose() const;
		void setDialogPurpose(RBX::DialogRoot::DialogPurpose value);
		RBX::DialogRoot::DialogTone getDialogTone() const;
		void setDialogTone(RBX::DialogRoot::DialogTone value);
		float getConversationDistance() const;
		void setConversationDistance(float value);
		bool getInUse() const;
		void setInUse(bool value);
		void signalDialogChoice(boost::shared_ptr<RBX::Instance> arg1, boost::shared_ptr<RBX::Instance> arg2);
	};

} // namespace RBX
