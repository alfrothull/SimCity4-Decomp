#ifndef SC4_CS3DTRANSFORM_H
#define SC4_CS3DTRANSFORM_H
// cS3DTransform: rotation, position and scale of a model (0x38 bytes). The class name is the original one; the names of the members are ours.
#include "cS3DMatrix3.h"

struct cS3DTransform
{
	cS3DTransform() : changeCount(0), changeFlags(0) { SetIdentity(); }
	cS3DTransform(const cS3DTransform &other) : changeCount(0), rotation(other.rotation), position(other.position), scale(other.scale)
	{
		changeFlags = other.changeFlags;
	}
	cS3DTransform &operator=(const cS3DTransform &other)
	{
		++changeCount;
		rotation = other.rotation;
		position = other.position;
		scale = other.scale;
		changeFlags = other.changeFlags;
		return *this;
	}

	void SetIdentity()
	{
		rotation.SetIdentity();
		scale = 1.0f;
		position.Set(0.0f, 0.0f, 0.0f);
		changeFlags = 0;
		changeCount = 0;
	}
	void SetPosition(const cS3DVector3 &newPosition)
	{
		position = newPosition;
		changeFlags |= 1;
		++changeCount;
	}
	void SetScale(float newScale)
	{
		scale = newScale;
		if (newScale == 1.0f)
			changeFlags &= ~2;
		else
			changeFlags |= 2;
		++changeCount;
	}
	void RotateY(float angle)
	{
		rotation.RotateY(angle);
		changeFlags |= 4;
		++changeCount;
	}
	void TransformVector(cS3DVector3 &vector) const
	{
		vector = rotation * vector;
		vector *= scale;
	}
	void TransformPoint(cS3DVector3 &point) const
	{
		point = rotation * point;
		point *= scale;
		point += position;
	}

	unsigned char changeCount;    // goes up with every change
	unsigned char changeFlags;    // 1: position, 2: scale, 4: rotation set
	cS3DMatrix3 rotation;         // +0x04
	cS3DVector3 position;         // +0x28
	float scale;                  // +0x34
};

#endif
