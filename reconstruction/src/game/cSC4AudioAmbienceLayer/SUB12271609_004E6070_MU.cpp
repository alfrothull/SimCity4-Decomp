// cSC4AudioAmbienceLayer_004E6070::_GetEquallyDistributedPositions (004E6070, name from the Mac symbols; called by the matched 004E6340):
// returns all positions when there are at most nine, otherwise the first one found in each cell of a 3 x 3 grid.
#include <list>
#include <algorithm>
#include "cS3DVector3.h"

typedef std::list<cS3DVector3> PositionList_004E6070;
void RZFillDwords_004E6070(void *dest, unsigned value, unsigned count);   // 0x00910003
template <class T> struct SC4Rect_004E6070 { T left, top, right, bottom; };
class cSC4AudioAmbienceLayer_004E6070
{
public:
	virtual bool QueryInterface(unsigned long id, void **object);
	void _GetEquallyDistributedPositions(PositionList_004E6070 *list, unsigned int count, cS3DVector3 *out, int *outCount);
private:
	char pad_0x04[0xc];
	SC4Rect_004E6070<float> mArea;                                  // +0x10, copied from the argument of BeginUpdate (0x004E4CE0)
};
#pragma code_seg(".text$004E6070")
void cSC4AudioAmbienceLayer_004E6070::_GetEquallyDistributedPositions(PositionList_004E6070 *list, unsigned int count, cS3DVector3 *out, int *outCount)
{
	PositionList_004E6070::iterator it = list->begin();
	PositionList_004E6070::iterator end = list->end();
	if (count <= 9)
	{
		*outCount = 0;
		for (; it != end; ++it)
			out[(*outCount)++] = *it;
	}
	else
	{
		int grid[9];
		RZFillDwords_004E6070(grid, 0, 9);
		int width = (int)((mArea.right - mArea.left) * 0.33333334f);
		int height = (int)((mArea.bottom - mArea.top) * 0.33333334f);
		*outCount = 0;
		for (; it != end; ++it)
		{
			int x = (int)(((*it).x - mArea.left) / width);
			int z = (int)(((*it).z - mArea.top) / height);
			x = std::max(x, 0);
			z = std::max(z, 0);
			x = std::min(x, 2);
			z = std::min(z, 2);
			// the binary has both minimums and the index in registers before it reads the grid; with the index written
			// inside the brackets the minimums are read later (28 rows)
			int index = x + z * 3;
			if (grid[index]++ == 0)
				out[(*outCount)++] = *it;
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
