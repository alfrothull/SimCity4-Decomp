#include <vector>
#include <algorithm>
#include <math.h>
#pragma intrinsic(sqrt)
#include "gzcom.h"

struct cVector3
{
	float x, y, z;
	cVector3() {}
	cVector3(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}
	void Set(float newX, float newY, float newZ)
	{
		x = newX;
		y = newY;
		z = newZ;
	}
	cVector3 &operator=(const cVector3 &other)
	{
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}
	cVector3 &operator*=(float scale)
	{
		x *= scale;
		y *= scale;
		z *= scale;
		return *this;
	}
	cVector3 &operator+=(const cVector3 &other)
	{
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}
};

struct cTerrainVertex
{
	float height;
	char pad_0x04[0x20];
};
struct cWaterCell
{
	float meanDepth;      // +0x00, of both steps; the depth that the rest of the game reads
	float source;         // +0x04
	float depth[2];       // +0x08, old and new step
	cVector3 velocity;    // +0x10
	float sediment;       // +0x1c
	float field_0x20;
	float GetSpeed() const { return sqrtf(velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z); }
	bool IsSlow() const { return GetSpeed() <= 0.1f; }
};

#define SLOT(n) virtual void vfn_##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
#define SLOT16(n) SLOT4(n##0) SLOT4(n##4) SLOT4(n##8) SLOT4(n##c)
class cSTETerrain
{
public:
	SLOT4(0x0) SLOT4(0x1) SLOT(0x20)
	virtual int GetVertIndex(int x, int z);                   // +0x24
	SLOT(0x28) SLOT(0x2c) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7)
	SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT4(0xb) SLOT4(0xc) SLOT4(0xd) SLOT4(0xe) SLOT4(0xf)
	SLOT4(0x10) SLOT4(0x11) SLOT4(0x12) SLOT4(0x13) SLOT4(0x14) SLOT4(0x15) SLOT4(0x16) SLOT(0x170)
	virtual void FlipInternalTriangulation(int x, int z, bool diagonal);  // +0x174
	uint8_t GetNeighborFlags(int x, int z);                      // 0x00741710
	// (the width is read again after this test in the original)
	bool IsInside(int x, int z) const { return (uint32_t)x < mWidth && (uint32_t)z < mDepth; }

	char pad_0x04[0x24];
	uint32_t mWidth;             // +0x28
	uint32_t mDepth;             // +0x2c
	char pad_0x30[0x3c];
	cTerrainVertex *mVertices;   // +0x6c
	char pad_0x70[0xc];
	float mSeaLevel;             // +0x7c
	char pad_0x80[4];
	int mNeighborOffsets[8];     // +0x84
};
class cISC4City
{
public:
	SLOT4(0x0) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT(0x50) SLOT(0x54)
	virtual bool GetEstablished();     // +0x58
};
extern cISC4City *gCity;   // 0x00B43CEC
#undef SLOT
#undef SLOT4
#undef SLOT16

class cSpinTimer
{
public:
	cSpinTimer(int kind);   // 0x0088FEDF
	~cSpinTimer();          // 0x00A6D837 (empty)
	void Restart();         // 0x008905C4
private:
	char pad_0x00[0x18];
};

class cFloatVector : public std::vector<float>
{
public:
	void Resize(uint32_t count, const float &value);   // 0x00464130
	void Resize(uint32_t count) { Resize(count, 0.0f); }
};
struct cCellRect
{
	int left, top, right, bottom;
};
struct cSC4CellRegion
{
	cCellRect bounds;   // the cells follow
};

static const float kMaxDeposit = 0.1f;   // 0x00AB3B44

class cSTESurfaceWater
{
public:
	void Simulate();
private:
	// Moves water and the sediment in it to one neighbour cell.
	void AddToNeighbor(int neighbor, int next, float drop, float waterShare, float sedimentShare, float &sediment)
	{
		if (!(drop > 0.0f))
			return;
		cWaterCell *cells = mCells;
		cells[neighbor].depth[next] += drop * waterShare;
		float &neighborSediment = cells[neighbor].sediment;
		float moved = drop * sedimentShare;
		sediment -= moved;
		neighborSediment += moved;
	}
	void MoveWater(uint8_t open, int direction, int index, int next, float drop, float waterShare, float sedimentShare, float &sediment)
	{
		if (open)
			AddToNeighbor(mTerrain->mNeighborOffsets[direction] + index, next, drop, waterShare, sedimentShare, sediment);
	}

	char pad_0x00[0x14];
	cSTETerrain *mTerrain;     // +0x14
	cWaterCell *mCells;        // +0x18
	char pad_0x1c[8];
	cFloatVector mFlowMarks;   // +0x24
	char pad_0x30[8];
	int mCurrent;              // +0x38, which of the two depths is the old one
	cSC4CellRegion *mRegion;   // +0x3c
};

// Water that wants to flow over the edge in one direction, and what it adds to the flow vector.
#define FLOW_TO_NEIGHBOR(isOpen, direction, dx, dz) \
				drop = 0.0f; \
				uint8_t isOpen = mask & (1 << direction); \
				if (isOpen) \
				{ \
					int neighbor = mTerrain->mNeighborOffsets[direction] + index; \
					drop = level - (mTerrain->mVertices[neighbor].height + mCells[neighbor].depth[current]); \
					if (drop < 0.0f) \
						drop = 0.0f; \
				} \
				else if (source <= 0.0f) \
					drop = depth; \
				drops[direction] = drop; \
				if (drop > 0.0f) \
				{ \
					total += drop; \
					slope.Set(dx, -drop, dz); \
					slope *= drop; \
					flow += slope; \
				}

// One step of the surface water: new water at the sources, flow to the eight neighbours with
// the sediment it carries, then the sea level and, every second step, the mean of both depths.
#pragma code_seg(".text$0073EF00")
void cSTESurfaceWater::Simulate()
{
    cSpinTimer timer(4);
    timer.Restart();
    int current = mCurrent;
    int next = 1 - current;
    if (mFlowMarks.empty())
        mFlowMarks.Resize(mTerrain->mDepth * mTerrain->mWidth);
    int x;
    cCellRect *area = &mRegion->bounds;
    for (x = area->left; x <= area->right; x++)
    {
        for (int z = area->top; z <= area->bottom; z++)
        {
            cWaterCell &cell = mCells[mTerrain->GetVertIndex(x, z)];
            float source = cell.source;
            if (source > 0.0f)
                cell.depth[next] = source;
            // the original compares the old depth with 0 here and does the same in both cases
            else if (cell.depth[current] > 0.0f)
                cell.depth[next] = 0.0f;
            else
                cell.depth[next] = 0.0f;
        }
    }
    for (x = area->left; x <= area->right; x++)
    {
        for (int z = area->top; z <= area->bottom; z++)
        {
            int index = mTerrain->GetVertIndex(x, z);
            cWaterCell *cell = &mCells[index];
            float source = cell->source;
            float depth = mCells[index].depth[current];
            float level = depth + mTerrain->mVertices[index].height;
            float &sediment = cell->sediment;
            if (depth > 0.0f)
            {
                uint8_t mask = mTerrain->GetNeighborFlags(x, z);
                float total = depth;
                cVector3 flow(0.0f, 0.0f, 0.0f);
                float drop;
                cVector3 slope;   // one object for all directions: a single group of slots
                float drops[8];
                FLOW_TO_NEIGHBOR(open0, 0, -16.0f, 0.0f)
                FLOW_TO_NEIGHBOR(open1, 1, -16.0f, -16.0f)
                FLOW_TO_NEIGHBOR(open2, 2, 0.0f, -16.0f)
                FLOW_TO_NEIGHBOR(open3, 3, 16.0f, -16.0f)
                FLOW_TO_NEIGHBOR(open4, 4, 16.0f, 0.0f)
                FLOW_TO_NEIGHBOR(open5, 5, 16.0f, 16.0f)
                FLOW_TO_NEIGHBOR(open6, 6, 0.0f, 16.0f)
                FLOW_TO_NEIGHBOR(open7, 7, -16.0f, 16.0f)
                if (flow.x == 0.0f && (flow.z == 0.0f || !(flow.y < 0.0f)))
                    cell->velocity = cVector3(0.0f, 0.0f, 0.0f);
                else
                {
                    float zz = flow.z * flow.z;
                    float xx = flow.x * flow.x;
                    float lengthSquared = flow.y * flow.y + xx + zz;
                    if (lengthSquared > 0.0f)
                    {
                        float inverseRun = -1.0f / sqrtf(xx + zz);
                        float speed = sqrtf(inverseRun * flow.y);
                        flow *= speed / sqrtf(lengthSquared);
                    }
                    cell->velocity = flow;
                }
                if (flow.x != 0.0f || flow.z != 0.0f)
                {
                    int targetX = x;
                    int targetZ = z;
                    if (flow.x < 0.0f)
                        targetX--;
                    if (flow.z < 0.0f)
                        targetZ--;
                    if (mTerrain->IsInside(targetX, targetZ))
                    {
                        float mark = (1.0f - depth / total) * depth;
                        float &oldMark = mFlowMarks[mTerrain->mWidth * targetZ + targetX];
                        if (mark > oldMark)
                        {
                            oldMark = mark;
                            bool diagonal = flow.z * flow.x < 0.0f;   // has its own stack slot
                            mTerrain->FlipInternalTriangulation(targetX, targetZ, diagonal);
                        }
                        else
                            oldMark *= 0.9f;
                    }
                }
                // the original computes waterShare first and rounds it to a float; neither share depends on the other
                float inverseTotal = 1.0f / total;
                float sedimentShare = inverseTotal * sediment;
                float waterShare = depth * inverseTotal;
                MoveWater(open0, 0, index, next, drops[0], waterShare, sedimentShare, sediment);
                MoveWater(open1, 1, index, next, drops[1], waterShare, sedimentShare, sediment);
                MoveWater(open2, 2, index, next, drops[2], waterShare, sedimentShare, sediment);
                MoveWater(open3, 3, index, next, drops[3], waterShare, sedimentShare, sediment);
                MoveWater(open4, 4, index, next, drops[4], waterShare, sedimentShare, sediment);
                MoveWater(open5, 5, index, next, drops[5], waterShare, sedimentShare, sediment);
                MoveWater(open6, 6, index, next, drops[6], waterShare, sedimentShare, sediment);
                MoveWater(open7, 7, index, next, drops[7], waterShare, sedimentShare, sediment);
                mCells[index].depth[next] += waterShare * depth;
                if (sediment > 0.0f && cell->IsSlow())
                {
                    float deposit = std::min(sediment, kMaxDeposit);
                    cTerrainVertex &vertex = mTerrain->mVertices[index];
                    vertex.height += deposit;
                    sediment -= deposit;
                }
            }
        }
    }
    gCity->GetEstablished();
    for (x = area->left; x <= area->right; x++)
    {
        for (int z = area->top; z <= area->bottom; z++)
        {
            int index = mTerrain->GetVertIndex(x, z);
            float height = mTerrain->mVertices[index].height;
            float &depth = mCells[index].depth[next];
            float source = mCells[index].source;
            if (source > 0.0f)
            {
                if (source > depth)
                    depth = source;
            }
            else if (depth < 0.001f)
                depth = 0.0f;
            if (height < mTerrain->mSeaLevel)
                depth = mTerrain->mSeaLevel - height;
        }
    }
    mCurrent = next;
    if (next == 0)
    {
        for (x = area->left; x <= area->right; x++)
        {
            for (int z = area->top; z <= area->bottom; z++)
            {
                cWaterCell &cell = mCells[mTerrain->GetVertIndex(x, z)];
                float meanDepth = (cell.depth[1] + cell.depth[0]) * 0.5f;
                if (meanDepth < 0.01f)
                    meanDepth = 0.0f;
                else if (meanDepth < 1.0f)
                    meanDepth = 1.0f;
                cell.meanDepth = meanDepth;
            }
        }
    }
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0073EF00
