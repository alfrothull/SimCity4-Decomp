#include "cISC43DRender.h"
#include "cISC4Automaton.h"
#include "cISTETerrain.h"
// Moves the camera with the followed automaton. Called with the elapsed milliseconds: finds the point the camera
// has to look at from the position, the speed and the direction_00507470 on the screen, and gives the camera a new target
// position and velocity. Class, member and method names are inferred.
extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, fabs)

extern float gOne_00B09978_00507470;                 // 1.0f

struct cS3DVector3
{
	float x, y, z;
	cS3DVector3() {}
	cS3DVector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	cS3DVector3(const cS3DVector3 &o) : x(o.x), y(o.y), z(o.z) {}
	cS3DVector3 &operator=(const cS3DVector3 &o) { x = o.x; y = o.y; z = o.z; return *this; }
	cS3DVector3 operator-(const cS3DVector3 &o) const { return cS3DVector3(x - o.x, y - o.y, z - o.z); }
	cS3DVector3 operator+(const cS3DVector3 &o) const { return cS3DVector3(x + o.x, y + o.y, z + o.z); }
	cS3DVector3 operator*(float s) const { return cS3DVector3(x * s, y * s, z * s); }
	cS3DVector3 operator/(float s) const { float inverse = gOne_00B09978_00507470 / s; return cS3DVector3(x * inverse, y * inverse, z * inverse); }
};

class cSC4CameraControl
{
public:
	void GetViewportSize(int *width, int *height);           // 0x007CB990
	bool SetViewTargetPosition(const cS3DVector3 &position); // 0x007CD810
	bool SetViewTargetVelocity(const cS3DVector3 &velocity); // 0x007CBC60

	char pad_0x00[0x44];
	cS3DVector3 targetPosition;                 // +0x44
	char pad_0x50[0xb8];
	int zoom;                                   // +0x108
};

class cISC4View3DWin_00507470
{
public:
	void WorldToView(cS3DVector3 *position);            // 0x007F77D0
	void ViewToScreen(cS3DVector3 *position);           // 0x007F66C0
	void ScreenToWorld(cS3DVector3 *position);          // 0x007F79B0
};

extern cISC4Automaton *gFollowedAutomaton_00507470;  // 0x00B21B8C
extern cISC43DRender *g3DRender_00507470;            // 0x00B43DD0
extern cISTETerrain *gTerrain_00507470;              // 0x00B43CF4
extern cISC4View3DWin_00507470 *gView_00507470;               // 0x00B43DD8
extern float gDefaultCoordinate_00507470;            // 0x00B21BA4
extern bool gFollowUpdateRunning_00507470;           // 0x00B21B94
extern unsigned int gFollowScrollFlags_00507470;     // 0x00B21B90
extern cS3DVector3 gFollowVelocity_00507470;         // 0x00B21BA8
extern cS3DVector3 gFollowPosition_00507470;         // 0x00B21BB4

// Rounds by adding 1.5 * 2^23 and reading the integer from the mantissa.
inline int RoundToInt_00507470(float value)
{
	float shifted = value + 12582912.0f;
	return *(int *)&shifted - 0x4b400000;
}

// codegen-only: __forceinline (plain inline stays a call here).
__forceinline int FloorToInt_00507470(float value)
{
	float shifted = value - 0.5f + 12582912.0f;
	int result = *(int *)&shifted - 0x4b400000;
	int next = result + 1;
	if ((float)next == value)
		result = next;
	return result;
}

template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }
template <class T> inline const T &Min_00507470(const T &a, const T &b) { return a < b ? a : b; }

// codegen-only: __forceinline (plain inline stays a call here).
__forceinline float Clamp_00507470(float value, float low, float high)
{
	if (value < low)
		return low;
	if (value > high)
		return high;
	return value;
}

class cSC4AutomataManager_00507470
{
public:
	virtual void UpdateCameraFollow(float milliseconds);
};

#pragma code_seg(".text$00507470")
void cSC4AutomataManager_00507470::UpdateCameraFollow(float milliseconds)
{
	float seconds = milliseconds * 0.001f;
	float screenPart[6] = { 0.083333336f, 0.083333336f, 0.083333336f, 0.1f, 0.125f, 0.16666667f };
	if (!gFollowedAutomaton_00507470 || gFollowedAutomaton_00507470->CheckAutomataFlag(0x8000000) || !g3DRender_00507470)
		return;
	cSC4CameraControl *camera = g3DRender_00507470->GetCameraControl();
	if (!camera)
		return;
	gFollowUpdateRunning_00507470 = true;

	cS3DVector3 position(gDefaultCoordinate_00507470, gDefaultCoordinate_00507470, gDefaultCoordinate_00507470);
	gFollowedAutomaton_00507470->GetPosition(position);
	cS3DVector3 target(position);
	cS3DVector3 velocity = (position - gFollowPosition_00507470) / seconds;
	cS3DVector3 direction_00507470(gDefaultCoordinate_00507470, gDefaultCoordinate_00507470, gDefaultCoordinate_00507470);
	gFollowedAutomaton_00507470->GetOrientation(direction_00507470);
	cS3DVector3 ahead = direction_00507470 + position;

	cISTETerrain *terrain = gTerrain_00507470;
	bool inBounds = terrain->LocationIsInBounds(position.x, position.z);
	float altitude = inBounds ? terrain->GetAltitude(position.x, position.z) : terrain->GetSeaLevel();
	float waterAltitude = inBounds ? terrain->GetWaterLevel(position.x, position.z) : terrain->GetSeaLevel();
	cS3DVector3 ground_00507470(position.x, Max(altitude, waterAltitude), position.z);

	cISC4View3DWin_00507470 *view = gView_00507470;
	view->WorldToView(&target);
	view->WorldToView(&ahead);
	view->WorldToView(&ground_00507470);
	cS3DVector3 heading = target - ahead;
	float inverse = gOne_00B09978_00507470 / (float)sqrt(heading.x * heading.x + heading.y * heading.y);
	heading.x *= inverse;
	heading.y *= inverse;

	bool right = heading.x > 0.25f;
	bool left = heading.x < -0.25f;
	bool down = heading.y < -0.25f;
	bool up = heading.y > 0.25f;
	unsigned int oldFlags = gFollowScrollFlags_00507470;
	if (!right && !left)
	{
		right = (oldFlags >> 3) & 1;
		left = (oldFlags >> 1) & 1;
	}
	if (!down && !up)
	{
		down = oldFlags & 1;
		up = (oldFlags >> 2) & 1;
	}
	gFollowScrollFlags_00507470 = 0;

	int width;
	int height;
	camera->GetViewportSize(&width, &height);
	float part = screenPart[FloorToInt_00507470((float)camera->zoom)];
	int marginX = RoundToInt_00507470(width * part);
	int marginY = RoundToInt_00507470(height * part);
	view->ViewToScreen(&target);
	view->ViewToScreen(&ground_00507470);
	int heightOnScreen = RoundToInt_00507470((float)fabs(target.y - ground_00507470.y));
	if (right)
	{
		target.x -= marginX;
		gFollowScrollFlags_00507470 |= 8;
	}
	else if (left)
	{
		target.x += marginX;
		gFollowScrollFlags_00507470 |= 2;
	}
	if (down)
	{
		target.y -= marginY;
		if (inBounds)
			target.y += Min_00507470(marginY * 2, heightOnScreen);
		gFollowScrollFlags_00507470 |= 1;
	}
	else if (up)
	{
		target.y += marginY;
		gFollowScrollFlags_00507470 |= 4;
	}
	view->ScreenToWorld(&target);

	cS3DVector3 oldTarget_00507470(camera->targetPosition);
	cS3DVector3 wanted = (target - oldTarget_00507470) * 0.825f + velocity;
	float blend = Clamp_00507470(seconds * 2.5f, 0.0f, 1.0f);
	cS3DVector3 newVelocity = wanted * blend + gFollowVelocity_00507470 * (1.0f - blend);
	gFollowVelocity_00507470 = newVelocity;
	gFollowPosition_00507470 = position;
	cS3DVector3 newTarget = newVelocity * seconds + oldTarget_00507470;
	camera->SetViewTargetPosition(newTarget);
	camera->SetViewTargetVelocity(gFollowVelocity_00507470);
	gFollowUpdateRunning_00507470 = false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
