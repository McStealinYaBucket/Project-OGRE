/* V8DataModel/CharacterMesh.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<CharacterMesh, CharacterAppearance> 0x2AC308;
     sCharacterMesh = "CharacterMesh".
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/CharacterMesh.h */

#pragma once

#include "V8DataModel/CharacterAppearance.h"

namespace RBX {

	extern const char* const sCharacterMesh;

	class CharacterMesh
		: public DescribedCreatable<CharacterMesh, CharacterAppearance, sCharacterMesh>
	{
	public:
		enum BodyPart
		{
			HEAD = 0,
			TORSO = 1,
			LEFTARM = 2,
			RIGHTARM = 3,
			LEFTLEG = 4,
			RIGHTLEG = 5,
		};

		CharacterMesh() {}
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x4];
		int baseTextureAssetId;	// +0x64
		int overlayTextureAssetId;	// +0x68
		int meshAssetId;	// +0x6c
		RBX::CharacterMesh::BodyPart bodyPart;	// +0x70

	public:
		RBX::CharacterMesh::BodyPart getBodyPart() const;
		void setBodyPart(RBX::CharacterMesh::BodyPart value);
	};

} // namespace RBX
