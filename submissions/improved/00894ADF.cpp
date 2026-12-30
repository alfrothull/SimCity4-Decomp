// flags: o1
// cGZFontSys::FontAcquire (vtable 0x00AC5488 slot 11): finds the registered font that fits a list of face names best
// and returns an instance of it. Names inferred.
#include <string>
#include <vector>
#include <list>
#include <map>
#include <set>
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZString.h"

bool RZSplitString(const char *text, uint32_t length, char separator, cRZString *fields, uint32_t *count);   // 0x00910BD3
bool RZStringEqual(const std::string *a, const std::string *b);   // 0x0043AB70

class cIGZFont : public cIGZUnknown   // TODO(layout): only the slot used here
{
public:
	virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0; virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0;
	virtual uint32_t GetSize() = 0;   // +0x28
};

typedef std::pair<cIGZFont *, uint32_t> tFontRef;   // instance, style
typedef std::list<tFontRef> tFontRefList;

struct cFontEntry
{
	tFontRefList refs;
	cRZString family;
	uint32_t style;      // +0x18
	uint32_t kind;       // +0x1C
	uint32_t fileType;
};

typedef std::map<cRZString, cFontEntry> tFontMap;                  // by the path of the font file
typedef std::map<cRZString, std::vector<cRZString> > tAliasMap;    // family name -> its other names
typedef std::set<cRZString> tNameSet;

class cGZFontSys
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual cIGZFont *Make(const cIGZString &path, uint32_t size, uint32_t style, bool keep);   // +0x28, 0x00895A1C
	virtual cIGZFont *FontAcquire(const cIGZString &faceNames, uint32_t kind, uint32_t size, uint32_t style, bool keep);   // +0x2C

	char pad_0x04[0x28 - 4];
	tNameSet families;     // +0x28, lower case
	char pad_0x34[0xc];
	tFontMap fonts;        // +0x40
	tAliasMap aliases;     // +0x4C
};

// Finds the family in a list of at least one face name. index is the count if it is not in the list.
// codegen-only: the count by reference and the do/while put the locals in the stack slots of the original, which tests
// the count once more before the loop (0x00894C89); that test cannot fail, the caller has made it already
__forceinline void FindFace(const cRZString *faces, const uint32_t &count, const cRZString &family, int &index)
{
	index = 0;
	do
	{
		if (RZStringEqual(&faces[index], &family))
			break;
		++index;
	}
	while (static_cast<uint32_t>(index) < count);
}

#pragma code_seg(".text$00894ADF")
// faceNames is a list separated by commas. A face that is an alias of a family, and not a family itself, is replaced by
// that family. A family that is not the first one of the list, not in the list at all, another kind (without a list)
// and another style count against a font, the bits 0x3C of style are left out. With keep an instance of the same size and
// style is used again.
cIGZFont *cGZFontSys::FontAcquire(const cIGZString &faceNames, uint32_t kind, uint32_t size, uint32_t style, bool keep)
{
	cIGZFont *result = 0;
	cFontEntry *best = 0;
	int bestScore = 1000;
	cRZString key(faceNames);
	cRZString family;
	uint32_t wantedStyle = style & ~0x3C;
	key.MakeLower();
	cRZString faces[32];
	uint32_t faceCount = 32;
	RZSplitString(key.data(), key.size(), ',', faces, &faceCount);
	for (int i = faceCount - 1; i >= 0; i--)
	{
		cRZString *face = &faces[i];
		for (tAliasMap::iterator alias = aliases.begin(); alias != aliases.end(); ++alias)
		{
			std::vector<cRZString> &names = alias->second;
			for (uint32_t j = 0; j < names.size(); j++)
			{
				if (face->IsEqual(&names[j], false))
				{
					cRZString lower(*face);
					lower.MakeLower();
					if (families.find(lower) == families.end())
					{
						*face = alias->first;
						face->MakeLower();
						j = names.size() - 1;
					}
				}
			}
		}
	}
	const cRZString *bestPath;
	tFontMap::iterator end = fonts.end();
	for (tFontMap::iterator font = fonts.begin(); font != end; ++font)
	{
		cFontEntry *entry = &font->second;
		int score = 0;
		if (faceCount > 0)
		{
			family = entry->family;
			family.MakeLower();
			int k;
			FindFace(faces, faceCount, family, k);
			if (static_cast<uint32_t>(k) < faceCount)
			{
				if (k > 0)
					score = 2;
			}
			else
				score = 0x20;
		}
		else if (entry->kind != kind)
			score = 4;
		if (entry->style != wantedStyle)
		{
			if (entry->style & ~wantedStyle)
				score += 0x10;
			else
				score += 8;
		}
		if (score < bestScore)
		{
			best = entry;
			bestScore = score;
			bestPath = &font->first;
		}
	}
	if (best)
	{
		if (keep)
		{
			tFontRefList::iterator last = best->refs.end();
			for (tFontRefList::iterator ref = best->refs.begin(); ref != last; ++ref)
			{
				cIGZFont *known = ref->first;
				if (known->GetSize() == size && ref->second == style)
				{
					result = known;
					known->AddRef();
					goto done;
				}
			}
		}
		result = Make(*bestPath, size, style, keep);
	}
done:
	return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00894ADF
