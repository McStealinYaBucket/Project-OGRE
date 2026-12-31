/* CornerWedgePoly.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "Util/G3DCore.h"
#include "Util/NormalId.h"

#include "V8World/Poly.h"
#include "V8World/GeometryPool.h"
#include "V8World/CornerWedgeMesh.h"
#include "V8World/BlockMesh.h"
//- #include "V8World/BulletGeometryPoolObjects.h"

namespace RBX {

	class CornerWedgePoly : public Poly {
	public:
		typedef GeometryPool<Vector3, POLY::CornerWedgeMesh, Vector3Comparer> CornerWedgeMeshPool;
		

		/*override*/ Matrix3 getMoment(float mass) const;
		/*override*/ Vector3 getCofmOffset() const;
		/*override*/ CoordinateFrame getSurfaceCoordInBody( const size_t surfaceId ) const;
		/*override*/ bool isGeometryOrthogonal( void ) const { return false; }
		
		/*override*/ void setSize(const G3D::Vector3& _size);

	private:
		typedef Poly Super;

		boost::shared_ptr<CornerWedgeMeshPool::Token> aCornerWedgeMesh;
		

		/*override*/ virtual Vector3 getCenterToCorner(const Matrix3& rotation) const;

        

	protected:
		// Geometry Overrides
		/*override*/ virtual GeometryType getGeometryType() const	{return GEOMETRY_CORNERWEDGE;}
		
		// Poly Overrides
		/*override*/ void buildMesh();
		/*override*/ size_t getFaceFromLegacyNormalId( const NormalId nId ) const;

	};

} // namespace
