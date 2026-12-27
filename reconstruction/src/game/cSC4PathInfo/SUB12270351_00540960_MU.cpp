// flags: /O2 /G6
#include <hash_map>
#include <vector>

struct cS3DVector3_00540960
{
	float x, y, z;

	cS3DVector3_00540960() {}
	cS3DVector3_00540960(const cS3DVector3_00540960 &other) : x(other.x), y(other.y), z(other.z) {}
};

struct cSC4Path_00540960
{
	std::vector<cS3DVector3_00540960> points;
	int length;
	bool flag;
};

typedef std::hash_map<unsigned long, cSC4Path_00540960> tPathMap_00540960;

class cSC4PathInfo_00540960
{
public:
	cSC4Path_00540960 *AddPath(unsigned long key);

	void *vtbl;
	char pad_0x04[0x18];
	tPathMap_00540960 paths;          // +0x1c
};

#pragma code_seg(".text$00540960")
cSC4Path_00540960 *cSC4PathInfo_00540960::AddPath(unsigned long key)
{
	cSC4Path_00540960 *path = 0;
	cSC4Path_00540960 newPath;
	newPath.length = 0;
	newPath.flag = false;
	std::pair<tPathMap_00540960::iterator, bool> result;
	result = paths.insert(tPathMap_00540960::value_type(key, newPath));
	if (result.second)
	{
		tPathMap_00540960::iterator it = result.first;
		if (it != paths.end())
			path = &it->second;
	}
	return path;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
