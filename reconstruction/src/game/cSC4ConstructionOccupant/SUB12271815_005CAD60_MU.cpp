// cSC4ConstructionOccupant::RebuildModel: fills the vertex arrays of the scaffold around the building: the four walls, the
// walkway on top (outer and inner edge) and the four corner posts. Member names are taken from what this function and
// 0x005CC020 do with them.
#include <algorithm>
#include <string.h>
#include "cS3DVector3.h"
#include "cS3DVector2.h"
#include "cISC4BuildingOccupant.h"
#include "cISC4Occupant.h"
#include "cISTETerrain.h"

extern float DAT_00b0a7c8_005CAD60;                                     // 3.0f until StaticInit reads the property; height of one floor
extern float DAT_00b0a7cc_005CAD60;                                     // 1.0f, width of a corner post
extern float DAT_00b0a7d0_005CAD60;                                     // 1.0f, distance from the building to the scaffold
extern float DAT_00b0a7d4_005CAD60;                                     // 2.0f, width of the walkway
extern float DAT_00b22f88_005CAD60;                                     // texture coordinates per metre
extern float DAT_00b22f98_005CAD60;                                     // start value of a coordinate; no direct write in the exe (0.0f)

struct cS3DBox3_005CAD60
{
	cS3DVector3 min, max;
};

struct tScaffoldVertex_005CAD60                                         // 20 bytes
{
	float x, y, z, u, v;

	// a point of the walkway, the texture lies flat on it
	void Set(const cS3DVector3 &point) { x = point.x; y = point.y; z = point.z; u = point.x * DAT_00b22f88_005CAD60; v = point.z * DAT_00b22f88_005CAD60; }
	// a corner of the box moved by an offset, at the given height
	void SetPosition(const cS3DVector3 &corner, const cS3DVector2 &offset, const float &height) { x = corner.x + offset.x; y = height; z = corner.z + offset.y; }
};
struct tPostVertex_005CAD60                                             // 16 bytes
{
	float x, y, z;
	unsigned char color[4];                                     // [3] is alpha
};

extern cISTETerrain *DAT_00b43cf4_005CAD60;

// corners of a box for the four vertices of each side; corner: bit 0 = the far x side, bit 1 = the far z side
static const int kSideCorners[4][4] = { { 0, 0, 1, 1 }, { 2, 2, 3, 3 }, { 3, 3, 1, 1 }, { 0, 0, 2, 2 } };   // 0x00AA1FA8

inline int FloorToInt_005CAD60(float value)
{
	float shifted = value - 0.5f + 12582912.0f;
	int result = *reinterpret_cast<int *>(&shifted) - 0x4B400000;
	if (static_cast<float>(result + 1) == value)
		result = result + 1;
	return result;
}

class cSC4ConstructionOccupant_005CAD60
{
public:
	void RebuildModel();

private:
	unsigned char pad_0x000[0x6c];
	cISC4BuildingOccupant *mBuilding;                           // +0x6c
	unsigned char pad_0x070[0xa8 - 0x70];
	cS3DBox3_005CAD60 mOuterBox;                                         // +0xa8, with the corner posts
	cS3DBox3_005CAD60 mScaffoldBox;                                      // +0xc0
	unsigned char pad_0x0d8[4];
	tScaffoldVertex_005CAD60 *mWalls[4];                                 // +0xdc, 4 vertices each
	tScaffoldVertex_005CAD60 *mWalkway;                                  // +0xec, 4 vertices for each side
	tScaffoldVertex_005CAD60 *mInnerEdge;                                // +0xf0, 4 vertices
	tPostVertex_005CAD60 *mPosts;                                        // +0xf4, 20 vertices for each corner
	unsigned char pad_0x0f8[0x100 - 0xf8];
	bool mNeedsRotationChange;                                  // +0x100, Draw then calls DoRotationChange (0x005CB7C0)
	unsigned char pad_0x101[0x150 - 0x101];
	uint32_t mFloorCount;                                       // +0x150
	unsigned char pad_0x154[4];
	float mHeight;                                              // +0x158
	float mGroundHeight;                                        // +0x15c
};

#pragma code_seg(".text$005CAD60")
void cSC4ConstructionOccupant_005CAD60::RebuildModel()
{
	for (int wall = 0; wall < 4; ++wall)
	{
		if (!mWalls[wall])
		{
			mWalls[wall] = new tScaffoldVertex_005CAD60[4];
			memset(mWalls[wall], 0, 4 * sizeof(tScaffoldVertex_005CAD60));
		}
	}
	if (!mWalkway)
		mWalkway = new tScaffoldVertex_005CAD60[4 * 4];
	if (!mInnerEdge)
		mInnerEdge = new tScaffoldVertex_005CAD60[4];
	if (!mPosts)
		mPosts = new tPostVertex_005CAD60[4 * 20];

	cS3DVector3 min;
	cS3DVector3 max;
	mBuilding->AsOccupant()->GetBoundingBox(&min, &max);

	// the scaffold stands on the lowest corner of the ground
	cISTETerrain *terrain = DAT_00b43cf4_005CAD60;
	float ground = min.y;
	float altitude = terrain->GetAltitude(min.x, min.z);
	ground = std::min(ground, altitude);
	altitude = terrain->GetAltitude(max.x, min.z);
	ground = std::min(ground, altitude);
	altitude = terrain->GetAltitude(min.x, max.z);
	ground = std::min(ground, altitude);
	altitude = terrain->GetAltitude(max.x, max.z);
	ground = std::min(ground, altitude);
	mGroundHeight = min.y + 0.1;
	min.y = ground;
	min.x -= DAT_00b0a7d0_005CAD60;
	min.z -= DAT_00b0a7d0_005CAD60;
	max.x += DAT_00b0a7d0_005CAD60;
	max.z += DAT_00b0a7d0_005CAD60;

	mHeight = max.y - mGroundHeight;
	mFloorCount = FloorToInt_005CAD60(mHeight / DAT_00b0a7c8_005CAD60) + 1;
	if (mFloorCount < 1)
		mFloorCount = 1;
	mHeight = mFloorCount * DAT_00b0a7c8_005CAD60;

	cS3DVector3 corners[4];
	corners[0] = min;
	corners[1] = corners[0];
	corners[1].x = max.x;
	corners[2] = corners[0];
	corners[2].z = max.z;
	corners[3] = max;
	corners[3].y = min.y;

	for (int side = 0; side <= 3; ++side)
	{
		for (int j = 0; j < 4; ++j)
		{
			tScaffoldVertex_005CAD60 &vertex = mWalls[side][j];
			const cS3DVector3 &corner = corners[kSideCorners[side][j]];
			vertex.x = corner.x;
			vertex.z = corner.z;
			vertex.y = (j == 1 || j == 2) ? max.y : min.y;
		}
	}

	for (int i = 0; i < 4; ++i)
	{
		cS3DVector3 points[4] = { cS3DVector3(DAT_00b22f98_005CAD60), cS3DVector3(DAT_00b22f98_005CAD60), cS3DVector3(DAT_00b22f98_005CAD60), cS3DVector3(DAT_00b22f98_005CAD60) };
		switch (i)
		{
		case 0:
			points[0].Set(corners[0].x, max.y, corners[0].z + DAT_00b0a7d4_005CAD60);
			points[1].Set(corners[0].x, max.y, corners[0].z);
			points[2].Set(corners[1].x, max.y, corners[1].z);
			points[3].Set(corners[1].x, max.y, corners[1].z + DAT_00b0a7d4_005CAD60);
			break;
		case 1:
			points[0].Set(corners[3].x - DAT_00b0a7d4_005CAD60, max.y, corners[3].z - DAT_00b0a7d4_005CAD60);
			points[1].Set(corners[1].x - DAT_00b0a7d4_005CAD60, max.y, corners[1].z + DAT_00b0a7d4_005CAD60);
			points[2].Set(corners[1].x, max.y, corners[1].z + DAT_00b0a7d4_005CAD60);
			points[3].Set(corners[3].x, max.y, corners[3].z - DAT_00b0a7d4_005CAD60);
			break;
		case 2:
			points[0].Set(corners[2].x, max.y, corners[2].z);
			points[1].Set(corners[2].x, max.y, corners[2].z - DAT_00b0a7d4_005CAD60);
			points[2].Set(corners[3].x, max.y, corners[3].z - DAT_00b0a7d4_005CAD60);
			points[3].Set(corners[3].x, max.y, corners[3].z);
			break;
		case 3:
			points[0].Set(corners[2].x, max.y, corners[2].z - DAT_00b0a7d4_005CAD60);
			points[1].Set(corners[0].x, max.y, corners[0].z + DAT_00b0a7d4_005CAD60);
			points[2].Set(corners[0].x + DAT_00b0a7d4_005CAD60, max.y, corners[0].z + DAT_00b0a7d4_005CAD60);
			points[3].Set(corners[2].x + DAT_00b0a7d4_005CAD60, max.y, corners[2].z - DAT_00b0a7d4_005CAD60);
			break;
		}
		for (int j = 0; j < 4; ++j)
			mWalkway[i * 4 + j].Set(points[j]);
	}

	const int kTopOrder[4] = { 2, 0, 1, 3 };                    // the corners in the order of the vertices of a horizontal quad
	static cS3DVector2 insets[4] =
	{
		cS3DVector2(DAT_00b0a7d4_005CAD60, -DAT_00b0a7d4_005CAD60),
		cS3DVector2(DAT_00b0a7d4_005CAD60, DAT_00b0a7d4_005CAD60),
		cS3DVector2(-DAT_00b0a7d4_005CAD60, DAT_00b0a7d4_005CAD60),
		cS3DVector2(-DAT_00b0a7d4_005CAD60, -DAT_00b0a7d4_005CAD60)
	};
	for (int j = 0; j < 4; ++j)
		mInnerEdge[j].SetPosition(corners[kTopOrder[j]], insets[j], max.y);

	// each post is centred on its corner of the scaffold
	cS3DVector2 postOffsets[4];
	const float offset = DAT_00b0a7cc_005CAD60 * -0.5f;
	for (int j = 0; j < 4; ++j)
	{
		postOffsets[j].x = offset;
		postOffsets[j].y = offset;
	}
	float top = max.y + DAT_00b0a7cc_005CAD60;
	for (int post = 0; post < 4; ++post)
	{
		cS3DVector3 postCorners[4];
		float x = corners[post].x;
		float z = corners[post].z;
		postCorners[0].Set(x + postOffsets[post].x, min.y, z + postOffsets[post].y);
		postCorners[1] = postCorners[0];
		postCorners[1].x += DAT_00b0a7cc_005CAD60;
		postCorners[2] = postCorners[0];
		postCorners[2].z += DAT_00b0a7cc_005CAD60;
		postCorners[3] = postCorners[0];
		postCorners[3].x += DAT_00b0a7cc_005CAD60;
		postCorners[3].z += DAT_00b0a7cc_005CAD60;
		for (int side = 0; side < 4; ++side)
		{
			for (int j = 0; j < 4; ++j)
			{
				tPostVertex_005CAD60 &vertex = mPosts[(post * 5 + side) * 4 + j];
				const cS3DVector3 &corner = postCorners[kSideCorners[side][j]];
				vertex.x = corner.x;
				vertex.z = corner.z;
				vertex.y = (j == 1 || j == 2) ? top : min.y;
				vertex.color[3] = 0xff;
			}
		}
		// the lid
		for (int j = 0; j < 4; ++j)
		{
			tPostVertex_005CAD60 &vertex = mPosts[post * 20 + 16 + j];
			const cS3DVector3 &corner = postCorners[kTopOrder[j]];
			vertex.x = corner.x;
			vertex.z = corner.z;
			vertex.y = top;
			vertex.color[3] = 0xff;
		}
	}

	mNeedsRotationChange = true;
	mScaffoldBox.max = max;
	mScaffoldBox.min = min;
	min.x -= DAT_00b0a7cc_005CAD60;
	min.z -= DAT_00b0a7cc_005CAD60;
	max.x += DAT_00b0a7cc_005CAD60;
	max.z += DAT_00b0a7cc_005CAD60;
	mOuterBox.min = min;
	mOuterBox.max = max;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
