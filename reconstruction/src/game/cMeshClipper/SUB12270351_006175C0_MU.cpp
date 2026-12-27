#include <algorithm>
#include <vector>

struct cAllocatorLock_006175C0                                   // global lock of the small block pool
{
	virtual void vfn_0x00_006175C0();
	virtual void Lock();
	virtual void Unlock();
};
struct cSmallBlockPool_006175C0
{
	void *Alloc(unsigned int size);                     // 0x5B9FC0
};
extern char DAT_00b62698_006175C0[];                             // the cAllocatorLock_006175C0
extern cSmallBlockPool_006175C0 DAT_00b626a0_006175C0;

template <class T> struct cPoolAllocator_006175C0
{
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cPoolAllocator_006175C0<U> other; };
	cPoolAllocator_006175C0() {}
	template <class U> cPoolAllocator_006175C0(const cPoolAllocator_006175C0<U> &) {}
	T *allocate(size_type count, const void * = 0)
	{
		reinterpret_cast<cAllocatorLock_006175C0 *>(DAT_00b62698_006175C0)->Lock();
		T *block = static_cast<T *>(DAT_00b626a0_006175C0.Alloc(count * sizeof(T)));
		reinterpret_cast<cAllocatorLock_006175C0 *>(DAT_00b62698_006175C0)->Unlock();
		return block;
	}
	void deallocate(T *block, size_type count);         // 0x614380
	size_type max_size() const { return size_type(-1) / sizeof(T); }
	void construct(T *p, const T &value) { new (p) T(value); }
	void destroy(T *p) { p->~T(); }
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
};
#ifdef _STLP_NO_MEMBER_TEMPLATE_CLASSES
namespace _STL {
template <class T1, class T2> inline cPoolAllocator_006175C0<T2> &__stl_alloc_rebind(cPoolAllocator_006175C0<T1> &a, const T2 *) { return (cPoolAllocator_006175C0<T2> &)a; }
template <class T1, class T2> inline cPoolAllocator_006175C0<T2> __stl_alloc_create(const cPoolAllocator_006175C0<T1> &, const T2 *) { return cPoolAllocator_006175C0<T2>(); }
}
#endif
template <class T, class U> inline bool operator==(const cPoolAllocator_006175C0<T> &, const cPoolAllocator_006175C0<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cPoolAllocator_006175C0<T> &, const cPoolAllocator_006175C0<U> &) { return false; }

struct cVertex_006175C0                                          // 0x14 bytes
{
	float x, y, z;
	float u, v;
};
cVertex_006175C0 Interpolate_006175C0(const cVertex_006175C0 &from, const cVertex_006175C0 &to, float t);        // 0x614170

// Clips the polygons of a mesh against a box and collects the triangles that are left.
class cMeshClipper_006175C0
{
public:
	void ClipPolygonY(const unsigned short *indices, const unsigned int *outcodes, int count);
private:
	unsigned short AddMeshVertex_006175C0(unsigned short index);                       // 0x616E20
	cVertex_006175C0 ClipEdge_006175C0(unsigned char planes, const cVertex_006175C0 &outside, const cVertex_006175C0 &inside);   // 0x614490
	const cVertex_006175C0 &GetMeshVertex_006175C0(unsigned short index) const { return *reinterpret_cast<const cVertex_006175C0 *>(mMeshVertices + index * mVertexStride); }

	float mMinX, mMinY, mMinZ;                          // +0x00
	float mMaxX, mMaxY, mMaxZ;                          // +0x0C
	const char *mMeshVertices;                          // +0x18
	int mVertexStride;                                  // +0x1C
	std::vector<cVertex_006175C0, cPoolAllocator_006175C0<cVertex_006175C0> > mVertices;                 // +0x20
	std::vector<unsigned short, cPoolAllocator_006175C0<unsigned short> > mIndices;    // +0x2C
};
#pragma code_seg(".text$006175C0")
void cMeshClipper_006175C0::ClipPolygonY(const unsigned short *indices, const unsigned int *outcodes, int count)
{
	unsigned short polygon[16];
	unsigned short *end = polygon;
	for (int i = 0; i < count; ++i)
	{
		// both indices are read before either vertex address is worked out
		unsigned short nextIndex = indices[i == count - 1 ? 0 : i + 1];
		unsigned short index = indices[i];
		const cVertex_006175C0 &next = GetMeshVertex_006175C0(nextIndex);
		const cVertex_006175C0 &current = GetMeshVertex_006175C0(index);
		unsigned int nextPlanes = outcodes[i == count - 1 ? 0 : i + 1] & 0x30;
		unsigned int planes = outcodes[i] & 0x30;
		if (planes == 0)
		{
			*end++ = AddMeshVertex_006175C0(index);
			if (nextPlanes != 0)
			{
				*end++ = mVertices.size();
				mVertices.push_back(ClipEdge_006175C0(nextPlanes, next, current));
			}
		}
		else if (nextPlanes == 0)
		{
			*end++ = mVertices.size();
			mVertices.push_back(ClipEdge_006175C0(planes, current, next));
		}
		else if ((nextPlanes & planes) == 0)
		{
			float t0 = (mMinY - current.y) / (next.y - current.y);
			float t1 = (mMaxY - current.y) / (next.y - current.y);
			if (t0 > t1)
				std::swap(t0, t1);
			cVertex_006175C0 first, second;                      // each has its own slot, filled from the returned temporary
			*end++ = mVertices.size();
			first = Interpolate_006175C0(current, next, t0);
			mVertices.push_back(first);
			*end++ = mVertices.size();
			second = Interpolate_006175C0(current, next, t1);
			mVertices.push_back(second);
		}
	}
	for (const unsigned short *index = polygon + 2; index < end; ++index)
	{
		mIndices.push_back(polygon[0]);
		mIndices.push_back(index[-1]);
		mIndices.push_back(index[0]);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
