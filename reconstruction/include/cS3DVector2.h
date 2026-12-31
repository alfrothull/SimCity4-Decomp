#ifndef SC4_CS3DVECTOR2_H
#define SC4_CS3DVECTOR2_H

// The two float vector of the engine. The name is the original one (names/mac64_pairs.tsv: 0x0049CC60, 0x00575A30, 0x005A9150); it takes
// both points on the ground (x and z of the world) and texture coordinates.
#include <math.h>
#pragma intrinsic(sqrt)

struct cS3DVector2
{
	cS3DVector2() {}
	cS3DVector2(float newX, float newY) : x(newX), y(newY) {}
	cS3DVector2(const cS3DVector2 &other) : x(other.x), y(other.y) {}

	cS3DVector2 &operator=(const cS3DVector2 &other)
	{
		x = other.x;
		y = other.y;
		return *this;
	}
	void Set(float newX, float newY)
	{
		x = newX;
		y = newY;
	}

	float &operator[](int index) { return (&x)[index]; }
	float operator[](int index) const { return (&x)[index]; }

	cS3DVector2 &operator+=(const cS3DVector2 &other)
	{
		x += other.x;
		y += other.y;
		return *this;
	}
	cS3DVector2 &operator-=(const cS3DVector2 &other)
	{
		x -= other.x;
		y -= other.y;
		return *this;
	}
	cS3DVector2 &operator*=(float factor)
	{
		x *= factor;
		y *= factor;
		return *this;
	}

	cS3DVector2 operator+(const cS3DVector2 &other) const { return cS3DVector2(x + other.x, y + other.y); }
	cS3DVector2 operator-(const cS3DVector2 &other) const { return cS3DVector2(x - other.x, y - other.y); }
	cS3DVector2 operator-() const { return cS3DVector2(-x, -y); }
	cS3DVector2 operator*(float factor) const { return cS3DVector2(x * factor, y * factor); }

	float Dot(const cS3DVector2 &other) const { return x * other.x + y * other.y; }
	float LengthSquared() const { return x * x + y * y; }
	float Length() const { return (float)sqrt(x * x + y * y); }

	float x, y;
};

#endif
