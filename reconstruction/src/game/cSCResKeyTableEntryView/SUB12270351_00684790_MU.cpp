
#include <vector>
typedef std::vector<unsigned long> cIndexVector_00684790;

// Class and method names are inferred from the calls; slots from the binary.
struct tTriangle_00684790
{
	tTriangle_00684790() : a(0), b(0), c(0) {}
	unsigned long a, b, c;
};

class cITriangleSource_00684790
{
public:
	virtual void vfn_0x00_00684790();
	virtual void vfn_0x04_00684790();
	virtual void vfn_0x08_00684790();
	virtual void vfn_0x0c_00684790();
	virtual void vfn_0x10_00684790();
	virtual void vfn_0x14_00684790();
	virtual void GetTriangle(unsigned long index, tTriangle_00684790 &triangle);
	virtual void vfn_0x1c_00684790();
	virtual void vfn_0x20_00684790();
	virtual void vfn_0x24_00684790();
	virtual void vfn_0x28_00684790();
	virtual void vfn_0x2c_00684790();
	virtual void vfn_0x30_00684790();
	virtual void vfn_0x34_00684790();
	virtual unsigned long GetTriangleCount();
};

#define VFN_NAME2(a, b) a##b
#define VFN_NAME(a, b) VFN_NAME2(a, b)
#define VFN virtual void VFN_NAME(vfn_, __COUNTER__)();
#define VFN4 VFN VFN VFN VFN
#define VFN16 VFN4 VFN4 VFN4 VFN4
class cIIndexTarget_00684790
{
public:
	VFN16 VFN16 VFN16 VFN16 VFN16 VFN16 VFN4 VFN VFN
	virtual void SetIndices(const unsigned long *indices, unsigned long count);   // +0x198
};

class cTriangleOwner_00684790
{
public:
	void CopyIndices(cIIndexTarget_00684790 *target);
	// Inferred: the count is tested at the loop top and never at the bottom, as with an inline method that
	// returns in two places; the test written in the loop itself gives 0.341.
	bool GetTriangle(unsigned long index, tTriangle_00684790 &triangle)
	{
		if (index >= mTriangles->GetTriangleCount())
			return false;
		mTriangles->GetTriangle(index, triangle);
		return true;
	}

	char pad_0x00[0x104];
	cITriangleSource_00684790 *mTriangles;
};

#pragma code_seg(".text$00684790")
void cTriangleOwner_00684790::CopyIndices(cIIndexTarget_00684790 *target)
{
	cIndexVector_00684790 indices;
	unsigned long i = 0;
	tTriangle_00684790 triangle;
	while (GetTriangle(i, triangle))
	{
		indices.push_back(triangle.b);
		indices.push_back(triangle.a);
		indices.push_back(triangle.c);
		++i;
	}
	target->SetIndices(&*indices.begin(), indices.size());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
