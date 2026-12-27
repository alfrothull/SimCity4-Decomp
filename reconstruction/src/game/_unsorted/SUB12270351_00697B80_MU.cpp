// Copies the first *count ids of the global id set to out; returns how many there are.
#include <hash_set>
typedef unsigned int uint32_t;

extern std::hash_set<uint32_t> DAT_00b48548_00697B80;

#pragma code_seg(".text$00697B80")
uint32_t __stdcall GetIds_00697B80(uint32_t *out, uint32_t *count)
{
	uint32_t total = DAT_00b48548_00697B80.size();
	if (*count > total)
		*count = total;
	if (out != 0 && *count != 0)
	{
		uint32_t i = 0;
		std::hash_set<uint32_t>::iterator it = DAT_00b48548_00697B80.begin();
		while (i < *count && it != DAT_00b48548_00697B80.end())
		{
			out[i] = *it;
			++it;
			++i;
		}
	}
	return total;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
