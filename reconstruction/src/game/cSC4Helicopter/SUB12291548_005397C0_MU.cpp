// Moves a helicopter by one frame: the share of the start phase that is left, the change of its state,
// then engine power, rotation and position.
#include "cS3DVector3.h"

template <class T> inline const T &Min_005397C0(const T &a, const T &b) { return a < b ? a : b; }
struct cPlanePoint_005397C0
{
	float x, z;
	cPlanePoint_005397C0 &operator=(const cPlanePoint_005397C0 &o) { x = o.x; z = o.z; return *this; }
	bool operator!=(const cPlanePoint_005397C0 &o) const { return x != o.x || z != o.z; }
};
struct cFrameState_005397C0             // only constructed here
{
	cFrameState_005397C0();                       // 0x00536560
	char data[0x50];
};
struct HELI_TUNING_005397C0                       // name is a guess
{
	int field_0x00;
	int field_0x04;                      // 120 frames each
	int field_0x08;
};
struct HELI_NODE_005397C0                         // name is a guess
{
	char pad_0x00[0x18];
	cS3DVector3 offset;                  // +0x18
};
struct HELI_DATA_005397C0
{
	HELI_TUNING_005397C0 *tuning;                 // +0x00
	int mode;                            // +0x04
	unsigned char flags;                 // +0x08
	char pad_0x09[7];
	cPlanePoint_005397C0 last;                    // +0x10
	cPlanePoint_005397C0 cell;                    // +0x18
	char pad_0x20[0x94 - 0x20];
	HELI_NODE_005397C0 *node;                     // +0x94
	char pad_0x98[0xc0 - 0x98];
	int field_0xc0;
	char pad_0xc4[0x14c - 0xc4];
	int field_0x14c;
	char pad_0x150[0x168 - 0x150];
	float field_0x168;
	int field_0x16c;
	char pad_0x170[0x1b4 - 0x170];
	int field_0x1b4;
	int field_0x1b8;
	int frame;                           // +0x1bc, name is a guess
	char pad_0x1c0[4];
	float elapsed;                       // +0x1c4, name is a guess
	float remaining;                     // +0x1c8, name is a guess
};
class cSC4Helicopter_005397C0
{
public:
	void NextFrame(HELI_DATA_005397C0 *data, float seconds);
	float GetAltitude(const cS3DVector3 *position);                 // 0x004FB0B0
	void CalculateEnginePower(HELI_DATA_005397C0 *data, float seconds);      // 0x005346D0
	void YawPitchRollSlideReal(HELI_DATA_005397C0 *data, float seconds);     // 0x00538860
	void MoveXZReal(HELI_DATA_005397C0 *data, float seconds);                // 0x00539000
	void MoveYReal(HELI_DATA_005397C0 *data, float seconds);                 // 0x005348C0
private:
	char pad_0x00[0x40];
	cS3DVector3 position;                // +0x40
};
#pragma code_seg(".text$005397C0")
void cSC4Helicopter_005397C0::NextFrame(HELI_DATA_005397C0 *data, float seconds)
{
	HELI_TUNING_005397C0 *tuning = data->tuning;
	cFrameState_005397C0 state;
	float total = (float)(tuning->field_0x04 * 120 + tuning->field_0x08 + 30);
	const int &count = Min_005397C0(tuning->field_0x04, 2);
	float done = (float)((float)(count * 120 + data->frame));   // (the second cast was found by trying)
	data->remaining = (total - done) / total;
	data->field_0x1b4 = 0;
	data->field_0x14c = 0;
	data->field_0x1b8 = 0;
	if (data->flags & 1)
	{
		cS3DVector3 &offset = data->node->offset;
		position = cS3DVector3(offset.x * 0.3f, offset.y * 0.3f, offset.z * 0.3f);
		float altitude = GetAltitude(&position);
		if (data->mode == 5)
		{
			if (altitude > position.y)
			{
				data->mode = 6;
				data->field_0x16c = 0;
			}
		}
		if (data->mode == 6)
			return;
		if (data->field_0xc0 < 0 && data->mode != 5)
		{
			data->mode = 5;
			data->field_0x168 = 0.8f;
		}
	}
	else
	{
		if (data->field_0xc0 < 0)
		{
			if (data->mode == 6)
				return;
			data->mode = 6;
			data->field_0x16c = 0;
		}
		if (data->mode == 6)
			return;
	}
	CalculateEnginePower(data, seconds);
	YawPitchRollSlideReal(data, seconds);
	MoveXZReal(data, seconds);
	MoveYReal(data, seconds);
	cPlanePoint_005397C0 &cell = data->cell;
	cell.x = data->node->offset.x;
	cell.z = data->node->offset.z;
	if (cell != data->last)
		data->last = cell;
	if (data->mode == 1)
		data->elapsed = seconds + data->elapsed;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
