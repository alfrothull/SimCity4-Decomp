#include <vector>
#include <list>
#include <hash_map>
#include "gzcom.h"
#include "cRZRandom.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"

struct cRZTime_006F3410 { int v; cRZTime_006F3410(); };   // 0x470B50

// integer rectangle (min corner, max corner)
struct sCellRect_006F3410
{
	int x0, y0_006F3410, x1, y1;
	sCellRect_006F3410(int left, int top, int right, int bottom) : x0(left), y0_006F3410(top), x1(right), y1(bottom) {}
	bool Contains(int x, int y) const { return x0 <= x && y0_006F3410 <= y && x <= x1 && y <= y1; }
};
// random cell iterator over a rectangle, same class as in the integrated constructor 0x700510
struct sAreaIterator_006F3410
{
	uint8_t state;
	int field_0x04;
	int field_0x08;
	int field_0x0c_006F3410;
	sCellRect_006F3410 bounds;
	sAreaIterator_006F3410() : field_0x0c_006F3410(1), bounds(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff) { Reset(); }
	void Reset()
	{
		field_0x04 = 0;
		field_0x08 = 0;
		state = 0;
		if (!bounds.Contains(0, 0))
			state = 2;
	}
};
struct sAreaUpdate_006F3410
{
	bool dirty;
	sAreaIterator_006F3410 area;
};
class cIGZIStream;
class cIGZOStream;
class cIGZMessage2;
class cISC4PropRequester_006F3410;
class cISC4PropDeveloper_006F3410 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool AddPropRequester_006F3410(cISC4PropRequester_006F3410 *r) = 0;
	virtual bool RemovePropRequester_006F3410(cISC4PropRequester_006F3410 *r) = 0;
	virtual void UpdateAllOptionalProps_006F3410() = 0;
	virtual void ShowSignsAndLabels_006F3410(bool show) = 0;
	virtual void ToggleSignsAndLabels_006F3410() = 0;
	virtual bool AreSignsAndLabelsVisible_006F3410() = 0;
	virtual void vfn_0x2c_006F3410(int) = 0;
};
class cSC4PropDeveloper_006F3410 : public cISC4PropDeveloper_006F3410, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	cSC4PropDeveloper_006F3410();
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool AddPropRequester_006F3410(cISC4PropRequester_006F3410 *r);
	virtual bool RemovePropRequester_006F3410(cISC4PropRequester_006F3410 *r);
	virtual void UpdateAllOptionalProps_006F3410();
	virtual void ShowSignsAndLabels_006F3410(bool show);
	virtual void ToggleSignsAndLabels_006F3410();
	virtual bool AreSignsAndLabelsVisible_006F3410();
	virtual void vfn_0x2c_006F3410(int);
	virtual bool DoMessage(cIGZMessage2 *msg);
	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	bool m0c_006F3410;
	int m10_006F3410;
	sAreaUpdate_006F3410 m14_006F3410;                        // +0x14
	cRZRandomSuper mRandom_006F3410;                    // +0x38
	bool ma00_006F3410;
	std::vector<int> ma04;
	long ma10_006F3410, ma14_006F3410, ma18_006F3410, ma1c_006F3410;
	std::vector<void *> ma20;
	unsigned long ma2c_006F3410, ma30_006F3410, ma34, ma38_006F3410;
	bool ma3c_006F3410;
	float ma40_006F3410, ma44_006F3410;
	std::hash_map<unsigned long, std::list<void *> > ma48;
	std::list<void *> ma5c, ma60, ma64;
	bool ma68_006F3410;
	std::list<void *> ma6c;
};

#pragma code_seg(".text$006F3410")
cSC4PropDeveloper_006F3410::cSC4PropDeveloper_006F3410()
	// m14_006F3410() value-initialises the block without its own constructor: 9 dwords are zeroed, then the iterator is built
	: m0c_006F3410(false), m10_006F3410(0), m14_006F3410(), mRandom_006F3410(cRZTime_006F3410().v * 0x1c),
	  ma00_006F3410(false), ma10_006F3410(0), ma14_006F3410(0), ma18_006F3410(0), ma1c_006F3410(0),
	  ma2c_006F3410(0), ma30_006F3410(0), ma38_006F3410(0), ma3c_006F3410(false), ma40_006F3410(0.4f), ma44_006F3410(-100.0f), ma68_006F3410(true)
{
	m14_006F3410.dirty = false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
