// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cS3DVector3.h"
#include "cISCLua.h"

// ---- Lua extension stubs (cLUAExtensionsCollector, game.* Lua functions).
// Names are from the Mac build (LUAExtension_*); stand-in interfaces use offsets only.
struct lua_State_0040AF90;

class cISC4AdviceSubjectI_0040AF90 : public cIGZUnknown
{
public:
	virtual void S03() = 0;
	virtual float GetX() = 0;                              // +0x10
	virtual float GetZ() = 0;                              // +0x14
	virtual bool IsLocation() = 0;                         // +0x18
	virtual void S07_0040AF90() = 0;
	virtual cIGZUnknown *GetObject() = 0;                  // +0x20
};

class cISC4AdviceI_0040AF90 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040AF90() = 0; virtual void S06_0040AF90() = 0;
	virtual void S07_0040AF90() = 0; virtual void S08() = 0; virtual void S09_0040AF90() = 0; virtual void S10_0040AF90() = 0;
	virtual int GetAdvisorID_0040AF90() = 0;                        // +0x2C
	virtual void S12() = 0; virtual void S13_0040AF90() = 0; virtual void S14_0040AF90() = 0; virtual void S15_0040AF90() = 0;
	virtual void S16() = 0; virtual void S17() = 0;
	virtual cIGZString *GetTextTitle_0040AF90() = 0;                // +0x48
};

class cSC4AdvisorSystemI_0040AF90 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040AF90() = 0; virtual void S06_0040AF90() = 0;
	virtual void S07_0040AF90() = 0; virtual void S08() = 0; virtual void S09_0040AF90() = 0; virtual void S10_0040AF90() = 0;
	virtual void S11_0040AF90() = 0; virtual void S12() = 0; virtual void S13_0040AF90() = 0; virtual void S14_0040AF90() = 0;
	virtual void TriggerEvent_0040AF90(int guid, int flags) = 0;    // +0x3C
	virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual cISC4AdviceI_0040AF90 *GetContextAdvice() = 0;          // +0x50
	virtual void S21() = 0;
	virtual int S22(int index) = 0;                        // +0x58
};
// the Mac build has GetAdvisor(id) at +0x1C of the advisor system
extern cSC4AdvisorSystemI_0040AF90 *gAdvisorSystem_0040AF90;   // 0x00B207C0

extern float gInvalidFloat_0040AF90;             // 0x00B207C8

class cSC4CameraControl_0040AF90
{
public:
	void SetViewTargetPosition(cS3DVector3 *pos);   // 0x007CD810
	void SetZoom_0040AF90(float zoom);                       // 0x007CDC50
};

class cISC4RendererI_0040AF90 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040AF90() = 0; virtual void S06_0040AF90() = 0;
	virtual void S07_0040AF90() = 0; virtual void S08() = 0; virtual void S09_0040AF90() = 0; virtual void S10_0040AF90() = 0;
	virtual void S11_0040AF90() = 0; virtual void S12() = 0; virtual void S13_0040AF90() = 0; virtual void S14_0040AF90() = 0;
	virtual void S15_0040AF90() = 0;
	virtual cSC4CameraControl_0040AF90 *GetCameraControl() = 0;      // +0x40
};
extern cISC4RendererI_0040AF90 *gRenderer_0040AF90;     // 0x00B43DD0

class cISC4TerrainI_0040AF90 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040AF90() = 0;
	virtual float CellSize() = 0;                           // +0x18
	virtual void S07_0040AF90() = 0; virtual void S08() = 0; virtual void S09_0040AF90() = 0; virtual void S10_0040AF90() = 0;
	virtual void S11_0040AF90() = 0; virtual void S12() = 0;
	virtual float GetAltitude(float x, float z) = 0;        // +0x34
};
extern cISC4TerrainI_0040AF90 *gTerrain_0040AF90;       // 0x00B43CF4

class cISC4Location_0040AF90 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040AF90() = 0; virtual void S06_0040AF90() = 0;
	virtual void S07_0040AF90() = 0;
	virtual void GetPosition(cS3DVector3 *out) = 0;         // +0x20
};

void __cdecl gAdviceMessageBox_0040AF90(cIGZString *where, cIGZString *message);   // 0x004179A0

struct sLuaRef_0040AF90
{
	cISCLua *p;
	sLuaRef_0040AF90(lua_State_0040AF90 *L) : p(0)
	{
		cIGZUnknown *w = ((cIGZUnknown **)L)[-1];
		if (w)
			w->QueryInterface(0xEA10C4A2, (void **)&p);
	}
	~sLuaRef_0040AF90() { if (p) p->Release(); }
	cISCLua *operator->() const { return p; }
};

template <class T> inline T *W_addr_0040AF90(T &r) { return &r; }
#pragma code_seg(".text$0040AF90")
int __cdecl LUAExtension_camera_jump_0040AF90(lua_State_0040AF90 *L)
{
    sLuaRef_0040AF90 lua_0040AF90(L);
    cSC4AdvisorSystemI_0040AF90 *sys = gAdvisorSystem_0040AF90;
    sys->GetContextAdvice();
    if (lua_0040AF90->GetTop() > 0 && lua_0040AF90->IsUserData(-1) && lua_0040AF90->ToUserData(-1) && lua_0040AF90->Tag(-1) == sys->S22(0))
    {
        cSC4CameraControl_0040AF90 *cam;
        if (gRenderer_0040AF90 && (cam = gRenderer_0040AF90->GetCameraControl()) != 0)
        {
            cS3DVector3 pos(gInvalidFloat_0040AF90);
            cISC4AdviceSubjectI_0040AF90 *subj = reinterpret_cast<cISC4AdviceSubjectI_0040AF90 *>(lua_0040AF90->ToUserTag(-1));
            if (subj->IsLocation())
            {
                cISC4TerrainI_0040AF90 *terrain = gTerrain_0040AF90;
                float c1 = terrain->CellSize();
                pos.x = subj->GetX() * c1;
                float c2 = terrain->CellSize();
                pos.z = subj->GetZ() * c2;
                pos.y = terrain->GetAltitude(pos.x, pos.z);
                cam->SetViewTargetPosition(&pos);
                return 0;
            }
            if (subj->GetObject())
            {
                {
                    cRZAutoRefCount<cISC4Location_0040AF90> loc;
                    if ((subj->GetObject())->QueryInterface(0x26BB767E, loc.AsPPVoid()))
                    {
                        loc->GetPosition(&pos);
                        cam->SetViewTargetPosition(&pos);
                        return 0;
                    }
                }
            }
        }
    }
    gAdviceMessageBox_0040AF90(&cRZString("game.LUAExtension_camera_jump()"), &cRZString("The subject for camera jump is unknown..."));
    done:
    return 0;
}
#pragma code_seg()
