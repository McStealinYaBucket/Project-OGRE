/* V8DataModel/DialogChoice.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<DialogChoice, Instance> 0x32F778 (Dialog itself has no symbols — deferred);
     sDialogChoice = "DialogChoice".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/DialogChoice.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sDialogChoice;

	class DialogChoice
		: public DescribedCreatable<DialogChoice, Instance, sDialogChoice>
	{
	public:
		DialogChoice();
	private:
		char unk_60[0x3c];	// 2013 size 0x9c (create<DialogChoice>, PLAYER 0x7799a0, STUDIO 0x724270); fields not decompiled

	public:
		std::string getUserDialog() const;
		void setUserDialog(std::string value);
		std::string getResponseDialog() const;
		void setResponseDialog(std::string value);
	};

} // namespace RBX
