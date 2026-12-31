// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include "cGZWinItems.h"
#include "cIGZWinMgr.h"

// (class name from the class tables): a cGZWin (+0, vtable 0xAE3508) plus an interface at +0xD8 (vtable 0xAE3420,
// 57 slots), with a vector of 0x30-byte items at +0x18C. Offsets are absolute.
class cGZWinPieMenu_009D436D : public cGZWin, public cIGZItemsI
{
public:
	cGZWinPieMenu_009D436D();
	virtual ~cGZWinPieMenu_009D436D();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GZPaint();
	virtual bool GZOnCharacter(uint8_t character);
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpR(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual void DrawLabelFrame(uint32_t color, int32_t x, int32_t y, int32_t w, int32_t h);   // slot 151, 0x009D4720
	virtual void DrawFramedLabel(const char *text, int32_t item, int32_t length, cIGZFont *font, uint32_t textColor, uint32_t frameColor, int32_t x, int32_t y, int32_t w, int32_t h);   // 0x009D4899
	virtual void S03();
	virtual float S04();
	virtual void ClearItems();
	virtual bool AddItem(const cIGZString &text, cIGZIcon *icon);
	virtual bool SetSel(int32_t idx, bool notify);
	virtual void S08();
	virtual bool Layout();
	virtual bool Relayout();
	virtual int32_t GetCount();
	virtual int32_t HitTest(int32_t x, int32_t z);
	virtual void SetItemEnabled(int32_t idx, bool value);
	virtual float GetF160();
	virtual float GetF164();
	virtual void S16();
	virtual void SetI15C(int32_t v);
	virtual void S18();
	virtual int32_t S19();
	virtual void S20(int32_t v);
	virtual void S21();
	virtual void S22();
	virtual bool S23();
	virtual int32_t S24();
	virtual int32_t S25();
	virtual void S26();
	virtual int32_t S27();
	virtual void S28();
	virtual void S29();
	virtual int32_t GetCenterX();
	virtual int32_t GetCenterY();
	virtual uint32_t S32();
	virtual bool S33(void *p);
	virtual void S34();
	virtual void S35(void *p);
	virtual void S36();
	virtual void SetColE0(uint8_t r, uint8_t g, uint8_t b);
	virtual void S38();
	virtual void SetColE4(uint8_t r, uint8_t g, uint8_t b);
	virtual void S40();
	virtual void SetColE8(uint8_t r, uint8_t g, uint8_t b);
	virtual void S42();
	virtual void SetI158(int32_t v);
	virtual void SetI168(int32_t v);
	virtual void SetI16C(int32_t v);
	virtual void SetArea(int32_t l, int32_t t, int32_t r, int32_t b);
	virtual int32_t S47(int32_t a, int32_t b, int32_t c, int32_t d);
	virtual void S48(int32_t a, int32_t b, int32_t c, int32_t d);
	virtual int32_t S49();
	virtual void S50();
	virtual void S51(int32_t a, int32_t b, int32_t c, int32_t d);
	virtual void S52();
	virtual void SetSizes(int32_t a, int32_t b);
	virtual void SendNotify(int32_t arg);
	virtual void SendNotifyCur();
	virtual bool SetObj188(cIGZUnknown *o);
	int32_t sel;   // +0xDC
	int32_t colE0, colE4, colE8;    // +0xE0
	cAutoRefV voiceEC, voiceF0;   // +0xEC
	cRZString textF4;               // +0xF4
	int32_t i108, i10C, i110, i114, i118, i11C, i120, i124, i128;
	int32_t i12C, i130, i134, i138, i13C, i140, i144;
	bool b148, b149, b14A;
	int32_t i14C;
	bool b150, b151;
	int32_t i154, i158, i15C;
	float f160, f164;
	int32_t i168, i16C, i170, i174, i178, i17C, i180;
	bool b184;
	cIGZUnknown *obj188;
	cItemI *itemsRaw[3];   // +0x18C (a std::vector<cItemI>, set up by hand)
	int32_t Cnt() { return (cItemI *)itemsRaw[1] - (cItemI *)itemsRaw[0]; }
	std::vector<cItemI> &Items() { return *reinterpret_cast<std::vector<cItemI> *>(itemsRaw); }
};

#pragma code_seg(".text$009D436D")
bool cGZWinPieMenu_009D436D::GZOnMouseMove(int32_t x, int32_t z, uint32_t modifiers)
{
    if (b149)
    {
        if (b150)
        {
            int32_t mouseX = 0;
            int32_t mouseZ = 0;
            winMgr->GetCursorScreenPosition(mouseX, mouseZ);
            // same steps as in S51 (009D4C69): the local position is moved, then taken over
            mouseX -= i138;
            mouseZ -= i13C;
            x = mouseX;
            z = mouseZ;
        }
        int32_t old = sel;
        sel = HitTest(x, z);
        if (sel != old)
            SetSel(sel, false);

        if (i174 && i170 && sel == -1)
        {
            if ((float)(uint32_t)i170 < f160)
                SetSel(-1, true);
        }
        if (notificationTarget)
            SendMsg(notificationTarget, 3, 0x1AAD67D4, (uint32_t)this, 0);
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
