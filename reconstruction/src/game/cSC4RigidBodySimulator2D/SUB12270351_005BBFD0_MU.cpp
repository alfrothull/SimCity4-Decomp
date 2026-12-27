#include <list>
#include <math.h>
#include <new>
#include <stddef.h>

typedef unsigned int uint32_t;

extern const float DAT_00aa0f98_005BBFD0;	// 1.5 * 2^23: adding it leaves the rounded integer in the low bits of the float

struct cVector2D_005BBFD0
{
	cVector2D_005BBFD0() {}
	cVector2D_005BBFD0(float newX, float newY) : x(newX), y(newY) {}
	cVector2D_005BBFD0 &operator=(const cVector2D_005BBFD0 &other) { x = other.x; y = other.y; return *this; }
	cVector2D_005BBFD0 &operator+=(const cVector2D_005BBFD0 &other) { x += other.x; y += other.y; return *this; }
	float X() const { return x; }
	float Y() const { return y; }
	float x;
	float y;
};

inline cVector2D_005BBFD0 operator+(const cVector2D_005BBFD0 &a, const cVector2D_005BBFD0 &b) { return cVector2D_005BBFD0(a.x + b.x, a.y + b.y); }
inline cVector2D_005BBFD0 operator*(const cVector2D_005BBFD0 &v, float factor) { return cVector2D_005BBFD0(v.x * factor, v.y * factor); }
inline cVector2D_005BBFD0 operator*(float factor, const cVector2D_005BBFD0 &v) { return cVector2D_005BBFD0(factor * v.x, factor * v.y); }
inline float Dot_005BBFD0(const cVector2D_005BBFD0 &a, const cVector2D_005BBFD0 &b) { return a.x * b.x + a.y * b.y; }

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
	cVector2D_005BBFD0 mPosition;
	cVector2D_005BBFD0 mVelocity;
	float mHeight;
	float mVerticalSpeed;
	float mAngle;
	float mAngularSpeed;
	cVector2D_005BBFD0 mSize;	// half extents
	float field_0x28;
	float mMass;
	cVector2D_005BBFD0 mFriction;
	float mAngularFriction;
	bool mHasFriction;
	cVector2D_005BBFD0 mAcceleration;
	float mLimit1;
	float mLimit2;
	float mLimit3;
	cVector2D_005BBFD0 field_0x54;
	float field_0x5c;
};
struct cRigidBody_005BBFD0 : public cRigidBodyDescription_005BBFD0
{
	cVector2D_005BBFD0 mExtents;	// half extents of the axis aligned box around the rotated body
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
			cVector2D_005BBFD0 forward(body->mRotation.cosine, body->mRotation.sine);
			cVector2D_005BBFD0 sideways_005BBFD0(-body->mRotation.sine, body->mRotation.cosine);
			float forwardSpeed = Dot_005BBFD0(forward, body->mVelocity) - time * body->mFriction.X();
			if (forwardSpeed < 0.0f)
				forwardSpeed = 0.0f;
			float sidewaysSpeed = Dot_005BBFD0(sideways_005BBFD0, body->mVelocity) - time * body->mFriction.Y();
			if (sidewaysSpeed < 0.0f)
				sidewaysSpeed = 0.0f;
			body->mVelocity = forward * forwardSpeed + sideways_005BBFD0 * sidewaysSpeed;
			body->mAngularSpeed -= time * body->mAngularFriction;
			if (body->mAngularSpeed < 0.0f)
				body->mAngularSpeed = 0.0f;
		}
		float sine = fabsf(body->mRotation.sine);
		float cosine = fabsf(body->mRotation.cosine);
		cVector2D_005BBFD0 extents;
		extents.x = cosine * body->mSize.X() + sine * body->mSize.Y();
		extents.y = sine * body->mSize.X() + cosine * body->mSize.Y();
		body->mExtents = extents;
		int sectorZ = FloorToInt_005BBFD0((body->mPosition.Y() - body->mExtents.Y()) * mInverseSectorSize);
		int sectorX = FloorToInt_005BBFD0((body->mPosition.X() - body->mExtents.X()) * mInverseSectorSize);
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
