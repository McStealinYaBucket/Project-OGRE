/* V8DataModel/Explosion.h -- October 2013 STUB (minimal shell).
   Evidence: FactoryProduct<Explosion, Instance>;
     sExplosion = "Explosion" (0.125 metadata class list).
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/Explosion.h */

#pragma once

#include "V8Tree/Instance.h"

namespace RBX {

	extern const char* const sExplosion;

	class Explosion
		: public DescribedCreatable<Explosion, Instance, sExplosion>
	{
	public:
		enum ExplosionType
		{
			NO_EFFECT = 0,
			NO_DEBRIS = 1,
			WITH_DEBRIS = 2,
		};

		Explosion() {}
	public:
		// Named from the reflection descriptors that bind them (offsets from the 2013 getters).
		char unk_60[0x28];
		G3D::Vector3 position;	// +0x88
		float blastRadius;	// +0x94
		float blastPressure;	// +0x98
		RBX::Explosion::ExplosionType explosionType;	// +0x9c
		rbx::signal<void (boost::shared_ptr<RBX::Instance>, float)> hitSignal;	// +0xa0

	public:
		float getBlastRadius() const;
		void setBlastRadius(float value);
		RBX::Explosion::ExplosionType getExplosionType() const;
		void setExplosionType(RBX::Explosion::ExplosionType value);
	};

} // namespace RBX
