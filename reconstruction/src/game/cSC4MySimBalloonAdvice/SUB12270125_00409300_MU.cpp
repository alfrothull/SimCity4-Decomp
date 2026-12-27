// cSC4Advice_00409300::refresh_text (0x00409300): rebuilds the advice's texts from the advisor script's table.
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"

// The string interface as the game code's string classes see it (reconstruction/include/models/RZString.h).
// codegen-only: novtable on both; with the plain interfaces the string constructor for the "not in database"
// message is no longer expanded (rel 0.14), plain form tested.
class __declspec(novtable) cIGZUnknownNV { public: virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0; virtual uint32_t AddRef() = 0; virtual uint32_t Release() = 0; };
class __declspec(novtable) cIGZString : public cIGZUnknownNV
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

class cRZString : public cIGZString, public std::string
{
public:
	cRZString();
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // inline (ix1, 26 Nov): out-of-line COMDAT copy at 0x408BE0
	// (inline, with an inline operator=: the original's temporaries built
	// from const char * drop the destructor's vptr store, which only an
	// inline body lets cl do; the game-code copies at 0x408480 and
	// 0x4D7ED0 are out-of-line copies of these)
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}   // (out-of-line copy at 0x00408B90)
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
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

// The Lua wrapper of the advisor system (the slots that are used here have names).
class cISCLua_00409300 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00409300() = 0;
	virtual void vfn_0x10_00409300() = 0;
	virtual void vfn_0x14_00409300() = 0;
	virtual int32_t GetTop_00409300() = 0;                        // +0x18
	virtual void SetTop(int32_t top) = 0;                // +0x1C
	virtual void vfn_0x20_00409300() = 0;
	virtual void vfn_0x24_00409300() = 0;
	virtual void vfn_0x28_00409300() = 0;
	virtual void Pop(int32_t count) = 0;                 // +0x2C
	virtual void vfn_0x30_00409300() = 0;
	virtual void vfn_0x34_00409300() = 0;
	virtual void vfn_0x38_00409300() = 0;
	virtual void vfn_0x3c_00409300() = 0;
	virtual void vfn_0x40_00409300() = 0;
	virtual void vfn_0x44_00409300() = 0;
	virtual void vfn_0x48_00409300() = 0;
	virtual void vfn_0x4c_00409300() = 0;
	virtual void vfn_0x50_00409300() = 0;
	virtual void vfn_0x54_00409300() = 0;
	virtual void vfn_0x58_00409300() = 0;
	virtual double ToNumber_00409300(int32_t index) = 0;          // +0x5C
	virtual const char *ToString(int32_t index) = 0;     // +0x60
	virtual void vfn_0x64_00409300() = 0;
	virtual void vfn_0x68_00409300() = 0;
	virtual void vfn_0x6c_00409300() = 0;
	virtual void vfn_0x70_00409300() = 0;
	virtual void vfn_0x74_00409300() = 0;
	virtual void vfn_0x78_00409300() = 0;
	virtual void PushNumber_00409300(double value) = 0;           // +0x7C
	virtual void vfn_0x80_00409300() = 0;
	virtual void PushString(const char *text) = 0;       // +0x84
	virtual void vfn_0x88_00409300() = 0;
	virtual void vfn_0x8c_00409300() = 0;
	virtual void vfn_0x90_00409300() = 0;
	virtual void GetGlobal_00409300(const char *name) = 0;        // +0x94
	virtual void GetTable(int32_t index) = 0;            // +0x98
};

// Reads the fields of one row of a script table; restores the Lua stack at the end.
class cTablePropertyReader_00409300
{
public:
	cTablePropertyReader_00409300(cISCLua_00409300 *lua, const char *table, int32_t row);   // 0x004084E0
	~cTablePropertyReader_00409300()
	{
		if (mValid)
			mLua->SetTop(mTop);
	}

	bool IsValid() const { return mValid; }
	const cRZString &GetString(const char *field)
	{
		if (mValid)
		{
			mText.Erase(0, (uint32_t)-1);
			mLua->PushString(field);
			mLua->GetTable(-2);
			mText.FromChar(mLua->ToString(-1));
			mLua->Pop(1);
		}
		return mText;
	}

private:
	int32_t mTop;
	int32_t mRow;
	cISCLua_00409300 *mLua;
	bool mValid;
	cRZString mText;
};

// The key of a text resource; id 0 means that the text does not come from one.
struct sTextKey_00409300
{
	uint32_t type, group, id;
	sTextKey_00409300() : type(0), group(0), id(0) {}
};

// A string that can be loaded from a text resource and that can hold tokens to replace.
class cADVString_00409300 : public cRZString
{
public:
	void SetText(const char *text);                       // 0x00417A00
	bool Load(int32_t a, int32_t b);                      // 0x00603300
	bool ConvertTokens(int32_t a, int32_t b);             // 0x00602FB0
	void GetKey(sTextKey_00409300 *key) const;                     // 0x00602F70
private:
	sTextKey_00409300 mKey;
};

bool ConvertURLFromEncodedForm_00409300(const cRZString &source, cRZString &result);                 // 0x004184B0
bool RZStringFromEncoding_00409300(const cIGZString *source, int32_t codePage, cRZString *result);   // 0x00911466

class cISC4Advice_00409300;

// The advisor system (only the slots that are used here have names).
class cISC4AdvisorSystem_00409300 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00409300() = 0;
	virtual void vfn_0x10_00409300() = 0;
	virtual void vfn_0x14_00409300() = 0;
	virtual void vfn_0x18_00409300() = 0;
	virtual void vfn_0x1c_00409300() = 0;
	virtual void vfn_0x20_00409300() = 0;
	virtual void vfn_0x24_00409300() = 0;
	virtual cISCLua_00409300 *GetScriptingContext() = 0;           // +0x28
	virtual bool DoLink_00409300(const cIGZString &name) = 0;      // +0x2C
	virtual void vfn_0x30_00409300() = 0;
	virtual void vfn_0x34_00409300() = 0;
	virtual void vfn_0x38_00409300() = 0;
	virtual void vfn_0x3c_00409300() = 0;
	virtual void vfn_0x40_00409300() = 0;
	virtual void vfn_0x44_00409300() = 0;
	virtual bool PushContextAdvice(cISC4Advice_00409300 *advice) = 0;   // +0x48
	virtual cISC4Advice_00409300 *PopContextAdvice() = 0;          // +0x4C
};

extern cISC4AdvisorSystem_00409300 *DAT_00b207c0_00409300;   // the advisor system
extern const char *PTR_DAT_00b07c60_00409300;       // the name of the script's advice table

class cISC4AdviceSubject_00409300;

class cISC4Advice_00409300 : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Clone_00409300(cISC4Advice_00409300 **out) = 0;
	virtual int32_t GetMood_00409300() = 0;
	virtual int32_t GetPriority_00409300() = 0;
	virtual bool GetTrigger_00409300() = 0;
	virtual cIGZString *GetTriggerString_00409300() = 0;
	virtual int32_t GetGUID_00409300() = 0;                        // +0x28
	virtual int32_t GetAdvisorID_00409300() = 0;
	virtual int32_t SetAdvisorID_00409300(int32_t id) = 0;
	virtual int32_t GetSessionID_00409300() = 0;
	virtual bool SetFlags_00409300(int32_t flags, bool on) = 0;    // +0x38
	virtual bool CheckFlags_00409300(int32_t flags) = 0;           // +0x3C
	virtual int32_t GetFrequencyInDays_00409300() = 0;
	virtual int32_t GetTimeOutInDays_00409300() = 0;
	virtual cIGZString *GetTextTitle_00409300() = 0;
	virtual int32_t GetTextTitleGUID_00409300() = 0;
	virtual cIGZString *GetTextMessage_00409300() = 0;
	virtual int32_t GetTextMessageGUID_00409300() = 0;
	virtual bool DoLink_00409300(const cIGZString &name) = 0;
	virtual void NotifyGlobalEffectTriggerChanged_00409300() = 0;
	virtual bool SetEventSubject_00409300(cISC4AdviceSubject_00409300 *subject) = 0;
	virtual cISC4AdviceSubject_00409300 *GetEventSubject_00409300() = 0;
	virtual int32_t GetEventID_00409300() = 0;
	virtual int32_t GetCommandID_00409300() = 0;
	virtual bool UpdateText_00409300() = 0;
};

// One text of the advice: its field in the script's table and the member that receives it.
struct sAdviceTextField_00409300
{
	const char *field;
	cADVString_00409300 *text;
};

class cSC4Advice_00409300 : public cISC4Advice_00409300
{
public:
	virtual bool IsCurrent_00409300();
	virtual bool refresh_text();

protected:
	uint8_t pad_0x04[0x10 - 0x04];                  // cRZUnknown and cIGZSerializable
	std::vector<sAdviceTextField_00409300> mTextFields;      // +0x10
	uint8_t pad_0x1c[0x88 - 0x1c];
	int32_t mTableRow;                              // +0x88
};

#pragma code_seg(".text$00409300")
bool cSC4Advice_00409300::refresh_text()
{
	if (!mTextFields.empty())
	{
		cISC4AdvisorSystem_00409300 *advisorSystem = DAT_00b207c0_00409300;
		advisorSystem->PushContextAdvice(this);
		// (the row and the table name are read after this call)
		cISCLua_00409300 *lua = advisorSystem->GetScriptingContext();
		cTablePropertyReader_00409300 reader_00409300(lua, PTR_DAT_00b07c60_00409300, mTableRow);
		if (reader_00409300.IsValid())
		{
			std::vector<sAdviceTextField_00409300>::iterator last = mTextFields.end();
			std::vector<sAdviceTextField_00409300>::iterator it = mTextFields.begin();
			while (it != last)
			{
				// (the old position is kept in a register of its own while `it` moves on)
				std::vector<sAdviceTextField_00409300>::iterator textField = it++;
				const char *field = textField->field;
				cADVString_00409300 *text = textField->text;
				cRZString value(reader_00409300.GetString(field));
				ConvertURLFromEncodedForm_00409300(value, value);
				text->SetText(value.ToChar());
				if (!text->Load(0, 0))
				{
					value = cRZString("***_NOT_IN_TEXT_DATABASE_*** ") + value;
					RZStringFromEncoding_00409300(&value, 1252, &value);
					text->Copy(value);
				}
				text->ConvertTokens(0, 1);
				if (CheckFlags_00409300(0x200))
				{
					// show the text's id and the advice's id for debugging
					sTextKey_00409300 key;
					text->GetKey(&key);
					if (key.id != 0)
					{
						cRZString plainText_00409300(text->ToChar());
						text->Sprintf("=text@%08X= %s =adv@%08X=", key.id, plainText_00409300.ToChar(), GetGUID_00409300());
					}
				}
			}
		}
		advisorSystem->PopContextAdvice();
		SetFlags_00409300(0x10, false);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
