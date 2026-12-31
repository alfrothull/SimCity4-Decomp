#include <list>
#include <math.h>
#include <new>
#include <stddef.h>
#include "cS3DVector2.h"

typedef unsigned int uint32_t;

extern const float DAT_00aa0f98_005BBFD0;	// 1.5 * 2^23: adding it leaves the rounded integer in the low bits of the float

inline float X(const cS3DVector2 &v) { return v.x; }
inline float Y(const cS3DVector2 &v) { return v.y; }

inline cS3DVector2 operator*(float factor, const cS3DVector2 &v) { return cS3DVector2(factor * v.x, factor * v.y); }
// A running sum. As one expression the extents_005BBFD0 of 0x005BBC10 come out in another order (11 rows differ).
inline float Dot_005BBFD0(const cS3DVector2 &a, const cS3DVector2 &b)
{
	float sum = a.x * b.x;
	sum += a.y * b.y;
	return sum;
}

// copied as a whole where the binary goes through the integer registers
struct cRotation2D_005BBFD0
{
	float cosine;
	float sine;
};

inline int FloorToInt_005BBFD0(float value)
{
	float rounded = value - 0.5f + DAT_00aa0f98_005BBFD0;
	int result = *reinterpret_cast<int *>(&rounded) - 0x4b400000;
	int next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}
inline cRotation2D_005BBFD0 GetRotation_005BBFD0(float angle)
{
	cRotation2D_005BBFD0 rotation;
	rotation.cosine = (float)cos(angle);
	rotation.sine = (float)sin(angle);
	return rotation;
}

// what a caller sets up
struct cRigidBodyDescription_005BBFD0
{
	cS3DVector2 mPosition;
	cS3DVector2 mVelocity;
	float mHeight;
	float mVerticalSpeed;
	float mAngle;
	float mAngularSpeed;
	cS3DVector2 mSize;	// half extents_005BBFD0
	float field_0x28;
	float mMass;
	cS3DVector2 mFriction;
	float mAngularFriction;
	bool mHasFriction;
	cS3DVector2 mAcceleration;
	float mLimit1;
	float mLimit2;
	float mLimit3;
	cS3DVector2 field_0x54;
	float field_0x5c;
};
struct cRigidBody_005BBFD0 : public cRigidBodyDescription_005BBFD0
{
	// The same text is exact in 0x005BBC10 and 0x005BBFD0.
	void UpdateExtents()
	{
		float sine = fabsf(mRotation.sine);
		float cosine = fabsf(mRotation.cosine);
		cS3DVector2 extents_005BBFD0(Dot_005BBFD0(cS3DVector2(cosine, sine), mSize), Dot_005BBFD0(cS3DVector2(sine, cosine), mSize));
		mExtents = extents_005BBFD0;
	}
	cS3DVector2 mExtents;	// half extents_005BBFD0 of the axis aligned box around the rotated body
	float mInverseInertia;
	cRotation2D_005BBFD0 mRotation;
	bool mWeightless;
	bool mMoves;
	bool mActive;
	int mSectorKey;
	int mSectorWidth;
	int mSectorHeight;
};

class cFixedPool_005BBFD0
{
public:
	void *Allocate(uint32_t size);	// 0x5B9FC0
	void Free(void *block, uint32_t size);
};
extern cFixedPool_005BBFD0 DAT_00b62608_005BBFD0;

template <class T> class cPoolAllocator_005BBFD0
{
public:
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cPoolAllocator_005BBFD0<U> other; };
	cPoolAllocator_005BBFD0() {}
	cPoolAllocator_005BBFD0(const cPoolAllocator_005BBFD0 &) {}
	template <class U> cPoolAllocator_005BBFD0(const cPoolAllocator_005BBFD0<U> &) {}
	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	T *allocate(size_type count, const void * = 0) { return (T *)DAT_00b62608_005BBFD0.Allocate(count * sizeof(T)); }
	void deallocate(T *block, size_type count) { DAT_00b62608_005BBFD0.Free(block, count * sizeof(T)); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *place, const T &value) { new (place) T(value); }
	void destroy(T *place) { place->~T(); }
};
template <class T, class U> inline bool operator==(const cPoolAllocator_005BBFD0<T> &, const cPoolAllocator_005BBFD0<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cPoolAllocator_005BBFD0<T> &, const cPoolAllocator_005BBFD0<U> &) { return false; }
typedef std::list<cRigidBody_005BBFD0, cPoolAllocator_005BBFD0<cRigidBody_005BBFD0> > BodyList_005BBFD0;

class cSC4RigidBodySimulator2D_005BBFD0
{
public:
	void MoveObjects(BodyList_005BBFD0 &bodies, float time);
private:
	void RemoveFromSectors_005BBFD0(cRigidBody_005BBFD0 *body);	// 0x5BB6A0
	void AddToSectors_005BBFD0(cRigidBody_005BBFD0 *body);	// 0x5BBA40
	char pad_0x00[0x28];
	float mInverseSectorSize;
};

#pragma code_seg(".text$005BBFD0")
void cSC4RigidBodySimulator2D_005BBFD0::MoveObjects(BodyList_005BBFD0 &bodies, float time)
{
	BodyList_005BBFD0::iterator end = bodies.end();
	for (BodyList_005BBFD0::iterator it = bodies.begin(); it != end; ++it)
	{
		cRigidBody_005BBFD0 *body = &*it;
		if (!body->mActive)
			continue;
		body->mPosition += time * body->mVelocity;
		body->mHeight += time * body->mVerticalSpeed;
		float angle = time * body->mAngularSpeed + body->mAngle;
		body->mAngle = angle;
		if (fabs((double)angle) > 3.141592653589793)
			body->mAngle = (float)fmod((double)angle, 6.283185307179586);
		body->mRotation = GetRotation_005BBFD0(body->mAngle);
		body->mVelocity += time * body->mAcceleration;
		if (body->mHasFriction)
		{
			cS3DVector2 forward(body->mRotation.cosine, body->mRotation.sine);
			cS3DVector2 sideways_005BBFD0(-body->mRotation.sine, body->mRotation.cosine);
			// written out: through Dot_005BBFD0 these two products differ from the binary
			float forwardSpeed = (forward.x * body->mVelocity.x + forward.y * body->mVelocity.y) - time * X(body->mFriction);
			if (forwardSpeed < 0.0f)
				forwardSpeed = 0.0f;
			float sidewaysSpeed = (sideways_005BBFD0.x * body->mVelocity.x + sideways_005BBFD0.y * body->mVelocity.y) - time * Y(body->mFriction);
			if (sidewaysSpeed < 0.0f)
				sidewaysSpeed = 0.0f;
			body->mVelocity = forward * forwardSpeed + sideways_005BBFD0 * sidewaysSpeed;
			body->mAngularSpeed -= time * body->mAngularFriction;
			if (body->mAngularSpeed < 0.0f)
				body->mAngularSpeed = 0.0f;
		}
		body->UpdateExtents();
		int sectorZ = FloorToInt_005BBFD0((Y(body->mPosition) - Y(body->mExtents)) * mInverseSectorSize);
		int sectorX = FloorToInt_005BBFD0((X(body->mPosition) - X(body->mExtents)) * mInverseSectorSize);
		int sectorKey = (sectorX << 16) + sectorZ + 0x40004000;
		if (sectorKey != body->mSectorKey)
		{
			if (body->mSectorKey)
				RemoveFromSectors_005BBFD0(body);
			body->mSectorKey = sectorKey;
			AddToSectors_005BBFD0(body);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
