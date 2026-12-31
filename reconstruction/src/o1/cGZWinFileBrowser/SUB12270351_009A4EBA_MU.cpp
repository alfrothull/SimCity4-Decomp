// flags: o1
// cGZWinFileBrowser_009A4EBA::UpdateFileList (vtable slot 96): reads the current directory, applies the
// file name filters, sorts the entries and fills the rows of the list grid.
#include <list>
#include <string>
#include <vector>
#include "cIGZString.h"
#include "cIGZWin.h"
#include "cRZString.h"
#include "cIGZWinCombo.h"
#include "cIGZWinGrid.h"

// (a directory listing; declarations as in cRZDirectory_009A4EBA/RZDirectory.cpp)
struct cRZDirectoryEntry_009A4EBA;

class cRZDirectory_009A4EBA
{
public:
	cRZDirectory_009A4EBA(const cRZString &path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir);   // 0x0091BD31
	~cRZDirectory_009A4EBA();   // 0x0091B2F7

	void SetNewDirectoryEntryFilter(const cRZString &filter, bool readDirEntriesImmediately);   // 0x0091BCD7
	bool GetDirectoryNames(std::list<cRZString> &names, uint32_t flags);   // 0x0091B9D5
	bool GetFileNames(std::list<cRZString> &names);                        // 0x0091B9C7

protected:
	std::list<cRZDirectoryEntry_009A4EBA> dirEntries;   // +0x00
	uint32_t entryCount;         // +0x04
	cRZString path;              // +0x08
	cRZString entryFilter;       // +0x1C
	bool includeCurrentDotDir;   // +0x30
	bool includeParentDotDir;    // +0x31
};

// (the parts of a path; declarations as in cRZPath/RZPathParts.cpp)
class cRZPathParts_009A4EBA
{
public:
	cRZPathParts_009A4EBA(const cRZString &path);   // 0x0091C2C5
	~cRZPathParts_009A4EBA();                       // 0x0043AF80
	cRZString GetNameAndExtension();       // 0x0091C54D

protected:
	uint8_t parts[0x64];   // (five cRZString: drive, directory, name, extension, full)
};

void __cdecl AlphabetizeEntryList_009A4EBA(std::list<cRZString> &names);                                      // 0x0091AE1E
bool __cdecl RZSplitPath_009A4EBA(const char *path, char (*parts)[260], int32_t *count);                      // 0x00917D1A
bool __cdecl RZWildcardMatchStrings_009A4EBA(const cRZString &name, const cRZString &pattern, bool caseSensitive);   // 0x00918EE2
bool __cdecl RZGetFileExtension_009A4EBA(const cIGZString &path, cIGZString &extension);                        // 0x00918417
extern const char *gRZAllFilesPattern_009A4EBA;   // 0x00B17B08

class cIGZBuffer;
class cIGZFont_009A4EBA;

// (the text settings of one column: 0x24 bytes)
struct CellFormat
{
	cIGZFont_009A4EBA *font;
	uint32_t colors[6];
	uint8_t flag;
	uint8_t alignment;
	uint8_t pad_0x1E[6];
};

void __cdecl FitStringIntoWidth_009A4EBA(cRZString &text, int32_t maxWidth, cIGZFont_009A4EBA *font);   // 0x009A3B67

// (one row of the list: 0x48 bytes)
struct cBrowserEntryA_009A4EBA
{
	cBrowserEntryA_009A4EBA();    // 0x009A1EE6
	uint32_t type;
	uint32_t unknown04;
	cIGZBuffer *icon;    // +0x08
	cRZString name;      // +0x0C
	cRZString string20;
	cRZString string34;
};
enum
{
	kEntryParentDirectory = 0xBAA88501,
	kEntryDirectory = 0xBAA88502,
	kEntryFile = 0xBAA88503
};

// (one name pattern of a filter set)
struct cBrowserEntryC_009A4EBA
{
	uint32_t unknown00;
	uint32_t unknown04;
	cRZString pattern;   // +0x08
};

// (how the entries are ordered: passed by value to the sort)
struct cBrowserEntryCompare_009A4EBA
{
	uint32_t fileSortColumn;
	uint32_t fileSortDirection;
	uint32_t directorySort;
	int (__cdecl *compare)(cBrowserEntryA_009A4EBA *, cBrowserEntryA_009A4EBA *, uint32_t, uint32_t, uint32_t);
};
void __cdecl SortEntries_009A4EBA(cBrowserEntryA_009A4EBA **first, cBrowserEntryA_009A4EBA **last, cBrowserEntryCompare_009A4EBA compare);   // 0x009A308D (std::sort)

// (one column of the file list)
struct cFileListColumn_009A4EBA
{
	bool visible;
	int32_t order;
	int32_t width;
};

class cIGZWinFileBrowser_009A4EBA : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_009A4EBA(); virtual void vfn_0x10_009A4EBA(); virtual void vfn_0x14_009A4EBA(); virtual void vfn_0x18_009A4EBA();
	virtual void vfn_0x1C_009A4EBA();
	virtual bool IsFlagBitSet_009A4EBA(uint32_t flag);   // +0x20
	virtual void vfn_0x24_009A4EBA(); virtual void vfn_0x28_009A4EBA(); virtual void vfn_0x2C_009A4EBA(); virtual void vfn_0x30_009A4EBA();
	virtual void vfn_0x34_009A4EBA(); virtual void vfn_0x38_009A4EBA(); virtual void vfn_0x3C_009A4EBA(); virtual void vfn_0x40_009A4EBA();
	virtual void vfn_0x44_009A4EBA(); virtual void vfn_0x48_009A4EBA(); virtual void vfn_0x4C_009A4EBA(); virtual void vfn_0x50_009A4EBA();
	virtual void vfn_0x54_009A4EBA(); virtual void vfn_0x58_009A4EBA(); virtual void vfn_0x5C_009A4EBA(); virtual void vfn_0x60_009A4EBA();
	virtual void vfn_0x64_009A4EBA(); virtual void vfn_0x68_009A4EBA(); virtual void vfn_0x6C_009A4EBA(); virtual void vfn_0x70_009A4EBA();
	virtual void vfn_0x74_009A4EBA(); virtual void vfn_0x78_009A4EBA(); virtual void vfn_0x7C_009A4EBA(); virtual void vfn_0x80_009A4EBA();
	virtual void vfn_0x84_009A4EBA(); virtual void vfn_0x88_009A4EBA(); virtual void vfn_0x8C_009A4EBA(); virtual void vfn_0x90_009A4EBA();
	virtual void vfn_0x94_009A4EBA(); virtual void vfn_0x98_009A4EBA(); virtual void vfn_0x9C_009A4EBA(); virtual void vfn_0xA0_009A4EBA();
	virtual void vfn_0xA4_009A4EBA(); virtual void vfn_0xA8_009A4EBA(); virtual void vfn_0xAC_009A4EBA(); virtual void vfn_0xB0_009A4EBA();
	virtual void vfn_0xB4_009A4EBA(); virtual void vfn_0xB8_009A4EBA(); virtual void vfn_0xBC_009A4EBA(); virtual void vfn_0xC0_009A4EBA();
	virtual void vfn_0xC4_009A4EBA(); virtual void vfn_0xC8_009A4EBA(); virtual void vfn_0xCC_009A4EBA(); virtual void vfn_0xD0_009A4EBA();
	virtual void vfn_0xD4_009A4EBA(); virtual void vfn_0xD8_009A4EBA(); virtual void vfn_0xDC_009A4EBA(); virtual void vfn_0xE0_009A4EBA();
	virtual void vfn_0xE4_009A4EBA(); virtual void vfn_0xE8_009A4EBA(); virtual void vfn_0xEC_009A4EBA(); virtual void vfn_0xF0_009A4EBA();
	virtual void vfn_0xF4_009A4EBA(); virtual void vfn_0xF8_009A4EBA(); virtual void vfn_0xFC_009A4EBA(); virtual void vfn_0x100_009A4EBA();
	virtual void vfn_0x104_009A4EBA(); virtual void vfn_0x108_009A4EBA(); virtual void vfn_0x10C_009A4EBA(); virtual void vfn_0x110_009A4EBA();
	virtual void vfn_0x114_009A4EBA(); virtual void vfn_0x118_009A4EBA(); virtual void vfn_0x11C_009A4EBA(); virtual void vfn_0x120_009A4EBA();
	virtual void vfn_0x124_009A4EBA(); virtual void vfn_0x128_009A4EBA(); virtual void vfn_0x12C_009A4EBA(); virtual void vfn_0x130_009A4EBA();
	virtual void vfn_0x134_009A4EBA(); virtual void vfn_0x138_009A4EBA(); virtual void vfn_0x13C_009A4EBA(); virtual void vfn_0x140_009A4EBA();
	virtual void vfn_0x144_009A4EBA(); virtual void vfn_0x148_009A4EBA(); virtual void vfn_0x14C_009A4EBA(); virtual void vfn_0x150_009A4EBA();
	virtual void vfn_0x154_009A4EBA(); virtual void vfn_0x158_009A4EBA(); virtual void vfn_0x15C_009A4EBA(); virtual void vfn_0x160_009A4EBA();
	virtual void vfn_0x164_009A4EBA(); virtual void vfn_0x168_009A4EBA(); virtual void vfn_0x16C_009A4EBA(); virtual void vfn_0x170_009A4EBA();
	virtual void vfn_0x174_009A4EBA(); virtual void vfn_0x178_009A4EBA(); virtual void vfn_0x17C_009A4EBA();
	virtual bool UpdateFileList();   // +0x180
	virtual void vfn_0x184_009A4EBA(); virtual void vfn_0x188_009A4EBA(); virtual void vfn_0x18C_009A4EBA(); virtual void vfn_0x190_009A4EBA();
	virtual void vfn_0x194_009A4EBA();
	virtual bool SelectEntry_009A4EBA(uint32_t index);   // +0x198
	virtual void vfn_0x19C_009A4EBA();
	virtual bool ClearEntries_009A4EBA();   // +0x1A0
};

class cGZWinFileBrowser_009A4EBA : public cIGZWinFileBrowser_009A4EBA
{
public:
	virtual bool UpdateFileList();

protected:
	enum { kShowDirectories = 4, kShowFiles = 8, kShowParentDirectory = 1 };

	uint8_t pad_0x04[0xD8];                  // (cGZWin)
	std::vector<cBrowserEntryA_009A4EBA *> entries;   // +0xDC
	uint8_t pad_0xE8[0xC];
	cIGZWinCombo *directoryControl;          // +0xF4
	uint8_t pad_0xF8[4];
	cIGZWinGrid *grid;                       // +0xFC
	uint8_t pad_0x100[0x2C];
	cBrowserEntryCompare_009A4EBA entryCompare;       // +0x12C
	std::vector<std::vector<cBrowserEntryC_009A4EBA *> > filterSets;   // +0x13C
	uint8_t pad_0x148[0xC];
	uint32_t currentFilterSet;               // +0x154
	uint8_t pad_0x158[4];
	bool filterCaseSensitive;                // +0x15C
	uint8_t pad_0x160[0x10];
	cRZString currentDirectory;              // +0x170
	cRZString string184;                     // +0x184
	uint32_t selectionType;                  // +0x198 (1: a directory, 2: a file)
	uint32_t unknown19C;
	cRZString defaultSelection;              // +0x1A0
	cRZString parentDirectoryText;           // +0x1B4
	cRZString newDirectoryName;              // +0x1C8
	cFileListColumn_009A4EBA iconColumn;              // +0x1DC
	cFileListColumn_009A4EBA nameColumn;              // +0x1E8
	cFileListColumn_009A4EBA typeColumn;              // +0x1F4
	cFileListColumn_009A4EBA column3;                 // +0x200
	cFileListColumn_009A4EBA column4;                 // +0x20C
	cFileListColumn_009A4EBA gutterColumn;            // +0x218
	uint32_t rowHeight;                      // +0x224
	uint8_t pad_0x228[0x10];
	CellFormat nameField;             // +0x238
	CellFormat typeField;             // +0x25C
	CellFormat iconField;             // +0x280
	CellFormat driveField;            // +0x2A4
	cIGZFont_009A4EBA *defaultFont;                   // +0x2C8
	cIGZBuffer *iconBuffers[7];              // +0x2CC (parent directory, directory, file, ..)
	uint8_t pad_0x2E8[0x2C];
	uint32_t scrollBarWidth;                 // +0x314
};

#pragma code_seg(".text$009A4EBA")
bool cGZWinFileBrowser_009A4EBA::UpdateFileList()
{
	cRZString text;
	std::list<cRZString> directoryNames;
	std::list<cRZString> fileNames;
	cBrowserEntryA_009A4EBA *entry;
	std::list<cRZString>::iterator it, end;   // (both name loops use them)
	cRZDirectory_009A4EBA directory(currentDirectory, true, false, false);

	grid->ClearSelection();
	grid->ClearAllCells();
	ClearEntries_009A4EBA();

	if (IsFlagBitSet_009A4EBA(kShowDirectories))
	{
		{
			cRZString filter(gRZAllFilesPattern_009A4EBA);
			directory.SetNewDirectoryEntryFilter(filter, true);
		}
		directory.GetDirectoryNames(directoryNames, 0);
		AlphabetizeEntryList_009A4EBA(directoryNames);

		char parts[2][260];
		int32_t count = 2;
		RZSplitPath_009A4EBA(currentDirectory.data(), parts, &count);
		bool isRoot = count <= 1;
		if (!isRoot && IsFlagBitSet_009A4EBA(kShowParentDirectory))
		{
			entry = new cBrowserEntryA_009A4EBA;
			entry->type = kEntryParentDirectory;
			entry->name = parentDirectoryText;
			entries.push_back(entry);
		}
		if (directoryControl)
			directoryControl->AsIGZWin()->SetFlag(2, !isRoot);

		for (it = directoryNames.begin(), end = directoryNames.end(); it != end; ++it)
		{
			const cRZString &name = *it;   // (its address is taken before the allocation)
			entry = new cBrowserEntryA_009A4EBA;
			entry->type = kEntryDirectory;
			entry->name = name;
			entries.push_back(entry);
		}
	}

	if (IsFlagBitSet_009A4EBA(kShowFiles))
	{
		{
			cRZString filter(gRZAllFilesPattern_009A4EBA);
			directory.SetNewDirectoryEntryFilter(filter, false);
		}
		directory.GetFileNames(fileNames);

		if (!fileNames.empty())
		{
			for (it = fileNames.begin(), end = fileNames.end(); it != end; ++it)
			{
				if (!filterSets.empty())
				{
					const std::vector<cBrowserEntryC_009A4EBA *> &patterns = filterSets[currentFilterSet];
					if (!patterns.empty())
					{
						uint32_t i = 0;
						uint32_t patternCount = patterns.size();
						for (; i < patternCount; ++i)
						{
							if (RZWildcardMatchStrings_009A4EBA(*it, patterns[i]->pattern, filterCaseSensitive))
								break;
						}
						if (i == patternCount)
							continue;
					}
				}
				cRZPathParts_009A4EBA parts(*it);
				entry = new cBrowserEntryA_009A4EBA;
				entry->type = kEntryFile;
				entry->name = parts.GetNameAndExtension();
				entry->icon = 0;
				entries.push_back(entry);
			}
		}
	}

	SortEntries_009A4EBA(entries.begin(), entries.end(), entryCompare);

	nameColumn.width = grid->AsIGZWin()->GetW() - 2;
	if (entries.size() > grid->AsIGZWin()->GetH() / rowHeight)
		nameColumn.width -= scrollBarWidth;
	if (iconColumn.visible)
		nameColumn.width -= iconColumn.width;
	if (gutterColumn.visible)
		nameColumn.width -= gutterColumn.width;
	if (typeColumn.visible)
		nameColumn.width -= typeColumn.width;

	if (iconColumn.visible)
		grid->SetColumnWidth(iconColumn.order, 1, iconColumn.width);
	if (gutterColumn.visible)
		grid->SetColumnWidth(gutterColumn.order, 1, gutterColumn.width);
	if (nameColumn.visible)
		grid->SetColumnWidth(nameColumn.order, 1, nameColumn.width);
	if (typeColumn.visible)
		grid->SetColumnWidth(typeColumn.order, 1, typeColumn.width);

	int32_t row = 0;
	int32_t selectedRow = 0;
	int32_t found = 0;
	for (std::vector<cBrowserEntryA_009A4EBA *>::iterator entryIt = entries.begin(); entryIt != entries.end(); ++entryIt, ++row)
	{
		cBrowserEntryA_009A4EBA *entry = *entryIt;
		grid->SetCellFormat(gutterColumn.order, row, reinterpret_cast<const cIGZWinGrid::CellFormat &>(iconField));
		// (each case fills all three columns; the binary shows the shared tails merged)
		switch (entry->type)
		{
		default:
			if (selectionType == 2 && !found)
			{
				if (defaultSelection.empty())
				{
					selectedRow = row;
					found = 1;
				}
				else
				{
					cRZString name(entry->name);
					cRZString wanted_009A4EBA(defaultSelection);
					name.MakeLower();
					wanted_009A4EBA.MakeLower();
					if (name == wanted_009A4EBA)
					{
						selectedRow = row;
						found = 1;
					}
				}
			}
			if (iconColumn.visible)
			{
				if (entry->icon)
					grid->SetCellBitmap(iconColumn.order, row, entry->icon, true);
				else if (iconBuffers[2])
					grid->SetCellBitmap(iconColumn.order, row, iconBuffers[2], true);
				grid->SetCellFormat(iconColumn.order, row, reinterpret_cast<const cIGZWinGrid::CellFormat &>(iconField));
			}
			if (typeColumn.visible)
			{
				RZGetFileExtension_009A4EBA(entry->name, text);
				if (text.size() > 1 && text[0] == '.')
					text.erase(0, 1);
				text.MakeLower();
				if (typeField.font)
					FitStringIntoWidth_009A4EBA(text, typeColumn.width - 2, typeField.font);
				else
					FitStringIntoWidth_009A4EBA(text, typeColumn.width - 2, defaultFont);
				grid->SetCellTextValue(typeColumn.order, row, text.data(), -1, true, 0);
				grid->SetCellFormat(typeColumn.order, row, reinterpret_cast<const cIGZWinGrid::CellFormat &>(typeField));
			}
			text = entry->name;
			if (nameField.font)
				FitStringIntoWidth_009A4EBA(text, nameColumn.width - 2, nameField.font);
			else
				FitStringIntoWidth_009A4EBA(text, nameColumn.width - 2, defaultFont);
			grid->SetCellTextValue(nameColumn.order, row, text.data(), -1, true, 0);
			grid->SetCellFormat(nameColumn.order, row, reinterpret_cast<const cIGZWinGrid::CellFormat &>(nameField));
			break;

		case kEntryDirectory:
			if (selectionType == 1 && !found)
			{
				if (defaultSelection.size())
				{
					cRZString name(entry->name);
					cRZString wanted_009A4EBA(defaultSelection);
					name.MakeLower();
					wanted_009A4EBA.MakeLower();
					if (name == wanted_009A4EBA)
					{
						selectedRow = row;
						found = 1;
					}
				}
				else
				{
					selectedRow = row;
					found = 1;
				}
			}
			if (iconColumn.visible)
			{
				if (iconBuffers[1])
					grid->SetCellBitmap(iconColumn.order, row, iconBuffers[1], true);
				grid->SetCellFormat(iconColumn.order, row, reinterpret_cast<const cIGZWinGrid::CellFormat &>(iconField));
			}
			if (typeColumn.visible)
				grid->SetCellFormat(typeColumn.order, row, reinterpret_cast<const cIGZWinGrid::CellFormat &>(typeField));
			text = entry->name;
			if (nameField.font)
				FitStringIntoWidth_009A4EBA(text, nameColumn.width - 2, nameField.font);
			else
				FitStringIntoWidth_009A4EBA(text, nameColumn.width - 2, defaultFont);
			grid->SetCellTextValue(nameColumn.order, row, text.data(), -1, true, 0);
			grid->SetCellFormat(nameColumn.order, row, reinterpret_cast<const cIGZWinGrid::CellFormat &>(nameField));
			break;

		case kEntryParentDirectory:
			if (iconColumn.visible)
			{
				if (iconBuffers[0])
					grid->SetCellBitmap(iconColumn.order, row, iconBuffers[0], true);
				grid->SetCellFormat(iconColumn.order, row, reinterpret_cast<const cIGZWinGrid::CellFormat &>(iconField));
			}
			if (typeColumn.visible)
				grid->SetCellFormat(typeColumn.order, row, reinterpret_cast<const cIGZWinGrid::CellFormat &>(typeField));
			text = entry->name;
			if (nameField.font)
				FitStringIntoWidth_009A4EBA(text, nameColumn.width - 2, nameField.font);
			else
				FitStringIntoWidth_009A4EBA(text, nameColumn.width - 2, defaultFont);
			grid->SetCellTextValue(nameColumn.order, row, text.data(), -1, true, 0);
			grid->SetCellFormat(nameColumn.order, row, reinterpret_cast<const cIGZWinGrid::CellFormat &>(nameField));
			break;
		}
	}

	grid->SetRowHeight(0, entries.size(), rowHeight);
	grid->ScrollToRow(0);
	grid->AddCellToSelection(0, selectedRow, true);
	grid->Refresh();
	if (!grid->IsCellVisible(0, selectedRow))
		grid->SetFirstVisibleCell(0, selectedRow);
	if (!entries.empty())
		SelectEntry_009A4EBA(selectedRow);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
