#ifndef SC4_CS3DVECTOR3_H
#define SC4_CS3DVECTOR3_H
// cS3DVector3: the engine's vector of three floats (12 bytes). The class name is the original one (Mac symbols cS3DVector3::operator!=
// and 89 signatures with cS3DVector3 const &); the names of the other members are ours.
// Copies go member by member: with the compiler's own copy about 170 sources that copy a vector no longer match.
// 0x0048F7BC (y is not copied with the others) and 0x004BE3AA (an unused y is not copied at all) show the same.
#include <math.h>
#pragma intrinsic(sqrt)

struct cS3DVector3
{
	// The original default constructor fills the vector with a zero that every original source holds as a variable of its own (such as 0x00B22954).
	// 0x00409670 is an out of line copy of it, with the variable 0x00B207C8; 0x00592CB0 is a place where the fill is stored.
	// Where the bytes show that fill, a source passes its variable to the constructor from one float. That constructor is our
	// reconstruction, not a fact: the code at 0x00409670 (one load, three stores) also fits a default argument, and the Mac names
	// (names/mac64_pairs.tsv) show no constructor of this struct.
	cS3DVector3() {}
	explicit cS3DVector3(const float &all) : x(all), y(all), z(all) {}
	cS3DVector3(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}
	cS3DVector3(const cS3DVector3 &other) : x(other.x), y(other.y), z(other.z) {}

	cS3DVector3 &operator=(const cS3DVector3 &other)
	{
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}
	void Set(float newX, float newY, float newZ)
	{
		x = newX;
		y = newY;
		z = newZ;
	}

	float &operator[](int index) { return (&x)[index]; }
	float operator[](int index) const { return (&x)[index]; }

	cS3DVector3 &operator+=(const cS3DVector3 &other)
	{
		x += other.x;
		y += other.y;
		z += other.z;
		return *this;
	}
	cS3DVector3 &operator-=(const cS3DVector3 &other)
	{
		x -= other.x;
		y -= other.y;
		z -= other.z;
		return *this;
	}
	cS3DVector3 &operator*=(float factor)
	{
		x *= factor;
		y *= factor;
		z *= factor;
		return *this;
	}

	cS3DVector3 operator+(const cS3DVector3 &other) const { return cS3DVector3(x + other.x, y + other.y, z + other.z); }
	cS3DVector3 operator-(const cS3DVector3 &other) const { return cS3DVector3(x - other.x, y - other.y, z - other.z); }
	cS3DVector3 operator-() const { return cS3DVector3(-x, -y, -z); }
	cS3DVector3 operator*(float factor) const { return cS3DVector3(x * factor, y * factor, z * factor); }

	float Dot(const cS3DVector3 &other) const { return x * other.x + y * other.y + z * other.z; }
	cS3DVector3 Cross(const cS3DVector3 &other) const
	{
		return cS3DVector3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
	}
	float LengthSquared() const { return x * x + y * y + z * z; }
	float Length() const { return (float)sqrt(x * x + y * y + z * z); }

	// Not here: Normalize, operator/ and the like. The original divides a 1.0f that is also a variable of each source (such as 0x00B0A078).

	float x, y, z;
};

#endif
