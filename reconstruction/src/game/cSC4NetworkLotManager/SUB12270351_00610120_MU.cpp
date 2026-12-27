//@@block 00610120
// cSC4NetworkLotManager_00610120::Init (vtable slot 3)
// codegen-only: the original stores one vtable pointer in the message string (see gzcom.h). With the
// plain headers there is a second store before it (tested in this file, 0.044 instead of 0.041).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include <vector>
#include <hash_map>
#include "cRZAutoRefCount.h"
#include "gzcom.h"

// codegen-only: cIGZString.h with novtable added, for the same reason.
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

// cRZString.h with the default constructor inline, because it is expanded in this function.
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
	cRZString(const std::string &src);   // 0x00408B90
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

class cIGZMessageTarget2_00610120 : public cIGZUnknown
{
public:
	virtual bool DoMessage(void *message) = 0;
};
class cIGZSerializable_00610120 : public cIGZUnknown
{
public:
	virtual bool Write(void *stream) = 0;
	virtual bool Read(void *stream) = 0;
	virtual uint32_t GetGZCLSID() = 0;
};
class cIGZMessageServer2_00610120 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00610120(); virtual void vfn_0x10();
	virtual void AddNotification(cIGZMessageTarget2_00610120 *target, uint32_t messageID);   // +0x14
};
extern cIGZMessageServer2_00610120 *gMessageServer_00610120;                       // 0x00B43CCC

class cISC4City_00610120
{
public:
	virtual void vfn_0x00_00610120(); virtual void vfn_0x04_00610120(); virtual void vfn_0x08_00610120(); virtual void vfn_0x0c_00610120(); virtual void vfn_0x10(); virtual void vfn_0x14_00610120();
	virtual void vfn_0x18_00610120(); virtual void vfn_0x1c_00610120(); virtual void vfn_0x20_00610120(); virtual void vfn_0x24_00610120(); virtual void vfn_0x28_00610120(); virtual void vfn_0x2c_00610120();
	virtual void vfn_0x30_00610120(); virtual void vfn_0x34_00610120(); virtual void vfn_0x38_00610120(); virtual void vfn_0x3c_00610120(); virtual void vfn_0x40_00610120(); virtual void vfn_0x44_00610120();
	virtual void vfn_0x48_00610120(); virtual void vfn_0x4c_00610120(); virtual void vfn_0x50_00610120(); virtual void vfn_0x54_00610120(); virtual void vfn_0x58_00610120(); virtual void vfn_0x5c_00610120();
	virtual void vfn_0x60_00610120(); virtual void vfn_0x64_00610120(); virtual void vfn_0x68_00610120(); virtual void vfn_0x6c_00610120(); virtual void vfn_0x70_00610120(); virtual void vfn_0x74_00610120();
	virtual void vfn_0x78_00610120(); virtual void vfn_0x7c_00610120(); virtual void vfn_0x80_00610120(); virtual void vfn_0x84_00610120(); virtual void vfn_0x88_00610120(); virtual void vfn_0x8c_00610120();
	virtual void vfn_0x90_00610120(); virtual void vfn_0x94_00610120(); virtual void vfn_0x98_00610120(); virtual void vfn_0x9c_00610120(); virtual void vfn_0xa0_00610120(); virtual void vfn_0xa4_00610120();
	virtual void vfn_0xa8_00610120(); virtual void vfn_0xac_00610120(); virtual void vfn_0xb0_00610120(); virtual void vfn_0xb4_00610120(); virtual void vfn_0xb8_00610120(); virtual void vfn_0xbc_00610120();
	virtual void vfn_0xc0_00610120(); virtual void vfn_0xc4_00610120(); virtual void vfn_0xc8_00610120(); virtual void vfn_0xcc_00610120(); virtual void vfn_0xd0_00610120(); virtual void vfn_0xd4_00610120();
	virtual void vfn_0xd8_00610120(); virtual void vfn_0xdc_00610120(); virtual void vfn_0xe0_00610120(); virtual void vfn_0xe4_00610120(); virtual void vfn_0xe8_00610120(); virtual void vfn_0xec_00610120();
	virtual void vfn_0xf0_00610120(); virtual void vfn_0xf4_00610120(); virtual void vfn_0xf8_00610120(); virtual void vfn_0xfc_00610120(); virtual void vfn_0x100_00610120(); virtual void vfn_0x104_00610120();
	virtual void vfn_0x108_00610120(); virtual void vfn_0x10c_00610120(); virtual void vfn_0x110_00610120(); virtual void vfn_0x114_00610120(); virtual void vfn_0x118_00610120(); virtual void vfn_0x11c_00610120();
	virtual void vfn_0x120_00610120(); virtual void vfn_0x124_00610120(); virtual void vfn_0x128_00610120(); virtual void vfn_0x12c_00610120(); virtual void vfn_0x130_00610120(); virtual void vfn_0x134_00610120();
	virtual void vfn_0x138_00610120(); virtual void vfn_0x13c_00610120(); virtual void vfn_0x140_00610120(); virtual void vfn_0x144_00610120(); virtual void vfn_0x148_00610120(); virtual void vfn_0x14c_00610120();
	virtual void vfn_0x150_00610120(); virtual void vfn_0x154_00610120(); virtual void vfn_0x158_00610120(); virtual void vfn_0x15c_00610120(); virtual void vfn_0x160_00610120(); virtual void vfn_0x164_00610120();
	virtual void vfn_0x168_00610120(); virtual void vfn_0x16c_00610120(); virtual void vfn_0x170_00610120();
	virtual int32_t CellCountX();                             // +0x174
	virtual int32_t CellCountZ();                             // +0x178
};
extern cISC4City_00610120 *gCity_00610120;                                         // 0x00B43CEC
inline cISC4City_00610120 *City_00610120() { return gCity_00610120; }

class cNetworkLotPiece_00610120 : public cIGZUnknown                      // neutral name, the class is not known
{
public:
	virtual void vfn_0x0c_00610120();
	virtual uint32_t vfn_0x10();                                 // +0x10, compared with the ID below
};
struct cNetworkLotConfiguration_00610120
{
	int field_0x00;
	int field_0x04;
	cRZAutoRefCount<cNetworkLotPiece_00610120> configuration;        // +0x08
	uint32_t configurationID;                                    // +0x0c
};

struct cSC4CellRect_00610120
{
	int32_t left, top, right, bottom;
	cSC4CellRect_00610120() {}
	cSC4CellRect_00610120(int32_t left_, int32_t top_, int32_t right_, int32_t bottom_) : left(left_), top(top_), right(right_), bottom(bottom_) {}
	bool Contains(int32_t x, int32_t z) const { return left <= x && top <= z && right >= x && bottom >= z; }
};
// A cell position that walks over a rectangle.
class cSC4CellWalker_00610120
{
public:
	void SetBounds(const cSC4CellRect_00610120 &bounds)
	{
		mBounds = bounds;
		if (mBounds.right < mBounds.left)
			mBounds.right = mBounds.left;
		if (mBounds.bottom < mBounds.top)
			mBounds.bottom = mBounds.top;
	}
	void SetPosition(int32_t x, int32_t z)
	{
		mX = x;
		mZ = z;
		mState = 0;
		if (!mBounds.Contains(mX, mZ))
			mState = 2;
	}

	uint8_t mState;                                              // +0x00 (2: outside the rectangle)
	int32_t mX, mZ;                                              // +0x04
	int32_t field_0x0c;
	cSC4CellRect_00610120 mBounds;                                        // +0x10
};

class cISC4NetworkLotManager_00610120 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;                                     // +0x0c
	virtual bool Shutdown() = 0;
};
class cSC4NetworkLotManager_00610120 : public cISC4NetworkLotManager_00610120, public cIGZMessageTarget2_00610120, public cIGZSerializable_00610120
{
public:
	virtual bool Init();
	void LoadAllConfigurations_00610120();                                // 0x006100D0

private:
	std::hash_map<unsigned short, cNetworkLotConfiguration_00610120 *> mLots;                          // +0x0c
	std::hash_map<unsigned long, std::vector<cNetworkLotPiece_00610120 *> > mConfigurations;      // +0x20
	char pad_0x34[4];
	cSC4CellWalker_00610120 mWalker;                                      // +0x38
	char pad_0x58[0x70 - 0x58];
	bool mInitialized;                                           // +0x70
};

#pragma code_seg(".text$00610120")
bool cSC4NetworkLotManager_00610120::Init()
{
	if (!mInitialized)
	{
		mInitialized = true;
		gMessageServer_00610120->AddNotification(this, 0x89d3e9f3);
		gMessageServer_00610120->AddNotification(this, 0x99ef1143);
		gMessageServer_00610120->AddNotification(this, 0xa9b6c2d6);
		gMessageServer_00610120->AddNotification(this, 0x07699455);
		gMessageServer_00610120->AddNotification(this, 0xe8bda2e7);
		gMessageServer_00610120->AddNotification(this, 0x69247dc8);

		mWalker.SetBounds(cSC4CellRect_00610120(0, 0, City_00610120()->CellCountX() - 1, City_00610120()->CellCountZ() - 1));
		mWalker.SetPosition(0, 0);
		LoadAllConfigurations_00610120();

		std::vector<unsigned long> missingLots;
		for (std::hash_map<unsigned short, cNetworkLotConfiguration_00610120 *>::iterator lot = mLots.begin(); lot != mLots.end(); ++lot)
		{
			cNetworkLotConfiguration_00610120 *entry = (*lot).second;
			bool found = false;
			for (std::hash_map<unsigned long, std::vector<cNetworkLotPiece_00610120 *> >::iterator family = mConfigurations.begin(); family != mConfigurations.end(); ++family)
			{
				std::vector<cNetworkLotPiece_00610120 *> &configurations = (*family).second;
				for (std::vector<cNetworkLotPiece_00610120 *>::iterator p = configurations.begin(), last = configurations.end(); p != last; ++p)   // (the end has its own slot)
				{
					cNetworkLotPiece_00610120 *configuration = *p;
					if (configuration->vfn_0x10() == entry->configurationID)
					{
						entry->configuration = configuration;
						found = true;
						break;
					}
				}
				if (found)
					break;
			}
			if (!found)
			{
				cRZString message;
				message.Sprintf("Missing lot configuration 0x%08x\n", entry->configurationID);
				missingLots.push_back((*lot).first);
			}
		}
		for (uint32_t i = 0; i < missingLots.size(); ++i)
			mLots.erase((unsigned short)missingLots[i]);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
