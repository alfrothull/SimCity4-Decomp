#include <algorithm>
#include <vector>

struct cAllocatorLock_006187D0                                   // global lock of the small block pool
{
	virtual void vfn_0x00_006187D0();
	virtual void Lock();
	virtual void Unlock();
};
struct cSmallBlockPool_006187D0
{
	void *Alloc(unsigned int size);                     // 0x5B9FC0
};
extern char DAT_00b62698_006187D0[];                             // the cAllocatorLock_006187D0
extern cSmallBlockPool_006187D0 DAT_00b626a0_006187D0;

template <class T> struct cPoolAllocator_006187D0
{
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cPoolAllocator_006187D0<U> other; };
	cPoolAllocator_006187D0() {}
	template <class U> cPoolAllocator_006187D0(const cPoolAllocator_006187D0<U> &) {}
	T *allocate(size_type count, const void * = 0)
	{
		reinterpret_cast<cAllocatorLock_006187D0 *>(DAT_00b62698_006187D0)->Lock();
		T *block = static_cast<T *>(DAT_00b626a0_006187D0.Alloc(count * sizeof(T)));
		reinterpret_cast<cAllocatorLock_006187D0 *>(DAT_00b62698_006187D0)->Unlock();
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
template <class T1, class T2> inline cPoolAllocator_006187D0<T2> &__stl_alloc_rebind(cPoolAllocator_006187D0<T1> &a, const T2 *) { return (cPoolAllocator_006187D0<T2> &)a; }
template <class T1, class T2> inline cPoolAllocator_006187D0<T2> __stl_alloc_create(const cPoolAllocator_006187D0<T1> &, const T2 *) { return cPoolAllocator_006187D0<T2>(); }
}
#endif
template <class T, class U> inline bool operator==(const cPoolAllocator_006187D0<T> &, const cPoolAllocator_006187D0<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cPoolAllocator_006187D0<T> &, const cPoolAllocator_006187D0<U> &) { return false; }

struct cVertex_006187D0                                          // 0x18 bytes
{
	float x, y, z;
	float attributes[3];
};
cVertex_006187D0 Interpolate_006187D0(const cVertex_006187D0 &from, const cVertex_006187D0 &to, float t);        // 0x614200

struct cClippedPoint_006187D0                                    // a corner of the polygon after the first pass
{
	const cVertex_006187D0 *vertex;
	unsigned int outcode;                               // sides of the box that the vertex is outside of
	int index;                                          // of a vertex of the mesh, or -1 for a new one
};

// Clips the polygons of a mesh against a box and collects the triangles that are left.
class cMeshClipper_006187D0
{
public:
	// 0x00617980, not byte-verified here: its body was visible to AddTriangles, which calls it
	void ClipPolygonXZ_006187D0(const unsigned short *indices, const unsigned int *outcodes, int count)
	{
		unsigned short polygon[16];
		cClippedPoint_006187D0 points[16];
		cVertex_006187D0 newVertices[16];
		unsigned short *end = polygon;
		cClippedPoint_006187D0 *point = points;
		int newVertexCount = 0;             // the address of the next one is only set up after the loop's entry test
		int i;
		for (i = 0; i < count; ++i)
		{
			// both indices are read before either vertex address is worked out
			unsigned short nextIndex = indices[i == count - 1 ? 0 : i + 1];
			unsigned short index = indices[i];
			const cVertex_006187D0 &next = GetMeshVertex_006187D0(nextIndex);
			const cVertex_006187D0 &current = GetMeshVertex_006187D0(index);
			unsigned int nextPlanes = outcodes[i == count - 1 ? 0 : i + 1] & 5;
			unsigned int outcode = outcodes[i];
			unsigned int planes = outcode & 5;
			if (planes == 0)
			{
				point->vertex = &current;
				point->outcode = outcode;
				point->index = index;
				++point;
				if (nextPlanes != 0)
				{
					newVertices[newVertexCount] = ClipEdge_006187D0(nextPlanes, next, current);
					point->vertex = &newVertices[newVertexCount++];
					point->outcode = GetOutcode_006187D0(*point->vertex);
					point->index = -1;
					++point;
				}
			}
			else if (nextPlanes == 0)
			{
				newVertices[newVertexCount] = ClipEdge_006187D0(planes, current, next);
				point->vertex = &newVertices[newVertexCount++];
				point->outcode = GetOutcode_006187D0(*point->vertex);
				point->index = -1;
				++point;
			}
			else if ((nextPlanes & planes) == 0)
			{
				float t0 = (mMinX - current.x) / (next.x - current.x);
				float t1 = (mMaxX - current.x) / (next.x - current.x);
				if (t0 > t1)
					std::swap(t0, t1);
				newVertices[newVertexCount] = Interpolate_006187D0(current, next, t0);
				point->vertex = &newVertices[newVertexCount++];
				point->outcode = GetOutcode_006187D0(*point->vertex);
				point->index = -1;
				++point;
				newVertices[newVertexCount] = Interpolate_006187D0(current, next, t1);
				point->vertex = &newVertices[newVertexCount++];
				point->outcode = GetOutcode_006187D0(*point->vertex);
				point->index = -1;
				++point;
			}
		}
		count = point - points;
		for (i = 0; i < count; ++i)
		{
			const cClippedPoint_006187D0 &nextPoint = points[i == count - 1 ? 0 : i + 1];
			const cVertex_006187D0 &current = *points[i].vertex;
			const cVertex_006187D0 &next = *nextPoint.vertex;
			unsigned int nextPlanes = nextPoint.outcode & 0xa;
			unsigned int planes = points[i].outcode & 0xa;
			if (planes == 0)
			{
				if (points[i].index >= 0)
					*end++ = AddMeshVertex_006187D0(points[i].index);
				else
				{
					*end++ = mVertices.size();
					mVertices.push_back(current);
				}
				if (nextPlanes != 0)
				{
					*end++ = mVertices.size();
					mVertices.push_back(ClipEdge_006187D0(nextPlanes, next, current));
				}
			}
			else if (nextPlanes == 0)
			{
				*end++ = mVertices.size();
				mVertices.push_back(ClipEdge_006187D0(planes, current, next));
			}
			else if ((nextPlanes & planes) == 0)
			{
				float t0 = (mMinZ - current.z) / (next.z - current.z);
				float t1 = (mMaxZ - current.z) / (next.z - current.z);
				if (t0 > t1)
					std::swap(t0, t1);
				cVertex_006187D0 first, second;                      // each has its own slot, filled from the returned temporary
				*end++ = mVertices.size();
				first = Interpolate_006187D0(current, next, t0);
				mVertices.push_back(first);
				*end++ = mVertices.size();
				second = Interpolate_006187D0(current, next, t1);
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
	// 0x00618030, not byte-verified here: its body was visible to AddTriangles, which calls it
	void ClipPolygonY_006187D0(const unsigned short *indices, const unsigned int *outcodes, int count)
	{
		unsigned short polygon[16];
		unsigned short *end = polygon;
		for (int i = 0; i < count; ++i)
		{
			// both indices are read before either vertex address is worked out
			unsigned short nextIndex = indices[i == count - 1 ? 0 : i + 1];
			unsigned short index = indices[i];
			const cVertex_006187D0 &next = GetMeshVertex_006187D0(nextIndex);
			const cVertex_006187D0 &current = GetMeshVertex_006187D0(index);
			unsigned int nextPlanes = outcodes[i == count - 1 ? 0 : i + 1] & 0x30;
			unsigned int planes = outcodes[i] & 0x30;
			if (planes == 0)
			{
				*end++ = AddMeshVertex_006187D0(index);
				if (nextPlanes != 0)
				{
					*end++ = mVertices.size();
					mVertices.push_back(ClipEdge_006187D0(nextPlanes, next, current));
				}
			}
			else if (nextPlanes == 0)
			{
				*end++ = mVertices.size();
				mVertices.push_back(ClipEdge_006187D0(planes, current, next));
			}
			else if ((nextPlanes & planes) == 0)
			{
				float t0 = (mMinY - current.y) / (next.y - current.y);
				float t1 = (mMaxY - current.y) / (next.y - current.y);
				if (t0 > t1)
					std::swap(t0, t1);
				cVertex_006187D0 first, second;                      // each has its own slot, filled from the returned temporary
				*end++ = mVertices.size();
				first = Interpolate_006187D0(current, next, t0);
				mVertices.push_back(first);
				*end++ = mVertices.size();
				second = Interpolate_006187D0(current, next, t1);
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
	void AddTriangles(const unsigned short *indices, int first, int count);
private:
	unsigned short AddMeshVertex_006187D0(unsigned short index);                       // 0x616EC0
	cVertex_006187D0 ClipEdge_006187D0(unsigned char planes, const cVertex_006187D0 &outside, const cVertex_006187D0 &inside);   // 0x6145D0
	int GetOutcode_006187D0(float x, float y, float z) const;                          // 0x614100
	int GetOutcode_006187D0(const cVertex_006187D0 &vertex) const { return GetOutcode_006187D0(vertex.x, vertex.y, vertex.z); }
	const cVertex_006187D0 &GetMeshVertex_006187D0(unsigned short index) const { return *reinterpret_cast<const cVertex_006187D0 *>(mMeshVertices + index * mVertexStride); }

	float mMinX, mMinY, mMinZ;                          // +0x00
	float mMaxX, mMaxY, mMaxZ;                          // +0x0C
	const char *mMeshVertices;                          // +0x18
	int mVertexStride;                                  // +0x1C
	std::vector<cVertex_006187D0, cPoolAllocator_006187D0<cVertex_006187D0> > mVertices;                 // +0x20
	std::vector<unsigned short, cPoolAllocator_006187D0<unsigned short> > mIndices;    // +0x2C
	char pad_0x38[0x14];                                // map of the mesh vertices that are used already
	bool mClipYOnly;                                    // +0x4C
};
#pragma code_seg(".text$006187D0")
void cMeshClipper_006187D0::AddTriangles(const unsigned short *indices, int first, int count)
{
	count -= 2;
	if (indices)
		indices += first;
	for (int i = 0; i < count; i += 3)
	{
		unsigned short triangle[3];
		unsigned int outcodes[3];
		if (indices)
		{
			triangle[0] = *indices++;
			triangle[1] = *indices++;
			triangle[2] = *indices++;
		}
		else
		{
			triangle[0] = first + i;
			triangle[1] = first + i + 1;
			triangle[2] = first + i + 2;
		}
		const cVertex_006187D0 &a = GetMeshVertex_006187D0(triangle[0]);
		const cVertex_006187D0 &b = GetMeshVertex_006187D0(triangle[1]);
		const cVertex_006187D0 &c = GetMeshVertex_006187D0(triangle[2]);
		outcodes[0] = GetOutcode_006187D0(a);
		outcodes[1] = GetOutcode_006187D0(b);
		outcodes[2] = GetOutcode_006187D0(c);
		if ((outcodes[0] & outcodes[1] & outcodes[2]) == 0)
		{
			if ((outcodes[0] | outcodes[1] | outcodes[2]) != 0)
			{
				if (mClipYOnly)
					ClipPolygonY_006187D0(triangle, outcodes, 3);
				else
					ClipPolygonXZ_006187D0(triangle, outcodes, 3);
			}
			else
			{
				mIndices.push_back(AddMeshVertex_006187D0(triangle[0]));
				mIndices.push_back(AddMeshVertex_006187D0(triangle[1]));
				mIndices.push_back(AddMeshVertex_006187D0(triangle[2]));
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
