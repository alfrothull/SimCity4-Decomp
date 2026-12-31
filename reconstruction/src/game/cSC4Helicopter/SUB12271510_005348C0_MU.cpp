// cSC4Helicopter_005348C0::MoveYReal: vertical movement of a helicopter; class layout as in the matched 0x0053AC50.
#include "cS3DVector3.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"

extern cISTETerrain *gTerrain_005348C0;         // 0x00B43CF4
extern cISC4OccupantManager *gOccupantManager_005348C0;  // 0x00B43D0C

struct cModelTransform_005348C0
{
	char pad_0x00[0x18];
	cS3DVector3 position;   // +0x18
};

struct cFlightState_005348C0
{
	int field_0x00;
	int phase;                // +0x04
	int field_0x08;
	int direction;            // +0x0C
	char pad_0x10[0x84];
	cModelTransform_005348C0 *model;   // +0x94
	char pad_0x98[0x38];
	cS3DVector3 velocity;     // +0xD0
	char pad_0xDC[0x28];
	cS3DVector3 field_0x104;
	char pad_0x110[8];
	float field_0x118;
	char pad_0x11C[4];
	cS3DVector3 newVelocity;  // +0x120
	char pad_0x12C[0xC];
	float height;             // +0x138
	int field_0x13C;
	char pad_0x140[8];
	float distance;           // +0x148
	char pad_0x14C[4];
	float groundHeight;       // +0x150
	float roofHeight;         // +0x154
	char pad_0x158[0x18];
	int isBelowSurface;       // +0x170
	char pad_0x174[0x58];
	int mode;                 // +0x1CC
};

class cSC4Helicopter_005348C0
{
public:
	float GetAltitude(const cS3DVector3 &position);
	void MoveYReal(cFlightState_005348C0 *state, float dt);

	char pad_0x00[0x40];
	cS3DVector3 mPosition;    // +0x40
};

#pragma code_seg(".text$005348C0")
void cSC4Helicopter_005348C0::MoveYReal(cFlightState_005348C0 *state, float dt)
{
	float altitude = GetAltitude(mPosition);
	state->roofHeight = state->groundHeight = altitude * 3.3333333f;
	state->field_0x13C = 0;

	cISTETerrain *terrain = gTerrain_005348C0;
	// kept in a bool and used twice, as in the matched 0x0053AC50 (same class), 0x00507470 and 0x00503CB0
	bool inBounds = terrain->LocationIsInBounds(mPosition.x, mPosition.z);
	if (inBounds)
	{
		cISC4Occupant *building = 0;
		gOccupantManager_005348C0->GetFirstOccupantByPosition(building, mPosition.x, mPosition.z, 0x278128A0);
		if (building)
		{
			cS3DVector3 low, high;
			building->GetBoundingBox(reinterpret_cast<cS3DVector3 *>(&low), reinterpret_cast<cS3DVector3 *>(&high));
			state->roofHeight = high.y * 3.3333333f;
			building->Release();
		}
	}
	float surface = inBounds ? terrain->GetWaterLevel(mPosition.x, mPosition.z) : terrain->GetSeaLevel();
	state->isBelowSurface = surface > altitude;

	if (state->phase == 5 || state->phase == 6)
		return;

	// velocity is read through operator[] (as declared in 0x0053AC50): the binary copies this value with fld/fst, velocity.y copies it through a register
	if ((state->newVelocity.y = state->velocity[1]) > 0.0f)
		state->direction = 1;
	else
		state->direction = -1;

	if (state->mode == 1 && state->distance < 400.0f)
	{
		state->newVelocity.y = 0.0f;
		state->velocity[1] = 0.0f;
		return;
	}
	if (state->phase == 0)
	{
		if (state->mode == 0)
		{
			state->newVelocity.y = 0.0f;
			state->velocity[1] = 0.0f;
			return;
		}
		if (state->newVelocity.y < 0.0f)
		{
			state->newVelocity.y = 0.0f;
			state->velocity[1] = 0.0f;
		}
	}
	state->velocity[1] = state->newVelocity.y;
	state->model->position.y += dt * state->newVelocity.y;
	state->height = state->model->position.y - state->groundHeight;
	if (state->phase == 0 && state->newVelocity.y > 0.0f)
	{
		state->field_0x104.x = state->field_0x104.y = state->field_0x104.z = 0.0f;
		state->field_0x118 = 0.0f;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
