#include <vector>
#include <string.h>
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : pointer(0) {}
	cRZAutoRefCount(const cRZAutoRefCount &source) : pointer(source.pointer)
	{
		if (pointer)
			pointer->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (pointer)
			pointer->Release();
	}
	cRZAutoRefCount &operator=(T *source)
	{
		if (source != pointer)
		{
			T *old = pointer;
			if (source)
				source->AddRef();
			pointer = source;
			if (old)
				old->Release();
		}
		return *this;
	}
	cRZAutoRefCount &operator=(const cRZAutoRefCount &source)
	{
		if (&source != this)
			*this = source.pointer;
		return *this;
	}
	T *operator->() const { return pointer; }
	operator T *() const { return pointer; }
	void **AsPPVoid() { return reinterpret_cast<void **>(&pointer); }
	T *pointer;
};
// the game's vector::resize takes the fill value by reference (the repository's STLport takes it by value)
template <class T, class A = std::allocator<T> > class cRZVector_008038D0 : public std::vector<T, A>
{
public:
	void resize(size_t newSize, const T &value = T())
	{
		if (newSize < size())
			erase(begin() + newSize, end());
		else
			insert(end(), newSize - size(), value);
	}
};
int GDExpandVertexFormat_008038D0(int format);                            // 0x8D01F0
uint16_t GDVertexFormatStride_008038D0(int format);                       // 0x8D0370
void *RZPoolAlloc_008038D0(uint32_t size);                                // 0x800E80
void RZPoolFree_008038D0(void *memory, uint32_t size);                    // 0x800EC0
// the allocator of the vertex data (its functions are called out of line)
template <class T> class cS3DPoolAllocator_008038D0
{
public:
	typedef T value_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef size_t size_type;
	typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cS3DPoolAllocator_008038D0<U> other; };
	cS3DPoolAllocator_008038D0() {}
	cS3DPoolAllocator_008038D0(const cS3DPoolAllocator_008038D0 &) {}
	pointer address(reference x) const { return &x; }
	T *allocate(size_type count, const void * = 0);
	void deallocate(T *memory, size_type count);                 // 0x614380
	size_type max_size() const { return size_t(-1) / sizeof(T); }
	void construct(pointer p, const T &value) { new (p) T(value); }
	void destroy(pointer p) { p->~T(); }
};
struct cS3DVector3_008038D0
{
	float x, y, z;
	cS3DVector3_008038D0() : x(kUndefined), y(kUndefined), z(kUndefined) {}
	cS3DVector3_008038D0 &operator=(const cS3DVector3_008038D0 &other)
	{
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}
	void Set(float newX, float newY, float newZ) { x = newX; y = newY; z = newZ; }
	static float kUndefined;                                     // 0xB4E714
};
struct cS3DBox_008038D0
{
	cS3DVector3_008038D0 minimum, maximum;
	// an empty box: the minimum lies above the maximum
	cS3DBox_008038D0()
	{
		minimum.Set(1.0f, 1.0f, 1.0f);
		maximum.Set(0.0f, 0.0f, 0.0f);
	}
	cS3DBox_008038D0 &operator=(const cS3DBox_008038D0 &other)
	{
		maximum = other.maximum;
		minimum = other.minimum;
		return *this;
	}
};
class cS3DVertexBuffer_008038D0
{
public:
	cS3DVertexBuffer_008038D0() : format(2), stride(20), count(0), refCount(0) {}
	void *operator new(size_t size) { return RZPoolAlloc_008038D0(size); }
	void operator delete(void *memory, size_t size) { RZPoolFree_008038D0(memory, size); }
	void AddRef() { ++refCount; }
	uint32_t Release()                                           // out-of-line copy at 0x50C660
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
	void SetCount(uint32_t newCount)
	{
		count = static_cast<uint16_t>(newCount);
		data.resize(stride * newCount);
	}
	int format;                                                  // +0x00
	uint16_t stride;                                             // +0x04
	uint16_t count;                                              // +0x06
	cRZVector_008038D0<char, cS3DPoolAllocator_008038D0<char> > data;              // +0x08
	cS3DBox_008038D0 box;                                                 // +0x14
	uint16_t refCount;                                           // +0x2C
};
struct cS3DVector2_008038D0
{
	float x, y;
	cS3DVector2_008038D0 &operator=(const cS3DVector2_008038D0 &other)
	{
		x = other.x;
		y = other.y;
		return *this;
	}
};
struct sTexturedVertex_008038D0
{
	cS3DVector3_008038D0 position;
	cS3DVector2_008038D0 textureCoordinate;
};
struct sColoredVertex_008038D0
{
	cS3DVector3_008038D0 position;
	uint32_t color;
	cS3DVector2_008038D0 textureCoordinate;
};
class cIS3DVertexBufferSet_008038D0 : public cIGZUnknown                  // iid 0x26A68448
{
public:
	virtual uint32_t GetCount();                                 // +0x0C
	virtual cRZAutoRefCount<cS3DVertexBuffer_008038D0> &GetBuffer(uint32_t index);   // +0x10
};
class cIS3DModelInstanceBase_008038D0
{
public:
	virtual void baseVfn_0x00_008038D0();
	virtual void baseVfn_0x04_008038D0();
	virtual void Release();
};
class cIS3DModelInstanceAnimated_008038D0 : public virtual cIS3DModelInstanceBase_008038D0 // iid 0xA818EDD8
{
public:
	virtual void vfn_0x00_008038D0(); virtual void vfn_0x04_008038D0(); virtual void vfn_0x08_008038D0(); virtual void vfn_0x0c_008038D0(); virtual void vfn_0x10_008038D0();
	virtual void vfn_0x14_008038D0(); virtual void vfn_0x18_008038D0(); virtual void vfn_0x1c_008038D0(); virtual void vfn_0x20_008038D0(); virtual void vfn_0x24_008038D0();
	virtual void vfn_0x28_008038D0(); virtual void vfn_0x2c_008038D0();
	virtual int GetInstanceCount();                              // +0x30
};
extern uint32_t gDefaultVertexColor_008038D0;                             // 0xB0E37C
template <class T> inline cRZAutoRefCount<T> QueryFor_008038D0(cIGZUnknown *source, uint32_t riid)
{
	cRZAutoRefCount<T> result;
	source->QueryInterface(riid, result.AsPPVoid());
	return result;
}
class cS3DVertexColorizer_008038D0
{
public:
	bool SetModel(cIGZUnknown *newModel);
	cRZAutoRefCount<cIGZUnknown> model;                          // +0x00
	cRZAutoRefCount<cIS3DVertexBufferSet_008038D0> bufferSet;             // +0x04
	int vertexFormat;                                            // +0x08
	cRZVector_008038D0<cRZAutoRefCount<cS3DVertexBuffer_008038D0> > savedBuffers;  // +0x0C
	char pad_0x18[0x24 - 0x18];
	std::vector<std::vector<int> > field_0x24;                   // +0x24
	std::vector<char> field_0x30;                                // +0x30
	bool bufferSetIsStale;                                       // +0x3C
};
#pragma code_seg(".text$008038D0")
bool cS3DVertexColorizer_008038D0::SetModel(cIGZUnknown *newModel)
{
	if (bufferSet)
	{
		for (uint32_t i = 0; i < savedBuffers.size(); ++i)
			bufferSet->GetBuffer(i) = savedBuffers[i];
		savedBuffers.clear();
		field_0x24.clear();
		field_0x30.clear();
		if (bufferSetIsStale)
			bufferSet.pointer = 0;
		else
			bufferSet = 0;
	}
	model = newModel;
	bufferSetIsStale = false;
	if (newModel)
	{
		cIS3DModelInstanceAnimated_008038D0 *instance = 0;
		if (newModel->QueryInterface(0xa818edd8, reinterpret_cast<void **>(&instance)))
		{
			if (instance->GetInstanceCount() > 1)
			{
				model = 0;
				instance->Release();
				return false;
			}
			instance->Release();
		}
		bufferSet = QueryFor_008038D0<cIS3DVertexBufferSet_008038D0>(newModel, 0x26a68448);
		if (bufferSet)
		{
			for (uint32_t i = 0; i < bufferSet->GetCount(); ++i)
			{
				if (bufferSet->GetBuffer(i)->format != GDExpandVertexFormat_008038D0(2))
				{
					bufferSet = 0;
					break;
				}
			}
		}
	}
	if (bufferSet && bufferSet->GetCount())
	{
		uint32_t bufferCount = bufferSet->GetCount();
		savedBuffers.resize(bufferCount);
		for (uint32_t i = 0; i < bufferSet->GetCount(); ++i)
		{
			cRZAutoRefCount<cS3DVertexBuffer_008038D0> &source = bufferSet->GetBuffer(i);
			cS3DVertexBuffer_008038D0 *colored = new cS3DVertexBuffer_008038D0;
			savedBuffers[i] = source;
			colored->format = vertexFormat;
			colored->stride = GDVertexFormatStride_008038D0(vertexFormat);
			colored->SetCount(source->count);
			colored->box = source->box;
			sColoredVertex_008038D0 *to = reinterpret_cast<sColoredVertex_008038D0 *>(&*colored->data.begin());
			const sTexturedVertex_008038D0 *from = reinterpret_cast<const sTexturedVertex_008038D0 *>(&*savedBuffers[i]->data.begin());
			for (uint32_t j = 0; j < savedBuffers[i]->count; ++j)
			{
				to[j].position = from[j].position;
				to[j].color = gDefaultVertexColor_008038D0;
				to[j].textureCoordinate = from[j].textureCoordinate;
			}
			source = colored;
		}
		return true;
	}
	model = 0;
	bufferSet = 0;
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
