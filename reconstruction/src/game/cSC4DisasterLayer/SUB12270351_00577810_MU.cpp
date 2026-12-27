//@@block 00577810
#include <vector>
#define VP_(a, b) a##b
#define VP(a, b) VP_(a, b)
#define V1 virtual void VP(vslot_, __COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

struct cS3DVector3_00577810
{
	float x, y, z;
	cS3DVector3_00577810() {}
	cS3DVector3_00577810(const cS3DVector3_00577810 &o) : x(o.x), y(o.y), z(o.z) {}
};
class cISC4City_00577810
{
public:
	V16 V16 V16 V16 V16 V16 V1
	virtual void CellCenterToPosition(int cellX, int cellZ, float &x, float &z);   // +0x184
};
class cISTETerrain_00577810
{
public:
	V4 V4 V4 V1
	virtual float GetAltitude(float x, float z);    // +0x34
};
class cSC4CameraControl_00577810
{
public:
	bool SetViewTargetPosition(const cS3DVector3_00577810 &position);   // 0x007CD810
	bool SetZoom(float zoom);                       // 0x007CDC50
	char pad_0x000[0x108];
	int zoom;                                       // +0x108
};
class cSC43DRender_00577810
{
public:
	V16
	virtual cSC4CameraControl_00577810 *GetCameraControl();  // +0x40
};
struct cGamePreferences_00577810
{
	char pad_0x000[0x4bc];
	bool autoZoom;                                  // +0x4bc
};
class cSC4App_00577810
{
public:
	char pad_0x00[0xc];
	cGamePreferences_00577810 *preferences;                  // +0x0c
};
extern cISC4City_00577810 *gCity_00B43CEC_00577810;
extern cISTETerrain_00577810 *gTerrain_00B43CF4_00577810;
extern cSC43DRender_00577810 *g3DRender_00B43DD0_00577810;
extern cSC4App_00577810 *gApp_00B43CC4_00577810;

struct cDisasterLocation_00577810
{
	int type;
	int x, z;                                       // +0x04
	int zoom;                                       // +0x0c
	int occupant;
};

class cSC4DisasterLayerBase_00577810
{
public:
	virtual void vfn_0x00_00577810();
	int field_0x04;
};
class cISC4DisasterLayer_00577810
{
public:
	virtual bool GoToNextDisaster();
};
class cSC4DisasterLayer_00577810 : public cSC4DisasterLayerBase_00577810, public cISC4DisasterLayer_00577810   // cISC4DisasterLayer_00577810 at +0x08
{
public:
	bool GetNextDisasterLocation(int *x, int *z, int *zoom);
	virtual bool GoToNextDisaster();
	void UpdateLocation_00577810(cDisasterLocation_00577810 *location);          // 0x00577540

	char pad_0x0c[0xbc];
	int nextLocation;                               // +0xc8
	std::vector<cDisasterLocation_00577810> locations;       // +0xcc
};

// Visible callee (integrated at 0x00577770; copy not byte-verified here): cl sees that the pointers are not kept.
inline bool cSC4DisasterLayer_00577810::GetNextDisasterLocation(int *x, int *z, int *zoom)
{
	int count = locations.size();
	if (count == 0)
		return false;
	if (nextLocation >= count)
		nextLocation = count - 1;
	cDisasterLocation_00577810 *location = &locations[nextLocation];
	UpdateLocation_00577810(location);
	if (x)
		*x = location->x;
	if (z)
		*z = location->z;
	if (zoom)
		*zoom = location->zoom;
	if (--nextLocation < 0)
		nextLocation = count - 1;
	return true;
}

#pragma code_seg(".text$00577810")
bool cSC4DisasterLayer_00577810::GoToNextDisaster()
{
	int x = 0;
	int z = 0;
	int zoom;
	if (GetNextDisasterLocation(&x, &z, &zoom))
	{
		cS3DVector3_00577810 position;
		gCity_00B43CEC_00577810->CellCenterToPosition(x, z, position.x, position.z);
		position.y = gTerrain_00B43CF4_00577810->GetAltitude(position.x, position.z);
		cS3DVector3_00577810 target(position);
		cSC4CameraControl_00577810 *camera = g3DRender_00B43DD0_00577810->GetCameraControl();
		if (camera)
		{
			camera->SetViewTargetPosition(target);
			float newZoom = (float)zoom;
			float currentZoom = (float)camera->zoom;
			if (newZoom > currentZoom - 1.0f && gApp_00B43CC4_00577810 && gApp_00B43CC4_00577810->preferences->autoZoom)
			{
				if ((float)(zoom - 1) > currentZoom)
					camera->SetZoom(newZoom);
			}
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
