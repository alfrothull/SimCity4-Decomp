// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <string>
#include <list>
#include <map>
#include <algorithm>
#include <vector>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"

// (the fade effect a window surface exposes)
class cIGZWinSurfaceFade : public cIGZUnknown
{
public:
	virtual void SetFade(uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha) = 0;   // slot 3
};


typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

// (a buffer's drawing access: slot 4)
class cIGZBufferPixels : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual cIGZDrawContext *GetPixels() = 0;   // slot 4
};

class cIGZWinProc;

class cIGZWinA152 : public cIGZUnknown
{
public:
// vtable 00ADC2B0: 32 slots
	virtual void Slot003() = 0;  // [3] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot004() = 0;  // [4] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot005() = 0;  // [5] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot006(uint32_t mask, bool on) = 0;  // [6] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot007() = 0;  // [7] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual cIGZWinProc *GetWinProc() = 0;  // [8] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot009() = 0;  // [9] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot010() = 0;  // [10] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot011() = 0;  // [11] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot012() = 0;  // [12] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot013() = 0;  // [13] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot014() = 0;  // [14] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot015() = 0;  // [15] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot016() = 0;  // [16] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot017() = 0;  // [17] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot018() = 0;  // [18] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot019() = 0;  // [19] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot020() = 0;  // [20] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot021() = 0;  // [21] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot022() = 0;  // [22] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot023() = 0;  // [23] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot024() = 0;  // [24] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot025() = 0;  // [25] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot026() = 0;  // [26] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot027() = 0;  // [27] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot028() = 0;  // [28] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot029() = 0;  // [29] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot030() = 0;  // [30] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
	virtual void Slot031() = 0;  // [31] 005D4A10 __purecall; cWin687C20::S007; f104FactSecond::QueryInterface
};

// message router at +0x34 of the secondary interface (names inferred)
class cIGZRouter171 : public cIGZUnknown
{
public:
	virtual bool Try(cIGZWin *win, cGZMessage *msg) = 0;   // slot 3
	virtual void Send(cIGZWin *win, uint32_t type, uint32_t a, uint32_t b, uint32_t c) = 0;   // slot 4
};

// (its constructor 0x0099B6A5 is bound by address; its destructor is 0x0099AF6E)
class cWinA152 : public cGZWin, public cIGZWinA152
{
public:
	cWinA152();
// vtable 00ADC678: 152 slots
	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // [0] 00998F83 B998f83::QI; Obj2::BaseQI; cWinA152::QueryInterface
	virtual uint32_t AddRef();  // [1] 008FB729 cGZWinText::AddRef; cGZWinSpinner::AddRef; cGZWinSlider::AddRef
	virtual uint32_t Release();  // [2] 008FB72E cGZWinText::Release; cGZWinSpinner::Release; cGZWinSlider::Release
	virtual bool DoMessage(cGZMessage &msg);  // [3] 0099A276 Obj3::BaseDoMessage; WinR::B99a276; cWinA152::DoMessage
	virtual bool Init();  // [4] 0099AFA8 Obj9::BaseInit99AFA8; cWinA152::Init; WinN::BaseInit99AFA8
	virtual bool Shutdown();  // [5] 0099A804 Obj5::BaseShutdown; Obj9::BaseShutdown; Obj::BaseShutdownD
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);  // [55] 0099A0AF cWinA152::SetArea
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y);  // [62] 00998FD7 cWinA152::IsPointInWindowScreenCoordinates; Obj::f998FD7
	virtual cIGZString &SetCaption(cIGZString const &text);  // [74] 00998FB0 cWinA152::SetCaption; Obj::f998FB0
	virtual void SetCursor(cIGZCursor *cursor, bool update);  // [85] 00999B56 cWinA152::SetCursor; Obj::f999B56
	virtual bool GZPaint();  // [88] 009995E7 cWinA152::GZPaint
	virtual bool IsPointInWindowWindowCoordinates(int32_t x, int32_t y);  // [121] 0099955D Obj::f99955D
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);  // [130] 00999832 cWinA152::GZOnKeyDown; Obj::f999832
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);  // [131] 00999004 cWinA152::GZOnKeyUp; Obj::f999004
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);  // [134] 0099A361 cWinA152::GZOnMouseDownL; Obj::f99A361
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);  // [136] 00999039 cWinA152::GZOnMouseUpL; Obj::f999039
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);  // [138] 0099A3A7 cWinA152::GZOnMouseMove
	virtual bool GZOnCommand(uint32_t command, uint32_t data);  // [143] 00999896 cWinA152::GZOnCommand
	virtual ~cWinA152();  // [148] 0099B485 Obj::f99B485
	virtual void Slot151();  // [151] 009990A5 cWinA152::Slot151; Obj::f9990A5
// vtable 00ADC5F8: 32 slots
	virtual void Slot003();  // [3] 0095BA6F cGZWinText::AsIGZWin; cGZWinSpinner::AsIGZWin; cGZWinSlider::AsIGZWin
	virtual void Slot004();  // [4] 0099908D cWinA152::Slot004; Obj::f99908D
	virtual void Slot005();  // [5] 00999055 cGZWinSpinner::GetSpinnerFlag; cGZWinOptGrp::Slot04; cGZWinCombo::IsFlagSet
	virtual void Slot006(uint32_t mask, bool on);  // [6] 0099B5BF cWinA152::Slot006
	virtual void Slot007();  // [7] 009998C8 cWinA152::Slot007
	virtual cIGZWinProc *GetWinProc();  // [8] 009DB800 cClass7DD9C9F2::GetValue34; cClass3C1CF59E::GetValue34; cRZIniFile::GetFile
	virtual void Slot009();  // [9] 00999093 cWinA152::Slot009; Obj::f999093
	virtual void Slot010();  // [10] 00999065 cWinA152::Slot010; Obj::f999065
	virtual void Slot011();  // [11] 00999079 cWinA152::Slot011; Obj::f999079
	virtual void Slot012();  // [12] 009990EC cWinA152::Slot012; Obj::f9990EC
	virtual void Slot013();  // [13] 009990B0 cWinA152::Slot013; Obj::f9990B0
	virtual void Slot014();  // [14] 00999131 cWinA152::Slot014; Obj::f999131
	virtual void Slot015();  // [15] 0099911A cWinA152::Slot015; Obj::f99911A
	virtual void Slot016();  // [16] 00999159 cWinA152::Slot016; Obj::f999159
	virtual void Slot017();  // [17] 0099914B cWinA152::Slot017; Obj::f99914B
	virtual void Slot018();  // [18] 0099A90B cWinA152::Slot018; MsgRegistry::f99A90B
	virtual void Slot019();  // [19] 00945EAC cWinA152::Slot019; cClass7DD9C9F2::SetValue38
	virtual void Slot020();  // [20] 00999169 cWinA152::Slot020; Obj::f999169
	virtual void Slot021();  // [21] 0099A5ED cWinA152::Slot021; RegF::f99A5ED
	virtual void Slot022();  // [22] 00999165 cClass7DD9C9F2::GetValue38; cDirFiles::GetSegmentID; cDirFiles::GroupId
	virtual void Slot023();  // [23] 00999180 cWinA152::Slot023; Obj::f999180
	virtual void Slot024();  // [24] 0099A643 cWinA152::Slot024; RegF::f99A643
	virtual void Slot025();  // [25] 009991C7 cWinA152::Slot025; Obj::f9991C7
	virtual void Slot026();  // [26] 0099919B cWinA152::Slot026; Obj::f99919B
	virtual void Slot027();  // [27] 009991D7 cWinA152::Slot027; Obj::f9991D7
	virtual void Slot028();  // [28] 009991AE cWinA152::Slot028; Obj::f9991AE
	virtual void Slot029();  // [29] 009999BA cWinA152::Slot029
	virtual void Slot030();  // [30] 00999AFE cWinA152::Slot030; Obj::f999AFE
	virtual void Slot031();  // [31] 00999204 cWinA152::Slot031; Obj::f999204
	void M9993F7(uint32_t v);
};

struct Msg171 { uint32_t type, data1, data2, data3; Msg171(uint32_t t) : type(t), data1(0), data2(0), data3(0) {} };
template <int N> struct Idx171 {};
template <int N> struct Fill171 : Fill171<N - 1> { virtual void f(Idx171<N>) = 0; };
template <> struct Fill171<0> {};
struct IWin171 : Fill171<0xa4 / 4>
{
	virtual int V41(int v) = 0;
	virtual int V42(void *p) = 0;
};
class cWinA152;
struct PrimA171
{
	void M99933C();
	void M99A96E();
	void M999EB9();
	void M9993D7();
	void M99922F(int v);
	void M999D43();
};
// the secondary part of cWinA152 (this = the object + 0xD8): a stand-in with the
// members the interface methods use
struct SubA171
{
	uint32_t vptr;
	uint32_t flags;   // +4
	char pad_0x8[0x18 - 8];
	void *m18;
	char pad_0x1c[0x24 - 0x1c];
	char rect24[0x10];
	cIGZRouter171 *router;   // +0x34
	bool Slot007(cIGZRouter171 *p);
	bool Slot006(uint32_t mask, bool on);
	void M99B50F(uint32_t a, bool on);
};
#define WIN171 ((cGZWin *)((char *)this - 0xd8))

#pragma code_seg(".text$009998C8")
bool SubA171::Slot007(cIGZRouter171 *p)
{
	cGZMessage msg;
	if (p != router)
	{
		if (router)
		{
			msg.type = 0xa2bf8ad6;
			msg.data1 = 0;
			msg.data2 = 0;
			msg.data3 = 0;
			if (!router->Try(WIN171, &msg) && router)
				router->Send(WIN171, msg.type, msg.data1, msg.data2, msg.data3);
			router->Release();
		}
		router = p;
		if (p)
		{
			msg.type = 0xa2bf8ad5;
			msg.data1 = 0;
			msg.data2 = 0;
			msg.data3 = 0;
			router->AddRef();
			if (!router->Try(WIN171, &msg) && router)
				router->Send(WIN171, msg.type, msg.data1, msg.data2, msg.data3);
			msg.type = 0xa2bf8ad8;
			if (!router->Try(WIN171, &msg) && router)
				router->Send(WIN171, msg.type, msg.data1, msg.data2, msg.data3);
		}
	}
	return true;
}
#pragma code_seg()

#pragma code_seg()
