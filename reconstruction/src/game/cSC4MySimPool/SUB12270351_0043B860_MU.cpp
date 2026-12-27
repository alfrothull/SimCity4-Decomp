#include <string>
#include <vector>
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"

// codegen-only: a copy of cIGZString.h with novtable added, because the original constructors store only
// the cRZString vtable (no interface vtable store before it), as in cSC4App (0x00452360); plain form tested: 0.008, two extra vptr stores.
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


// cRZString as in include/cRZString.h, with the default and std::string constructors inline, because they are
// expanded in this function (out-of-line COMDAT copies at 0x00578390 and 0x00408B90)
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}
	cRZString(const std::string &src) : std::string(src), refCount(0) {}
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	virtual ~cRZString() {}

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

class cIGZFile : public cIGZUnknown
{
public:
	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags) = 0;
	virtual bool IsOpen() const = 0;
	virtual bool Close() = 0;
	virtual int32_t Position() = 0;
	virtual int32_t Length() = 0;
	virtual bool SetLength(uint32_t length) = 0;
	virtual int32_t SeekToBegin() = 0;
	virtual int32_t SeekToEnd() = 0;
	virtual int32_t SeekToRelativePosition(int32_t offset) = 0;
	virtual int32_t SeekToPosition(int32_t position) = 0;
	virtual int32_t Seek(int32_t offset, int32_t mode) = 0;
	virtual bool Read(void *data, uint32_t byteCount) = 0;
};
class cRZFile : public cIGZFile
{
public:
	cRZFile(const cIGZString &path);                // 0x00918C00
	static void *operator new(unsigned int size);   // 0x005E55E0
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual int32_t Position();
	virtual int32_t Length();
	virtual bool SetLength(uint32_t length);
	virtual int32_t SeekToBegin();
	virtual int32_t SeekToEnd();
	virtual int32_t SeekToRelativePosition(int32_t offset);
	virtual int32_t SeekToPosition(int32_t position);
	virtual int32_t Seek(int32_t offset, int32_t mode);
	virtual bool Read(void *data, uint32_t byteCount);
private:
	char pad_0x04[0x80 - 4];
};

class cISC4App_0043B860 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_0043B860(); virtual void vfn_0x10_0043B860(); virtual void vfn_0x14_0043B860(); virtual void vfn_0x18_0043B860(); virtual void vfn_0x1C_0043B860(); virtual void vfn_0x20_0043B860();
	virtual void vfn_0x24_0043B860(); virtual void vfn_0x28_0043B860(); virtual void vfn_0x2C_0043B860(); virtual void vfn_0x30_0043B860(); virtual void vfn_0x34_0043B860(); virtual void vfn_0x38_0043B860();
	virtual void vfn_0x3C_0043B860(); virtual void vfn_0x40_0043B860(); virtual void vfn_0x44_0043B860(); virtual void vfn_0x48_0043B860(); virtual void vfn_0x4C_0043B860(); virtual void vfn_0x50_0043B860();
	virtual void vfn_0x54_0043B860(); virtual void vfn_0x58_0043B860(); virtual void vfn_0x5C_0043B860(); virtual void vfn_0x60_0043B860(); virtual void vfn_0x64_0043B860(); virtual void vfn_0x68_0043B860();
	virtual void vfn_0x6C_0043B860(); virtual void vfn_0x70_0043B860(); virtual void vfn_0x74_0043B860(); virtual void vfn_0x78_0043B860(); virtual void vfn_0x7C_0043B860(); virtual void vfn_0x80_0043B860();
	virtual void vfn_0x84_0043B860(); virtual void vfn_0x88_0043B860(); virtual void vfn_0x8C_0043B860(); virtual void vfn_0x90_0043B860(); virtual void vfn_0x94_0043B860(); virtual void vfn_0x98_0043B860();
	virtual void vfn_0x9C_0043B860(); virtual void vfn_0xA0_0043B860(); virtual void vfn_0xA4_0043B860(); virtual void vfn_0xA8_0043B860(); virtual void vfn_0xAC_0043B860(); virtual void vfn_0xB0_0043B860();
	virtual void vfn_0xB4_0043B860(); virtual void vfn_0xB8_0043B860(); virtual void vfn_0xBC_0043B860(); virtual void vfn_0xC0_0043B860(); virtual void vfn_0xC4_0043B860(); virtual void vfn_0xC8_0043B860();
	virtual void vfn_0xCC_0043B860(); virtual void vfn_0xD0_0043B860(); virtual void vfn_0xD4_0043B860(); virtual void vfn_0xD8_0043B860(); virtual void vfn_0xDC_0043B860(); virtual void vfn_0xE0_0043B860();
	virtual void vfn_0xE4_0043B860(); virtual void vfn_0xE8_0043B860(); virtual void vfn_0xEC_0043B860(); virtual void vfn_0xF0_0043B860();
	virtual void GetMySimDirectory(cIGZString &directory);   // +0xF4
};
extern cISC4App_0043B860 *gSC4App_0043B860;            // 0x00B43C94
extern cRZString gMySimsFileName_0043B860;    // 0x00B20E6C: "MySims.dat"

struct cMySimTemplate_0043B860
{
	uint32_t mID;
	cRZString mBitmapName;
	cRZString mName;
	bool mIsMale;
	uint8_t mAstrologicalSign;
	cMySimTemplate_0043B860();                              // 0x008B5E70
	cMySimTemplate_0043B860(const cMySimTemplate_0043B860 &other);   // 0x0043B100
};

class cSC4MySimPool_0043B860
{
public:
	void LoadImportedMySims();
private:
	char pad_0x00[0x0C];
	std::vector<cMySimTemplate_0043B860> mImportedMySims;   // +0x0C
};

#pragma code_seg(".text$0043B860")
void cSC4MySimPool_0043B860::LoadImportedMySims()
{
	cRZString directory;
	cRZString path;
	cMySimTemplate_0043B860 mySim;
	gSC4App_0043B860->GetMySimDirectory(directory);
	path = directory + gMySimsFileName_0043B860;
	cRZFile *file = new cRZFile(path);
	file->AddRef();
	if (!file->Open(1, 2, 1))
	{
		file->Release();
		return;
	}
	uint32_t magic;
	if (!file->Read(&magic, sizeof(magic)) || magic != 0x4A32E4AA)
	{
		file->Close();
		file->Release();
		return;
	}
	mySim.mID = 0;
	uint8_t length;
	char text[256];
	while (file->Read(&length, 1))
	{
		if (!file->Read(text, length))
			break;
		mySim.mName.FromChar(text, length);
		uint8_t value;
		if (!file->Read(&value, 1))
			break;
		mySim.mIsMale = value != 0;
		if (!file->Read(&value, 1))
			break;
		mySim.mAstrologicalSign = value;
		if (!file->Read(&length, 1))
			break;
		if (!file->Read(text, length))
			break;
		mySim.mBitmapName.FromChar(text, length);
		mySim.mBitmapName.Append(".bmp", 4);
		mImportedMySims.push_back(mySim);
	}
	file->Close();
	file->Release();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
