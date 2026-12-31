#include <list>
#include <new>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"

cIGZFramework *RZGetFramework();
struct AllocHold_00495B00 { cIGZAllocatorService *p; ~AllocHold_00495B00(); };   // 0x411870
extern cIGZAllocatorService *gOccupantListAllocService_00495B00;   // 0xB207E4

template <class T> class ListAlloc_00495B00
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef ListAlloc_00495B00<U> other; };
	ListAlloc_00495B00() {}
	ListAlloc_00495B00(const ListAlloc_00495B00 &) {}
	template <class U> ListAlloc_00495B00(const ListAlloc_00495B00<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	static cIGZAllocatorService *Service()
	{
		if (gOccupantListAllocService_00495B00 == 0)
		{
			AllocHold_00495B00 hold;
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
template <class T, class U> inline bool operator==(const ListAlloc_00495B00<T> &, const ListAlloc_00495B00<U> &) { return true; }
template <class T, class U> inline bool operator!=(const ListAlloc_00495B00<T> &, const ListAlloc_00495B00<U> &) { return false; }

struct cCellRect_00495B00
{
	int left, top, right, bottom;
};

struct cCellPoint_00495B00
{
	int x, z;
};

// The destructor is a call to 0x00413FE0 in the binary.
class cOccupantList_00495B00 : public std::list<cISC4Occupant *, ListAlloc_00495B00<cISC4Occupant *> >
{
public:
	~cOccupantList_00495B00();
};

// Flushes the input queue at the end of its scope if at least interval ms have passed.
class cSC4AutoFlushInputMessageQueue_00495B00
{
public:
	cSC4AutoFlushInputMessageQueue_00495B00(uint32_t interval);   // 0x005F8630
	~cSC4AutoFlushInputMessageQueue_00495B00();              // 0x005F90D0

private:
	uint32_t interval;
	uint32_t state[7];
};

// Shows another cursor while it lives.
class cRZAutoCursor_00495B00
{
public:
	cRZAutoCursor_00495B00(int cursor);   // 0x00891D9A
	~cRZAutoCursor_00495B00();            // 0x00891DCA

private:
	bool isSet;
};

class SC4ViewUtilities_00495B00
{
public:
	void GetCameraViewAnglesForRotation(int rotation, int zoom, float &yaw, float &pitch, float &projectedPitch);   // 0x007F7780

	char pad_0x00[0x1c];
	float rotationAngle;   // +0x1c
};

class cISC4OccupantFilter : public cIGZUnknown
{
public:
	void SetZoomAndRotation(int zoom, int rotation);   // 0x004967B0
};

class cSC4ModelBackgroundLoader_00495B00 : public cIGZUnknown
{
public:
	void StartLoadingForZoomAndRotation(int zoom, int rotation, const cCellRect_00495B00 &cells, const cCellPoint_00495B00 &center);   // 0x0048DAE0
	void CancelAllLoadTasks();   // 0x0048CD60
};

class cS3DTextureBinding_00495B00;
void FillTextures_00495B00(cS3DTextureBinding_00495B00 **first, cS3DTextureBinding_00495B00 **last, cS3DTextureBinding_00495B00 *const *texture);   // 0x0048EEA0
void SC4FlushInputMessageQueue_00495B00();   // 0x005F8610

class cSC4ModelMaker_00495B00
{
public:
	void DoZoomAndRotationChange(int fromZoom, int fromRotation, int toZoom, int toRotation);

private:
	void RemoveModelsInappropriateForRotation(int rotation);   // 0x00492780
	void LoadOccupantModelsForZoomAndRotation(cISC4Occupant *occupant, int zoom, int rotation);   // 0x00495430
	bool DoTerrainHidingForCells(const cCellRect_00495B00 &area, bool clear);   // 0x00491CD0

	char pad_0x00[0x18];
	SC4ViewUtilities_00495B00 *camera;                                                  // +0x18
	char pad_0x1c[0x0c];
	int cityWidth;                                                             // +0x28
	int cityDepth;                                                             // +0x2c
	cCellRect_00495B00 visibleCells;                                                    // +0x30
	char pad_0x40[0x10];
	bool updatingModels;                                                       // +0x50
	char pad_0x51[3];
	cRZAutoRefCount<cISC4OccupantManager> occupants;                           // +0x54
	char pad_0x58[0x0c];
	cRZAutoRefCount<cISC4OccupantFilter> changeFilter;   // +0x64
	char pad_0x68[8];
	cRZAutoRefCount<cISTETerrain> terrain;                                     // +0x70
	char pad_0x74[0x18];
	cCellRect_00495B00 loadCells;                                                       // +0x8c
	cCellPoint_00495B00 center;                                                         // +0x9c
	bool loading;                                                              // +0xa4
	char pad_0xa5[3];
	cCellPoint_00495B00 lastCenter;                                                     // +0xa8
	char pad_0xb0[8];
	bool useBackgroundLoader;                                                  // +0xb8
	char pad_0xb9[3];
	cRZAutoRefCount<cSC4ModelBackgroundLoader_00495B00> loader;                         // +0xbc
	bool loaderDisabled;                                                       // +0xc0
	char pad_0xc1;
	bool zoomOrRotationChanged;                                                // +0xc2
	char pad_0xc3[0x0d];
	cS3DTextureBinding_00495B00 *textures[5];                                           // +0xd0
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
// Origin of the names: symbols of the Mac edition (issue #169) for this method, LoadOccupantModelsForZoomAndRotation, DoTerrainHidingForCells,
// SetZoomAndRotation, GetCameraViewAnglesForRotation, StartLoadingForZoomAndRotation and CancelAllLoadTasks. Members are descriptive.
#pragma code_seg(".text$00495B00")
void cSC4ModelMaker_00495B00::DoZoomAndRotationChange(int fromZoom, int fromRotation, int toZoom, int toRotation)
{
	cSC4AutoFlushInputMessageQueue_00495B00 flushAll(1000);
	bool changed = true;
	if (fromZoom != toZoom)
	{
		cS3DTextureBinding_00495B00 *noTexture = 0;
		FillTextures_00495B00(textures, textures + 5, &noTexture);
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
			cRZAutoCursor_00495B00 cursor(0xf);
			cSC4AutoFlushInputMessageQueue_00495B00 flush(1000);

			oldZoom = fromZoom;
			oldRotation = fromRotation;
			zoom = toZoom;
			rotation = toRotation;
			camera->GetCameraViewAnglesForRotation(toRotation, toZoom, yaw, pitch, projectedPitch);
			viewAngle = camera->rotationAngle;

			// The decision is saved and used again after RemoveModelsInappropriateForRotation. The binary has no second branch, but its
			// block order shows it: the shared end (0x00495C2B) follows the background arm, and the arm that lists the occupants
			// (0x00495C55) stands behind the return and jumps back. With one decision and two arms cl gives another order.
			// The contributor reports a second test after that call in the Mac edition as well.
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

				cOccupantList_00495B00 changedOccupants;
				changeFilter->SetZoomAndRotation(zoom, rotation);
				occupants->GetOccupantsByOccupantManagerCells(reinterpret_cast<std::list<cISC4Occupant *> &>(changedOccupants), 0, 0, changeFilter, -1);
				if (!changedOccupants.empty())
				{
					updatingModels = true;
					for (cOccupantList_00495B00::iterator it = changedOccupants.begin(), last = changedOccupants.end(); it != last; ++it)
					{
						cISC4Occupant *occupant = *it;
						LoadOccupantModelsForZoomAndRotation(occupant, zoom, rotation);
						occupant->Release();
					}
					updatingModels = false;

					cCellRect_00495B00 area = { 0, 0, cityWidth - 1, cityDepth - 1 };
					DoTerrainHidingForCells(area, false);
					terrain->RedisplayTerrain(false, false, reinterpret_cast<const SC4Rect<int32_t> &>(visibleCells), 0);
				}
			}
			else
			{
				loading = true;
				loader->StartLoadingForZoomAndRotation(zoom, rotation, loadCells, center);
				lastCenter = center;
			}
			SC4FlushInputMessageQueue_00495B00();
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
