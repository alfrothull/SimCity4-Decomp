//@@block 005F40B0
#include <vector>

// Allocator of the integrated vector<tGridCell_005F40B0>::_M_fill_insert (005F3C30).
struct cPool_005F40B0 { virtual void v0_005F40B0(); virtual void Del(void *p); };
extern cPool_005F40B0 *DAT_00b62674_005F40B0[];
extern "C" void __cdecl FUN_009f015b_005F40B0(void *p);
struct cPoolHeap_005F40B0 { void *Alloc(unsigned n); };
extern cPoolHeap_005F40B0 DAT_00b62608_005F40B0;
inline void PoolFree_005F40B0(void *p)
{
    unsigned char *q = (unsigned char *)p - 4;
    unsigned t = q[3];
    if (t < 9)
        DAT_00b62674_005F40B0[t]->Del(q);
    else
        FUN_009f015b_005F40B0(q);
}
template <class T> struct cPoolAllocator_005F40B0 {
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
    typedef T &reference; typedef const T &const_reference;
    typedef size_t size_type; typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef cPoolAllocator_005F40B0<U> other; };
    cPoolAllocator_005F40B0() {}
    cPoolAllocator_005F40B0(const cPoolAllocator_005F40B0 &) {}
    template <class U> cPoolAllocator_005F40B0(const cPoolAllocator_005F40B0<U> &) {}
    ~cPoolAllocator_005F40B0() {}
    pointer address(reference x) const { return &x; }
    const_pointer address(const_reference x) const { return &x; }
    T *allocate(size_type n, const void * = 0) { return (T *)DAT_00b62608_005F40B0.Alloc(n * sizeof(T)); }
    void deallocate(pointer p, size_type) { PoolFree_005F40B0(p); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    void construct(pointer p, const T &v) { new (p) T(v); }
    void destroy(pointer p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const cPoolAllocator_005F40B0<T> &, const cPoolAllocator_005F40B0<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cPoolAllocator_005F40B0<T> &, const cPoolAllocator_005F40B0<U> &) { return false; }

// The game's STLport takes the fill value of resize by reference (0x5F4040 receives a pointer);
// the shared header takes it by value.
template <class T> struct cGameVector_005F40B0 : std::vector<T>
{
	void resize(size_type count, const T &fill)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
	void resize(size_type count) { resize(count, T()); }
};

struct tGridCell_005F40B0
{
	tGridCell_005F40B0() : flags(0) {}
	std::vector<int, cPoolAllocator_005F40B0<int> > items;
	short flags;
};
typedef cGameVector_005F40B0<tGridCell_005F40B0> tGridRow_005F40B0;

// Class and member names are inferred from this function.
class cCellGrid_005F40B0
{
public:
	bool Init(float width, float cellSize);

	int field_0x00;
	float mWidth;
	float mCellSize;
	float mInverseCellSize;
	int mCount;
	cGameVector_005F40B0<tGridRow_005F40B0> mRows;
};

#pragma code_seg(".text$005F40B0")
bool cCellGrid_005F40B0::Init(float width, float cellSize)
{
	float inverse = 1.0f / cellSize;
	int count = (int)(width * inverse + 0.1);
	mInverseCellSize = inverse;
	mWidth = width;
	mCellSize = cellSize;
	mCount = count;
	mRows.resize(count);
	int rows = mCount;
	for (int i = 0; i < rows; ++i)
		mRows[i].resize(mCount);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
