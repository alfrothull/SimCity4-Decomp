// cSC4PathInfoFactory: reads the paths and stops of a network tile from its text resource.
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include <hash_map>
#include <vector>
#include <math.h>
#include "cRZString.h"
#include "cIGZLanguageManager.h"
#include "cIGZLanguageUtility.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZPersistResource.h"

bool operator!=(const cRZString &a, const cRZString &b);   // 0x00454BB0
double RZStringToDouble(const char *text);                 // 0x00910991
int RZStringToInt(const char *text);                       // 0x0090FE93
extern const char *kPathFileHeader;                        // 0x00B09FE0
extern float kInvalidPosition;                           // 0x00B228C4

struct cS3DVector3
{
	float x, y, z;
};

cIGZLanguageManager *RZGetLanguageManager();                                      // 0x00913D7A

class cISC4PathInfo
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void SetUseElevationFlag(bool on);   // +0x44
};

// The game's vector resizes through a constant reference (0x004FC6B0).
template <class T>
class tResizableVector : public std::vector<T>
{
public:
	void resize(size_type count, const T &fill)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
};

// One path of a tile: its points, its length and the edge it leads to.
struct cSC4Path
{
	tResizableVector<cS3DVector3> points;   // reserve 0x0053DC50, push_back 0x0050DA30
	float length;                           // +0x0c
	char direction;                         // +0x10
};
typedef std::hash_map<unsigned long, cSC4Path> tPathMap;

class cSC4PathInfo : public cISC4PathInfo, public cIGZPersistResource
{
public:
	bool AddPathPoint(const cS3DVector3 &point, unsigned long key);                                               // 0x00540A00
	cSC4Path *AddPath(uint32_t type, uint8_t from, uint8_t to, uint8_t id);                                        // 0x00542880
	void AddStop(const cS3DVector3 *position, uint32_t type, uint8_t from, uint8_t to, uint8_t id, bool flipped);   // 0x005428B0
	void Finish();                                                                                              // 0x005423D0

	char pad_0x08[0x14];
	tPathMap paths;          // +0x1c
	unsigned char flags;     // +0x30
	bool usedKinds[16];      // +0x31
};

class cSC4PathInfoFactory
{
public:
	bool ReadString(cIGZPersistDBSerialRecord &record, cRZString *line, int *bytesLeft);      // 0x0053DEB0
	bool ReadUint(cIGZPersistDBSerialRecord &record, uint32_t *value, int *bytesLeft);        // 0x0053F8A0
	bool ReadVector3(cIGZPersistDBSerialRecord &record, cS3DVector3 *vector, int *bytesLeft); // 0x00540610
	bool SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record);
};

// Visible, as in the original translation unit, so cl knows that "value" does not escape.
#pragma code_seg(".text$0053F8A0")
bool cSC4PathInfoFactory::ReadUint(cIGZPersistDBSerialRecord &record, uint32_t *value, int *bytesLeft)
{
	cRZString line;
	*value = 0;
	bool read = ReadString(record, &line, bytesLeft);
	if (read)
		*value = RZStringToInt(line.ToChar());
	return read;
}
#pragma code_seg()

// The bodies below are visible, as in the original translation unit, so cl knows that the
// address of "point" does not escape.
inline bool cSC4PathInfoFactory::ReadVector3(cIGZPersistDBSerialRecord &record, cS3DVector3 *vector, int *bytesLeft)
{
	cRZString line;
	cRZString token;
	vector->x = 0.0f;
	vector->y = 0.0f;
	vector->z = 0.0f;
	bool read = ReadString(record, &line, bytesLeft);
	if (read)
	{
		token = line.SplitToken(",");
		vector->x = (float)RZStringToDouble(token.ToChar());
		token = line.SplitToken(",");
		vector->z = (float)-RZStringToDouble(token.ToChar());
		vector->y = (float)RZStringToDouble(line.ToChar());
	}
	return read;
}

inline bool cSC4PathInfo::AddPathPoint(const cS3DVector3 &point, unsigned long key)
{
	cSC4Path newPath;
	std::pair<tPathMap::iterator, bool> result;
	result = paths.insert(tPathMap::value_type(key, newPath));
	if (result.second)
	{
		tPathMap::iterator it = result.first;
		cSC4Path &path = it->second;
		path.length = 0;
		path.direction = 0;
		path.points.resize(1, point);
		usedKinds[(key >> 24) & 0xf] = true;
		flags |= 2;
	}
	return result.second;
}

inline void cSC4PathInfo::AddStop(const cS3DVector3 *position, uint32_t type, uint8_t from, uint8_t to, uint8_t id, bool flipped)
{
	uint32_t key = (flipped ? 2 : 1) << 4 | type;
	key = key << 8 | id;
	key = key << 8 | from;
	key = key << 8 | to;
	AddPathPoint(*position, key);
}

#pragma code_seg(".text$00542900")
bool cSC4PathInfoFactory::SerialRead(cIGZPersistResource &resource, cIGZPersistDBSerialRecord &record)
{
	if (resource.GetType() == 0x296678f7)
	{
		cSC4PathInfo &info = static_cast<cSC4PathInfo &>(resource);
		cRZString line;
		int bytesLeft = record.GetSize();
		uint32_t pathCount = 0;
		uint32_t stopCount = 0;
		uint32_t hasFlag = 0;
		cS3DVector3 point;
		point.x = kInvalidPosition;
		point.y = kInvalidPosition;
		point.z = kInvalidPosition;
		cS3DVector3 previous = point;
		bool rightHandDrive = true;
		cIGZLanguageUtility *languageUtility = RZGetLanguageManager()->GetLanguageUtility(0);
		if (languageUtility)
			rightHandDrive = languageUtility->GetLanguageRoadDrivingSide() == 1;
		if (!ReadString(record, &line, &bytesLeft) || line != cRZString(kPathFileHeader))
			return false;
		if (!ReadString(record, &line, &bytesLeft))
			return false;
		float version = (float)RZStringToDouble(line.ToChar());
		if (!ReadUint(record, &pathCount, &bytesLeft) || pathCount > 1000)
			return false;
		if (version >= 1.1f)
		{
			if (!ReadUint(record, &stopCount, &bytesLeft) || stopCount > 1000)
				return false;
		}
		if (!ReadUint(record, &hasFlag, &bytesLeft))
			return false;
		info.SetUseElevationFlag(hasFlag != 0);
		for (uint32_t i = 0; i < pathCount; ++i)
		{
			uint32_t type;
			if (!ReadUint(record, &type, &bytesLeft) || type == 0 || type >= 8)
				return false;
			uint32_t id;
			if (!ReadUint(record, &id, &bytesLeft))
				return false;
			uint32_t from;
			if (!ReadUint(record, &from, &bytesLeft) || (from > 3 && from != 0xff))
				return false;
			uint32_t to;
			if (!ReadUint(record, &to, &bytesLeft) || (to > 3 && to != 0xff))
				return false;
			uint32_t direction = 0;
			if (version >= 1.2f)
			{
				if (!ReadUint(record, &direction, &bytesLeft))
					return false;
			}
			uint32_t count;
			if (!ReadUint(record, &count, &bytesLeft) || count == 0)
				return false;
			cSC4Path *path = info.AddPath(type, from, to, id);
			if (!path)
				return false;
			path->points.reserve(count);
			for (uint32_t j = 0; j < count; ++j)
			{
				if (!ReadVector3(record, &point, &bytesLeft))
					return false;
				if (j > 0)
				{
					float dx = point.x - previous.x;
					float dy = point.y - previous.y;
					float dz = point.z - previous.z;
					float distance = (float)sqrt(dz * dz + dy * dy + dx * dx);
					if (distance > 1e-05f)
					{
						path->points.push_back(point);
						path->length += distance;
					}
				}
				else
				{
					path->points.push_back(point);
				}
				path->direction = (char)direction;
				previous = point;
			}
		}
		for (uint32_t k = 0; k < stopCount; ++k)
		{
			uint32_t kind = 1;
			if (!ReadUint(record, &kind, &bytesLeft) || (kind != 1 && kind != 2))
				return false;
			uint32_t type;
			if (!ReadUint(record, &type, &bytesLeft) || type == 0 || type >= 8)
				return false;
			uint32_t id;
			if (!ReadUint(record, &id, &bytesLeft))
				return false;
			uint32_t from;
			if (!ReadUint(record, &from, &bytesLeft) || (from > 3 && from != 0xff))
				return false;
			uint32_t to;
			if (!ReadUint(record, &to, &bytesLeft) || (to > 3 && to != 0xff))
				return false;
			if (!ReadVector3(record, &point, &bytesLeft))
				return false;
			bool onLeft = kind != 2;   // kept: the original compares two bytes (cmp dl, al); the expression in place compares ints
			info.AddStop(&point, type, from, to, id, onLeft != rightHandDrive);
		}
		info.Finish();
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSC4PathInfoFactory/GM399_0053F8A0_M.cpp
// merge-vas: 00542900
