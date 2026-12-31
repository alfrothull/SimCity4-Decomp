// flags: o1
// cGZClipboardManager (Mac names; vtable 0x00ACFEE0, svc id 0x27EBFFFD), its
// clipboards (cGZClipboardManagerClipboard, vtable 0x00ACFE40) and the data
// objects (cGZClipboardManagerClipboardData, vtable 0x00ACFDCC). Vtable
// pointers are stored as raw addresses; slot numbers follow the original.
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZCriticalSection.h"

inline const uint32_t &MinU78(const uint32_t &a, const uint32_t &b) { return a < b ? a : b; }

struct sNode78_00922974
{
	uint32_t color;
	sNode78_00922974 *parent;
	sNode78_00922974 *left;
	sNode78_00922974 *right;
	uint32_t key;
	void *value;
};
sNode78_00922974 *__cdecl TreeNext78(sNode78_00922974 *n);   // 0x0040D4C0
struct sIter78_00922974
{
	sNode78_00922974 *n;
	sIter78_00922974(sNode78_00922974 *x) : n(x) {}
	sIter78_00922974(const sIter78_00922974 &o) : n(o.n) {}
};
struct sMapB78_00922974   // manager map (id -> clipboard)
{
	sNode78_00922974 *header;
	uint32_t count;
	uint8_t cmp;
	sNode78_00922974 *Find(const uint32_t &k);   // 0x0098129C
	void Erase(sIter78_00922974 it);             // 0x00927CF8
	void Insert(void *ret, const void *v);   // 0x0094950A
	void Ctor();                        // 0x0092E6C9
	void MErase(sNode78_00922974 *x);            // 0x00922780
	void ClearTree();                   // 0x00922894
	void Dtor();                        // 0x00922E9B
};

#pragma code_seg()
extern "C" void *__cdecl memset(void *, int, size_t);
#pragma function(memset)

class cIGZClipboard78_00922974
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init(); virtual bool Shutdown(); virtual int32_t GetID(); virtual void SetID(int32_t id); virtual bool GetChangeNotificationEnabled(); virtual void SetChangeNotificationEnabled(uint8_t b);
	virtual uint32_t GetChangeCount();
	virtual bool IsDataTypeAvailable(uint32_t type);                             // 10
	virtual uint32_t GetAvailableTypes(uint32_t *arr, uint32_t *count);          // 11
	virtual bool GetData(uint32_t type, uint32_t iid, void **out);               // 12
	virtual cIGZUnknown *GetClipboardData(uint32_t type);                        // 13
	virtual bool SetClipboardData(cIGZUnknown *d, uint32_t notify);                  // 14
	virtual void Clear(uint32_t type);                                           // 15
	virtual bool m16(uint32_t a, uint32_t b, uint32_t c);                        // 16
	virtual bool GetClipboardText(cIGZString *out);                              // 17
	virtual bool m18(uint32_t a, uint32_t b, uint32_t c, uint32_t d);            // 18
	virtual bool SetClipboardText(const cIGZString *s, uint32_t a);              // 19
};

#pragma code_seg()
class cMgr78_00922974
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);   // 0  0x0092254E
	virtual uint32_t AddRef();                               // 1  0x0092259C
	virtual uint32_t Release();                              // 2  0x0092270F
	virtual bool Init();                                     // 3  0x00923367
	virtual bool Shutdown();                                 // 4  0x0092251A
	virtual uint32_t GetClipboardCount();                    // 5  0x009227F9
	virtual cIGZClipboard78_00922974 *GetClipboard(uint32_t id);      // 6  0x009230A8
	virtual uint32_t GetClipboards(cIGZClipboard78_00922974 **arr, uint32_t *count);   // 7  0x00922974
	virtual bool AddClipboard(cIGZClipboard78_00922974 *c);           // 8  0x009233DC
	virtual bool RemoveClipboardID(uint32_t id);             // 9  0x0092314F
	virtual bool RemoveClipboard(cIGZClipboard78_00922974 *c);        // 10 0x009230E4
	virtual bool IsDataTypeAvailable(uint32_t type, uint32_t id);                 // 11 0x009229F3
	virtual uint32_t GetAvailableTypes(uint32_t *arr, uint32_t *count, uint32_t id);  // 12 0x00922A66
	virtual int32_t GetClipboardWithType(uint32_t type);                          // 13 0x00922AFA
	virtual bool GetData(uint32_t type, uint32_t iid, void **out, uint32_t id);   // 14 0x00922B4B
	virtual bool SetData(cIGZUnknown *d, uint32_t notify, uint32_t id);           // 15 0x00922BCA
	virtual bool Clear(uint32_t type, uint32_t id);                               // 16 0x00922C3B
	virtual bool m17(uint32_t a, uint32_t b, uint32_t c, uint32_t id);            // 17 0x00922D8A
	virtual bool m18(uint32_t a, uint32_t id);                                    // 18 0x00922CA6
	virtual bool m19(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e); // 19 0x00922E09
	virtual bool m20(uint32_t a, uint32_t b, uint32_t id);                        // 20 0x00922D19

	uint8_t pad4[0x20 - 4];
	bool inited;            // +0x20
	char pad_0xad21[3];
	uint32_t refCount;      // +0x24
	sMapB78_00922974 clips;          // +0x28
	uint8_t csbuf[8];       // +0x34
	cRZCriticalSection &CS() { return *(cRZCriticalSection *)csbuf; }
	cMgr78_00922974 *Ctor();         // 0x00923272
	void Dtor();            // 0x00923035
	cMgr78_00922974 *SDel(unsigned flags);   // 0x009232C0
};



#pragma code_seg(".text$00922974")
uint32_t cMgr78_00922974::GetClipboards(cIGZClipboard78_00922974 **arr, uint32_t *count)
{
    cRZCriticalSectionHolder h(CS());
    uint32_t n = clips.count;
    uint32_t i = 0;
    sNode78_00922974 *it;
    if (arr != 0)
    {
        it = clips.header->left;
        *count = MinU78(*count, n);
        if (*count > i)
        {
            uint32_t c_10 = i;
            do
            {
                cIGZClipboard78_00922974 *c = (cIGZClipboard78_00922974 *)it->value;
                c->AddRef();
                arr[c_10] = c;
                c_10++;
                it = TreeNext78(it);
            }
            while (c_10 < *count);
        }
    }
    else
    {
        *count = n;
    }
    return *count;
}





#pragma code_seg()
#pragma code_seg()
