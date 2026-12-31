#include <vector>
#include <hash_map>
#include <hash_set>
#include <algorithm>

#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cIGZWinProc.h"

class cIGZWin;
struct tGridSelection_004827D0 { int column, row; };
class cIGZWinGrid_004827D0                                                // iid 0xDAA6B9BE
{
public:
	virtual void vfn_0x00_004827D0(); virtual void vfn_0x04_004827D0();
	virtual void Release();                                      // +0x08
	virtual void vfn_0x0c_004827D0(); virtual void vfn_0x10_004827D0(); virtual void vfn_0x14(); virtual void vfn_0x18_004827D0(); virtual void vfn_0x1c_004827D0();
	virtual void vfn_0x20_004827D0(); virtual void vfn_0x24_004827D0(); virtual void vfn_0x28_004827D0(); virtual void vfn_0x2c_004827D0(); virtual void vfn_0x30_004827D0();
	virtual void vfn_0x34_004827D0(); virtual void vfn_0x38_004827D0(); virtual void vfn_0x3c_004827D0(); virtual void vfn_0x40_004827D0(); virtual void vfn_0x44_004827D0();
	virtual void vfn_0x48_004827D0(); virtual void vfn_0x4c_004827D0(); virtual void vfn_0x50_004827D0(); virtual void vfn_0x54_004827D0(); virtual void vfn_0x58_004827D0();
	virtual void vfn_0x5c_004827D0(); virtual void vfn_0x60_004827D0(); virtual void vfn_0x64_004827D0(); virtual void vfn_0x68_004827D0(); virtual void vfn_0x6c_004827D0();
	virtual void vfn_0x70_004827D0(); virtual void vfn_0x74_004827D0();
	virtual void ActLikeAListbox(int, int, int);                        // +0x78
	virtual void vfn_0x7c_004827D0(); virtual void vfn_0x80_004827D0(); virtual void vfn_0x84_004827D0(); virtual void vfn_0x88_004827D0(); virtual void vfn_0x8c_004827D0();
	virtual void vfn_0x90_004827D0(); virtual void vfn_0x94_004827D0(); virtual void vfn_0x98_004827D0(); virtual void vfn_0x9c_004827D0(); virtual void vfn_0xa0_004827D0();
	virtual void GetSelection(tGridSelection_004827D0 *cells, int *count);   // +0xA4
	virtual void vfn_0xa8_004827D0(); virtual void vfn_0xac_004827D0();
	virtual void AddCellToSelection(int column, int row, int);           // +0xB0
	virtual void vfn_0xb4_004827D0();
	virtual void ClearSelection();                                        // +0xB8
	virtual void vfn_0xbc_004827D0(); virtual void vfn_0xc0_004827D0(); virtual void vfn_0xc4_004827D0(); virtual void vfn_0xc8_004827D0(); virtual void vfn_0xcc_004827D0();
	virtual void vfn_0xd0_004827D0(); virtual void vfn_0xd4_004827D0(); virtual void vfn_0xd8_004827D0(); virtual void vfn_0xdc_004827D0(); virtual void vfn_0xe0_004827D0();
	virtual void vfn_0xe4_004827D0(); virtual void vfn_0xe8_004827D0(); virtual void vfn_0xec_004827D0(); virtual void vfn_0xf0_004827D0(); virtual void vfn_0xf4_004827D0();
	virtual void vfn_0xf8_004827D0(); virtual void vfn_0xfc_004827D0(); virtual void vfn_0x100_004827D0(); virtual void vfn_0x104_004827D0(); virtual void vfn_0x108_004827D0();
	virtual void vfn_0x10c_004827D0(); virtual void vfn_0x110_004827D0(); virtual void vfn_0x114_004827D0(); virtual void vfn_0x118_004827D0(); virtual void vfn_0x11c_004827D0();
	virtual void vfn_0x120_004827D0(); virtual void vfn_0x124_004827D0(); virtual void vfn_0x128_004827D0(); virtual void vfn_0x12c_004827D0(); virtual void vfn_0x130_004827D0();
	virtual void vfn_0x134_004827D0(); virtual void vfn_0x138_004827D0(); virtual void vfn_0x13c_004827D0(); virtual void vfn_0x140_004827D0(); virtual void vfn_0x144_004827D0();
	virtual void vfn_0x148_004827D0(); virtual void vfn_0x14c_004827D0(); virtual void vfn_0x150_004827D0(); virtual void vfn_0x154_004827D0(); virtual void vfn_0x158_004827D0();
	virtual void vfn_0x15c_004827D0(); virtual void vfn_0x160_004827D0(); virtual void vfn_0x164_004827D0(); virtual void vfn_0x168_004827D0(); virtual void vfn_0x16c_004827D0();
	virtual void vfn_0x170_004827D0(); virtual void vfn_0x174_004827D0(); virtual void vfn_0x178_004827D0(); virtual void vfn_0x17c_004827D0(); virtual void vfn_0x180_004827D0();
	virtual void vfn_0x184_004827D0(); virtual void vfn_0x188_004827D0(); virtual void vfn_0x18c_004827D0(); virtual void vfn_0x190_004827D0(); virtual void vfn_0x194_004827D0();
	virtual void vfn_0x198_004827D0(); virtual void vfn_0x19c_004827D0(); virtual void vfn_0x1a0_004827D0(); virtual void vfn_0x1a4_004827D0(); virtual void vfn_0x1a8_004827D0();
	virtual void vfn_0x1ac_004827D0(); virtual void vfn_0x1b0_004827D0(); virtual void vfn_0x1b4_004827D0(); virtual void vfn_0x1b8_004827D0();
	virtual void GetCellTextValue(int column, int row, cIGZString &text);   // +0x1BC
	virtual void SetCellTextValue(int column, int row, const char *text, unsigned length, int, int);   // +0x1C0
	virtual void vfn_0x1c4_004827D0(); virtual void vfn_0x1c8_004827D0(); virtual void vfn_0x1cc_004827D0(); virtual void vfn_0x1d0_004827D0(); virtual void vfn_0x1d4_004827D0();
	virtual void vfn_0x1d8_004827D0(); virtual void vfn_0x1dc_004827D0(); virtual void vfn_0x1e0_004827D0(); virtual void vfn_0x1e4_004827D0(); virtual void vfn_0x1e8_004827D0();
	virtual void vfn_0x1ec_004827D0(); virtual void vfn_0x1f0_004827D0(); virtual void vfn_0x1f4_004827D0(); virtual void vfn_0x1f8_004827D0(); virtual void vfn_0x1fc_004827D0();
	virtual void vfn_0x200_004827D0(); virtual void vfn_0x204_004827D0(); virtual void vfn_0x208_004827D0();
	virtual void SortColumn(int, int, int, int);                       // +0x20C
};
class cIGZWin
{
public:
	virtual void vfn_0x00_004827D0(); virtual void vfn_0x04_004827D0();
	virtual void Release();                                      // +0x08
	virtual void vfn_0x0c_004827D0(); virtual void vfn_0x10_004827D0();
	virtual void vfn_0x14();
	virtual void vfn_0x18_004827D0(); virtual void vfn_0x1c_004827D0(); virtual void vfn_0x20_004827D0(); virtual void vfn_0x24_004827D0(); virtual void vfn_0x28_004827D0();
	virtual void vfn_0x2c_004827D0(); virtual void vfn_0x30_004827D0(); virtual void vfn_0x34_004827D0(); virtual void vfn_0x38_004827D0(); virtual void vfn_0x3c_004827D0();
	virtual void vfn_0x40_004827D0(); virtual void vfn_0x44_004827D0(); virtual void vfn_0x48_004827D0(); virtual void vfn_0x4c_004827D0(); virtual void vfn_0x50_004827D0();
	virtual void vfn_0x54_004827D0(); virtual void vfn_0x58_004827D0(); virtual void vfn_0x5c_004827D0(); virtual void vfn_0x60_004827D0(); virtual void vfn_0x64_004827D0();
	virtual void vfn_0x68_004827D0(); virtual void vfn_0x6c_004827D0(); virtual void vfn_0x70_004827D0(); virtual void vfn_0x74_004827D0(); virtual void vfn_0x78_004827D0();
	virtual void vfn_0x7c_004827D0(); virtual void vfn_0x80_004827D0(); virtual void vfn_0x84_004827D0(); virtual void vfn_0x88_004827D0(); virtual void vfn_0x8c_004827D0();
	virtual bool GetChildAs(unsigned id, unsigned riid, void **ppvObj);   // +0x90
	virtual void vfn_0x94_004827D0(); virtual void vfn_0x98_004827D0(); virtual void vfn_0x9c_004827D0(); virtual void vfn_0xa0_004827D0(); virtual void vfn_0xa4_004827D0();
	virtual void vfn_0xa8_004827D0(); virtual void vfn_0xac_004827D0(); virtual void vfn_0xb0_004827D0(); virtual void vfn_0xb4_004827D0(); virtual void vfn_0xb8_004827D0();
	virtual void vfn_0xbc_004827D0(); virtual void vfn_0xc0_004827D0(); virtual void vfn_0xc4_004827D0(); virtual void vfn_0xc8_004827D0(); virtual void vfn_0xcc_004827D0();
	virtual void vfn_0xd0_004827D0(); virtual void vfn_0xd4_004827D0(); virtual void vfn_0xd8_004827D0(); virtual void vfn_0xdc_004827D0(); virtual void vfn_0xe0_004827D0();
	virtual void vfn_0xe4_004827D0(); virtual void vfn_0xe8_004827D0(); virtual void vfn_0xec_004827D0(); virtual void vfn_0xf0_004827D0(); virtual void vfn_0xf4_004827D0();
	virtual void vfn_0xf8_004827D0(); virtual void vfn_0xfc_004827D0(); virtual void vfn_0x100_004827D0(); virtual void vfn_0x104_004827D0(); virtual void vfn_0x108_004827D0();
	virtual void vfn_0x10c_004827D0(); virtual void vfn_0x110_004827D0(); virtual void vfn_0x114_004827D0(); virtual void vfn_0x118_004827D0(); virtual void vfn_0x11c_004827D0();
	virtual void vfn_0x120_004827D0(); virtual void vfn_0x124_004827D0(); virtual void vfn_0x128_004827D0(); virtual void vfn_0x12c_004827D0(); virtual void vfn_0x130_004827D0();
	virtual void vfn_0x134_004827D0(); virtual void vfn_0x138_004827D0(); virtual void vfn_0x13c_004827D0(); virtual void vfn_0x140_004827D0(); virtual void vfn_0x144_004827D0();
	virtual void vfn_0x148_004827D0(); virtual void vfn_0x14c_004827D0(); virtual void vfn_0x150_004827D0(); virtual void vfn_0x154_004827D0(); virtual void vfn_0x158_004827D0();
	virtual void vfn_0x15c_004827D0(); virtual void vfn_0x160_004827D0(); virtual void vfn_0x164_004827D0(); virtual void vfn_0x168_004827D0(); virtual void vfn_0x16c_004827D0();
	virtual void vfn_0x170_004827D0(); virtual void vfn_0x174_004827D0(); virtual void vfn_0x178_004827D0(); virtual void vfn_0x17c_004827D0(); virtual void vfn_0x180_004827D0();
	virtual void vfn_0x184_004827D0(); virtual void vfn_0x188_004827D0(); virtual void vfn_0x18c_004827D0(); virtual void vfn_0x190_004827D0(); virtual void vfn_0x194_004827D0();
	virtual void vfn_0x198_004827D0(); virtual void vfn_0x19c_004827D0(); virtual void vfn_0x1a0_004827D0(); virtual void vfn_0x1a4_004827D0(); virtual void vfn_0x1a8_004827D0();
	virtual void vfn_0x1ac_004827D0(); virtual void vfn_0x1b0_004827D0(); virtual void vfn_0x1b4_004827D0(); virtual void vfn_0x1b8_004827D0(); virtual void vfn_0x1bc_004827D0();
	virtual void vfn_0x1c0_004827D0(); virtual void vfn_0x1c4_004827D0(); virtual void vfn_0x1c8_004827D0(); virtual void vfn_0x1cc_004827D0();
	virtual void AddMessageFilter(cIGZWinProc *proc);                  // +0x1D0
	virtual void RemoveMessageFilter(cIGZWinProc *proc);               // +0x1D4
};
typedef std::vector<unsigned long> IdVector_004827D0;
typedef std::hash_set<unsigned long> IdSet_004827D0;
class cISC4BuildingDevelopmentSimulator_004827D0                          // 0xB43D68
{
public:
	virtual void vfn_0x00_004827D0(); virtual void vfn_0x04_004827D0(); virtual void vfn_0x08_004827D0(); virtual void vfn_0x0c_004827D0(); virtual void vfn_0x10_004827D0();
	virtual void vfn_0x14(); virtual void vfn_0x18_004827D0(); virtual void vfn_0x1c_004827D0(); virtual void vfn_0x20_004827D0(); virtual void vfn_0x24_004827D0();
	virtual void vfn_0x28_004827D0();
	virtual void GetAllBuildingTypes(IdVector_004827D0 &ids);                    // +0x2C
	virtual void vfn_0x30_004827D0();
	virtual void GetAllBuildingFamilyTypes(IdVector_004827D0 &ids);                     // +0x34
	virtual void vfn_0x38_004827D0(); virtual void vfn_0x3c_004827D0(); virtual void vfn_0x40_004827D0(); virtual void vfn_0x44_004827D0(); virtual void vfn_0x48_004827D0();
	virtual int GetBuildingTypesByFamily(IdSet_004827D0 &members, unsigned long family);   // +0x4C
};
class cModalWindowHost_004827D0                                           // 0xB43CE0, neutral name
{
public:
	virtual void vfn_0x00_004827D0(); virtual void vfn_0x04_004827D0(); virtual void vfn_0x08_004827D0(); virtual void vfn_0x0c_004827D0(); virtual void vfn_0x10_004827D0();
	virtual void vfn_0x14();
	virtual void EndModal(cIGZWin *window);                      // +0x18
	virtual void vfn_0x1c_004827D0(); virtual void vfn_0x20_004827D0(); virtual void vfn_0x24_004827D0();
	virtual void StartModal(cIGZWin *window, int);               // +0x28
};
class cIGZWinMgr
{
public:
	virtual void vfn_0x00_004827D0(); virtual void vfn_0x04_004827D0(); virtual void vfn_0x08_004827D0(); virtual void vfn_0x0c_004827D0(); virtual void vfn_0x10_004827D0();
	virtual void vfn_0x14(); virtual void vfn_0x18_004827D0(); virtual void vfn_0x1c_004827D0(); virtual void vfn_0x20_004827D0(); virtual void vfn_0x24_004827D0();
	virtual void vfn_0x28_004827D0(); virtual void vfn_0x2c_004827D0(); virtual void vfn_0x30_004827D0(); virtual void vfn_0x34_004827D0(); virtual void vfn_0x38_004827D0();
	virtual void vfn_0x3c_004827D0(); virtual void vfn_0x40_004827D0(); virtual void vfn_0x44_004827D0(); virtual void vfn_0x48_004827D0(); virtual void vfn_0x4c_004827D0();
	virtual void vfn_0x50_004827D0(); virtual void vfn_0x54_004827D0(); virtual void vfn_0x58_004827D0(); virtual void vfn_0x5c_004827D0(); virtual void vfn_0x60_004827D0();
	virtual void vfn_0x64_004827D0(); virtual void vfn_0x68_004827D0(); virtual void vfn_0x6c_004827D0(); virtual void vfn_0x70_004827D0(); virtual void vfn_0x74_004827D0();
	virtual void vfn_0x78_004827D0(); virtual void vfn_0x7c_004827D0(); virtual void vfn_0x80_004827D0(); virtual void vfn_0x84_004827D0(); virtual void vfn_0x88_004827D0();
	virtual void vfn_0x8c_004827D0(); virtual void vfn_0x90_004827D0();
	virtual cIGZWin *GZSetFocus(void *editor);                   // +0x94
	virtual void vfn_0x98_004827D0(); virtual void vfn_0x9c_004827D0(); virtual void vfn_0xa0_004827D0();
	virtual unsigned DoModalWin(cIGZWin *window);                // +0xA4
};
extern cIGZWin *gMainWindow_004827D0;                                        // 0xB43DC8
extern cISC4BuildingDevelopmentSimulator_004827D0 *gBuildingDevelopmentSimulator_004827D0;            // 0xB43D68
extern cModalWindowHost_004827D0 *gModalWindowHost_004827D0;                       // 0xB43CE0
cIGZWin *CreateWindowFromScript_004827D0(const cGZPersistResourceKey &key, cIGZWin *parent, unsigned id);   // 0x5F9390
unsigned long HexToUint32_004827D0(const char *text);                     // 0x90FCEF
inline bool Contains(const IdVector_004827D0 &ids, unsigned long id)
{
	return std::find(ids.begin(), ids.end(), id) != ids.end();
}
typedef std::hash_map<unsigned long, cRZString> NameMap_004827D0;
extern NameMap_004827D0 gFamilyNames_004827D0;                                     // 0xB21690
class cSC4LotEditorBase_004827D0
{
public:
	virtual void vfn_0x00_004827D0();
	cIGZWinMgr *windowManager;                                         // +0x04
	char pad_0x08[0x128 - 8];
};
class cSC4WinLotConfigurationEditor_004827D0 : public cSC4LotEditorBase_004827D0, public cIGZWinProc
{
public:
	bool DoSelectBuildingFamiliesUI(IdVector_004827D0 &chosen, const IdVector_004827D0 *current);
	void GetBuildingName_004827D0(unsigned long id, cRZString &name, cISC4BuildingDevelopmentSimulator_004827D0 *buildings);   // 0x47F6C0
	// Body visible so cl knows that the name does not escape; the function itself is 0x47F750
	// (integrated in SUB12121952_0047F750_MU.cpp), written here with the real types and not byte-verified.
	void GetFamilyName_004827D0(unsigned long id, cRZString &name, cISC4BuildingDevelopmentSimulator_004827D0 *buildings)
	{
		IdSet_004827D0 members;
		NameMap_004827D0::iterator known = gFamilyNames_004827D0.find(id);
		if (known != gFamilyNames_004827D0.end())
			static_cast<std::string &>(name) = known->second;
		else if (buildings->GetBuildingTypesByFamily(members, id))
		{
			cRZString memberName;
			int count = 0;
			for (IdSet_004827D0::iterator it = members.begin(); it != members.end(); ++it, ++count)
			{
				if (count >= 8)
				{
					name.append(", ...");
					break;
				}
				GetBuildingName_004827D0(*it, memberName, buildings);
				if (count > 0)
					name.append(", ");
				name.append(memberName);
			}
		}
		else
			static_cast<std::string &>(name) = cRZString("<Family>");
	}
};
#pragma code_seg(".text$004827D0")
bool cSC4WinLotConfigurationEditor_004827D0::DoSelectBuildingFamiliesUI(IdVector_004827D0 &chosen, const IdVector_004827D0 *current)
{
	bool result = false;
	cGZPersistResourceKey key(0, 0x96a006b0, 0xe9263d4f);
	// The parent is a local of its own, as in the matched dialogs of this class (0x0047CC30, 0x00480D10): at
	// 0x004827E3 the key's address goes to eax while ecx still holds this, which is copied only afterwards.
	// With the global written as the argument, this is copied first and the address goes to ecx.
	cIGZWin *parent = gMainWindow_004827D0;
	cIGZWin *window = CreateWindowFromScript_004827D0(key, parent, 0x89264bf9);
	if (window)
	{
		cIGZWinGrid_004827D0 *grid;
		if (window->GetChildAs(0xe9264e71, 0xdaa6b9be, reinterpret_cast<void **>(&grid)))
		{
			int row = 0;
			grid->ActLikeAListbox(2, 0x20, 0);
			grid->ClearSelection();
			cISC4BuildingDevelopmentSimulator_004827D0 *buildings = gBuildingDevelopmentSimulator_004827D0;
			IdVector_004827D0 ids;
			buildings->GetAllBuildingFamilyTypes(ids);
			if (!ids.empty())
			{
				for (unsigned i = 0; i < ids.size(); ++i)
				{
					unsigned long id = ids[i];
					cRZString idText;
					cRZString label_004827D0("Family: ");
					cRZString name;
					idText.Sprintf("0x%08x", id);
					GetFamilyName_004827D0(id, name, buildings);
					label_004827D0.append(name);
					grid->SetCellTextValue(0, row, idText.data(), idText.size(), 1, 0);
					grid->SetCellTextValue(1, row, label_004827D0.data(), label_004827D0.size(), 1, 0);
					if (current && Contains(*current, id))
						grid->AddCellToSelection(0, row, 1);
					++row;
				}
			}
			buildings->GetAllBuildingTypes(ids);
			if (!ids.empty())
			{
				for (unsigned i = 0; i < ids.size(); ++i)
				{
					unsigned long id = ids[i];
					cRZString idText;
					cRZString label_004827D0("Bldg: ");
					cRZString name;
					idText.Sprintf("0x%08x", id);
					GetBuildingName_004827D0(id, name, buildings);
					label_004827D0.append(name);
					grid->SetCellTextValue(0, row, idText.data(), idText.size(), 1, 0);
					grid->SetCellTextValue(1, row, label_004827D0.data(), label_004827D0.size(), 1, 0);
					if (current && Contains(*current, id))
						grid->AddCellToSelection(0, row, 1);
					++row;
				}
			}
			grid->SortColumn(0, 0, 1, 0);
			window->AddMessageFilter(this);
			gModalWindowHost_004827D0->StartModal(window, 1);
			unsigned button = windowManager->DoModalWin(window);
			gModalWindowHost_004827D0->EndModal(window);
			windowManager->GZSetFocus(this);
			window->RemoveMessageFilter(this);
			if (button == 0x42b7c356)
			{
				tGridSelection_004827D0 cells[32];
				int count = 32;
				result = true;
				grid->GetSelection(cells, &count);
				for (int k = 0; k < count; ++k)
				{
					cRZString text;
					grid->GetCellTextValue(0, cells[k].row, text);
					unsigned long id = HexToUint32_004827D0(text.data());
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
