#include <vector>
#include "cRZString.h"
#include "cS3DVector2.h"

float ParseFloat_005965B0(const cRZString &argument);   // 0x0067BBA0

typedef std::vector<cRZString> tArgumentList_005965B0;
typedef std::vector<unsigned int> tIndexList_005965B0;

// Reads an option with one or two values: a single value is both ends of the range.
#pragma code_seg(".text$005965B0")
cS3DVector2 __cdecl ParseRange_005965B0(const tArgumentList_005965B0 &arguments, const tIndexList_005965B0 &indices)
{
	cS3DVector2 range;
	range.x = ParseFloat_005965B0(arguments[indices[0]]);
	if (indices.size() > 1)
		range.y = ParseFloat_005965B0(arguments[indices[1]]);
	else
		range.y = range.x;
	return range;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
