// 00522F30: reads the generator templates of the automata scripts. Types and helpers of its sibling 00523500.
#include <list>
#include <vector>
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
// cIGZString: the GZCOM string interface (method order as in Scion; MSVC lays
// out each overload group in reverse).
#include "gzcom.h"

// codegen-only: a copy of cIGZString.h with novtable added, because the original constructors store only
// the cRZString vtable (no interface vtable store before it).
class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};


// codegen-only: as cRZString.h, the inline copy constructor is expanded in this function.
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // inline (ix1, 26 Nov): out-of-line COMDAT copy at 0x408BE0
	// (inline, with an inline operator=: the original's temporaries built
	// from const char * drop the destructor's vptr store, which only an
	// inline body lets cl do; the game-code copies at 0x408480 and
	// 0x4D7ED0 are out-of-line copies of these)
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}   // out-of-line copy at 0x00408B90
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src) : std::string(src.Data(), src.Strlen()), refCount(0) {}
	virtual ~cRZString() {}

	void MakeLower();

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
#include "cRZAutoRefCount.h"

class cIGZLuaState_00522F30
{
public:
	virtual void vfn_0x00_00522F30(); virtual unsigned int AddRef(); virtual unsigned int Release();
	virtual void vfn_0x0c_00522F30(); virtual void vfn_0x10_00522F30(); virtual void vfn_0x14_00522F30(); virtual void vfn_0x18_00522F30(); virtual void vfn_0x1c_00522F30();
	virtual void vfn_0x20_00522F30(); virtual void vfn_0x24_00522F30(); virtual void vfn_0x28_00522F30();
	virtual void Pop(int count);                         // +0x2c
	virtual void vfn_0x30_00522F30(); virtual void vfn_0x34_00522F30(); virtual void vfn_0x38_00522F30(); virtual void vfn_0x3c_00522F30(); virtual void vfn_0x40_00522F30();
	virtual void vfn_0x44_00522F30(); virtual void vfn_0x48_00522F30(); virtual void vfn_0x4c_00522F30(); virtual void vfn_0x50_00522F30(); virtual void vfn_0x54_00522F30();
	virtual void vfn_0x58_00522F30();
	virtual float ToNumber(int index);                   // +0x5c
	virtual const char *ToString(int index);             // +0x60
	virtual void vfn_0x64_00522F30(); virtual void vfn_0x68_00522F30(); virtual void vfn_0x6c_00522F30(); virtual void vfn_0x70_00522F30(); virtual void vfn_0x74_00522F30();
	virtual void vfn_0x78_00522F30(); virtual void vfn_0x7c_00522F30(); virtual void vfn_0x80_00522F30(); virtual void vfn_0x84_00522F30(); virtual void vfn_0x88_00522F30();
	virtual void vfn_0x8c_00522F30(); virtual void vfn_0x90_00522F30(); virtual void vfn_0x94_00522F30(); virtual void vfn_0x98_00522F30(); virtual void vfn_0x9c_00522F30();
	virtual void vfn_0xa0_00522F30(); virtual void vfn_0xa4_00522F30(); virtual void vfn_0xa8_00522F30(); virtual void vfn_0xac_00522F30(); virtual void vfn_0xb0_00522F30();
	virtual void vfn_0xb4_00522F30(); virtual void vfn_0xb8_00522F30(); virtual void vfn_0xbc_00522F30(); virtual void vfn_0xc0_00522F30(); virtual void vfn_0xc4_00522F30();
	virtual void vfn_0xc8_00522F30(); virtual void vfn_0xcc_00522F30(); virtual void vfn_0xd0_00522F30(); virtual void vfn_0xd4_00522F30(); virtual void vfn_0xd8_00522F30();
	virtual void vfn_0xdc_00522F30(); virtual void vfn_0xe0_00522F30(); virtual void vfn_0xe4_00522F30(); virtual void vfn_0xe8_00522F30(); virtual void vfn_0xec_00522F30();
	virtual void vfn_0xf0_00522F30(); virtual void vfn_0xf4_00522F30(); virtual void vfn_0xf8_00522F30(); virtual void vfn_0xfc_00522F30(); virtual void vfn_0x100_00522F30();
	virtual void vfn_0x104_00522F30(); virtual void vfn_0x108_00522F30(); virtual void vfn_0x10c_00522F30(); virtual void vfn_0x110_00522F30(); virtual void vfn_0x114_00522F30();
	virtual void vfn_0x118_00522F30(); virtual void vfn_0x11c_00522F30();
	virtual bool IsTable(int index);                     // +0x120
};
// Walks the fields of a table on the script stack.
class SCLuaTableRef_00522F30
{
public:
	SCLuaTableRef_00522F30(cIGZLuaState_00522F30 *lua, const char *name);  // 0x5FCA70
	SCLuaTableRef_00522F30(cIGZLuaState_00522F30 *lua, int index);         // 0x5FB9C0
	bool Begin();                                        // 0x5FB730
	bool Next();                                         // 0x5FB770

	cIGZLuaState_00522F30 *lua;
	cRZString key;
	int index;
	bool done;
};
bool __cdecl PushTableField_00522F30(cIGZLuaState_00522F30 *lua, const char *name, int tableIndex);                    // 0x5FB6A0
bool __cdecl GetTableNumber_00522F30(cIGZLuaState_00522F30 *lua, const char *name, float &value, int tableIndex);      // 0x5FB4E0
bool __cdecl GetTableNumber_00522F30(cIGZLuaState_00522F30 *lua, const char *name, int &value, int tableIndex);        // 0x5FB550
bool __cdecl ReadTableAsArray_00522F30(cIGZLuaState_00522F30 *lua, std::vector<float> &values, int tableIndex);        // 0x5FC100
bool __cdecl ReadTableAsArray_00522F30(cIGZLuaState_00522F30 *lua, std::list<cRZString> &values, int tableIndex);      // 0x5FCB70
void __cdecl RZSprintf_00522F30(cRZString &text, const char *format, ...);                                  // 0x90F574

// The number of automata per group, read as one value or as a pair.
struct tCountRange_00522F30
{
	int minimum, maximum;
};
bool __cdecl GetTableRange_00522F30(cIGZLuaState_00522F30 *lua, const char *name, tCountRange_00522F30 &value, int tableIndex);  // 0x5FC420

struct tControllerTemplate_00522F30
{
	char pad_0x00[4];                                    // TODO(layout): not used here
	cRZString name;                                      // +0x04
	unsigned int type;                                   // +0x18
	int field_0x1c;
	float radius;                                        // +0x20
	char pad_0x24[0x28];                                 // TODO(layout): not used here
	float lifetime;                                      // +0x4c
	float delay;                                         // +0x50
	int maxCount;                                        // +0x54
	int field_0x58;
	float exclusiveRadius;                               // +0x5c
	char pad_0x60[0xc];                                  // TODO(layout): not used here
	std::vector<unsigned int> ignoredStates;             // +0x6c
	char pad_0x78[0xc];                                  // TODO(layout): not used here
	std::list<cRZString> automata;                       // +0x84
};
struct tGeneratorTemplate_00522F30 : public tControllerTemplate_00522F30
{
	float population;                                    // +0x88, meaning given by populationType
	int populationType;                                  // +0x8c, 0 count, 1 percent of the occupancy, 2 percent of the population
	tCountRange_00522F30 groupCount;                              // +0x90
	float rate;                                          // +0x98
	int rateScale;                                       // +0x9c
	int eventID;                                         // +0xa0
	float randomChance;                                  // +0xa4
	float outerRadius;                                   // +0xa8
	int lifetimeCount;                                   // +0xac
	unsigned char priority;                              // +0xb0
};
extern const char *gGeneratorTableName_00522F30;                  // 0xB09A40

class cSC4AutomataScriptSystem_00522F30
{
public:
	virtual void vfn_0x00_00522F30(); virtual void vfn_0x04_00522F30(); virtual void vfn_0x08_00522F30(); virtual void vfn_0x0c_00522F30(); virtual void vfn_0x10_00522F30();
	virtual void vfn_0x14_00522F30(); virtual void vfn_0x18_00522F30(); virtual void vfn_0x1c_00522F30(); virtual void vfn_0x20_00522F30(); virtual void vfn_0x24_00522F30();
	virtual void vfn_0x28_00522F30(); virtual void vfn_0x2c_00522F30(); virtual void vfn_0x30_00522F30(); virtual void vfn_0x34_00522F30(); virtual void vfn_0x38_00522F30();
	virtual void vfn_0x3c_00522F30();
	virtual tControllerTemplate_00522F30 *CreateControllerTemplate_00522F30(const cRZString &name, unsigned int type);   // +0x40
	virtual tControllerTemplate_00522F30 *GetControllerTemplate_00522F30(const cRZString &name);                         // +0x44

	bool ImportGeneratorTemplates();
	bool ImportAutomata(int tableIndex, tControllerTemplate_00522F30 *controller);
	bool ImportLifetime(int tableIndex, tControllerTemplate_00522F30 *controller);
	bool ImportExclusiveRadius(int tableIndex, tControllerTemplate_00522F30 *controller);

	bool ImportGroups_00522F30(int tableIndex, tControllerTemplate_00522F30 *controller);         // 0x51F010
	bool ImportModels_00522F30(int tableIndex, tControllerTemplate_00522F30 *controller);         // 0x51CB40
	bool ImportBehaviorTable_00522F30(int tableIndex, tControllerTemplate_00522F30 *controller);  // 0x522860
	bool ImportEffectTriggerList_00522F30(int tableIndex, tControllerTemplate_00522F30 *controller);  // 0x51F2A0
	bool ImportFlags_00522F30(int tableIndex, tControllerTemplate_00522F30 *controller);          // 0x51C5D0
	bool ImportTimes_00522F30(int tableIndex, tControllerTemplate_00522F30 *controller);          // 0x51CBF0
	bool ImportIgnoredStates_00522F30(int tableIndex, tControllerTemplate_00522F30 *controller);  // 0x51CD20

	char pad_0x04[0x14];                                 // TODO(layout): not used here
	cRZAutoRefCount<cIGZLuaState_00522F30> mLua;                  // +0x18
};

// Expanded in ImportGeneratorTemplates, as in its sibling ImportAttractorTemplates (0x523500).
// codegen-only: __forceinline on ImportLifetime and ImportExclusiveRadius; with plain inline cl leaves each of them a call (tested one at a time).
inline bool cSC4AutomataScriptSystem_00522F30::ImportAutomata(int tableIndex, tControllerTemplate_00522F30 *controller)
{
	std::list<cRZString> &automata = controller->automata;
	if (PushTableField_00522F30(mLua, "automata", tableIndex))
	{
		ReadTableAsArray_00522F30(mLua, automata, -1);
		mLua->Pop(1);
	}
	else
		automata.clear();
	return true;
}
__forceinline bool cSC4AutomataScriptSystem_00522F30::ImportLifetime(int tableIndex, tControllerTemplate_00522F30 *controller)
{
	controller->lifetime = 0.0f;
	GetTableNumber_00522F30(mLua, "lifetime", controller->lifetime, tableIndex);
	controller->delay = 0.0f;
	GetTableNumber_00522F30(mLua, "delay", controller->delay, tableIndex);
	return true;
}
__forceinline bool cSC4AutomataScriptSystem_00522F30::ImportExclusiveRadius(int tableIndex, tControllerTemplate_00522F30 *controller)
{
	controller->exclusiveRadius = 0.0f;
	GetTableNumber_00522F30(mLua, "exclusive_radius", controller->exclusiveRadius, tableIndex);
	return true;
}

#pragma code_seg(".text$00522F30")
bool cSC4AutomataScriptSystem_00522F30::ImportGeneratorTemplates()
{
	bool result = true;
	SCLuaTableRef_00522F30 table(mLua, gGeneratorTableName_00522F30);
	for (table.Begin(); !table.done; table.Next())
	{
		cRZString name(mLua->ToString(-2));
		SCLuaTableRef_00522F30 entry(mLua, -1);
		tGeneratorTemplate_00522F30 *generator = static_cast<tGeneratorTemplate_00522F30 *>(GetControllerTemplate_00522F30(name));
		if (!generator)
			generator = static_cast<tGeneratorTemplate_00522F30 *>(CreateControllerTemplate_00522F30(name, 0x4a1628c5));
		else if (generator->type != 0x4a1628c5)
		{
			cRZString message;
			RZSprintf_00522F30(message, "Couldn't create generator template \"%s\", it already exists of type %d!", name.ToChar(), generator->type);
		}
		generator->name = name;

		result = result
			&& ImportAutomata(entry.index, generator)
			&& ImportGroups_00522F30(entry.index, generator)
			&& ImportModels_00522F30(entry.index, generator)
			&& ImportBehaviorTable_00522F30(entry.index, generator)
			&& ImportEffectTriggerList_00522F30(entry.index, generator)
			&& ImportLifetime(entry.index, generator)
			&& ImportFlags_00522F30(entry.index, generator)
			&& ImportTimes_00522F30(entry.index, generator)
			&& ImportIgnoredStates_00522F30(entry.index, generator)
			&& ImportExclusiveRadius(entry.index, generator);

		if (PushTableField_00522F30(mLua, "radius", entry.index))
		{
			if (mLua->IsTable(-1))
			{
				std::vector<float> radii;
				ReadTableAsArray_00522F30(mLua, radii, -1);
				generator->radius = radii[0];
				generator->outerRadius = radii[1];
			}
			else
				generator->outerRadius = generator->radius = mLua->ToNumber(-1);
			mLua->Pop(1);
		}

		if (PushTableField_00522F30(mLua, "population_pct", entry.index))
		{
			generator->population = mLua->ToNumber(-1);
			generator->populationType = 2;
			mLua->Pop(1);
		}
		else if (PushTableField_00522F30(mLua, "occupancy_pct", entry.index))
		{
			generator->population = mLua->ToNumber(-1);
			generator->populationType = 1;
			mLua->Pop(1);
		}
		else if (PushTableField_00522F30(mLua, "count", entry.index))
		{
			generator->population = mLua->ToNumber(-1);
			generator->populationType = 0;
			mLua->Pop(1);
		}
		else
		{
			generator->population = 0.0f;
			generator->populationType = 0;
		}

		if (!GetTableNumber_00522F30(mLua, "max_count", generator->maxCount, entry.index))
			generator->maxCount = 0;
		GetTableNumber_00522F30(mLua, "rate", generator->rate, entry.index);
		int rateScale = 0;
		GetTableNumber_00522F30(mLua, "rate_scale", rateScale, entry.index);
		generator->rateScale = rateScale;
		int eventID;
		if (!GetTableNumber_00522F30(mLua, "event", eventID, entry.index))
			eventID = 0;
		generator->eventID = eventID;
		if (!GetTableNumber_00522F30(mLua, "random_chance", generator->randomChance, entry.index))
			generator->randomChance = 1.0f;
		generator->lifetimeCount = 0;
		GetTableNumber_00522F30(mLua, "lifetime_count", generator->lifetimeCount, entry.index);
		generator->groupCount.minimum = 1;
		generator->groupCount.maximum = 1;
		GetTableRange_00522F30(mLua, "group_count", generator->groupCount, entry.index);
		unsigned int priority;
		if (!GetTableNumber_00522F30(mLua, "priority", reinterpret_cast<int &>(priority), entry.index))
			priority = 25;
		generator->priority = static_cast<unsigned char>(std::min(priority, 255u));
	}
	mLua->Pop(1);
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
