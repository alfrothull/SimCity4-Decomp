// The root interface has no vtable stores in this function (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cIGZVariant.h"
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cS3DVector3.h"
#include "cIGZPersistResourceManager.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"

// a string that names an entry of a text table
class cSLString_00642220 : public cRZString
{
public:
	cSLString_00642220(uint32_t group, uint32_t instance, bool load);   // 0x00603580

private:
	uint32_t mType, mGroup, mInstance;
};

struct cS3DVector2_00642220 { float x, y; };

class cISCProperty : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual cIGZVariant *GetPropertyValue();        // +0x14
};
extern cIGZPersistResourceManager *gResourceManager_00642220;   // 0xB43CA8

bool GetPropertyValue(cISCPropertyHolder *properties, uint32_t propertyID, bool &value);                  // 0x005FD390
bool GetPropertyValue(cISCPropertyHolder *properties, uint32_t propertyID, uint32_t &value);            // 0x005FD480
bool GetPropertyValue(cISCPropertyHolder *properties, uint32_t propertyID, float &value);                // 0x005FD4F0
bool GetPropertyValue(cISCPropertyHolder *properties, uint32_t propertyID, std::vector<float> &values); // 0x005FFCC0
uint32_t RZConvertToUint32A_00642220(const char *text);                                                                       // 0x0090FE93
bool RZParseDelimitedText_00642220(const char *text, uint32_t length, char delimiter, cRZString *parts, uint32_t *partCount);    // 0x00910BD3
void RotatePoint2D_00642220(const cS3DVector2_00642220 &center, const cS3DVector2_00642220 &point, float angle, cS3DVector2_00642220 &result); // 0x005D77A0

// The game's vector takes the fill value of resize by reference (as the calls of 0x00464130 show); the build's STLport takes it by value.
// resize for float is not byte-verified: 0x00464130 calls erase (0x00464180), here cl expands it, as the original does at 0x00642727.
template <class T> struct cGameVector_00642220 : std::vector<T>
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

struct cBridgePiece_00642220
{
	uint32_t id;
	uint8_t rotation;
};

// constructor 0x00640030, copy constructor 0x00640FA0, destructor 0x00640230
class cSC4NetworkBridgeTypeInfo_00642220
{
public:
	cSC4NetworkBridgeTypeInfo_00642220();
	cSC4NetworkBridgeTypeInfo_00642220(const cSC4NetworkBridgeTypeInfo_00642220 &other);
	~cSC4NetworkBridgeTypeInfo_00642220();

	int mID;                                   // +0x00
	uint32_t field_0x04, field_0x08;
	uint32_t mWidth;                           // +0x0C, pieces in one row
	uint32_t mRowCount;                        // +0x10
	cGameVector_00642220<cBridgePiece_00642220> mPieces;         // +0x14, mWidth * mRowCount
	cGameVector_00642220<float> mRowHeights;            // +0x20
	uint32_t field_0x2c;
	uint8_t field_0x30;
	uint32_t field_0x34, field_0x38;
	float field_0x3c;
	uint32_t mEndRowCount;                     // +0x40
	cGameVector_00642220<cBridgePiece_00642220> mEndPieces;      // +0x44, mWidth * mEndRowCount
	cGameVector_00642220<float> mEndRowHeights;         // +0x50
	float field_0x5c;
	cGameVector_00642220<float> mRowStarts;             // +0x60
	cGameVector_00642220<float> mRowEnds;               // +0x6C
	float mTotalLength;                        // +0x78
	uint32_t mLastRaisedRow;                   // +0x7C
	std::vector<float> mOutline;               // +0x80, x and y of the corners
	std::vector<float> mSecondOutline;         // +0x8C
	bool field_0x98, field_0x99;
	float field_0x9c, field_0xa0, field_0xa4;
	uint32_t field_0xa8, field_0xac, field_0xb0, field_0xb4;
	float field_0xb8, field_0xbc, field_0xc0, field_0xc4, field_0xc8, field_0xcc, field_0xd0, field_0xd4;
	bool mbHasSupports;                        // +0xD8
	uint32_t field_0xdc;
	float field_0xe0;
	cS3DVector3 field_0xe4[2], field_0xfc[2];
	cS3DVector3 field_0x114[2];
	cS3DVector3 field_0x12c[2];                // field_0x114 mirrored in x
	uint32_t field_0x144, field_0x148, field_0x14c, field_0x150, field_0x154;
	cRZString mName;                           // +0x158
	void *pad_0x16c[3];                        // a std::map
};

#pragma code_seg(".text$00642220")
// Reads one line "id = type,group,instance,name" and the exemplar that the resource key names.
void ReadBridgeTypeInfo_00642220(const cRZString &key, const cRZString &value, std::vector<cSC4NetworkBridgeTypeInfo_00642220> &types)
{
	cRZString parts[4];
	uint32_t partCount = 4;
	cGZPersistResourceKey resourceKey;

	types.push_back(cSC4NetworkBridgeTypeInfo_00642220());
	cSC4NetworkBridgeTypeInfo_00642220 &info = types.back();
	info.mID = RZConvertToUint32A_00642220(key.c_str());
	RZParseDelimitedText_00642220(value.c_str(), value.size(), ',', parts, &partCount);
	if (partCount != 4)
		return;
	resourceKey.type = RZConvertToUint32A_00642220(parts[0].c_str());
	resourceKey.group = RZConvertToUint32A_00642220(parts[1].c_str());
	resourceKey.instance = RZConvertToUint32A_00642220(parts[2].c_str());

	cISCResExemplar *exemplar;
	if (!gResourceManager_00642220->GetResource(resourceKey, 0xa52160f5, (void **)&exemplar, 0, 0))
	{
		types.pop_back();
		return;
	}
	info.mName = parts[3];

	cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
	cISCProperty *property = properties->GetProperty(0x482cb441);
	if (property)
		property->GetPropertyValue()->GetValFloat32(info.field_0x5c);
	if (!GetPropertyValue(properties, 0x482cb45f, info.mWidth))
		info.mWidth = 1;
	if (!GetPropertyValue(properties, 0x482cb442, info.mRowCount))
		info.mRowCount = 0;
	info.mPieces.resize(info.mWidth * info.mRowCount);
	info.mRowStarts.resize(info.mRowCount + 1, 0.0f);
	info.mRowEnds.resize(info.mRowCount, 0.0f);
	info.mRowHeights.resize(info.mRowCount, 0.0f);
	if (info.mRowCount)
	{
		property = properties->GetProperty(0x482cb443);
		if (property)
		{
			cIGZVariant *values = property->GetPropertyValue();
			const uint32_t *ids = values->RefUint32();
			uint32_t count = values->GetCount();
			if (count > info.mWidth * info.mRowCount)
				count = info.mWidth * info.mRowCount;
			for (uint32_t i = 0; i < count; ++i)
				info.mPieces[i].id = ids[i];
		}
		property = properties->GetProperty(0x482cb444);
		if (property)
		{
			cIGZVariant *values = property->GetPropertyValue();
			const uint8_t *rotations = values->RefUint8();
			uint8_t count = values->GetCount();
			if (count > info.mWidth * info.mRowCount)
				count = info.mWidth * info.mRowCount;
			for (int i = 0; i < count; ++i)
				info.mPieces[i].rotation = rotations[i];
		}
		property = properties->GetProperty(0x482cb44d);
		if (property)
		{
			cIGZVariant *values = property->GetPropertyValue();
			const float *heights = values->RefFloat32();
			uint32_t count = values->GetCount();
			if (count > info.mRowCount)
				count = info.mRowCount;
			for (uint32_t i = 0; i < count; ++i)
				info.mRowHeights[i] = heights[i];
			info.mLastRaisedRow = 0;
			for (uint32_t i = 1; i < count; ++i)
			{
				if (info.mRowHeights[i] >= 0.0f)
					info.mLastRaisedRow = i;
			}
		}
	}
	else
		info.mLastRaisedRow = 0;

	property = properties->GetProperty(0x482cb445);
	if (property)
		property->GetPropertyValue()->GetValUint32(info.field_0x2c);
	property = properties->GetProperty(0x482cb446);
	if (property)
		property->GetPropertyValue()->GetValUint8(info.field_0x30);

	info.mEndRowCount = 0;
	info.field_0x34 = 0;
	info.field_0x38 = 0;
	property = properties->GetProperty(0x482cb448);
	if (property)
	{
		property->GetPropertyValue()->GetValUint32(info.mEndRowCount);
		if (info.mEndRowCount > 0)
		{
			info.mEndPieces.resize(info.mWidth * info.mEndRowCount);
			info.mEndRowHeights.resize(info.mEndRowCount, 0.0f);
			property = properties->GetProperty(0x482cb447);
			if (property)
				property->GetPropertyValue()->GetValUint32(info.field_0x34);
			if (!GetPropertyValue(properties, 0x482cb459, info.field_0x38))
				info.field_0x38 = info.field_0x34;
			info.field_0x3c = 0.0f;
			GetPropertyValue(properties, 0x482cd465, info.field_0x3c);
			property = properties->GetProperty(0x482cb449);
			if (property)
			{
				cIGZVariant *values = property->GetPropertyValue();
				const uint32_t *ids = values->RefUint32();
				uint32_t count = values->GetCount();
				if (count > info.mWidth * info.mEndRowCount)
					count = info.mWidth * info.mEndRowCount;
				for (uint32_t i = 0; i < count; ++i)
					info.mEndPieces[i].id = ids[i];
			}
			property = properties->GetProperty(0x482cb44a);
			if (property)
			{
				cIGZVariant *values = property->GetPropertyValue();
				const uint8_t *rotations = values->RefUint8();
				uint8_t count = values->GetCount();
				if (count > info.mWidth * info.mEndRowCount)
					count = info.mWidth * info.mEndRowCount;
				for (int i = 0; i < count; ++i)
					info.mEndPieces[i].rotation = rotations[i];
			}
			property = properties->GetProperty(0x482cb44c);
			if (property)
			{
				cIGZVariant *values = property->GetPropertyValue();
				const float *heights = values->RefFloat32();
				uint32_t count = values->GetCount();
				if (count > info.mEndRowCount)
					count = info.mEndRowCount;
				for (uint32_t i = 0; i < count; ++i)
					info.mEndRowHeights[i] = heights[i];
			}
		}
	}

	GetPropertyValue(properties, 0x482cb44e, info.mOutline);
	info.mTotalLength = 0.0f;
	if (info.mRowCount)
	{
		property = properties->GetProperty(0x482cb44b);
		if (property)
		{
			cIGZVariant *values = property->GetPropertyValue();
			const float *spans = values->RefFloat32();   // start and end of each row
			values->GetCount();
			info.mRowStarts[info.mRowCount] = 0.0f;
			// In the binary the end is read through a pointer that moves with the loop, the start through the index
			// (0x00642922 and 0x00642927); with one index for both, cl folds the start into the moving pointer.
			int i = info.mRowCount - 1;
			const float *span = &spans[i * 2];
			for (; i >= 0; --i, span -= 2)
			{
				info.mRowStarts[i] = span[1] - spans[i * 2] + info.mRowStarts[i + 1];
				info.mRowEnds[i] = info.mRowStarts[i + 1] + span[1];
			}
			info.mTotalLength = info.mRowStarts[0];
		}
	}
	if (!GetPropertyValue(properties, 0x482cb45e, info.mSecondOutline))
		info.mSecondOutline = info.mOutline;

	// the exemplar holds the outline of one quadrant, the other three are rotated copies
	int quadrant;
	cS3DVector2_00642220 center = { 0.0f, 0.0f };
	cS3DVector2_00642220 corners[4];
	for (int i = 0; i < 4; ++i)
	{
		corners[i].x = info.mOutline[i * 2];
		corners[i].y = info.mOutline[i * 2 + 1];
	}
	for (quadrant = 1; quadrant < 4; ++quadrant)
	{
		float angle = quadrant * 1.5707964f;   // the binary keeps it in its own slot over the inner loop
		for (int i = 0; i < 4; ++i)
		{
			cS3DVector2_00642220 rotated;
			RotatePoint2D_00642220(center, corners[i], angle, rotated);
			info.mOutline.push_back(rotated.x);
			info.mOutline.push_back(rotated.y);
		}
	}
	for (int i = 0; i < 4; ++i)
	{
		corners[i].x = info.mSecondOutline[i * 2];
		corners[i].y = info.mSecondOutline[i * 2 + 1];
	}
	for (quadrant = 1; quadrant < 4; ++quadrant)
	{
		float angle = quadrant * 1.5707964f;   // the binary keeps it in its own slot over the inner loop
		for (int i = 0; i < 4; ++i)
		{
			cS3DVector2_00642220 rotated;
			RotatePoint2D_00642220(center, corners[i], angle, rotated);
			info.mSecondOutline.push_back(rotated.x);
			info.mSecondOutline.push_back(rotated.y);
		}
	}
	if (!GetPropertyValue(properties, 0x482cb458, info.field_0x04))
		info.field_0x04 = info.mRowCount * 2 + 2;
	if (!GetPropertyValue(properties, 0x482cb467, info.field_0x08))
		info.field_0x08 = 100000;
	GetPropertyValue(properties, 0x482cb44f, info.field_0x98);
	GetPropertyValue(properties, 0x482cb450, info.field_0x99);
	if (!GetPropertyValue(properties, 0x482cb455, info.field_0x9c))
		info.field_0x9c = 0.0f;
	if (!GetPropertyValue(properties, 0x482cb456, info.field_0xa0))
		info.field_0xa0 = 0.0f;
	if (!GetPropertyValue(properties, 0x482cb457, info.field_0xa4))
		info.field_0xa4 = 0.0f;
	if (!GetPropertyValue(properties, 0x482cb45a, info.field_0xa8))
		info.field_0xa8 = 0;
	if (!GetPropertyValue(properties, 0x482cb45b, info.field_0xac))
		info.field_0xac = 100;
	if (!GetPropertyValue(properties, 0x482cb45c, info.field_0xb0))
		info.field_0xb0 = 0;
	if (!GetPropertyValue(properties, 0x482cb45d, info.field_0xb4))
		info.field_0xb4 = 0;
	if (!GetPropertyValue(properties, 0x482cb471, info.field_0xb8))
		info.field_0xb8 = 0.0f;
	if (!GetPropertyValue(properties, 0x482cd460, info.field_0xbc))
		info.field_0xbc = 0.0f;
	if (!GetPropertyValue(properties, 0x482cd461, info.field_0xc0))
		info.field_0xc0 = 0.0f;
	if (!GetPropertyValue(properties, 0x482cd462, info.field_0xc4))
		info.field_0xc4 = 0.0f;
	if (!GetPropertyValue(properties, 0x482cd463, info.field_0xc8))
		info.field_0xc8 = 0.0f;
	if (!GetPropertyValue(properties, 0x482cd464, info.field_0xcc))
		info.field_0xcc = 10000.0f;
	if (!GetPropertyValue(properties, 0x482cb468, info.field_0xd0))
		info.field_0xd0 = 0.0f;
	if (!GetPropertyValue(properties, 0x482cb472, info.field_0xd4))
		info.field_0xd4 = 0.0f;
	property = properties->GetProperty(0x482cd466);
	if (property)
	{
		const uint32_t *textKey = property->GetPropertyValue()->RefUint32();
		info.mName = cSLString_00642220(textKey[0], textKey[1], true);
	}
	property = properties->GetProperty(0x482cb46f);
	if (property)
	{
		cIGZVariant *values = property->GetPropertyValue();
		info.field_0x148 = values->RefUint32()[0];
		info.field_0x14c = values->RefUint32()[1];
	}
	else
		info.field_0x148 = info.field_0x14c = 0;
	property = properties->GetProperty(0x482cb470);
	if (property)
	{
		cIGZVariant *values = property->GetPropertyValue();
		info.field_0x150 = values->RefUint32()[0];
		info.field_0x154 = values->RefUint32()[1];
	}
	else
		info.field_0x150 = info.field_0x154 = 0;

	std::vector<float> points;   // x, y and z of two points
	info.mbHasSupports = false;
	if (GetPropertyValue(properties, 0x482cb46b, info.field_0xdc) && GetPropertyValue(properties, 0x482cb46c, info.field_0xe0)
		&& GetPropertyValue(properties, 0x482cb469, points))
	{
		info.field_0xe4[0] = reinterpret_cast<const cS3DVector3 &>(points[0]);
		info.field_0xe4[1] = reinterpret_cast<const cS3DVector3 &>(points[3]);
		if (GetPropertyValue(properties, 0x482cb46a, points))
		{
			info.field_0xfc[0] = reinterpret_cast<const cS3DVector3 &>(points[0]);
			info.field_0xfc[1] = reinterpret_cast<const cS3DVector3 &>(points[3]);
			if (GetPropertyValue(properties, 0x482cb46d, points))
			{
				info.field_0x114[0] = reinterpret_cast<const cS3DVector3 &>(points[0]);
				info.field_0x114[1] = reinterpret_cast<const cS3DVector3 &>(points[3]);
				info.field_0x12c[0] = cS3DVector3(info.field_0x114[0].x * -1.0f, info.field_0x114[0].y, info.field_0x114[0].z);
				info.field_0x12c[1] = cS3DVector3(info.field_0x114[1].x * -1.0f, info.field_0x114[1].y, info.field_0x114[1].z);
				if (GetPropertyValue(properties, 0x482cb46e, info.field_0x144))
					info.mbHasSupports = true;
			}
		}
	}
	exemplar->Release();
	exemplar = 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
