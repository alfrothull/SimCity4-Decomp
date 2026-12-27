#include <set>
#include "cRZString.h"

// Virtual slots without a known role are named after their vtable offset.
#define SLOT_00486D30(n) virtual void vfn_0x##n();
#define SLOT4_00486D30(n) SLOT_00486D30(n##0) SLOT_00486D30(n##4) SLOT_00486D30(n##8) SLOT_00486D30(n##c)

struct cGZPersistResourceKey
{
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}
	cGZPersistResourceKey(uint32_t t, uint32_t g, uint32_t i) : type(t), group(g), instance(i) {}
	uint32_t type, group, instance;
};
class cIGZWin : public cIGZUnknown
{
public:
	SLOT_00486D30(c) SLOT_00486D30(10)
	virtual bool Shutdown();                                                  // +0x14
	SLOT_00486D30(18) SLOT_00486D30(1c) SLOT4_00486D30(2) SLOT_00486D30(30) SLOT_00486D30(34) SLOT_00486D30(38)
	virtual bool ChildRemove(cIGZWin *window);                                // +0x3c
};
class cIGZWinMgr : public cIGZUnknown
{
public:
	SLOT_00486D30(c) SLOT4_00486D30(1) SLOT4_00486D30(2) SLOT4_00486D30(3) SLOT4_00486D30(4) SLOT4_00486D30(5) SLOT4_00486D30(6) SLOT4_00486D30(7) SLOT4_00486D30(8) SLOT_00486D30(90)
	virtual cIGZWin *GZSetFocus(cIGZWin *window);                             // +0x94
	SLOT_00486D30(98) SLOT_00486D30(9c) SLOT4_00486D30(a)
	virtual int32_t GZMsgBox(const cIGZString &text, const cIGZString &caption, uint32_t flags, bool, uint32_t);   // +0xb0
};
extern cIGZWin *DAT_00b43dc8_00486D30;
cIGZWin *FUN_005f9390_00486D30(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // creates a window from a UI resource

class cUnknownRef_00486D30                                                        // smart pointer, target type not known
{
public:
	cUnknownRef_00486D30 &operator=(const cUnknownRef_00486D30 &other);                 // 0x54DB10
	void *p;
};
class cSC4WinLotConfigurationChooser_00486D30;
class cSC4WinLotConfigurationEditor_00486D30 : public cIGZWin
{
public:
	void SetChooser(cSC4WinLotConfigurationChooser_00486D30 *newChooser);              // 0x47AB30
	bool Load(const cGZPersistResourceKey &key);                              // 0x486530
	char pad_0x004[0x130];
	cUnknownRef_00486D30 field_0x134;                                              // +0x134
};
class cSC4WinLotConfigurationChooser_00486D30
{
public:
	uint32_t GetSelectedLot_00486D30();                                                // 0x49A7F0
	bool IsLotOpen_00486D30();                                                         // 0x47D940
	bool GetSelectedKey_00486D30(cGZPersistResourceKey &key);                          // 0x47E580
	void OpenEditor(bool newLot);

	void *vtable;
	cIGZWinMgr *windowManager;                                                // +0x004
	char pad_0x008[0x120];
	cUnknownRef_00486D30 field_0x128;                                              // +0x128
	char pad_0x12c[0x14];
	std::set<cSC4WinLotConfigurationEditor_00486D30 *> editors;                        // +0x140
};
extern const char DAT_00a8dc98_00486D30[];
extern const char DAT_00a8e358_00486D30[];
extern const char DAT_00a8e334_00486D30[];

#pragma code_seg(".text$00486D30")
void cSC4WinLotConfigurationChooser_00486D30::OpenEditor(bool newLot)
{
	if (GetSelectedLot_00486D30())
	{
		if (IsLotOpen_00486D30())
		{
			windowManager->GZMsgBox(cRZString(DAT_00a8e358_00486D30), cRZString(DAT_00a8dc98_00486D30), 0x10000, true, 0);
		}
		else
		{
			cGZPersistResourceKey lotKey;
			if (newLot || GetSelectedKey_00486D30(lotKey))
			{
				cIGZWin *mainWindow = DAT_00b43dc8_00486D30;
				cGZPersistResourceKey windowKey_00486D30(0, 0x96a006b0, 0x09234182);
				cIGZWin *created = FUN_005f9390_00486D30(windowKey_00486D30, mainWindow, 0xc9235387);
				if (created)
				{
					cSC4WinLotConfigurationEditor_00486D30 *editor = static_cast<cSC4WinLotConfigurationEditor_00486D30 *>(created);
					editor->SetChooser(this);
					editor->field_0x134 = field_0x128;
					windowManager->GZSetFocus(editor);
					if (editor->Load(lotKey))
					{
						editor->AddRef();
						editors.insert(editor);
					}
					else
					{
						windowManager->GZMsgBox(cRZString(DAT_00a8e334_00486D30), cRZString(DAT_00a8dc98_00486D30), 0x10000, true, 0);
						mainWindow->ChildRemove(editor);
						editor->Shutdown();
					}
					editor->Release();
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
