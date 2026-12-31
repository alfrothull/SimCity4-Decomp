#include <math.h>
#include <stddef.h>
#include <list>
#include <vector>
#include "cS3DVector3.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISC4PylonOccupant.h"
#include "cISTETerrain.h"
#include "gzcom.h"

#define V4_0046B060(n) virtual void vfn_0x##n##0(); virtual void vfn_0x##n##4(); virtual void vfn_0x##n##8(); virtual void vfn_0x##n##c();

cIGZFramework *RZGetFramework();
struct cAllocatorHolder_0046B060 { cIGZAllocatorService *p; ~cAllocatorHolder_0046B060(); };   // 0x411870
extern cIGZAllocatorService *DAT_00b207e4_0046B060;   // 0xB207E4

template <class T> class ListAlloc_0046B060
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc_0046B060<U> other; };
	ListAlloc_0046B060() {}
	ListAlloc_0046B060(const ListAlloc_0046B060 &) {}
	template <class U> ListAlloc_0046B060(const ListAlloc_0046B060<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service_0046B060()
	{
		if (DAT_00b207e4_0046B060 == 0)
		{
			cAllocatorHolder_0046B060 hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			DAT_00b207e4_0046B060 = hold.p;
		}
		return DAT_00b207e4_0046B060;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service_0046B060()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service_0046B060()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const ListAlloc_0046B060<T> &, const ListAlloc_0046B060<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc_0046B060<T> &, const ListAlloc_0046B060<U> &) { return false; }

extern float kUnsetCoordinate_0046B060;                     // 0x00B215F8
struct SC4CellRect_0046B060 { int left, top, right, bottom; };

typedef std::list<cISC4Occupant *, ListAlloc_0046B060<cISC4Occupant *> > OccupantList_0046B060;
class cISC4DispatchStation_0046B060
{
public:
    V4_0046B060(0) virtual void vfn_0x10_0046B060(); virtual void vfn_0x14_0046B060();
    virtual bool GetSourceOccupants(OccupantList_0046B060 *occupants);
    virtual bool GetVehicleInfo(cISC4Occupant *source, uint32_t *availableMask, int *firstNumber, uint32_t *count);
};
class cSC4PylonOccupant_0046B060 : public cISC4PylonOccupant
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cISC4Occupant *AsOccupant();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetUIState(uint32_t value);
	virtual uint32_t GetUIState();
	virtual void SetBitmapInfo(uint32_t textureIID, const cIGZString &mysimBitmapPath);
	virtual void SetDispatchType(int32_t value);
	virtual int32_t GetDispatchType();
	virtual void SetDispatchState(uint32_t value);
	virtual uint32_t GetDispatchState();
	virtual void SetCallNumber(uint16_t value);
	virtual uint16_t GetCallNumber();
	virtual void SetDragState(bool dragState);
	virtual bool GetDragState();
	virtual void SetSourceOccupant(cISC4Occupant *pOccupant);
	virtual cISC4Occupant *GetSourceOccupant();
	virtual void SetPylonOwner(cIGZUnknown *pOwner);
	virtual cIGZUnknown *GetPylonOwner();
    cSC4PylonOccupant_0046B060(int type);                   // 0x005F1730
    static void *operator new(size_t size);        // 0x005E55E0
private:
    char pad_0x04[0x1c8];
};

class cSC4DispatchManager_0046B060
{
public:
    V4_0046B060(0) V4_0046B060(1) V4_0046B060(2)
    virtual void vfn_0x30_0046B060(); virtual void vfn_0x34_0046B060(); virtual void vfn_0x38_0046B060();
    virtual cISC4DispatchStation_0046B060 *GetDispatchSource_0046B060(int dispatchType);
    bool BeginDispatchTool(int dispatchType);
    void ClearAvailablePylonList_0046B060();                // 0x00469E10
private:
    char pad_0x04[0x18];
    cISC4City *mCity;                              // +0x1c
    char pad_0x20[0x10];
    std::vector<cISC4PylonOccupant *> mAvailablePylons;   // +0x30
    int mDispatchType;                             // +0x3c
};

#pragma code_seg(".text$0046B060")
bool cSC4DispatchManager_0046B060::BeginDispatchTool(int dispatchType)
{
    if (dispatchType == mDispatchType)
        return true;
    cISC4DispatchStation_0046B060 *station = GetDispatchSource_0046B060(dispatchType);
    if (!station)
        return false;
    mDispatchType = dispatchType;
    ClearAvailablePylonList_0046B060();

    OccupantList_0046B060 sources;
    if (station->GetSourceOccupants(&sources))
    {
        for (OccupantList_0046B060::iterator it = sources.begin(); it != sources.end(); ++it)
        {
            cISC4Occupant *source = *it;
            uint32_t availableMask = 0;
            int firstNumber = 0;
            uint32_t count = 0;
            cS3DVector3 start(kUnsetCoordinate_0046B060, kUnsetCoordinate_0046B060, kUnsetCoordinate_0046B060);
            cS3DVector3 end(kUnsetCoordinate_0046B060, kUnsetCoordinate_0046B060, kUnsetCoordinate_0046B060);
            if (station->GetVehicleInfo(source, &availableMask, &firstNumber, &count))
            {
                cS3DVector3 direction;
                float spacing;
                if (count > 1)
                {
                    SC4CellRect_0046B060 cells;
                    source->GetBoundingCityCells(reinterpret_cast<SC4Rect<int32_t> &>(cells));
                    mCity->CellCornerToPosition(cells.left, cells.top, start.x, start.z);
                    mCity->CellCornerToPosition(cells.right + 1, cells.bottom + 1, end.x, end.z);
                    start.y = mCity->GetTerrain()->GetAltitude(start.x, start.z);
                    end.y = mCity->GetTerrain()->GetAltitude(end.x, end.z);

                    cS3DVector3 delta = end - start;
                    direction = delta;
                    float length = direction.Length();
                    spacing = length / (count + 1);
                    if (length > 0.0f)
                        direction *= 1.0f / length;
                }
                else
                {
                    source->GetPosition(&start);
                    direction = cS3DVector3(0.0f, 0.0f, 0.0f);
                    spacing = 0.0f;
                }
                for (uint8_t i = 0; i < count; i++)
                {
                    if (availableMask & (1 << i))
                    {
                        cSC4PylonOccupant_0046B060 *pylon = new cSC4PylonOccupant_0046B060(1);
                        pylon->AddRef();
                        pylon->Init();
                        end = direction * spacing * (float)(i + 1) + start;
                        pylon->SetCallNumber(firstNumber + i);
                        pylon->SetDispatchState(0);
                        pylon->SetDispatchType(mDispatchType);
                        pylon->SetUIState(1);
                        pylon->SetSourceOccupant(source);
                        pylon->AsOccupant()->SetPosition(&end);
                        mAvailablePylons.push_back(pylon);
                    }
                }
            }
        }
        mCity->GetOccupantManager()->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(sources));
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
