/* RightAngleRampPoly.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

#include "V8World/Poly.h"
#include "V8World/GeometryPool.h"
#include "V8World/RightAngleRampMesh.h"
#include "V8World/BlockMesh.h"

namespace RBX {

	class RightAngleRampPoly : public Poly {
	public:
		typedef GeometryPool<Vector3, POLY::RightAngleRampMesh, Vector3Comparer> RightAngleRampMeshPool;

		/*override*/ Matrix3 getMoment(float mass) const;
		/*override*/ Vector3 getCofmOffset() const;
		/*override*/ bool isGeometryOrthogonal( void ) const { return false; }
		

	private:
		boost::shared_ptr<RightAngleRampMeshPool::Token> aRightAngleRampMesh;

	protected:
		// Geometry Overrides
		/*override*/ virtual GeometryType getGeometryType() const	{return GEOMETRY_RIGHTANGLERAMP;}
		
		// Poly Overrides
		/*override*/ void buildMesh();
		/*override*/ size_t getFaceFromLegacyNormalId( const NormalId nId ) const;

	};

} // namespace
