#define SC4_MODEL_RZSTRING_NV
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#include <vector>
#include <algorithm>
#include <hash_map>
#include "models/RZString.h"

// Virtual slots without a known role are named after their vtable offset.
#define SLOT_004832E0(n) virtual void vfn_0x##n();
#define SLOT4_004832E0(n) SLOT_004832E0(n##0) SLOT_004832E0(n##4) SLOT_004832E0(n##8) SLOT_004832E0(n##c)

typedef std::vector<uint32_t> IDVector_004832E0;

struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey(uint32_t t, uint32_t g, uint32_t i) : type(t), group(g), instance(i) {}
};
struct cGridCell_004832E0
{
	uint32_t column;
	uint32_t row;
};
class cIGZWinGrid_004832E0 : public cIGZUnknown
{
public:
	SLOT_004832E0(0c)
	SLOT4_004832E0(1) SLOT4_004832E0(2) SLOT4_004832E0(3) SLOT4_004832E0(4) SLOT4_004832E0(5) SLOT4_004832E0(6) SLOT_004832E0(70) SLOT_004832E0(74)
	virtual void ActLikeAListbox(int columns, int rows, int unknown);                      // +0x78
	SLOT_004832E0(7c) SLOT4_004832E0(8) SLOT4_004832E0(9) SLOT_004832E0(a0)
	virtual void GetSelection(cGridCell_004832E0 *cells, int *count);                       // +0xa4
	SLOT_004832E0(a8) SLOT_004832E0(ac)
	virtual void AddCellToSelection(int column, int row, int select);                          // +0xb0
	SLOT_004832E0(b4)
	virtual void vfn_0xb8();                                                           // +0xb8
	SLOT_004832E0(bc) SLOT4_004832E0(c) SLOT4_004832E0(d) SLOT4_004832E0(e) SLOT4_004832E0(f) SLOT4_004832E0(10) SLOT4_004832E0(11) SLOT4_004832E0(12) SLOT4_004832E0(13) SLOT4_004832E0(14) SLOT4_004832E0(15) SLOT4_004832E0(16)
	SLOT4_004832E0(17) SLOT4_004832E0(18) SLOT4_004832E0(19) SLOT4_004832E0(1a) SLOT_004832E0(1b0) SLOT_004832E0(1b4) SLOT_004832E0(1b8)
	virtual void GetCellTextValue(int column, uint32_t row, cRZString &text);               // +0x1bc
	virtual void SetCellTextValue(int column, int row, const char *text, uint32_t length, int unknown1, int unknown2);   // +0x1c0
	SLOT_004832E0(1c4) SLOT_004832E0(1c8) SLOT_004832E0(1cc) SLOT4_004832E0(1d) SLOT4_004832E0(1e) SLOT4_004832E0(1f) SLOT_004832E0(200) SLOT_004832E0(204) SLOT_004832E0(208)
	virtual void vfn_0x20c(int a, int b, int c, int d);                                // +0x20c
};
class cIGZWinProc_004832E0
{
public:
	SLOT_004832E0(00)
};
class cIGZWin : public cIGZUnknown
{
public:
	SLOT_004832E0(0c) SLOT_004832E0(10)
	virtual void vfn_0x14();                                                           // +0x14
	SLOT_004832E0(18) SLOT_004832E0(1c) SLOT4_004832E0(2) SLOT4_004832E0(3) SLOT4_004832E0(4) SLOT4_004832E0(5) SLOT4_004832E0(6) SLOT4_004832E0(7) SLOT4_004832E0(8)
	virtual bool GetChildAs(uint32_t id, uint32_t iid, void **child);                  // +0x90
	SLOT_004832E0(94) SLOT_004832E0(98) SLOT_004832E0(9c) SLOT4_004832E0(a) SLOT4_004832E0(b) SLOT4_004832E0(c) SLOT4_004832E0(d) SLOT4_004832E0(e) SLOT4_004832E0(f)
	SLOT4_004832E0(10) SLOT4_004832E0(11) SLOT4_004832E0(12) SLOT4_004832E0(13) SLOT4_004832E0(14) SLOT4_004832E0(15) SLOT4_004832E0(16) SLOT4_004832E0(17) SLOT4_004832E0(18) SLOT4_004832E0(19)
	SLOT4_004832E0(1a) SLOT4_004832E0(1b) SLOT4_004832E0(1c)
	virtual void AddMessageFilter(cIGZWinProc_004832E0 *winProc);                                     // +0x1d0
	virtual void RemoveMessageFilter(cIGZWinProc_004832E0 *winProc);                                  // +0x1d4
};
class cModalWindowHost_004832E0   // DAT_00b43ce0_004832E0
{
public:
	SLOT4_004832E0(0) SLOT_004832E0(10) SLOT_004832E0(14)
	virtual void RemoveWindow(cIGZWin *window);                                        // +0x18
	SLOT_004832E0(1c) SLOT_004832E0(20) SLOT_004832E0(24)
	virtual void AddWindow(cIGZWin *window, int unknown);                              // +0x28
};
class cISC4PropManager_004832E0   // DAT_00b43d10_004832E0
{
public:
	SLOT4_004832E0(0) SLOT_004832E0(10)
	virtual void GetAllPropTypes(IDVector_004832E0 &ids);                                            // +0x14
	virtual void GetAllPropFamilyTypes(IDVector_004832E0 &ids);                                      // +0x18
	SLOT_004832E0(1c)
	virtual bool IsPropTypeValid_004832E0(uint32_t id);                                                 // +0x20
	virtual int GetPropTypesByFamily(IDVector_004832E0 &ids, uint32_t familyID);                    // +0x24
};
class cSC4WinLotConfigurationEditor_004832E0;
class cIGZWinMgr
{
public:
	SLOT4_004832E0(0) SLOT4_004832E0(1) SLOT4_004832E0(2) SLOT4_004832E0(3) SLOT4_004832E0(4) SLOT4_004832E0(5) SLOT4_004832E0(6) SLOT4_004832E0(7) SLOT4_004832E0(8) SLOT_004832E0(90)
	virtual void GZSetFocus(cSC4WinLotConfigurationEditor_004832E0 *editor);                      // +0x94
	SLOT_004832E0(98) SLOT_004832E0(9c) SLOT_004832E0(a0)
	virtual uint32_t DoModalWin(cIGZWin *window);                                        // +0xa4
};
cIGZWin *__cdecl CreateWindowFromKey_004832E0(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x5F9390
unsigned long __cdecl RZHexToULong_004832E0(const char *text);                                  // 0x90FCEF
typedef std::hash_map<uint32_t, cRZString> NameMap_004832E0;
extern NameMap_004832E0 gPropFamilyNames_004832E0;                                                       // 0xB2167C
extern cModalWindowHost_004832E0 *DAT_00b43ce0_004832E0;
extern cIGZWin *DAT_00b43dc8_004832E0;
extern cISC4PropManager_004832E0 *DAT_00b43d10_004832E0;

inline bool ContainsID_004832E0(const IDVector_004832E0 &ids, uint32_t id)
{
	return std::find(ids.begin(), ids.end(), id) != ids.end();
}

class cSC4WinLotConfigurationEditorBase_004832E0
{
public:
	SLOT_004832E0(00)
	cIGZWinMgr *windowManager;            // +0x04
	char pad_0x08[0x120];
};
class cSC4WinLotConfigurationEditor_004832E0 : public cSC4WinLotConfigurationEditorBase_004832E0, public cIGZWinProc_004832E0
{
public:
	void GetPropName_004832E0(uint32_t id, cRZString &name, cISC4PropManager_004832E0 *manager);         // 0x47FA00
	// 0x47FA80 (integrated in GM1733_0047FA80_MU.cpp)
	// Body visible so cl knows that the name string does not escape in the family loop;
	// follows 0x47FA80, not byte-verified here (tested: worse when only declared)
	void GetPropFamilyName_004832E0(uint32_t id, cRZString &name, cISC4PropManager_004832E0 *manager)
	{
		IDVector_004832E0 props;
		NameMap_004832E0::iterator found = gPropFamilyNames_004832E0.find(id);
		if (found != gPropFamilyNames_004832E0.end())
			name = (*found).second;
		else if (manager->GetPropTypesByFamily(props, id))
		{
			int count = 0;
			cRZString propName;
			for (IDVector_004832E0::iterator it = props.begin(), last = props.end(); it != last; ++it, ++count)
			{
				if (count >= 8)
				{
					name += ", ...";
					break;
				}
				GetPropName_004832E0(*it, propName, manager);
				if (count > 0)
					name += ", ";
				name += propName;
			}
		}
		else
			name = cRZString("<Family>");
	}
	bool ChooseProps(IDVector_004832E0 &chosen, const IDVector_004832E0 *selected, bool showFamilies, bool showProps);
};
#pragma code_seg(".text$004832E0")
bool cSC4WinLotConfigurationEditor_004832E0::ChooseProps(IDVector_004832E0 &chosen, const IDVector_004832E0 *selected, bool showFamilies, bool showProps)
{
	bool result = false;
	cGZPersistResourceKey key(0, 0x96a006b0, 0x697cef4c);
	// The parent is a local of its own, as in the matched dialogs of this class (0x0047CC30, 0x00480D10): at
	// 0x004832F4 the key's address goes to eax while ecx still holds this, which is copied only afterwards.
	// With the global written as the argument, this is copied first and the address goes to ecx.
	cIGZWin *parent = DAT_00b43dc8_004832E0;
	cIGZWin *window = CreateWindowFromKey_004832E0(key, parent, 0x097cefb0);
	if (window)
	{
		cIGZWinGrid_004832E0 *grid;
		if (window->GetChildAs(0x097cefb1, 0xdaa6b9be, reinterpret_cast<void **>(&grid)))
		{
			int row = 0;
			grid->ActLikeAListbox(2, 0x20, 0);
			grid->vfn_0xb8();
			IDVector_004832E0 ids;
			cISC4PropManager_004832E0 *manager = DAT_00b43d10_004832E0;
			if (showFamilies)
			{
				manager->GetAllPropFamilyTypes(ids);
				if (!ids.empty())
				{
					for (uint32_t i = 0; i < ids.size(); ++i)
					{
						uint32_t id = ids[i];
						cRZString idText;
						cRZString name;
						cRZString suffix(" (F)");
						idText.Sprintf("0x%08x", id);
						GetPropFamilyName_004832E0(id, name, manager);
						name += suffix;
						grid->SetCellTextValue(0, row, idText.c_str(), idText.size(), 1, 0);
						grid->SetCellTextValue(1, row, name.c_str(), name.size(), 1, 0);
						if (selected && ContainsID_004832E0(*selected, id))
							grid->AddCellToSelection(0, row, 1);
						++row;
					}
				}
			}
			if (showProps)
			{
				manager->GetAllPropTypes(ids);
				if (!ids.empty())
				{
					for (uint32_t i = 0; i < ids.size(); ++i)
					{
						uint32_t id = ids[i];
						cRZString idText;
						cRZString name;
						cRZString suffix(" (P)");
						idText.Sprintf("0x%08x", id);
						GetPropName_004832E0(id, name, manager);
						name += suffix;
						grid->SetCellTextValue(0, row, idText.c_str(), idText.size(), 1, 0);
						grid->SetCellTextValue(1, row, name.c_str(), name.size(), 1, 0);
						if (selected && ContainsID_004832E0(*selected, id))
							grid->AddCellToSelection(0, row, 1);
						++row;
					}
				}
			}
			grid->vfn_0x20c(0, 0, 1, 0);
			window->AddMessageFilter(this);
			DAT_00b43ce0_004832E0->AddWindow(window, 1);
			uint32_t button = windowManager->DoModalWin(window);
			DAT_00b43ce0_004832E0->RemoveWindow(window);
			windowManager->GZSetFocus(this);
			window->RemoveMessageFilter(this);
			if (button == 0x42b7c356)
			{
				cGridCell_004832E0 cells[0x20];
				int count = 0x20;
				result = true;
				grid->GetSelection(cells, &count);
				for (int i = 0; i < count; ++i)
				{
					cRZString idText;
					grid->GetCellTextValue(0, cells[i].row, idText);
					uint32_t id = RZHexToULong_004832E0(idText.c_str());
					if (id)
						chosen.push_back(id);
				}
			}
			grid->Release();
		}
		window->vfn_0x14();
		window->Release();
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
