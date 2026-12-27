// flags: o1
// cClass7B1ACFCD_00943DBC::Load (vtable 0x00AD4648 slot 19, the running-median store of
// RunMedian101.cpp): reads the resource into a buffer and accepts three
// layouts: a length-prefixed text list ("1,4,7-9"), a version-1 block (1,
// count, values) or a plain block (count, values). Every value goes into the
// first list; the median target is then set to a third of the count, plus one.
// Names inferred.
#include "gzcom.h"
#include <string>

void *operator new[](unsigned int size);   // 0x005E55E0
void operator delete[](void *p);           // 0x005E5620

class cRZString : public std::string   // TODO(layout): cIGZString vptr at +0 via the virtuals below
{
public:
	cRZString(const char *src);                                      // 0x00408480
	cRZString(const cRZString &src, int position = 0, int count = -1);   // 0x00408BE0
	cRZString &operator=(const cRZString &src);                      // 0x00424380
	virtual ~cRZString() {}
	virtual uint32_t Strlen() const;                                 // 0x0090E4B6
	virtual const char *ToChar() const;                              // 0x009D7E63
	cRZString SplitToken(const char *delimiters);                    // 0x0090E98C
	uint32_t refCount;
};
int SpecAtoi_00943DBC(const char *text);   // 0x0090FE93

struct LNode_00943DBC { LNode_00943DBC *next; LNode_00943DBC *prev; uint32_t value; };
struct cLB_00943DBC
{
	LNode_00943DBC *head;
	void PushBack(const uint32_t &v);   // 0x00427640
	inline uint32_t Len() { uint32_t n = 0; LNode_00943DBC *l = head; LNode_00943DBC *f = l->next; while (f != l) { f = f->next; n++; } return n; }
};

// the sized stream interface asked for with 0xC56B8F08
class cIGZIStreamSized_00943DBC : public cIGZUnknown   // TODO(layout): only the slots used here
{
public:
	virtual void vfn_0x0c_00943DBC(); virtual void vfn_0x10_00943DBC(); virtual void vfn_0x14_00943DBC(); virtual void vfn_0x18_00943DBC();
	virtual void vfn_0x1c_00943DBC(); virtual void vfn_0x20_00943DBC(); virtual void vfn_0x24_00943DBC(); virtual void vfn_0x28_00943DBC();
	virtual void vfn_0x2c_00943DBC(); virtual void vfn_0x30_00943DBC(); virtual void vfn_0x34_00943DBC(); virtual void vfn_0x38_00943DBC();
	virtual void vfn_0x3c_00943DBC(); virtual void vfn_0x40_00943DBC(); virtual void vfn_0x44_00943DBC(); virtual void vfn_0x48_00943DBC();
	virtual void vfn_0x4c_00943DBC(); virtual void vfn_0x50_00943DBC(); virtual void vfn_0x54_00943DBC(); virtual void vfn_0x58_00943DBC();
	virtual void vfn_0x5c_00943DBC(); virtual void vfn_0x60_00943DBC(); virtual void vfn_0x64_00943DBC(); virtual void vfn_0x68_00943DBC();
	virtual void Read(void *buffer, uint32_t size);   // +0x6C
	virtual void vfn_0x70_00943DBC(); virtual void vfn_0x74_00943DBC(); virtual void vfn_0x78_00943DBC(); virtual void vfn_0x7c_00943DBC();
	virtual void vfn_0x80_00943DBC(); virtual void vfn_0x84_00943DBC(); virtual void vfn_0x88_00943DBC(); virtual void vfn_0x8c_00943DBC();
	virtual void vfn_0x90_00943DBC(); virtual void vfn_0x94_00943DBC(); virtual void vfn_0x98_00943DBC(); virtual void vfn_0x9c_00943DBC();
	virtual void vfn_0xa0_00943DBC(); virtual void vfn_0xa4_00943DBC(); virtual void vfn_0xa8_00943DBC(); virtual void vfn_0xac_00943DBC();
	virtual void vfn_0xb0_00943DBC(); virtual void vfn_0xb4_00943DBC(); virtual void vfn_0xb8_00943DBC(); virtual void vfn_0xbc_00943DBC();
	virtual void vfn_0xc0_00943DBC(); virtual void vfn_0xc4_00943DBC(); virtual void vfn_0xc8_00943DBC(); virtual void vfn_0xcc_00943DBC();
	virtual uint32_t GetSize();                       // +0xD0
};

struct cRCBase_00943DBC { int refs_00943DBC; cRCBase_00943DBC() : refs_00943DBC(0) {} };

class cClass7B1ACFCD_00943DBC : public cRCBase_00943DBC
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool S3(uint32_t v);
	virtual bool Add(uint32_t v);
	virtual bool Rebalance_00943DBC(uint32_t v);
	virtual bool Clear();
	virtual bool SetMedian_00943DBC(uint32_t v);                       // +0x1C
	virtual uint32_t S8();
	virtual uint32_t Count_00943DBC();
	virtual bool S10_00943DBC(uint8_t &v, uint32_t i);
	virtual bool GetAt_00943DBC(uint32_t i, uint32_t *out);
	virtual bool S12(uint8_t &v, uint32_t i);
	virtual bool S13_00943DBC(uint8_t &v, uint32_t i);
	virtual bool SetAt_00943DBC(uint32_t i, uint32_t v);
	virtual bool S15_00943DBC(uint8_t &v, uint32_t i);
	virtual bool RemoveAt_00943DBC(uint32_t i);
	virtual ~cClass7B1ACFCD_00943DBC();
	virtual void S18();
	virtual bool Load(cIGZUnknown *stream, uint32_t, cIGZUnknown *);   // +0x4C
	virtual bool Save(cIGZUnknown *out, uint32_t, uint32_t);
	virtual void S21();
protected:
	cLB_00943DBC listA;
	cLB_00943DBC listB;
	uint32_t median;
	bool fixed;
};

#pragma code_seg(".text$00943DBC")
bool cClass7B1ACFCD_00943DBC::Load(cIGZUnknown *stream, uint32_t, cIGZUnknown *)
{
	cIGZIStreamSized_00943DBC *sized = 0;
	uint32_t size;   // (not set when the query fails, as in the original)
	if (stream->QueryInterface(0xC56B8F08, (void **)&sized))
		size = sized->GetSize();
	char *buffer = new char[size + 1];
	sized->Read(buffer, size);
	uint32_t *words = (uint32_t *)buffer;
	int layout = -1;
	uint32_t count = (uint32_t)-1;
	if (size == words[0] + 4)
		layout = 0;
	else
	{
		count = words[1];
		if (words[0] == 1 && size == count * 4 + 8)
			layout = 1;
		else
		{
			count = words[0];
			if (size == count * 4 + 4)
				layout = 2;
		}
	}
	switch (layout)
	{
	case 0:
	{
		buffer[size] = 0;
		cRZString text(buffer + 4);
		while (text.Strlen() != 0)
		{
			cRZString item(text.SplitToken(","));
			if (item.Strlen() == 0)
			{
				item = text;
				text = cRZString("");
			}
			cRZString low(item.SplitToken("-"));
			uint32_t value;
			if (low.Strlen() != 0)
			{
				uint32_t first = SpecAtoi_00943DBC(low.ToChar());
				uint32_t last = SpecAtoi_00943DBC(item.ToChar());
				for (uint32_t i = first; i <= last; i++)
				{
					value = i;
					listA.PushBack(value);
				}
			}
			else
			{
				value = SpecAtoi_00943DBC(item.ToChar());
				listA.PushBack(value);
			}
		}
		break;
	}
	case 1:
	{
		uint32_t *p = words + 2;
		for (; count != 0; count--, p++)
		{
			uint32_t value = *p;
			listA.PushBack(value);
		}
		break;
	}
	case 2:
	{
		uint32_t *p = words + 1;
		for (; count != 0; count--, p++)
		{
			uint32_t value = *p;
			listA.PushBack(value);
		}
		break;
	}
	default:
		delete[] buffer;
		if (sized)
			sized->Release();
		return false;
	}
	SetMedian_00943DBC(listA.Len() / 3 + 1);
	delete[] buffer;
	if (sized)
		sized->Release();
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
// improves: 00943DBC
// submitted: noratheexplora; model Claude Opus 5.6
