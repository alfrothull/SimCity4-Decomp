// flags: o1
// cGZWinHTML_008FB771::DoLinkJump (class tables): the cIGZWinHTML_008FB771 override (slot 25) of the HTML window.
// It runs with `this` adjusted to the cIGZWinHTML_008FB771 subobject at +0xD8.
#include "models/GZWinCore.h"

// (a window message built in place)
struct cGZWinMessage_008FB771 : public cGZMessage
{
	cGZWinMessage_008FB771(uint32_t msgType, uint32_t d1, uint32_t d2, uint32_t d3)
	{
		type = msgType;
		data1 = d1;
		data2 = d2;
		data3 = d3;
	}
};

// (only the slots below are known)
class cIGZWinHTML_008FB771 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_008FB771(); virtual void vfn_0x10_008FB771(); virtual void vfn_0x14_008FB771(); virtual void vfn_0x18_008FB771();
	virtual void vfn_0x1c_008FB771(); virtual void vfn_0x20_008FB771(); virtual void vfn_0x24_008FB771(); virtual void vfn_0x28_008FB771();
	virtual void vfn_0x2c_008FB771(); virtual void vfn_0x30_008FB771(); virtual void vfn_0x34_008FB771(); virtual void vfn_0x38_008FB771();
	virtual void vfn_0x3c_008FB771(); virtual void vfn_0x40_008FB771(); virtual void vfn_0x44_008FB771();
	virtual void LoadURL_008FB771(const cIGZString &url, bool reload);                         // +0x48
	virtual void vfn_0x4c_008FB771(); virtual void vfn_0x50_008FB771(); virtual void vfn_0x54_008FB771();
	virtual bool SetDocument_008FB771(const std::string &text, const cRZString &baseURL);       // +0x58
	virtual void vfn_0x5c_008FB771();
	virtual bool CancelCurrentLoadRequest_008FB771();                                           // +0x60
	virtual bool DoLinkJump(const cIGZString &url);                                    // +0x64
};

class cGZWinHTML_008FB771 : public cGZWin, public cIGZWinHTML_008FB771
{
public:
	virtual bool DoLinkJump(const cIGZString &url);

	char pad_0xdc[0x180 - 0xdc];
	uint32_t style;          // +0x180
	char pad_0x184[0x464 - 0x184];
	int32_t documentState;   // +0x464
};

enum { kGZMSG_HTMLLinkJump = 0xE4A85D91 };

#pragma code_seg(".text$008FB771")
bool cGZWinHTML_008FB771::DoLinkJump(const cIGZString &url)
{
	cRZAutoRefCount<cIGZString> link(new cRZString(url));
	cGZWinMessage_008FB771 msg(kGZMSG_HTMLLinkJump, (uint32_t)static_cast<cIGZWin *>(this), (uint32_t)(cIGZString *)link, 0);
	bool handled = SendMsg(notificationTarget, msg);
	if (handled && (style & 0x20))
		LoadURL_008FB771(*link, false);
	return handled;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
