#include <string>
#include <vector>

// The game's STLport takes the fill value of resize by reference (0x5BE170 and 0x5ABD50 receive a pointer).
template <class T> struct cGameVector_005BE1E0 : std::vector<T>
{
	void resize(size_type count, const T &fill)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), fill);
	}
	void resize(size_type count);
};

// Element read by 0x5BE240: 0x5DA4F0 reads the first 8 bytes, 0x5811F0 the string.
struct tNamedPair_005BE1E0
{
	tNamedPair_005BE1E0() : first(0), second(0) {}
	int first;
	int second;
	std::string name;
};

struct tNamedRange_005BE1E0
{
	tNamedRange_005BE1E0() : id(0), first(0), last(-1) {}
	int id;
	std::string name;
	int first;
	int last;
};

#pragma code_seg(".text$005BE1E0")
template <> void cGameVector_005BE1E0<tNamedPair_005BE1E0>::resize(size_type count)
{
	resize(count, tNamedPair_005BE1E0());
}
#pragma code_seg()

#pragma code_seg(".text$005ABDC0")
template <> void cGameVector_005BE1E0<tNamedRange_005BE1E0>::resize(size_type count)
{
	resize(count, tNamedRange_005BE1E0());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
