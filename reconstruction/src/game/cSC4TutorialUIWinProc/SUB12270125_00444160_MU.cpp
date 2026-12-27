#include <string.h>
#include <string>
#include "cIGZString.h"
#include "cRZAutoRefCount.h"

// (cRZString.h with the constructors and the destructor out of line: this function calls all three)
class cRZString : public cIGZString, public std::string
{
public:
	cRZString();                  // 0x00578390
	cRZString(const char *src);   // 0x00408480
	virtual ~cRZString();         // 0x00414250

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};


struct cGZWinMessage_00444160
{
	uint32_t type;
	uint32_t subType;
	uint32_t data;
};

class cRZMessage2Standard_00444160 : public cIGZUnknown
{
public:
	cRZMessage2Standard_00444160();                         // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160();
	virtual void SetType(uint32_t type);   // +0x14
	virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160(); virtual void vfn_0x24(); virtual void vfn_0x28_00444160();
	virtual void SetData1(uint32_t data);   // +0x2C
private:
	char pad_0x04[0x2C - 4];
};
class cIGZMessageServer2_00444160 : public cIGZUnknown
{
public:
	virtual bool MessageSend(cRZMessage2Standard_00444160 *message);   // +0x0C
};
extern cIGZMessageServer2_00444160 *gMessageServer2_00444160;   // 0x00B43CCC
class cISC4Simulator_00444160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual void vfn_0x24();   // +0x24
};
extern cISC4Simulator_00444160 *gService_00B43D5C_00444160;
class cISC4App_00444160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual void vfn_0x24(); virtual void vfn_0x28_00444160(); virtual void vfn_0x2C_00444160();
	virtual void vfn_0x30(uint32_t value);   // +0x30
};
extern cISC4App_00444160 *gSC4App_00444160;   // 0x00B43C94

class cISC4HTMLText_00444160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual void vfn_0x24(); virtual void vfn_0x28_00444160(); virtual void vfn_0x2C_00444160(); virtual void vfn_0x30(); virtual void vfn_0x34_00444160(); virtual void vfn_0x38_00444160();
	virtual void vfn_0x3C_00444160(); virtual void vfn_0x40(); virtual void vfn_0x44_00444160(); virtual void vfn_0x48_00444160(); virtual void vfn_0x4C_00444160(); virtual void vfn_0x50_00444160();
	virtual void vfn_0x54_00444160(); virtual void vfn_0x58_00444160(); virtual void vfn_0x5C_00444160(); virtual void vfn_0x60_00444160();
	virtual void SetText(cRZString *text);   // +0x64
};
class cIGZVariant : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual void vfn_0x24(); virtual void vfn_0x28_00444160(); virtual void vfn_0x2C_00444160(); virtual void vfn_0x30(); virtual void vfn_0x34_00444160(); virtual void vfn_0x38_00444160();
	virtual void vfn_0x3C_00444160(); virtual void vfn_0x40(); virtual void vfn_0x44_00444160(); virtual void vfn_0x48_00444160(); virtual void vfn_0x4C_00444160(); virtual void vfn_0x50_00444160();
	virtual void vfn_0x54_00444160(); virtual void vfn_0x58_00444160(); virtual void vfn_0x5C_00444160(); virtual void vfn_0x60_00444160(); virtual void vfn_0x64_00444160(); virtual void vfn_0x68_00444160();
	virtual void vfn_0x6C_00444160(); virtual void vfn_0x70_00444160(); virtual void vfn_0x74_00444160(); virtual void vfn_0x78_00444160(); virtual void vfn_0x7C_00444160(); virtual void vfn_0x80_00444160();
	virtual void vfn_0x84_00444160(); virtual void vfn_0x88_00444160(); virtual void vfn_0x8C_00444160(); virtual void vfn_0x90_00444160(); virtual void vfn_0x94_00444160(); virtual void vfn_0x98_00444160();
	virtual void vfn_0x9C_00444160(); virtual void vfn_0xA0_00444160(); virtual void vfn_0xA4_00444160(); virtual void vfn_0xA8_00444160(); virtual void vfn_0xAC_00444160(); virtual void vfn_0xB0_00444160();
	virtual void vfn_0xB4_00444160(); virtual void vfn_0xB8_00444160(); virtual void vfn_0xBC_00444160(); virtual void vfn_0xC0_00444160(); virtual void vfn_0xC4_00444160(); virtual void vfn_0xC8_00444160();
	virtual void vfn_0xCC_00444160(); virtual void vfn_0xD0_00444160(); virtual void vfn_0xD4_00444160(); virtual void vfn_0xD8_00444160();
	virtual bool GetValString(cRZString &text) const;   // +0xDC
};
class cIGZWin;
class cIGZWinGen_00444160 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // +0x0C
};
class cIGZWinMgr : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual bool GZWinMsgPost(uint32_t type, cIGZWin *window, uint32_t data);   // +0x24
};
class cIGZWin : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160();
	virtual cIGZWinMgr *GetWindowManager();   // +0x18
	virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160(); virtual void vfn_0x24(); virtual void vfn_0x28_00444160(); virtual void vfn_0x2C_00444160(); virtual void vfn_0x30(); virtual void vfn_0x34_00444160(); virtual void vfn_0x38_00444160(); virtual void vfn_0x3C_00444160();
	virtual void vfn_0x40(); virtual void vfn_0x44_00444160(); virtual void vfn_0x48_00444160(); virtual void vfn_0x4C_00444160(); virtual void vfn_0x50_00444160(); virtual void vfn_0x54_00444160();
	virtual void vfn_0x58_00444160(); virtual void vfn_0x5C_00444160(); virtual void vfn_0x60_00444160();
	virtual void vfn_0x64_00444160();
	virtual void vfn_0x68_00444160(); virtual void vfn_0x6C_00444160(); virtual void vfn_0x70_00444160(); virtual void vfn_0x74_00444160(); virtual void vfn_0x78_00444160(); virtual void vfn_0x7C_00444160();
	virtual void vfn_0x80_00444160(); virtual void vfn_0x84_00444160(); virtual void vfn_0x88_00444160();
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id);   // +0x8C
	virtual void vfn_0x90_00444160(); virtual void vfn_0x94_00444160(); virtual void vfn_0x98_00444160(); virtual void vfn_0x9C_00444160(); virtual void vfn_0xA0_00444160(); virtual void vfn_0xA4_00444160();
	virtual void vfn_0xA8_00444160(); virtual void vfn_0xAC_00444160(); virtual void vfn_0xB0_00444160(); virtual void vfn_0xB4_00444160(); virtual void vfn_0xB8_00444160(); virtual void vfn_0xBC_00444160();
	virtual void vfn_0xC0_00444160(); virtual void vfn_0xC4_00444160(); virtual void vfn_0xC8_00444160(); virtual void vfn_0xCC_00444160(); virtual void vfn_0xD0_00444160(); virtual void vfn_0xD4_00444160();
	virtual void vfn_0xD8_00444160(); virtual void vfn_0xDC_00444160(); virtual void vfn_0xE0_00444160(); virtual void vfn_0xE4_00444160(); virtual void vfn_0xE8_00444160(); virtual void vfn_0xEC_00444160();
	virtual void vfn_0xF0_00444160(); virtual void vfn_0xF4_00444160(); virtual void vfn_0xF8_00444160(); virtual void vfn_0xFC_00444160(); virtual void vfn_0x100_00444160(); virtual void vfn_0x104_00444160();
	virtual void vfn_0x108_00444160(); virtual void vfn_0x10C_00444160(); virtual void vfn_0x110_00444160(); virtual void vfn_0x114_00444160();
	virtual void HideWindow();   // +0x118
	virtual void vfn_0x11C_00444160(); virtual void vfn_0x120_00444160(); virtual void vfn_0x124_00444160(); virtual void vfn_0x128_00444160(); virtual void vfn_0x12C_00444160(); virtual void vfn_0x130_00444160();
	virtual void vfn_0x134_00444160(); virtual void vfn_0x138_00444160(); virtual void vfn_0x13C_00444160(); virtual void vfn_0x140_00444160(); virtual void vfn_0x144_00444160(); virtual void vfn_0x148_00444160();
	virtual void vfn_0x14C_00444160(); virtual void vfn_0x150_00444160(); virtual void vfn_0x154_00444160();
	virtual void SetNotificationTarget(cIGZWin *window);   // +0x158
	virtual void vfn_0x15C_00444160(); virtual void vfn_0x160_00444160(); virtual void vfn_0x164_00444160(); virtual void vfn_0x168_00444160(); virtual void vfn_0x16C_00444160(); virtual void vfn_0x170_00444160();
	virtual void vfn_0x174_00444160(); virtual void vfn_0x178_00444160(); virtual void vfn_0x17C_00444160(); virtual void vfn_0x180_00444160(); virtual void vfn_0x184_00444160(); virtual void vfn_0x188_00444160();
	virtual void vfn_0x18C_00444160(); virtual void vfn_0x190_00444160(); virtual void vfn_0x194_00444160(); virtual void vfn_0x198_00444160(); virtual void vfn_0x19C_00444160(); virtual void vfn_0x1A0_00444160();
	virtual void vfn_0x1A4_00444160(); virtual void vfn_0x1A8_00444160(); virtual void vfn_0x1AC_00444160(); virtual void vfn_0x1B0_00444160(); virtual void vfn_0x1B4_00444160(); virtual void vfn_0x1B8_00444160();
	virtual void vfn_0x1BC_00444160(); virtual void vfn_0x1C0_00444160();
	virtual bool GetParam(uint32_t key, cIGZVariant **variant);   // +0x1C4
};

// handles the sc4:// links of the tutorial texts
class cSC4HTMLLinkHandler_00444160
{
public:
	cSC4HTMLLinkHandler_00444160() : mFlag_00444160(false) {}
	bool HandleLink(cIGZString *link, uint32_t flags);   // 0x0078D140
private:
	bool mFlag_00444160;
};

class cIGZWinProc_00444160 { public: virtual bool DoWinProcMessage(cIGZWin *window, cGZWinMessage_00444160 *message) = 0; };
class cSC4TutorialTask_00444160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual void vfn_0x24(); virtual void vfn_0x28_00444160(); virtual void vfn_0x2C_00444160(); virtual void vfn_0x30(); virtual void vfn_0x34_00444160(); virtual void vfn_0x38_00444160();
	virtual void vfn_0x3C_00444160();
	virtual void vfn_0x40();   // +0x40
};
class cSC4TutorialUIWinProcBase_00444160 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_00444160(); virtual void vfn_0x10_00444160(); virtual void vfn_0x14_00444160(); virtual void vfn_0x18_00444160(); virtual void vfn_0x1C_00444160(); virtual void vfn_0x20_00444160();
	virtual cSC4TutorialTask_00444160 *GetCurrentTask_00444160();   // +0x24
};
class cSC4TutorialUIWinProcRoot_00444160 : public cSC4TutorialUIWinProcBase_00444160 { protected: uint32_t mRefCount; };
class cSC4TutorialUIWinProc_00444160 : public cSC4TutorialUIWinProcRoot_00444160, public cIGZWinProc_00444160
{
public:
	virtual bool DoWinProcMessage(cIGZWin *window, cGZWinMessage_00444160 *message);
	void MoveToNextTask_00444160();              // 0x00443BD0
	void RestartTutorial_00444160(bool pause);   // 0x00441E50
	void ShowExitDialog_00444160();              // 0x00441EE0
private:
	char pad_0x0C[4];
	cRZAutoRefCount<cIGZWinGen_00444160> mpWindow;      // +0x10
	cRZAutoRefCount<cISC4HTMLText_00444160> mpTextWindow;  // +0x14
	char pad_0x18[0x24 - 0x18];
	cRZAutoRefCount<cIGZWin> mpExitDialog;  // +0x24
	char pad_0x28[0x3B - 0x28];
	bool mFlag_0x3B;                    // +0x3B
};

#pragma code_seg(".text$00444160")
bool cSC4TutorialUIWinProc_00444160::DoWinProcMessage(cIGZWin *window, cGZWinMessage_00444160 *message)
{
	if (window == mpWindow->AsIGZWin())
	{
		cIGZString *link;
		switch (message->type)
		{
		case 0xE4A85D91:   // a link was clicked
			link = reinterpret_cast<cIGZString *>(message->data);
			if (link && link->IsEqual(&cRZString("sc4://action/next_tutorial"), false))
			{
				MoveToNextTask_00444160();
				return false;
			}
			return !cSC4HTMLLinkHandler_00444160().HandleLink(link, 0);
		case 0xA2BF8AD5:
			if (mpWindow)
			{
				cIGZWin *mainWindow = mpWindow->AsIGZWin();
				if (mainWindow)
				{
					mainWindow->AddRef();
					{
						cRZAutoRefCount<cIGZWin> child(mainWindow->GetChildWindowFromIDRecursive(0x4A383DA6));
						if (child)
							child->SetNotificationTarget(mainWindow);
					}
					mainWindow->Release();
					return false;
				}
			}
			break;
		case 3:   // command
		{
			cSC4TutorialTask_00444160 *task = GetCurrentTask_00444160();
			if (task)
			{
				task->AddRef();
				if (message->subType == 0x287259F6)   // button click
				{
					if (message->data != 0x4A383DA6)
					{
						if (message->data > 0x6AAEEC40 && message->data <= 0x6AAEEC43)
						{
							// a button of the exit dialog
							mpExitDialog->GetWindowManager()->GZWinMsgPost(15, mpExitDialog, 1);
							mpExitDialog->HideWindow();
							if (message->data == 0x6AAEEC41)
							{
								task->vfn_0x40();
								cRZAutoRefCount<cRZMessage2Standard_00444160> notification_00444160(new cRZMessage2Standard_00444160);
								notification_00444160->SetType(0xAA3840E6);
								notification_00444160->SetData1(!mFlag_0x3B);
								gMessageServer2_00444160->MessageSend(notification_00444160);
								gService_00B43D5C_00444160->vfn_0x24();
								gSC4App_00444160->vfn_0x30(0);
							}
							else if (message->data == 0x6AAEEC42)
								RestartTutorial_00444160(mFlag_0x3B);
						}
						else
						{
							cIGZWin *mainWindow = mpWindow->AsIGZWin();
							uint32_t id = message->data;
							cIGZWin *button = mainWindow->GetChildWindowFromIDRecursive(id);
							if (button && mpTextWindow)
							{
								cIGZVariant *linkText = 0;
								if (button->GetParam(0x0A8FE6CB, &linkText))
								{
									cRZString text;
									if (linkText->GetValString(text))
										mpTextWindow->SetText(&text);
									linkText->Release();
								}
							}
						}
					}
					else
						ShowExitDialog_00444160();
					task->Release();
					return true;
				}
				task->Release();
			}
			break;
		}
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
