#include <string>
#include <vector>

// The game's STLport takes the fill value of resize by reference (as in matched 006B78B0).
template <class T> struct cGameVector_007E3550 : std::vector<T>
{
	void resize(size_type count, const T &fill)           // 0x007E3480
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
};

struct sNamedEntry_007E3550                                        // 32 bytes
{
	int id;
	std::string name, text;                               // +0x04
	int value;
};

class cNamedEntryList_007E3550                                     // TODO(layout): class name not known, the vector is its first member
{
public:
	void SetCount(unsigned int count);                    // 0x007E3550
private:
	cGameVector_007E3550<sNamedEntry_007E3550> mEntries;
};

#pragma code_seg(".text$007E3550")
void cNamedEntryList_007E3550::SetCount(unsigned int count)
{
	mEntries.resize(count, sNamedEntry_007E3550());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
