// Clips every primitive of a model against a box, then narrows the stored clip box.
// The class names are placeholders, except cMeshClipper_00618B00.
#include <stddef.h>
#include <algorithm>
#include <vector>
#include "cS3DVector3.h"

// allocator of the mesh vectors: pool functions of the game
template <class T> class MeshAlloc_00618B00
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef MeshAlloc_00618B00<U> other; };
	MeshAlloc_00618B00() {}
	MeshAlloc_00618B00(const MeshAlloc_00618B00 &) {}
	template <class U> MeshAlloc_00618B00(const MeshAlloc_00618B00<U> &) {}
	T *allocate(size_type n, const void * = 0);
	void deallocate(T *p, size_type n);              // 0x614380
	size_type max_size() const { return size_type(-1) / sizeof(T); }
};
void *__cdecl AllocateMeshObject_00618B00(size_t size);           // 0x800E80
void __cdecl FreeMeshObject_00618B00(void *p, size_t size);       // 0x800EC0
void __cdecl FreeClipper_00618B00(void *p);                       // 0x5E5620

struct cS3DBox_00618B00
{
	cS3DVector3 low, high;
	cS3DBox_00618B00() : low(1.0f, 1.0f, 1.0f), high(0.0f, 0.0f, 0.0f) {}
};
struct PrimitiveRange_00618B00
{
	int type, first, count;
};
// The game's resize takes the fill value by reference (0x616CC0), the header's by value.
struct RangeVector_00618B00 : std::vector<PrimitiveRange_00618B00, MeshAlloc_00618B00<PrimitiveRange_00618B00> >
{
	void resize(size_type n, const PrimitiveRange_00618B00 &fill);
	void resize(size_type n) { resize(n, PrimitiveRange_00618B00()); }
};
typedef std::vector<unsigned short, MeshAlloc_00618B00<unsigned short> > IndexVector_00618B00;
typedef std::vector<char, MeshAlloc_00618B00<char> > ByteVector_00618B00;
struct RangeBuffer_00618B00
{
	unsigned short references;
	RangeVector_00618B00 ranges;                  // +0x04
	RangeBuffer_00618B00() : references(0) {}
	static void *operator new(size_t size) { return AllocateMeshObject_00618B00(size); }
	static void operator delete(void *p, size_t size) { FreeMeshObject_00618B00(p, size); }
	void AddRef() { ++references; }
	// codegen-only: __forceinline (tested: plain inline leaves one of the three deletes out of line)
	__forceinline void Release() { if (references > 1) --references; else delete this; }
};
struct IndexBuffer_00618B00
{
	IndexVector_00618B00 indices;
	unsigned short references;           // +0x0C
	IndexBuffer_00618B00() : references(0) {}
	static void *operator new(size_t size) { return AllocateMeshObject_00618B00(size); }
	static void operator delete(void *p, size_t size) { FreeMeshObject_00618B00(p, size); }
	void AddRef() { ++references; }
	void Release() { if (references > 1) --references; else delete this; }
};
struct VertexBuffer_00618B00
{
	int format;
	unsigned short stride;               // +0x04
	unsigned short count;                // +0x06
	ByteVector_00618B00 vertices;                 // +0x08
	cS3DVector3 low, high;                      // +0x14
	unsigned short references;           // +0x2C
	VertexBuffer_00618B00(int format);   // 0x6156B0
	static void *operator new(size_t size) { return AllocateMeshObject_00618B00(size); }
	static void operator delete(void *p, size_t size) { FreeMeshObject_00618B00(p, size); }
	void AddRef() { ++references; }
	void Release() { if (references > 1) --references; else delete this; }
};
struct Primitive_00618B00
{
	VertexBuffer_00618B00 *vertices;
	IndexBuffer_00618B00 *indices;
	RangeBuffer_00618B00 *ranges;
	void SetVertices(VertexBuffer_00618B00 *buffer)
	{
		if (buffer != vertices)
		{
			VertexBuffer_00618B00 *old = vertices;
			if (buffer)
				buffer->AddRef();
			vertices = buffer;
			if (old)
				old->Release();
		}
	}
	void SetIndices(IndexBuffer_00618B00 *buffer)
	{
		if (buffer != indices)
		{
			IndexBuffer_00618B00 *old = indices;
			buffer->AddRef();                // no null test in the original (0x618F17)
			indices = buffer;
			if (old)
				old->Release();
		}
	}
	// codegen-only: __forceinline (tested: as a plain inline function cl calls it, the original has it inline)
	__forceinline void SetRanges(RangeBuffer_00618B00 *buffer)
	{
		if (buffer != ranges)
		{
			RangeBuffer_00618B00 *old = ranges;
			if (buffer)
				buffer->AddRef();
			ranges = buffer;
			if (old)
				old->Release();
		}
	}
};
struct ReservedVector_00618B00
{
	void *first, *last, *end;
};
struct TexturedVertices_00618B00 : ReservedVector_00618B00 { void reserve(unsigned int n); };      // 0x615E80, 24-byte vertices
struct PlainVertices_00618B00 : ReservedVector_00618B00 { void reserve(unsigned int n); };         // 0x615DD0, 20-byte vertices
struct ClipIndices_00618B00 : ReservedVector_00618B00 { void reserve(unsigned int n); };           // 0x615BB0
struct TexturedClipper_00618B00                   // 0x50 bytes, the same members
{
	float mMinX, mMinY, mMinZ;           // +0x00
	float mMaxX, mMaxY, mMaxZ;           // +0x0C
	const char *mMeshVertices;           // +0x18
	int mVertexStride;                   // +0x1C
	TexturedVertices_00618B00 mVertices;          // +0x20
	ClipIndices_00618B00 mIndices;                // +0x2C
	char pad_0x38[0x14];
	bool mClipYOnly;                     // +0x4C
	TexturedClipper_00618B00(const TexturedClipper_00618B00 &other);                               // 0x6183C0
	// codegen-only: a member for the two assignments; written out at both calls rel is 0.125
	void SetSource(const char *source, int size) { mMeshVertices = source; mVertexStride = size; }
	~TexturedClipper_00618B00();                                                          // 0x6164E0
	static void operator delete(void *p) { FreeClipper_00618B00(p); }
	void Clear();                                                                // 0x616430
	int Clip(PrimitiveRange_00618B00 *ranges, const unsigned short *indices, int count);  // 0x618A70
	unsigned short TakeResult(ByteVector_00618B00 &vertices, IndexVector_00618B00 &indices);       // 0x616DA0
};
struct cMeshClipper_00618B00                      // 0x50 bytes, members as in its matched function 0x006185C0
{
	float mMinX, mMinY, mMinZ;           // +0x00
	float mMaxX, mMaxY, mMaxZ;           // +0x0C
	const char *mMeshVertices;           // +0x18
	int mVertexStride;                   // +0x1C
	PlainVertices_00618B00 mVertices;             // +0x20
	ClipIndices_00618B00 mIndices;                // +0x2C
	char pad_0x38[0x14];
	bool mClipYOnly;                     // +0x4C
	void SetSource(const char *source, int size) { mMeshVertices = source; mVertexStride = size; }
	~cMeshClipper_00618B00();                                                             // 0x6162F0
	static void operator delete(void *p) { FreeClipper_00618B00(p); }
	void Clear();                                                                // 0x6163D0
	int Clip(PrimitiveRange_00618B00 *ranges, const unsigned short *indices, int count);  // 0x6189E0
	unsigned short TakeResult(ByteVector_00618B00 &vertices, IndexVector_00618B00 &indices);       // 0x616D20
};
TexturedClipper_00618B00 *AcquireTexturedClipper_00618B00();                                       // 0x618500
cMeshClipper_00618B00 *AcquirePlainClipper_00618B00();                                             // 0x618440
extern TexturedClipper_00618B00 *gFreeTexturedClipper_00618B00;                                    // 0xB45244
extern cMeshClipper_00618B00 *gFreePlainClipper_00618B00;                                          // 0xB45240
inline void ReleaseClipper_00618B00(TexturedClipper_00618B00 *clipper_00618B00)
{
	if (gFreeTexturedClipper_00618B00)
		delete clipper_00618B00;
	else
	{
		gFreeTexturedClipper_00618B00 = clipper_00618B00;
		clipper_00618B00->Clear();
	}
}
inline void ReleaseClipper_00618B00(cMeshClipper_00618B00 *clipper_00618B00)
{
	if (gFreePlainClipper_00618B00)
		delete clipper_00618B00;
	else
	{
		gFreePlainClipper_00618B00 = clipper_00618B00;
		clipper_00618B00->Clear();
	}
}
class cBoundedModel_00618B00
{
public:
	virtual void vfn_0x00_00618B00(); virtual void vfn_0x04_00618B00(); virtual void vfn_0x08_00618B00(); virtual void vfn_0x0c_00618B00();
	virtual void vfn_0x10_00618B00(); virtual void vfn_0x14_00618B00(); virtual void vfn_0x18_00618B00();
	virtual void GetBoundingBox_00618B00(cS3DBox_00618B00 &box);           // +0x1c
};
class cPrimitiveModel_00618B00
{
public:
	virtual void vfn_0x00_00618B00(); virtual void vfn_0x04_00618B00(); virtual void vfn_0x08_00618B00();
	virtual unsigned int GetPrimitiveCount_00618B00();            // +0x0c
	virtual Primitive_00618B00 *GetPrimitive_00618B00(unsigned int index); // +0x10
	char pad_0x04[0x1c];
};
class cClippedModel_00618B00 : public cPrimitiveModel_00618B00, public virtual cBoundedModel_00618B00
{
public:
	void Clip(const cS3DVector3 *low, const cS3DVector3 *high, bool heightOnly);
	char pad_0x24[0x40];
	cS3DVector3 clipLow;                        // +0x64
	cS3DVector3 clipHigh;                       // +0x70
};
#pragma code_seg(".text$00618B00")
void cClippedModel_00618B00::Clip(const cS3DVector3 *low, const cS3DVector3 *high, bool heightOnly)
{
	if (!low)
		return;
	cS3DBox_00618B00 bounds;
	GetBoundingBox_00618B00(bounds);
	if (heightOnly)
	{
		if (bounds.low.y >= low->y && bounds.high.y <= high->y)
			return;
	}
	else
	{
		if (bounds.low.x >= low->x && bounds.low.z >= low->z && bounds.high.x <= high->x && bounds.high.z <= high->z)
			return;
	}
	unsigned int primitiveCount = GetPrimitiveCount_00618B00();
	for (unsigned int i = 0; i < primitiveCount; ++i)
	{
		Primitive_00618B00 *primitive = GetPrimitive_00618B00(i);
		int rangeCount = primitive->ranges->ranges.size();
		RangeBuffer_00618B00 *newRanges = new RangeBuffer_00618B00;
		newRanges->ranges = primitive->ranges->ranges;
		IndexBuffer_00618B00 *oldIndices = primitive->indices;
		VertexBuffer_00618B00 *oldVertices = primitive->vertices;
		VertexBuffer_00618B00 *newVertices = new VertexBuffer_00618B00(oldVertices->format);
		IndexBuffer_00618B00 *newIndices = new IndexBuffer_00618B00;
		const unsigned short *indices = oldIndices ? &oldIndices->indices[0] : 0;
		switch (oldVertices->format)
		{
		case 10:
			{
				TexturedClipper_00618B00 clipper_00618B00(*AcquireTexturedClipper_00618B00());
				clipper_00618B00.mMinX = low->x;
				clipper_00618B00.mMinY = low->y;
				clipper_00618B00.mMinZ = low->z;
				clipper_00618B00.mMaxX = high->x;
				clipper_00618B00.mMaxY = high->y;
				clipper_00618B00.mMaxZ = high->z;
				clipper_00618B00.mClipYOnly = heightOnly;
				clipper_00618B00.SetSource(&oldVertices->vertices[0], oldVertices->stride);
				clipper_00618B00.mIndices.reserve(12);
				clipper_00618B00.mVertices.reserve(12);
				if (!newRanges->ranges.empty())
					newRanges->ranges.resize(clipper_00618B00.Clip(&newRanges->ranges[0], indices, rangeCount));
				newVertices->count = clipper_00618B00.TakeResult(newVertices->vertices, newIndices->indices);
				ReleaseClipper_00618B00(&clipper_00618B00);
			}
			break;
		case (int)0x80004001:
		case 2:
			{
				cMeshClipper_00618B00 *clipper_00618B00 = AcquirePlainClipper_00618B00();
				clipper_00618B00->mMinX = low->x;
				clipper_00618B00->mMinY = low->y;
				clipper_00618B00->mMinZ = low->z;
				clipper_00618B00->mMaxX = high->x;
				clipper_00618B00->mMaxY = high->y;
				clipper_00618B00->mMaxZ = high->z;
				clipper_00618B00->mClipYOnly = heightOnly;
				clipper_00618B00->SetSource(&oldVertices->vertices[0], oldVertices->stride);
				clipper_00618B00->mIndices.reserve(12);
				clipper_00618B00->mVertices.reserve(12);
				if (!newRanges->ranges.empty())
					newRanges->ranges.resize(clipper_00618B00->Clip(&newRanges->ranges[0], indices, rangeCount));
				newVertices->count = clipper_00618B00->TakeResult(newVertices->vertices, newIndices->indices);
				ReleaseClipper_00618B00(clipper_00618B00);
			}
			break;
		}
		primitive->SetVertices(newVertices);
		primitive->SetIndices(newIndices);
		primitive->SetRanges(newRanges);
	}
	for (int axis = 0; axis < 3; ++axis)
	{
		clipLow[axis] = std::max(clipLow[axis], (*low)[axis]);
		clipHigh[axis] = std::min(clipHigh[axis], (*high)[axis]);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
