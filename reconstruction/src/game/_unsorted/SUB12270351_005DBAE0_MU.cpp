// reads a table of flags: the outer and the inner count, then one bool per entry
#include <vector>
#include "cIGZIStream.h"
typedef std::vector<bool> FlagRow_005DBAE0;
// the game's vector takes the fill value by const reference , the build's STLport by value
class FlagTable_005DBAE0 : public std::vector<FlagRow_005DBAE0>
{
public:
	// 0x005DB940, visible body (as in the integrated source)
	void resize(unsigned int count, const FlagRow_005DBAE0 &value = FlagRow_005DBAE0())
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};
#pragma code_seg(".text$005DBAE0")
cIGZIStream &operator>>(cIGZIStream &stream, FlagTable_005DBAE0 &table)
{
	unsigned int columnCount, rowCount;
	stream.GetUint32(columnCount);
	stream.GetUint32(rowCount);
	if (columnCount < 1000000 && rowCount < 1000000)
	{
		table.resize(columnCount);
		for (unsigned int column = 0; column < columnCount; ++column)
		{
			table[column].resize(rowCount);
			for (unsigned int row = 0; row < rowCount; ++row)
			{
				bool value;
				stream.GetUint8(reinterpret_cast<unsigned char &>(value));
				table[column][row] = value;
			}
		}
	}
	return stream;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
