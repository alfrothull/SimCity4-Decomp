#include <list>
#include <math.h>
#include <new>
#include <stddef.h>
#include "cS3DVector2.h"

typedef unsigned int uint32_t;

extern float DAT_00b22e40_005BBC10;	// default for the three limits of a body

// A running sum. As one expression the extents_005BBC10 of 0x005BBC10 come out in another order (11 rows differ).
inline float Dot_005BBC10(const cS3DVector2 &a, const cS3DVector2 &b)
{
	float sum = a.x * b.x;
	sum += a.y * b.y;
	return sum;
}

// copied as a whole where the binary goes through the integer registers
struct cRotation2D_005BBC10
{
	float cosine;
	float sine;
};

// adding 1.5 * 2^23 leaves the rounded integer in the low bits of the float
// (without the brackets in CeilToInt_005BBC10 3 rows differ)
inline int FloorToInt_005BBC10(float value)
{
	float rounded = (value - 0.5f) + 12582912.0f;
	int result = *reinterpret_cast<int *>(&rounded) - 0x4b400000;
	int next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}
inline int CeilToInt_005BBC10(float value)
{
	float rounded = (value + 0.5f) + 12582912.0f;
	int result = *reinterpret_cast<int *>(&rounded) - 0x4b400000;
	int previous = result - 1;
	if (value == (float)previous)
		result = previous;
	return result;
}
inline cRotation2D_005BBC10 GetRotation_005BBC10(float angle)
{
	cRotation2D_005BBC10 rotation;
	rotation.cosine = (float)cos(angle);
	rotation.sine = (float)sin(angle);
	return rotation;
}

// what a caller sets up
struct cRigidBodyDescription_005BBC10
{
	cRigidBodyDescription_005BBC10()
		: mPosition(0.0f, 0.0f), mVelocity_005BBC10(0.0f, 0.0f), mSize(0.0f, 0.0f), mFriction_005BBC10(0.0f, 0.0f), mAcceleration_005BBC10(0.0f, 0.0f),
		  mLimit1_005BBC10(DAT_00b22e40_005BBC10), mLimit2_005BBC10(DAT_00b22e40_005BBC10), mLimit3_005BBC10(DAT_00b22e40_005BBC10), field_0x54_005BBC10(0.0f, 0.0f) {}
	cRigidBodyDescription_005BBC10(const cRigidBodyDescription_005BBC10 &other);
	cRigidBodyDescription_005BBC10 &operator=(const cRigidBodyDescription_005BBC10 &other);	// 0x5BADA0, folded with the copy constructor

	cS3DVector2 mPosition;
	cS3DVector2 mVelocity_005BBC10;
	float mHeight;
	float mVerticalSpeed;
	float mAngle;
	float mAngularSpeed;
	cS3DVector2 mSize;	// half extents_005BBC10
	float field_0x28;
	float mMass;
	cS3DVector2 mFriction_005BBC10;
	float mAngularFriction;
	bool mHasFriction;
	cS3DVector2 mAcceleration_005BBC10;
	float mLimit1_005BBC10;
	float mLimit2_005BBC10;
	float mLimit3_005BBC10;
	cS3DVector2 field_0x54_005BBC10;
	float field_0x5c;
};
struct cRigidBody_005BBC10 : public cRigidBodyDescription_005BBC10
{
	cRigidBody_005BBC10() : mExtents(0.0f, 0.0f) {}
	cRigidBody_005BBC10(const cRigidBody_005BBC10 &other);	// 0x5BAE40

	// The same text is exact in 0x005BBC10 and 0x005BBFD0.
	void UpdateExtents()
	{
		float sine = fabsf(mRotation.sine);
		float cosine = fabsf(mRotation.cosine);
		cS3DVector2 extents_005BBC10(Dot_005BBC10(cS3DVector2(cosine, sine), mSize), Dot_005BBC10(cS3DVector2(sine, cosine), mSize));
		mExtents = extents_005BBC10;
	}
	cS3DVector2 mExtents;	// half extents_005BBC10 of the axis aligned box around the rotated body
	float mInverseInertia;
	cRotation2D_005BBC10 mRotation;
	bool mWeightless;
	bool mMoves;
	bool mActive;
	int mSectorKey;
	int mSectorWidth;
	int mSectorHeight;
};

class cFixedPool_005BBC10
{
public:
	void *Allocate(uint32_t size);	// 0x5B9FC0
	void Free(void *block, uint32_t size);
};
extern cFixedPool_005BBC10 DAT_00b62608_005BBC10;

template <class T> class cPoolAllocator_005BBC10
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cPoolAllocator_005BBC10<U> other; };
	cPoolAllocator_005BBC10() {}
	cPoolAllocator_005BBC10(const cPoolAllocator_005BBC10 &) {}
	template <class U> cPoolAllocator_005BBC10(const cPoolAllocator_005BBC10<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	T *allocate(size_type count, const void * = 0) { return (T *)DAT_00b62608_005BBC10.Allocate(count * sizeof(T)); }
	void deallocate(T *block, size_type count) { DAT_00b62608_005BBC10.Free(block, count * sizeof(T)); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *place, const T &value) { new (place) T(value); }
	void destroy(T *place) { place->~T(); }
};
template <class T, class U> inline bool operator==(const cPoolAllocator_005BBC10<T> &, const cPoolAllocator_005BBC10<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cPoolAllocator_005BBC10<T> &, const cPoolAllocator_005BBC10<U> &) { return false; }
typedef std::list<cRigidBody_005BBC10, cPoolAllocator_005BBC10<cRigidBody_005BBC10> > BodyList_005BBC10;

class cSC4RigidBodySimulator2D_005BBC10
{
public:
	cRigidBody_005BBC10 *AddObject(const cRigidBodyDescription_005BBC10 &description, bool moves);
private:
	void AddToSectors_005BBC10(cRigidBody_005BBC10 *body);	// 0x5BBA40
	BodyList_005BBC10 mFixedBodies;
	BodyList_005BBC10 mWeightlessBodies;
	BodyList_005BBC10 mMovingBodies;
	char pad_0x0c[0x28 - 0xc];
	float mInverseSectorSize;
};
#pragma code_seg(".text$005BBC10")
cRigidBody_005BBC10 *cSC4RigidBodySimulator2D_005BBC10::AddObject(const cRigidBodyDescription_005BBC10 &description, bool moves)
{
	cRigidBody_005BBC10 body;
	static_cast<cRigidBodyDescription_005BBC10 &>(body) = description;
	body.mMoves = false;
	body.mWeightless = false;
	body.mSectorKey = 0;
	body.mActive = true;
	body.mInverseInertia = body.mMass * 48.0f / (body.mSize.x * body.mSize.x + body.mSize.y * body.mSize.y);
	if (moves)
	{
		body.mMoves = true;
		body.mRotation = GetRotation_005BBC10(body.mAngle);
		body.UpdateExtents();
		int sectorZ = FloorToInt_005BBC10((body.mPosition.y - body.mExtents.y) * mInverseSectorSize);
		int sectorX = FloorToInt_005BBC10((body.mPosition.x - body.mExtents.x) * mInverseSectorSize);
		body.mSectorKey = (sectorX << 16) + sectorZ + 0x40004000;
		body.mSectorWidth = CeilToInt_005BBC10(body.mExtents.x * mInverseSectorSize * 2.0f);
		body.mSectorHeight = CeilToInt_005BBC10(body.mExtents.y * mInverseSectorSize * 2.0f);
		mMovingBodies.push_back(body);
		AddToSectors_005BBC10(&mMovingBodies.back());
		return &mMovingBodies.back();
	}
	body.mSectorWidth = body.mSectorHeight = CeilToInt_005BBC10(sqrtf(body.mSize.x * body.mSize.x + body.mSize.y * body.mSize.y) * mInverseSectorSize);
	if (body.mMass < 1e-5f)
	{
		body.mWeightless = true;
		mWeightlessBodies.push_back(body);
		return &mWeightlessBodies.back();
	}
	mFixedBodies.push_back(body);
	return &mFixedBodies.back();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
