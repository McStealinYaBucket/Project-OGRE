

// --- 2016 members 2013 code calls: functions ours lacked (wave 25; from the March 2016 source, STUB until the bytes agree) ---
#include "Util/IndexBox.h"
#include "rbx/Debug.h"
#include "Util/Math.h"
#include "decomp.h"
namespace RBX {
IndexBox::IndexBox() {
}

// STUB: PLAYER 0x0074f2e0
// STUB: STUDIO 0x0088f2f0
IndexBox::IndexBox(const Vector3& min, const Vector3& max)
{
	RBXASSERT(Math::lessThan(min, max));

	corner[0].x = corner[1].x = corner[2].x = corner[3].x = max.x;
	corner[4].x = corner[5].x = corner[6].x = corner[7].x = min.x;

	corner[0].y = corner[1].y = corner[4].y = corner[5].y = max.y;
	corner[2].y = corner[3].y = corner[6].y = corner[7].y = min.y;

	corner[0].z = corner[2].z = corner[4].z = corner[6].z = max.z;
	corner[1].z = corner[3].z = corner[5].z = corner[7].z = min.z;
}


Vector3 IndexBox::getCenter() const {
    Vector3 c = corner[0];

    for (int i = 1; i < 8; i++) {
        c += corner[i];
    }

    return c / 8;
}

// FUNCTION: PLAYER 0x0074f130
// FUNCTION: STUDIO 0x0088f200
void IndexBox::getFaceCorners(int f, Vector3& v0, Vector3& v1, Vector3& v2, Vector3& v3) const 
{
    v0 = corner[ INDEXBOX_FACE_TO_VERTEX[f][0] ];
    v1 = corner[ INDEXBOX_FACE_TO_VERTEX[f][1] ];
    v2 = corner[ INDEXBOX_FACE_TO_VERTEX[f][2] ];
    v3 = corner[ INDEXBOX_FACE_TO_VERTEX[f][3] ];












































































































    RBXASSERT((f >= 0) && (f < 6));
}

void IndexBox::getEdge(
    int                     e,
    Vector3&           v0,
    Vector3&           v1,
    Vector3&           nL,
    Vector3&           nR) const {

    RBXASSERT(e < 12);
    v0 = corner[ INDEXBOX_EDGE_TO_VERTEX_AND_NORMALS[e][0] ];
    v1 = corner[ INDEXBOX_EDGE_TO_VERTEX_AND_NORMALS[e][1] ];
    nL = ((Vector3*)INDEXBOX_FACE_TO_NORMAL)[ INDEXBOX_EDGE_TO_VERTEX_AND_NORMALS[e][2] ];
    nR = ((Vector3*)INDEXBOX_FACE_TO_NORMAL)[ INDEXBOX_EDGE_TO_VERTEX_AND_NORMALS[e][3] ];
}

void IndexBox::getTextureCornersCentered(int f, const Vector3& halfSize, Vector2& t0, Vector2& t1, 
								 Vector2& t2, Vector2& t3)
{
	float face1, face2;
	switch (f) {
		case 0:		face1 = halfSize[2];	face2 = halfSize[1];	break;
		case 1:		face1 = halfSize[2];	face2 = halfSize[0];	break;
		case 2:		face1 = halfSize[0];	face2 = halfSize[1];	break;
		case 3:		face1 = halfSize[2];	face2 = halfSize[1];	break;
		case 4:		face1 = halfSize[0];	face2 = halfSize[2];	break;
		case 5:		face1 = halfSize[1];	face2 = halfSize[0];	break;
		default:	
			RBXASSERT(false);
			face1 = 0;	
			face2 = 0;	
			break;
	}

	float minX = -face1 + 0.5f;
	float minY = -face2 + 0.5f;
	float maxX = face1 + 0.5f;
	float maxY = face2 + 0.5f;

	t0 = Vector2(minX, minY);
	t1 = Vector2(maxX, minY);
	t2 = Vector2(maxX, maxY);
	t3 = Vector2(minX, maxY);
}

void IndexBox::getTextureCornersGrid(int f, const Vector3& halfSize, Vector2& t0, Vector2& t1, 
								 Vector2& t2, Vector2& t3)
{
	float face1, face2;
	switch (f) {
		case 0:		face1 = halfSize[2];	face2 = halfSize[1];	break;
		case 1:		face1 = halfSize[2];	face2 = halfSize[0];	break;
		case 2:		face1 = halfSize[0];	face2 = halfSize[1];	break;
		case 3:		face1 = halfSize[2];	face2 = halfSize[1];	break;
		case 4:		face1 = halfSize[0];	face2 = halfSize[2];	break;
		case 5:		face1 = halfSize[1];	face2 = halfSize[0];	break;
		default: RBXASSERT(false); face1 = 0; face2 = 0; break;
	}

	float minX = 0;
	float minY = 0;
	float maxX = face1*2;
	float maxY = face2*2;

	t0 = Vector2(minX, minY);
	t1 = Vector2(maxX, minY);
	t2 = Vector2(maxX, maxY);
	t3 = Vector2(minX, maxY);
}

bool IndexBox::culledBy(const Plane* plane, int numPlanes) const {

    // See if there is one plane for which all
    // of the vertices are on the wrong side
    for (int p = 0; p < numPlanes; p++) {
        bool culled = true;
        int v = 0;

        // Assume this plane culls all points.  See if there is a point
        // not culled by the plane.
        while ((v < 8) && culled) {
            culled = !plane[p].halfSpaceContains(corner[v]);
            v++;
        }

        if (culled) {
            // This plane culled the IndexBox
            return true;
        }
    }

    // None of the planes could cull this IndexBox
    return false;
}

bool IndexBox::contains(
    const Vector3&      point) const {

    // Form axes from three edges, transform the point into that
    // space, and perform 3 interval tests

    Vector3 u = corner[4] - corner[0];
    Vector3 v = corner[3] - corner[0];
    Vector3 w = corner[1] - corner[0];

	Matrix3 M = Matrix3(u.x, v.x, w.x,
		                        u.y, v.y, w.y,
				                u.z, v.z, w.z);

    // M^-1 * (point - corner[0]) = point in unit cube's object space
    // compute the inverse of M
    Vector3 osPoint = M.inverse() * (point - corner[0]);

    return
        (osPoint.x >= 0) && 
        (osPoint.y >= 0) &&
        (osPoint.z >= 0) &&
        (osPoint.x <= 1) &&
        (osPoint.y <= 1) &&
        (osPoint.z <= 1);
}
}
// --- end of 2016 members ---

namespace RBX {
const float IndexBox::INDEXBOX_FACE_TO_NORMAL[6][3] = 
{
// x     y       z
1.0,	0.0,	0.0,
0.0,	1.0,	0.0,
0.0,	0.0,	1.0, 
-1.0,	0.0,	0.0,
0.0,	-1.0,	0.0,
0.0,	0.0,	-1.0
};

const int IndexBox::INDEXBOX_FACE_TO_VERTEX[6][4] = 
{
1,0,2,3,		// x+
0,1,5,4,		// y+
0,4,6,2,		// z+
4,5,7,6,		// x-
2,6,7,3,		// y-
1,3,7,5			// z-
};

const int IndexBox::INDEXBOX_EDGE_TO_VERTEX_AND_NORMALS[12][4] = 
{
//  v0 v1 nL nR
    0, 2, 0, 2, 
    2, 3, 0, 4,
    3, 1, 0, 5,
    1, 0, 0, 1,

    0, 4, 2, 1,
    2, 6, 4, 2,
    3, 7, 5, 4,
    1, 5, 1, 5,

    6, 4, 3, 2,
    4, 5, 3, 1,
    5, 7, 3, 5,
    7, 6, 3, 4
};

const int IndexBox::INDEXBOX_FACE_EDGE_TO_NORMAL[6][4] = 
{
1,2,4,5,		// x+:	Normals are y+, z+, y-, z-, 
0,5,3,2,		// y+:	Normals are x+, z-, x-, z+
1,3,4,0,		// z+	Normals are y+, x-, y-, x+
1,5,4,2,		// x-	Normals are y+, z-, y-, z+
2,3,5,0,		// y-	Normals are z+, x-, z-, x+
0,4,3,1			// z-	Normals are x+, y-, x-, y+
};

}
