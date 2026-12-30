#include <list>
#include <new>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

struct cIGZFramework {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual bool GetSystemService(uint32_t clsid, uint32_t iid, void **out);
};
cIGZFramework *RZGetFramework();
struct cIGZAllocatorService {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual void *Allocate(uint32_t n);
	virtual void Deallocate(void *p);
};
struct AllocHold { cIGZAllocatorService *p; ~AllocHold(); };   // 0x411870
extern cIGZAllocatorService *gOccupantListAllocService_00495B00;   // 0xB207E4

template <class T> class ListAlloc
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc<U> other; };
	ListAlloc() {}
	ListAlloc(const ListAlloc &) {}
	template <class U> ListAlloc(const ListAlloc<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service()
	{
		if (gOccupantListAllocService_00495B00 == 0)
		{
			AllocHold hold;
			hold.p = 0;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&hold.p);
			gOccupantListAllocService_00495B00 = hold.p;
		}
		return gOccupantListAllocService_00495B00;
	}
	T *allocate(size_type n, const void * = 0) { return (T *)Service()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { Service()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &v) { new (p) T(v); }
	void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const ListAlloc<T> &, const ListAlloc<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc<T> &, const ListAlloc<U> &) { return false; }

class cISC4Occupant : public cIGZUnknown
{
};

struct cCellRect
{
	int left, top, right, bottom;
};

struct cCellPoint
{
	int x, z;
};

// The destructor is a call to 0x00413FE0 in the binary.
class cOccupantList : public std::list<cISC4Occupant *, ListAlloc<cISC4Occupant *> >
{
public:
	~cOccupantList();
};

// Flushes the input queue at the end of its scope if at least interval ms have passed.
class cSC4AutoFlushInputMessageQueue
{
public:
	cSC4AutoFlushInputMessageQueue(uint32_t interval);   // 0x005F8630
	~cSC4AutoFlushInputMessageQueue();              // 0x005F90D0

private:
	uint32_t interval;
	uint32_t state[7];
};

// Shows another cursor while it lives.
class cRZAutoCursor
{
public:
	cRZAutoCursor(int cursor);   // 0x00891D9A
	~cRZAutoCursor();            // 0x00891DCA

private:
	bool isSet;
};

class SC4ViewUtilities
{
public:
	void GetCameraViewAnglesForRotation(int rotation, int zoom, float &yaw, float &pitch, float &projectedPitch);   // 0x007F7780

	char pad_0x00[0x1c];
	float rotationAngle;   // +0x1c
};

class cSC4ZoomRotationModelChangeOccupantFilter : public cIGZUnknown
{
public:
	void SetZoomAndRotation(int zoom, int rotation);   // 0x004967B0
};

class cISC4OccupantManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0;
	virtual void vfn_0x90() = 0;
	virtual void vfn_0x94() = 0;
	virtual void GetOccupants(cOccupantList *occupants, const cCellPoint *from, const cCellPoint *to,
	                          cSC4ZoomRotationModelChangeOccupantFilter *filter, int limit) = 0;   // +0x98
};

class cISTETerrain : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0;
	virtual void vfn_0x90() = 0;
	virtual void vfn_0x94() = 0;
	virtual void vfn_0x98() = 0;
	virtual void vfn_0x9c() = 0;
	virtual void vfn_0xa0() = 0;
	virtual void vfn_0xa4() = 0;
	virtual void vfn_0xa8() = 0;
	virtual void vfn_0xac() = 0;
	virtual void vfn_0xb0() = 0;
	virtual void vfn_0xb4() = 0;
	virtual void vfn_0xb8() = 0;
	virtual void vfn_0xbc() = 0;
	virtual void vfn_0xc0() = 0;
	virtual void vfn_0xc4() = 0;
	virtual void vfn_0xc8() = 0;
	virtual void vfn_0xcc() = 0;
	virtual void vfn_0xd0() = 0;
	virtual void vfn_0xd4() = 0;
	virtual void vfn_0xd8() = 0;
	virtual void vfn_0xdc() = 0;
	virtual void vfn_0xe0() = 0;
	virtual void vfn_0xe4() = 0;
	virtual void vfn_0xe8() = 0;
	virtual void vfn_0xec() = 0;
	virtual void vfn_0xf0() = 0;
	virtual void vfn_0xf4() = 0;
	virtual void vfn_0xf8() = 0;
	virtual void vfn_0xfc() = 0;
	virtual void vfn_0x100() = 0;
	virtual void vfn_0x104() = 0;
	virtual void vfn_0x108() = 0;
	virtual void vfn_0x10c() = 0;
	virtual void RedisplayTerrain(bool isShapeChanged, bool isAppearanceChanged, const cCellRect *area, int flags) = 0;   // +0x110
};

class cSC4ModelBackgroundLoader : public cIGZUnknown
{
public:
	void StartLoadingForZoomAndRotation(int zoom, int rotation, const cCellRect &cells, const cCellPoint &center);   // 0x0048DAE0
	void CancelAllLoadTasks();   // 0x0048CD60
};

class cS3DTextureBinding;
void FillTextures(cS3DTextureBinding **first, cS3DTextureBinding **last, cS3DTextureBinding *const *texture);   // 0x0048EEA0
void SC4FlushInputMessageQueue();   // 0x005F8610

class cSC4ModelMaker
{
public:
	void DoZoomAndRotationChange(int fromZoom, int fromRotation, int toZoom, int toRotation);

private:
	void RemoveModelsInappropriateForRotation(int rotation);   // 0x00492780
	void LoadOccupantModelsForZoomAndRotation(cISC4Occupant *occupant, int zoom, int rotation);   // 0x00495430
	bool DoTerrainHidingForCells(const cCellRect &area, bool clear);   // 0x00491CD0

	char pad_0x00[0x18];
	SC4ViewUtilities *camera;                                                  // +0x18
	char pad_0x1c[0x0c];
	int cityWidth;                                                             // +0x28
	int cityDepth;                                                             // +0x2c
	cCellRect visibleCells;                                                    // +0x30
	char pad_0x40[0x10];
	bool updatingModels;                                                       // +0x50
	char pad_0x51[3];
	cRZAutoRefCount<cISC4OccupantManager> occupants;                           // +0x54
	char pad_0x58[0x0c];
	cRZAutoRefCount<cSC4ZoomRotationModelChangeOccupantFilter> changeFilter;   // +0x64
	char pad_0x68[8];
	cRZAutoRefCount<cISTETerrain> terrain;                                     // +0x70
	char pad_0x74[0x18];
	cCellRect loadCells;                                                       // +0x8c
	cCellPoint center;                                                         // +0x9c
	bool loading;                                                              // +0xa4
	char pad_0xa5[3];
	cCellPoint lastCenter;                                                     // +0xa8
	char pad_0xb0[8];
	bool useBackgroundLoader;                                                  // +0xb8
	char pad_0xb9[3];
	cRZAutoRefCount<cSC4ModelBackgroundLoader> loader;                         // +0xbc
	bool loaderDisabled;                                                       // +0xc0
	char pad_0xc1;
	bool zoomOrRotationChanged;                                                // +0xc2
	char pad_0xc3[0x0d];
	cS3DTextureBinding *textures[5];                                           // +0xd0
	char pad_0xe4[0x10];
	float yaw;                                                                 // +0xf4
	float viewAngle;                                                           // +0xf8
	float pitch;                                                               // +0xfc
	float projectedPitch;                                                      // +0x100
	int oldZoom;                                                               // +0x104
	int oldRotation;                                                           // +0x108
	int zoom;                                                                  // +0x10c
	int rotation;                                                              // +0x110
};

// Reloads the occupant models for a new zoom and rotation, in the background or at once.
#pragma code_seg(".text$00495B00")
void cSC4ModelMaker::DoZoomAndRotationChange(int fromZoom, int fromRotation, int toZoom, int toRotation)
{
	cSC4AutoFlushInputMessageQueue flushAll(1000);
	bool changed = true;
	if (fromZoom != toZoom)
	{
		cS3DTextureBinding *noTexture = 0;
		FillTextures(textures, textures + 5, &noTexture);
	}
	else if (fromRotation == toRotation)
	{
		changed = false;
	}

	if (changed)
	{
		zoomOrRotationChanged = true;
		if (occupants)
		{
			cRZAutoCursor cursor(0xf);
			cSC4AutoFlushInputMessageQueue flush(1000);

			oldZoom = fromZoom;
			oldRotation = fromRotation;
			zoom = toZoom;
			rotation = toRotation;
			camera->GetCameraViewAnglesForRotation(toRotation, toZoom, yaw, pitch, projectedPitch);
			viewAngle = camera->rotationAngle;

			// Kept across RemoveModelsInappropriateForRotation: the Mac edition also tests its saved loaderDisabled value again after that call.
			const bool loadInBackground = useBackgroundLoader && !loaderDisabled;
			if (loadInBackground && fromRotation != toRotation)
				RemoveModelsInappropriateForRotation(toRotation);

			if (!loadInBackground)
			{
				if (useBackgroundLoader)
				{
					loader->CancelAllLoadTasks();
					loading = false;
				}

				cOccupantList changedOccupants;
				changeFilter->SetZoomAndRotation(zoom, rotation);
				occupants->GetOccupants(&changedOccupants, 0, 0, changeFilter, -1);
				if (!changedOccupants.empty())
				{
					updatingModels = true;
					for (cOccupantList::iterator it = changedOccupants.begin(), last = changedOccupants.end(); it != last; ++it)
					{
						cISC4Occupant *occupant = *it;
						LoadOccupantModelsForZoomAndRotation(occupant, zoom, rotation);
						occupant->Release();
					}
					updatingModels = false;

					cCellRect area = { 0, 0, cityWidth - 1, cityDepth - 1 };
					DoTerrainHidingForCells(area, false);
					terrain->RedisplayTerrain(false, false, &visibleCells, 0);
				}
			}
			else
			{
				loading = true;
				loader->StartLoadingForZoomAndRotation(zoom, rotation, loadCells, center);
				lastCenter = center;
			}
			SC4FlushInputMessageQueue();
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
