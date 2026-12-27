#define SC4_MODEL_RZSTRING_NV
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#include <vector>
#include "models/RZString.h"
// Virtual slots without a known role are named after their vtable offset.
#define SLOT_0040FA10(n) virtual void vfn_0x##n();
#define SLOT4_0040FA10(n) SLOT_0040FA10(n##0) SLOT_0040FA10(n##4) SLOT_0040FA10(n##8) SLOT_0040FA10(n##c)

class cISCLua_0040FA10 : public cIGZUnknown
{
public:
	SLOT_0040FA10(c) SLOT_0040FA10(10) SLOT_0040FA10(14)
	virtual int GetTop();                      // +0x18
	virtual void SetTop(int top);              // +0x1c
	SLOT_0040FA10(20) SLOT_0040FA10(24) SLOT_0040FA10(28)
	virtual void Pop(int count);               // +0x2c
	SLOT4_0040FA10(3) SLOT4_0040FA10(4) SLOT_0040FA10(50) SLOT_0040FA10(54)
	virtual int ToSint32(int index);           // +0x58
	SLOT_0040FA10(5c) SLOT4_0040FA10(6) SLOT_0040FA10(70) SLOT_0040FA10(74) SLOT_0040FA10(78)
	virtual void PushNumber(double value);     // +0x7c
	SLOT_0040FA10(80)
	virtual void PushString(const char *text); // +0x84
	SLOT_0040FA10(88) SLOT_0040FA10(8c) SLOT_0040FA10(90)
	virtual void GetGlobal(const char *name);  // +0x94
	virtual void GetTable(int index);          // +0x98
	SLOT_0040FA10(9c) SLOT4_0040FA10(a) SLOT4_0040FA10(b) SLOT4_0040FA10(c) SLOT4_0040FA10(d) SLOT4_0040FA10(e) SLOT4_0040FA10(f)
	virtual int GetN(int index);               // +0x100
	SLOT_0040FA10(104) SLOT_0040FA10(108) SLOT_0040FA10(10c) SLOT4_0040FA10(11)
	virtual bool IsTable(int index);           // +0x120
};
class cSC4AdvisorSystemI_0040FA10 : public cIGZUnknown
{
public:
	SLOT_0040FA10(c) SLOT_0040FA10(10) SLOT_0040FA10(14) SLOT_0040FA10(18) SLOT_0040FA10(1c) SLOT_0040FA10(20) SLOT_0040FA10(24)
	virtual cISCLua_0040FA10 *GetScriptingContext();    // +0x28
};
// reads the fields of one Lua table
class cTablePropertyReader_0040FA10
{
public:
	// 0x4084E0 (integrated in cTablePropertyReader_0040FA10/GM1298_004084E0_M.cpp, same body)
	// the body is visible: cl then knows that the reader_0040FA10 does not escape and keeps mLua_0040FA10 in a register
	cTablePropertyReader_0040FA10(cISCLua_0040FA10 *lua, const char *table, int row)
		: mTop_0040FA10(lua->GetTop()), mRow_0040FA10(row), mLua_0040FA10(lua), mValid_0040FA10(false)
	{
		lua->GetGlobal(table);
		int count = lua->GetN(-1);
		mValid_0040FA10 = mRow_0040FA10 <= count && mRow_0040FA10 >= 0;
		if (mValid_0040FA10 && row)
		{
			lua->PushNumber((double)row);
			lua->GetTable(-2);
			mValid_0040FA10 = lua->IsTable(-1);
		}
	}
	~cTablePropertyReader_0040FA10() { if (mValid_0040FA10) mLua_0040FA10->SetTop(mTop_0040FA10); }
	int GetInt(const char *key)                  // out-of-line copy: 0x4079A0
	{
		if (mValid_0040FA10)
		{
			mLua_0040FA10->PushString(key);
			mLua_0040FA10->GetTable(-2);
			int value = mLua_0040FA10->ToSint32(-1);
			mLua_0040FA10->Pop(1);
			return value;
		}
		return 0;
	}
	int mTop_0040FA10;
	int mRow_0040FA10;
	cISCLua_0040FA10 *mLua_0040FA10;
	bool mValid_0040FA10;
	cRZString mString;
};
extern cSC4AdvisorSystemI_0040FA10 *gAdvisorSystem_0040FA10;   // 0xB207C0
extern const char *gAdvisorTable_0040FA10;            // 0xB07C98

class cISC4Advisor_0040FA10                           // the slots used here
{
public:
	SLOT4_0040FA10(0) SLOT_0040FA10(10)
	virtual int GetID() const;                 // +0x14
};
class cSC4AdvisorTarget_0040FA10 { public: virtual void vfn_0x00_0040FA10(); };
class cSC4AdvisorSerial_0040FA10 { public: virtual void vfn_0x00_0040FA10(); };
class cSC4Advisor_0040FA10 : public cSC4AdvisorTarget_0040FA10, public cSC4AdvisorSerial_0040FA10, public cISC4Advisor_0040FA10
{
public:
	bool LoadHeads();
	bool IsHeadValid_0040FA10() const
	{
		if (mHeadGender)
		{
			if ((unsigned int)mHeadIndex >= mMaleHeads.size())
				return false;
		}
		else if ((unsigned int)mHeadIndex >= mFemaleHeads.size())
			return false;
		return true;
	}
	char pad_0x0c[0x84];
	int mHeadIndex;                            // +0x90
	bool mHeadGender;                          // +0x94
	std::vector<unsigned long> mMaleHeads;     // +0x98
	std::vector<unsigned long> mFemaleHeads;   // +0xa4
};
#pragma code_seg(".text$0040FA10")
bool cSC4Advisor_0040FA10::LoadHeads()
{
	cISCLua_0040FA10 *lua = gAdvisorSystem_0040FA10->GetScriptingContext();
	lua->GetGlobal(gAdvisorTable_0040FA10);
	int count = lua->GetN(-1);
	lua->Pop(1);
	mMaleHeads.clear();
	mFemaleHeads.clear();
	for (unsigned long row = 1; (int)row <= count; ++row)
	{
		cTablePropertyReader_0040FA10 reader_0040FA10(lua, gAdvisorTable_0040FA10, row);
		if (reader_0040FA10.GetInt("advisor_type") == GetID())
		{
			if (reader_0040FA10.GetInt("advisor_gender") == 1)
				mMaleHeads.push_back(row);
			else
				mFemaleHeads.push_back(row);
		}
	}
	if (mHeadIndex >= 0)
	{
		if (IsHeadValid_0040FA10())
			return true;
		mHeadIndex = -1;
	}
	if (mHeadIndex < 0)
	{
		if (mMaleHeads.size() != 0)
		{
			mHeadGender = true;
			mHeadIndex = 0;
			return false;
		}
		if (mFemaleHeads.size() != 0)
		{
			mHeadGender = false;
			mHeadIndex = 0;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
