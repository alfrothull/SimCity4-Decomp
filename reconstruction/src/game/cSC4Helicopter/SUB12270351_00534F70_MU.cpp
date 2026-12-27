struct tHeliDescription_00534F70
{
	char pad_0x00[0xc];
	float maxRoll;                                   // +0x0c
	char pad_0x10[4];
	float maxPitch;                                  // +0x14
	char pad_0x18[4];
	float pitchGain;                                 // +0x1c
	char pad_0x20[4];
	float rollGain;                                  // +0x24
};
struct tHeliBody_00534F70
{
	tHeliDescription_00534F70 *description;
	char pad_0x04[0x104 - 4];
	float roll;                                      // +0x104
	char pad_0x108[4];
	float pitch;                                     // +0x10c
	char pad_0x110[0x1c8 - 0x110];
	float field_0x1c8;
};
class cSC4Helicopter_00534F70
{
public:
	void AI_ControlReset(float dt);

	char pad_0x00[0x254];
	tHeliBody_00534F70 *body;                                 // +0x254
	float *controls;                                 // +0x258: roll, pitch (negated), lift, stick
};

inline float Clamp_00534F70(float v, float lo, float hi) { return (v < lo) ? lo : ((v > hi) ? hi : v); }
// Moves "from" towards "to" by at most "limit".
inline float Step_00534F70(float from, float to, float limit) { return Clamp_00534F70(to - from, -limit, limit) + from; }

#pragma code_seg(".text$00534F70")
void cSC4Helicopter_00534F70::AI_ControlReset(float dt)
{
	float *current = controls;
	float roll = current[0];
	roll = Step_00534F70(roll, 0.0f, dt * 100.0f);
	float pitch = -current[1];
	pitch = Step_00534F70(pitch, 0.0f, dt * 100.0f);
	float stick = current[3];
	stick = Step_00534F70(stick, 0.0f, dt * 100.0f);
	float lift = current[2];
	lift = Step_00534F70(lift, -100.0f, dt * 100.0f);
	controls[0] = roll;
	controls[1] = -pitch;
	controls[3] = stick;
	controls[2] = lift;
	tHeliDescription_00534F70 *description = body->description;
	body->pitch = Clamp_00534F70(body->field_0x1c8 * description->pitchGain * pitch * 0.025f, -description->maxPitch, description->maxPitch);
	body->roll = Clamp_00534F70(roll * description->rollGain * 0.025f, -description->maxRoll, description->maxRoll);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
