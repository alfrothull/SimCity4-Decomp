//@@block 005F5510
// cSC4SignpostOccupant_005F5510: constructor
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
// cIGZString: the GZCOM string interface (method order as in Scion; MSVC lays
// out each overload group in reverse).
#include "gzcom.h"

// codegen-only: a copy of cIGZString.h with novtable added, because the original constructor stores only
// the cRZString vtable (no interface vtable store before it); plain interface tested, 0.012.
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


// codegen-only: as cRZString.h, with the constructors inline: the default constructor is expanded in this function.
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
#include <vector>

extern float DAT_00b43c18_005F5510;    // fill value of an unset vector component

struct cS3DVector3_005F5510 {
	float x, y, z;
	cS3DVector3_005F5510() : x(DAT_00b43c18_005F5510), y(DAT_00b43c18_005F5510), z(DAT_00b43c18_005F5510) {}
	cS3DVector3_005F5510(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
	void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
	float &operator[](int i) { return (&x)[i]; }
};
// cS3DMatrix3_005F5510 and cS3DTransform_005F5510 as in the integrated constructor 005D00F0
struct cS3DMatrix3_005F5510 {
	cS3DVector3_005F5510 rows[3];
	// codegen-only: __forceinline because the plain ctor stays a call (tested here); the original expands it
	__forceinline cS3DMatrix3_005F5510() {}
	void SetColumn_005F5510(int i, const cS3DVector3_005F5510 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
	void SetIdentity()
	{
		SetColumn_005F5510(0, cS3DVector3_005F5510(1.0f, 0.0f, 0.0f));
		SetColumn_005F5510(1, cS3DVector3_005F5510(0.0f, 1.0f, 0.0f));
		SetColumn_005F5510(2, cS3DVector3_005F5510(0.0f, 0.0f, 1.0f));
	}
};
struct cS3DTransform_005F5510 {
	unsigned char changeCount_005F5510;
	unsigned char changeFlags_005F5510;
	cS3DMatrix3_005F5510 rotation;    // +0x04
	cS3DVector3_005F5510 position;    // +0x28
	float scale;             // +0x34
	// codegen-only: __forceinline because the plain ctor stays a call (tested here); the original expands it
	__forceinline cS3DTransform_005F5510() : changeCount_005F5510(0), changeFlags_005F5510(0) { SetIdentity(); }
	void SetIdentity()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags_005F5510 = 0;
		changeCount_005F5510 = 0;
	}
	void Reset()
	{
		if (changeFlags_005F5510)
		{
			rotation.SetIdentity();
			scale = 1.0f;
			position.Set(0.0f, 0.0f, 0.0f);
			changeFlags_005F5510 = 0;
			++changeCount_005F5510;
		}
	}
};


// cSC4Occupant_005F5510, laid out as in the integrated constructor 0x5E9220
struct cOccupantInterface0_005F5510 { virtual void a0_005F5510() = 0; };
struct cOccupantInterface1_005F5510 { virtual void b0_005F5510() = 0; };
struct cPropertyBase0_005F5510 { virtual void c0_005F5510(); int field_0x4[4]; };
struct cPropertyBase1_005F5510 { virtual void e0_005F5510(); };
struct cPropertyHolder_005F5510 : cPropertyBase0_005F5510, cPropertyBase1_005F5510 {
    cPropertyHolder_005F5510();
    ~cPropertyHolder_005F5510();
    int field_0x18;
    unsigned type;
    unsigned char field_0x20;
};
struct cOccupantFlags_005F5510 { short field_0x0; char field_0x2; char field_0x3; };
struct cSC4Occupant_005F5510 : cOccupantInterface0_005F5510, cOccupantInterface1_005F5510, cPropertyHolder_005F5510, cOccupantFlags_005F5510 {
    void *field_0x30;
    cSC4Occupant_005F5510();                    // 0x5E9220
    virtual void a0_005F5510();
    virtual void b0_005F5510();
    virtual void c0_005F5510();
    virtual void e0_005F5510();
};

// cS3DModelInstanceBasic_005F5510, laid out as in the integrated constructor 0x801CF0
struct cS3DModelInstanceBase_005F5510 {
    virtual void d0_005F5510() = 0;
};
struct sModelInstanceState_005F5510 {
    bool field_0x00, field_0x01;
    float field_0x04[3];
    float field_0x10;
};
struct cS3DModelInstanceBasic_005F5510 : public virtual cS3DModelInstanceBase_005F5510 {
    int field_0x8, field_0xc;
    short field_0x10;
    int kind;                          // +0x14
    sModelInstanceState_005F5510 state;         // +0x18
    virtual void own();
    void d0_005F5510();
    cS3DModelInstanceBasic_005F5510();          // 0x801CF0
};

// laid out as in the integrated constructor 0x005EE050
struct cISC4PropOccupant_005F5510 { virtual void i0_005F5510(); };
struct cPropInterface1_005F5510 { virtual void i1(); };
struct cSC4PropOccupant_005F5510 : cISC4PropOccupant_005F5510, cPropInterface1_005F5510, cSC4Occupant_005F5510
{
	cSC4PropOccupant_005F5510();                // 0x005EE050
	virtual void i0_005F5510();
	virtual void i1();
	virtual void a0_005F5510();
	virtual void b0_005F5510();
	virtual void c0_005F5510();
	virtual void e0_005F5510();
	char pad_0x3c[0x68 - 0x3c];
};

struct cISC4SignpostOccupant_005F5510 { virtual void vfn_0x00_005F5510() = 0; };
struct tScaleOffset_005F5510
{
	cS3DVector3_005F5510 scale, offset;
	tScaleOffset_005F5510() { scale.Set(1.0f, 1.0f, 1.0f); offset.Set(0.0f, 0.0f, 0.0f); }
};
class cTexture_005F5510
{
public:
	void AddRef();                     // 0x004664A0
	void Release();                    // 0x008090E0
};
// the destructor 0x005F5D80 releases the eleven textures and destroys the two vectors and the string
struct cTextureRef_005F5510
{
	cTextureRef_005F5510() : texture(0) {}
	~cTextureRef_005F5510() { if (texture) texture->Release(); }
	cTexture_005F5510 *texture;
};
class cISC4SignpostLine_005F5510
{
public:
	virtual void vfn_0x00_005F5510();
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
struct cSignpostLineRef_005F5510
{
	cSignpostLineRef_005F5510() : line(0) {}
	cSignpostLineRef_005F5510(const cSignpostLineRef_005F5510 &o) : line(o.line) { if (line) line->AddRef(); }
	~cSignpostLineRef_005F5510() { if (line) line->Release(); }
	cISC4SignpostLine_005F5510 *line;
};

class cSC4SignpostOccupant_005F5510 : public cISC4SignpostOccupant_005F5510, public cSC4PropOccupant_005F5510, public cS3DModelInstanceBasic_005F5510
{
public:
	cSC4SignpostOccupant_005F5510();
	virtual void vfn_0x00_005F5510();
	virtual void i0_005F5510();
	virtual void i1();
	virtual void a0_005F5510();
	virtual void b0_005F5510();
	virtual void c0_005F5510();
	virtual void e0_005F5510();
	virtual void own();
	virtual void d0_005F5510();
private:
	cRZString mText;                   // +0x98
	bool field_0xac_005F5510;
	int field_0xb0;                    // not set here
	cS3DTransform_005F5510 mTransform;          // +0xb4
	tScaleOffset_005F5510 field_0xec;
	tScaleOffset_005F5510 field_0x104;
	tScaleOffset_005F5510 field_0x11c[2];
	char pad_0x14c[0x4bc - 0x14c];     // not set here
	std::vector<int> field_0x4bc;
	char pad_0x4c8[0x548 - 0x4c8];     // not set here
	cTextureRef_005F5510 mTextures[11];         // +0x548
	std::vector<cSignpostLineRef_005F5510> mLines;   // +0x574
	int field_0x580_005F5510;
	int field_0x584_005F5510;
};

#pragma code_seg(".text$005F5510")
cSC4SignpostOccupant_005F5510::cSC4SignpostOccupant_005F5510()
	: field_0xac_005F5510(false),
	  field_0x580_005F5510(0),
	  field_0x584_005F5510(0)
{
	mTransform.Reset();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
