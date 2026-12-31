#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cRZAutoRefCount.h"
#include "cIGZWin.h"
#include "cISC4App.h"
#include "cISC4City.h"

// Virtual slots without a known role are named after their vtable offset.
#define SLOT_00438390(n) virtual void vfn_0x##n();
#define SLOT4_00438390(n) SLOT_00438390(n##0) SLOT_00438390(n##4) SLOT_00438390(n##8) SLOT_00438390(n##c)

// reference-counted interface pointer
class cIGZBuffer;
class cSLBuffer_00438390
{
public:
	cSLBuffer_00438390(bool flag);                                          // 0x602AA0
	virtual ~cSLBuffer_00438390();                                          // 0x602BE0
	void SetKey(uint32_t type, uint32_t group, uint32_t instance); // 0x602710
	void SetName(const cRZString &path);                           // 0x602C90
	void SetSource(int source);                                    // 0x6026A0
	bool Load();                                                   // 0x6027C0
	cIGZBuffer *buffer;              // +0x04
	uint32_t key[3];                 // +0x08
	cRZString name;                  // +0x14
	int source;                      // +0x28
	bool field_0x2c;
};
class cIGZWinImage_00438390 : public cIGZUnknown      // iid 0xC12CEA13
{
public:
	SLOT_00438390(c)
	virtual void SetImage(cIGZBuffer *image);        // +0x10
};
class cIGZWinButton_00438390 : public cIGZUnknown     // iid 0x22BA0121
{
public:
	SLOT_00438390(c) SLOT4_00438390(1) SLOT4_00438390(2) SLOT4_00438390(3) SLOT4_00438390(4) SLOT4_00438390(5) SLOT4_00438390(6) SLOT4_00438390(7) SLOT4_00438390(8) SLOT4_00438390(9) SLOT4_00438390(a) SLOT4_00438390(b) SLOT4_00438390(c) SLOT4_00438390(d) SLOT4_00438390(e) SLOT4_00438390(f) SLOT4_00438390(10)
	SLOT_00438390(110) SLOT_00438390(114)
	virtual void vfn_0x118();
};
class cIGZWinOwner_00438390 : public cIGZUnknown      // window implementation with an embedded cIGZWin
{
public:
	virtual cIGZWin *AsWin();                                                  // +0x0c
};
class cIGZService5A4_00438390 : public cIGZUnknown
{
public:
	SLOT_00438390(c) SLOT4_00438390(1) SLOT4_00438390(2) SLOT4_00438390(3) SLOT4_00438390(4) SLOT4_00438390(5) SLOT4_00438390(6) SLOT4_00438390(7) SLOT4_00438390(8) SLOT_00438390(90)
	virtual void vfn_0x94(cIGZWin *window);
};
cIGZService5A4_00438390 *RZGetService000005A4_00438390();                                            // 0x913C46
bool CreateWindowFromKey_00438390(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id, uint32_t iid, void **object);   // 0x5F9480
// (method names here and in cISC4App are guesses from their use)
class cSC4MySim_00438390
{
public:
	SLOT4_00438390(0) SLOT4_00438390(1) SLOT4_00438390(2) SLOT4_00438390(3) SLOT_00438390(40) SLOT_00438390(44) SLOT_00438390(48)
	virtual int vfn_0x4c();                                                   // +0x4c
	SLOT_00438390(50) SLOT_00438390(54)
	virtual uint32_t GetBitmapID();                                             // +0x58
	virtual const cRZString &GetBitmapFile();                                   // +0x5c
};
class cSC4MySimOccupant_00438390 : public cIGZUnknown
{
public:
	char pad_0x04[0xb4];
	cSC4MySim_00438390 sim;                   // +0xb8
};
class cISC4MySimAgentSimulator : public cIGZUnknown {};
extern cISC4City *gCity_00438390;                                                           // 0xB43CEC
extern cISC4App *gSC4App_00438390;                                                          // 0xB43C94

class cSC4MySimInputControlChangeHouse_00438390
{
public:
	SLOT_00438390(0) SLOT_00438390(4) SLOT_00438390(8)
	virtual bool Init();                                                       // +0x0c
	bool Init(cSC4MySimOccupant_00438390 *occupant);
	char pad_0x04[0x18];
	cIGZWinOwner_00438390 *view;                              // +0x1c
	char pad_0x20[8];
	cRZAutoRefCount<cSC4MySimOccupant_00438390> mySim;        // +0x28
	char pad_0x2c[8];
	cRZAutoRefCount<cISC4MySimAgentSimulator> agent;          // +0x34
	char pad_0x38[4];
	cRZAutoRefCount<cIGZWinOwner_00438390> window;            // +0x3c
	cRZAutoRefCount<cIGZWin> pictureWindow;          // +0x40
	int windowWidth;                                 // +0x44
	int windowHalfHeight;                            // +0x48
};
#pragma code_seg(".text$00438390")
bool cSC4MySimInputControlChangeHouse_00438390::Init(cSC4MySimOccupant_00438390 *occupant)
{
	if (Init())
	{
		mySim = occupant;
		agent = gCity_00438390->GetMySimAgentSimulator();
		RZGetService000005A4_00438390()->vfn_0x94(view->AsWin());
		if (!window)
		{
			cGZPersistResourceKey key(0, 0x96a006b0, 0x6a9455c9);
			if (CreateWindowFromKey_00438390(key, view->AsWin(), 0x27df05be, 0x5386d516, window.AsPPVoid()))
			{
				windowWidth = window->AsWin()->GetH();
				windowHalfHeight = window->AsWin()->GetW() / 2;
				window->AsWin()->SetFlag(0x200000, true);
				pictureWindow = window->AsWin()->GetParentWin()->GetChildWindowFromIDRecursive(0x27df05bf);
				pictureWindow->SetFlag(0x200000, true);
				uint32_t imageID = occupant->sim.GetBitmapID();
				cSLBuffer_00438390 picture_00438390(false);
				if (imageID)
					picture_00438390.SetKey(0, 0x46a006b0, imageID);
				else
				{
					cRZString name(occupant->sim.GetBitmapFile());
					cRZString path;
					gSC4App_00438390->GetMySimDirectory(path);
					path += name;
					picture_00438390.SetName(path);
					picture_00438390.SetSource(8);
				}
				if (picture_00438390.Load())
				{
					cRZAutoRefCount<cIGZWinImage_00438390> image;
					if (window->AsWin()->GetChildAsRecursive(0xea9457ba, 0xc12cea13, image.AsPPVoid()))
						image->SetImage(picture_00438390.buffer);
					if (pictureWindow->GetChildAsRecursive(0xea9457bb, 0xc12cea13, image.AsPPVoid()))
						image->SetImage(picture_00438390.buffer);
				}
				cRZAutoRefCount<cIGZWinButton_00438390> button;
				switch (mySim->sim.vfn_0x4c())
				{
				case 1:
					if (window->AsWin()->GetChildAsRecursive(0xcbf33d81, 0x22ba0121, button.AsPPVoid()))
						button->vfn_0x118();
					// (the original falls through)
				case 2:
					if (window->AsWin()->GetChildAsRecursive(0xcbf33d8c, 0x22ba0121, button.AsPPVoid()))
						button->vfn_0x118();
					break;
				}
			}
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
