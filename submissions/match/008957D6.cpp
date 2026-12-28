// flags: o1
// registers an open font resource under its file name; a known file gets the resource
// added to its list unless one of the same size is there
#include <string>
#include <list>
#include <map>
#include <set>
#include "cIGZString.h"
#include "cRZString.h"

class cIGZFontResource
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void GetFamilyName(cIGZString &name);   // 0x14
	virtual void vfn_0x18();
	virtual uint32_t GetStyle();   // 0x1c
	virtual void vfn_0x20();
	virtual uint32_t GetKind();   // 0x24
	virtual uint32_t GetSize();   // 0x28
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void GetFileName(cIGZString &name);   // 0x54
};

typedef std::pair<cIGZFontResource *, uint32_t> tFontRef;   // resource, style
typedef std::list<tFontRef> tFontRefList;

struct cFontEntry
{
	tFontRefList refs;
	cRZString family;
	uint32_t style;
	uint32_t kind;
	uint32_t fileType;
};
typedef std::map<cRZString, cFontEntry> tFontMap;
typedef std::set<cRZString> tNameSet;

class cGZFontSys
{
public:
	bool AddFont(cIGZFontResource *font);

	char pad_0x00[0x28];
	tNameSet families;    // +0x28
	char pad_0x34[0xc];
	tFontMap fonts;       // +0x40
};

#pragma code_seg(".text$008957D6")
bool cGZFontSys::AddFont(cIGZFontResource *font)
{
	if (font)
	{
		cRZString fileName;
		font->GetFileName(fileName);
		tFontMap::iterator found = fonts.find(fileName);
		if (found == fonts.end())
		{
			tFontMap::value_type value(fileName, cFontEntry());
			font->GetFamilyName(value.second.family);
			value.second.style = font->GetStyle();
			value.second.kind = font->GetKind();
			font->AddRef();
			tFontRef ref;
			ref.first = font;
			ref.second = font->GetStyle();
			value.second.refs.insert(value.second.refs.end(), ref);
			fonts.insert(value);
			value.second.family.MakeLower();
			families.insert(value.second.family);
			return true;
		}
		tFontRefList::iterator it = found->second.refs.begin();
		tFontRefList::iterator end = found->second.refs.end();
		while (it != end)
		{
			if (it->first->GetSize() == font->GetSize())
				break;
			it++;
		}
		if (it == end)
		{
			font->AddRef();
			tFontRef ref(font, font->GetStyle());
			found->second.refs.push_back(ref);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
