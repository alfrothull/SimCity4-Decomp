// flags: /O2 /G6
#include <hash_map>
#include <vector>

struct cS3DVector3_00540A00
{
	float x, y, z;

	cS3DVector3_00540A00() {}
	cS3DVector3_00540A00(const cS3DVector3_00540A00 &other) : x(other.x), y(other.y), z(other.z) {}
};

// The game's vector resizes through a constant reference (0x004FC6B0).
template <class T>
class tResizableVector_00540A00 : public std::vector<T>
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

struct cSC4Path_00540A00
{
	tResizableVector_00540A00<cS3DVector3_00540A00> points;
	int length;
	bool flag;
};

typedef std::hash_map<unsigned long, cSC4Path_00540A00> tPathMap_00540A00;

class cSC4PathInfo_00540A00
{
public:
	bool AddPathPoint(const cS3DVector3_00540A00 &point, unsigned long key);

	void *vtbl;
	char pad_0x04[0x18];
	tPathMap_00540A00 paths;          // +0x1c
	unsigned char flags;     // +0x30
	bool usedKinds[16];      // +0x31
};

#pragma code_seg(".text$00540A00")
bool cSC4PathInfo_00540A00::AddPathPoint(const cS3DVector3_00540A00 &point, unsigned long key)
{
	cSC4Path_00540A00 newPath;
	std::pair<tPathMap_00540A00::iterator, bool> result;
	result = paths.insert(tPathMap_00540A00::value_type(key, newPath));
	if (result.second)
	{
		tPathMap_00540A00::iterator it = result.first;
		cSC4Path_00540A00 &path = it->second;
		path.length = 0;
		path.flag = false;
		path.points.resize(1, point);
		usedKinds[(key >> 24) & 0xf] = true;
		flags |= 2;
	}
	return result.second;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
