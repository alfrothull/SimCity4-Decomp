#define SC4_MODEL_RZSTRING_INLINE_CTOR
// codegen-only: the novtable form of cRZString (tested without it: 508 B)
#define SC4_MODEL_RZSTRING_NV
#include <string>
#include "models/RZString.h"
#include "cIGZWinGrid.h"

// the breakpoint list box (+0x130 of the window)
// walks the lines of a script: Next_008B2C80() advances start past the previous line and measures the next one
struct cLuaScriptLineReader_008B2C80
{
	// 0x008AEB10 (not byte-verified here): the compiler has to see that it leaves the reader_008B2C80 alone
	bool Next_008B2C80(const cRZString *text, uint32_t *start, uint32_t *length)
	{
		*start += *length;
		if (*start < text->size())
		{
			const char *p = text->data() + *start;
			const char *end = text->data() + text->size();
			const char *line = p;
			while (p < end && *p != '\r' && *p != '\n')
				++p;
			if (p < end)
			{
				++p;
				if (p < end && p[-1] != *p && (*p == '\r' || *p == '\n'))
					++p;
			}
			*length = p - line;
		}
		else
			*length = 0;
		return *length > 0;
	}
	cLuaScriptLineReader_008B2C80(const cRZString *source) : text(source), start(0), length(0) {}
	bool ReadLine(std::string &line)
	{
		if (text && Next_008B2C80(text, &start, &length))
		{
			line.assign(*text, start, length);
			return true;
		}
		return false;
	}
	const cRZString *text;
	uint32_t start;
	uint32_t length;
};

// cGZWinLuaScriptView (Mac name)
class cDbgWinX_008B2C80
{
public:
	void Fn8B2C80(cIGZWinGrid *grid, cRZString *script);   // ReadScriptDataIntoGrid
};

#pragma code_seg(".text$008B2C80")
void cDbgWinX_008B2C80::Fn8B2C80(cIGZWinGrid *grid, cRZString *script)
{
	grid->ClearAllCells();
	if (!script->empty())
	{
		cLuaScriptLineReader_008B2C80 reader_008B2C80(script);
		cRZString line;
		int row = 0;
		cRZString number;
		while (reader_008B2C80.ReadLine(line))
		{
			while (line.find_first_of("\r\n") != std::string::npos)
				line.resize(line.size() - 1);
			if (line.size() != 0)
				grid->SetCellTextValue(2, row, line.data(), line.size(), 1, 0);
			number.Sprintf("%u", row + 1);
			grid->SetCellTextValue(0, row, number.data(), number.size(), 1, 0);
			row++;
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
