// flags: o2
typedef unsigned int uint32_t;

namespace nSGLDX7
{
// Counts the elements of each type and packs the counts into a vertex format word (top bit = packed).
#pragma code_seg(".text$008D02C0")
uint32_t GDMakeVertexFormat(uint32_t count, const uint32_t *types)
{
	uint32_t counts[10];
	for (uint32_t type = 0; type < 10; type++)
		counts[type] = 0;
	for (uint32_t i = 0; i < count; i++)
		counts[types[i]]++;
	// the format is built in place, on top of the last count
	uint32_t &format = counts[9];
	format <<= 4;
	format |= counts[8];
	format <<= 4;
	format |= counts[7];
	format <<= 4;
	format |= counts[6];
	format <<= 2;
	format |= counts[5];
	format <<= 1;
	format |= counts[4];
	format <<= 1;
	format |= counts[3];
	format <<= 1;
	format |= counts[2];
	format <<= 3;
	format |= counts[1];
	format <<= 2;
	format |= counts[0];
	return format | 0x80000000;
}
#pragma code_seg()
}
// submitted: alfrothull; model claude-opus-5-6
