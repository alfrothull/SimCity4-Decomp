// flags: DEFAULT
// Network construction crew: moves one vehicle a step towards its target (names inferred).
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

extern float DAT_00b0b2e4_00606500;   // 1.0f
extern float DAT_00b43e64_00606500;

struct cS3DVector3_00606500
{
	float x, y, z;
	cS3DVector3_00606500() {}
	cS3DVector3_00606500(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_00606500 &operator=(const cS3DVector3_00606500 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	void Set(float x_, float y_, float z_) { x = x_; y = y_; z = z_; }
	cS3DVector3_00606500 operator-(const cS3DVector3_00606500 &o) const { return cS3DVector3_00606500(x - o.x, y - o.y, z - o.z); }
	float Length() const { return (float)sqrt(x * x + y * y + z * z); }
};

// Normalised copy of a vector, zero for a very short one; returns the length.
// codegen-only: __forceinline, plain inline stays a call (tested), the binary expands it.
__forceinline float Normalize_00606500(const cS3DVector3_00606500 &v, cS3DVector3_00606500 &out)
{
	float length = v.Length();
	if (length > 1e-05f)
	{
		float scale = DAT_00b0b2e4_00606500 / length;
		out.x = v.x * scale;
		out.y = v.y * scale;
		out.z = v.z * scale;
	}
	else
		out.Set(0.0f, 0.0f, 0.0f);
	return length;
}

class cISC4TrafficAutomaton_00606500
{
public:
	virtual void vfn_0x000_00606500();
	virtual void vfn_0x004_00606500();
	virtual void vfn_0x008_00606500();
	virtual void vfn_0x00c_00606500();
	virtual void vfn_0x010_00606500();
	virtual void vfn_0x014_00606500();
	virtual void vfn_0x018_00606500();
	virtual void GetPosition(cS3DVector3_00606500 *position);                                      // 0x01c
	virtual void vfn_0x020_00606500();
	virtual void vfn_0x024_00606500();
	virtual void vfn_0x028_00606500();
	virtual void vfn_0x02c_00606500();
	virtual void vfn_0x030_00606500();
	virtual void vfn_0x034_00606500();
	virtual void vfn_0x038_00606500();
	virtual void vfn_0x03c_00606500();
	virtual void MoveTo(cS3DVector3_00606500 *position, cS3DVector3_00606500 *direction);  // 0x040
	virtual void vfn_0x044_00606500();
	virtual void vfn_0x048_00606500();
	virtual void vfn_0x04c_00606500();
	virtual void vfn_0x050_00606500();
	virtual void vfn_0x054_00606500();
	virtual void vfn_0x058_00606500();
	virtual void vfn_0x05c_00606500();
	virtual void vfn_0x060_00606500();
	virtual void vfn_0x064_00606500();
	virtual void vfn_0x068_00606500();
	virtual void vfn_0x06c_00606500();
	virtual void vfn_0x070_00606500();
	virtual void vfn_0x074_00606500();
	virtual void vfn_0x078_00606500();
	virtual void vfn_0x07c_00606500();
	virtual void vfn_0x080_00606500();
	virtual void vfn_0x084_00606500();
	virtual void vfn_0x088_00606500();
	virtual void vfn_0x08c_00606500();
	virtual void vfn_0x090_00606500();
	virtual void vfn_0x094_00606500();
	virtual void vfn_0x098_00606500();
	virtual void vfn_0x09c_00606500();
	virtual void vfn_0x0a0_00606500();
	virtual void vfn_0x0a4_00606500();
	virtual void vfn_0x0a8_00606500();
	virtual void vfn_0x0ac();
	virtual void vfn_0x0b0_00606500();
	virtual void vfn_0x0b4_00606500();
	virtual void vfn_0x0b8_00606500();
	virtual void vfn_0x0bc_00606500();
	virtual void vfn_0x0c0_00606500();
	virtual void vfn_0x0c4_00606500();
	virtual void vfn_0x0c8_00606500();
	virtual void vfn_0x0cc_00606500();
	virtual void vfn_0x0d0_00606500();
	virtual void vfn_0x0d4_00606500();
	virtual void vfn_0x0d8_00606500();
	virtual void vfn_0x0dc_00606500();
	virtual void vfn_0x0e0_00606500();
	virtual void vfn_0x0e4_00606500();
	virtual void vfn_0x0e8_00606500();
	virtual void vfn_0x0ec_00606500();
	virtual void vfn_0x0f0_00606500();
	virtual void vfn_0x0f4_00606500();
	virtual void vfn_0x0f8_00606500();
	virtual void vfn_0x0fc_00606500();
	virtual void vfn_0x100_00606500();
	virtual void vfn_0x104_00606500();
	virtual void vfn_0x108_00606500();
	virtual void vfn_0x10c_00606500();
	virtual void vfn_0x110_00606500();
	virtual void vfn_0x114_00606500();
	virtual void vfn_0x118_00606500();
	virtual void vfn_0x11c_00606500();
	virtual void vfn_0x120_00606500();
	virtual void vfn_0x124_00606500();
	virtual void vfn_0x128_00606500();
	virtual void vfn_0x12c_00606500();
	virtual void vfn_0x130_00606500();
	virtual void vfn_0x134_00606500();
	virtual void vfn_0x138_00606500();
	virtual void vfn_0x13c_00606500();
	virtual void vfn_0x140_00606500();
	virtual void vfn_0x144_00606500();
	virtual void vfn_0x148_00606500();
	virtual void vfn_0x14c_00606500();
	virtual void vfn_0x150_00606500();
	virtual void vfn_0x154_00606500();
	virtual void vfn_0x158_00606500();
	virtual void vfn_0x15c_00606500();
	virtual void vfn_0x160_00606500();
	virtual void vfn_0x164_00606500();
	virtual void vfn_0x168_00606500();
	virtual void vfn_0x16c_00606500();
	virtual void vfn_0x170_00606500();
	virtual void vfn_0x174_00606500();
	virtual void vfn_0x178_00606500();
	virtual void vfn_0x17c_00606500();
	virtual void vfn_0x180_00606500();
	virtual void vfn_0x184_00606500();
	virtual void vfn_0x188_00606500();
	virtual void vfn_0x18c_00606500();
	virtual void vfn_0x190_00606500();
	virtual void vfn_0x194_00606500();
	virtual void vfn_0x198_00606500();
	virtual void vfn_0x19c_00606500();
	virtual void vfn_0x1a0_00606500();
	virtual void vfn_0x1a4_00606500();
	virtual void vfn_0x1a8_00606500();
	virtual void vfn_0x1ac_00606500();
	virtual void vfn_0x1b0_00606500();
	virtual void vfn_0x1b4_00606500();
	virtual void vfn_0x1b8_00606500();
	virtual void vfn_0x1bc_00606500();
	virtual void vfn_0x1c0_00606500();
	virtual void vfn_0x1c4_00606500();
	virtual void vfn_0x1c8_00606500();
	virtual void vfn_0x1cc_00606500();
	virtual void vfn_0x1d0_00606500();
	virtual void vfn_0x1d4_00606500();
	virtual void vfn_0x1d8_00606500();
	virtual void vfn_0x1dc_00606500();
	virtual void vfn_0x1e0_00606500();
	virtual void vfn_0x1e4_00606500();
	virtual void vfn_0x1e8_00606500();
	virtual void vfn_0x1ec_00606500();
	virtual void vfn_0x1f0_00606500();
	virtual void vfn_0x1f4_00606500();
	virtual void vfn_0x1f8_00606500();
	virtual void vfn_0x1fc_00606500();
	virtual void vfn_0x200_00606500();
	virtual void vfn_0x204_00606500();
	virtual void vfn_0x208_00606500();
	virtual void vfn_0x20c_00606500();
	virtual void vfn_0x210_00606500();
	virtual bool InterpolateAlongPath(float distance, cS3DVector3_00606500 *from, cS3DVector3_00606500 *to, int, int, int);   // 0x214
};

class cISC4City_00606500
{
public:
	virtual void vfn_0x000_00606500();
	virtual void vfn_0x004_00606500();
	virtual void vfn_0x008_00606500();
	virtual void vfn_0x00c_00606500();
	virtual void vfn_0x010_00606500();
	virtual void vfn_0x014_00606500();
	virtual void vfn_0x018_00606500();
	virtual void vfn_0x01c_00606500();
	virtual void vfn_0x020_00606500();
	virtual void vfn_0x024_00606500();
	virtual void vfn_0x028_00606500();
	virtual void vfn_0x02c_00606500();
	virtual void vfn_0x030_00606500();
	virtual void vfn_0x034_00606500();
	virtual void vfn_0x038_00606500();
	virtual void vfn_0x03c_00606500();
	virtual void vfn_0x040_00606500();
	virtual void vfn_0x044_00606500();
	virtual void vfn_0x048_00606500();
	virtual void vfn_0x04c_00606500();
	virtual void vfn_0x050_00606500();
	virtual void vfn_0x054_00606500();
	virtual void vfn_0x058_00606500();
	virtual void vfn_0x05c_00606500();
	virtual void vfn_0x060_00606500();
	virtual void vfn_0x064_00606500();
	virtual void vfn_0x068_00606500();
	virtual void vfn_0x06c_00606500();
	virtual void vfn_0x070_00606500();
	virtual void vfn_0x074_00606500();
	virtual void vfn_0x078_00606500();
	virtual void vfn_0x07c_00606500();
	virtual void vfn_0x080_00606500();
	virtual void vfn_0x084_00606500();
	virtual void vfn_0x088_00606500();
	virtual void vfn_0x08c_00606500();
	virtual void vfn_0x090_00606500();
	virtual void vfn_0x094_00606500();
	virtual void vfn_0x098_00606500();
	virtual void vfn_0x09c_00606500();
	virtual void vfn_0x0a0_00606500();
	virtual void vfn_0x0a4_00606500();
	virtual void vfn_0x0a8_00606500();
	virtual void vfn_0x0ac();
};
extern cISC4City_00606500 *DAT_00b43cec_00606500;

struct tConstructionVehicle_00606500
{
	char pad_0x00[8];
	cISC4TrafficAutomaton_00606500 *automaton;    // +0x08
	cS3DVector3_00606500 target;           // +0x0c
	bool isDone;                  // +0x18
	bool hasArrived;              // +0x19
};

struct tConstructionJob_00606500
{
	char pad_0x00[8];
	int field_0x08;
	char pad_0x0c[0x10];
	char cells[0x1c];             // +0x1c
	unsigned char field_0x38;
};

class cSC4NetworkConstructionCrew_00606500
{
public:
	void MoveVehicleToNextCell_00606500(void *cells, tConstructionVehicle_00606500 *vehicle, int a, unsigned char b);
	void AnimateVehicle(unsigned int milliseconds, tConstructionVehicle_00606500 *vehicle, tConstructionJob_00606500 *job);

private:
	char pad_0x00[8];
	float speed;                  // +0x08
};

#pragma code_seg(".text$00606500")
void cSC4NetworkConstructionCrew_00606500::AnimateVehicle(unsigned int milliseconds, tConstructionVehicle_00606500 *vehicle, tConstructionJob_00606500 *job)
{
	float distance = (float)milliseconds * speed;
	if (vehicle->automaton == 0 || vehicle->isDone)
		return;
	DAT_00b43cec_00606500->vfn_0x0ac();
	if (vehicle->automaton == 0)
		return;
	if (!vehicle->hasArrived)
		MoveVehicleToNextCell_00606500(job->cells, vehicle, job->field_0x08, job->field_0x38);
	if (vehicle->automaton == 0)
		return;
	cS3DVector3_00606500 position(DAT_00b43e64_00606500, DAT_00b43e64_00606500, DAT_00b43e64_00606500);
	vehicle->automaton->GetPosition(&position);
	vehicle->hasArrived = vehicle->automaton->InterpolateAlongPath(distance, &position, &position, 0, 0, 0);
	cS3DVector3_00606500 current(DAT_00b43e64_00606500, DAT_00b43e64_00606500, DAT_00b43e64_00606500);
	vehicle->automaton->GetPosition(&current);
	if ((vehicle->target - current).Length() < distance)
		position = vehicle->target;
	cS3DVector3_00606500 direction;
	float length = Normalize_00606500(vehicle->target - position, direction);
	vehicle->automaton->MoveTo(&position, &direction);
	if (length < 0.6f)
		vehicle->isDone = true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
