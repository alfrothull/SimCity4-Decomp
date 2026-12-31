// SC4TrainJunctionView::GetPathBitmap: the texture (a turn to either side or straight on) for one path of the junction, from
// the direction at the end of the path and the straight direction between its two tile edges.
// Member and parameter names are inferred. The vector class is one text for this function and the integrated sibling 0x005633C0,
// which fills the direction table: 0x005633C0 keeps its bytes with this class when its four edge points are set by constructor.
#include <math.h>
#include <vector>
#include "cS3DVector3.h"

extern const float DAT_00b0a13c_00564A60;            // 1.0f, a constant of this file
inline cS3DVector3 & Normalize(cS3DVector3 &v) { float inv = DAT_00b0a13c_00564A60 / v.Length(); v.x *= inv; v.y *= inv; v.z *= inv; return v; }
typedef std::vector<cS3DVector3> PathPoints_00564A60;

extern cS3DVector3 gEdgeDirections[4][4];   // 0x00B229B8, [i][j] = unit vector from edge i to edge j, filled by 0x005633C0
class cS3DTexture_00564A60;   // the caller 0x00564BE0 draws with it, 0x005633C0 loads the six from the texture manager
struct SC4TrainJunctionView_00564A60
{
	char pad_0x00[0x2c];
	cS3DTexture_00564A60 *bitmaps[6];   // +0x2c, pairs (plain, highlighted): positive turn, negative turn, straight on
	cS3DTexture_00564A60 *GetPathBitmap(unsigned char fromEdge, unsigned char toEdge, void *unused, const PathPoints_00564A60 *path, bool highlighted);
};

#pragma code_seg(".text$00564A60")
cS3DTexture_00564A60 *SC4TrainJunctionView_00564A60::GetPathBitmap(unsigned char fromEdge, unsigned char toEdge, void *, const PathPoints_00564A60 *path, bool highlighted)
{
	unsigned int index = path->size();
	if (index > 3)
		index -= 3;
	else
		index = 0;
	// horizontal direction over the last points of the path (the heights are made equal)
	cS3DVector3 last = path->back();
	cS3DVector3 previous = (*path)[index];
	previous.y = last.y;
	cS3DVector3 delta = last - previous;
	if (delta.Length() < 0.25f)
	{
		previous = (*path)[0];
		previous.y = last.y;
		delta = last - previous;
	}
	cS3DVector3 direction = Normalize(delta);   // the returned value is copied, as in 0x005633C0
	const cS3DVector3 &straight = gEdgeDirections[fromEdge][toEdge];
	float turn = direction.x * straight.z - direction.z * straight.x;
	if (turn < -0.25f)
		return highlighted ? bitmaps[3] : bitmaps[2];
	if (turn > 0.25f)
		return highlighted ? bitmaps[1] : bitmaps[0];
	return highlighted ? bitmaps[5] : bitmaps[4];
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
