// flags: o1
// cGZWinTextEdit_009BE96A::FindText: searches the text forwards or backwards; -1 when nothing is found.
#include <stddef.h>
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cIGZString.h"
#include "cGZWin.h"
#include "cIGZWinTextEdit.h"

template <int N> struct Idx_009BE96A {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx_009BE96A<N>) = 0; };
template <> struct Fill<1> { virtual void f(Idx_009BE96A<1>) = 0; };
template <class B, int N> struct IdxOn_009BE96A {};
template <class B, int N> struct FillOn_009BE96A : FillOn_009BE96A<B, N - 1> { virtual void f(IdxOn_009BE96A<B, N>) = 0; };
template <class B> struct FillOn_009BE96A<B, 0> : B {};

class cGZWinTextEdit_009BE96A : public cGZWin, public cIGZWinTextEdit
{
public:
	virtual bool InitializeMemberVariables_009BE96A(uint32_t id) = 0;   // slot 151, the first after cGZWin
	virtual void vfn_0x260_009BE96A() = 0;    // slot 152
	virtual void vfn_0x264_009BE96A() = 0;
	virtual void vfn_0x268_009BE96A() = 0;
	virtual bool vfn_0x26C_009BE96A(uint32_t reason) = 0;   // slot 155: 0 characters dropped, 1 text too long

	virtual uint32_t InsertText_009BE96A(const char *source, uint32_t length, uint32_t position);   // 0x009BF5B7

	uint32_t RemoveUnsupportedCharacters_009BE96A(cRZString &str);                                             // 0x009BF578
	uint32_t FixBadCharacterComposition_009BE96A(cRZString &str, const cRZString &before, uint32_t position);   // 0x009BE614
	void RebuildLines_009BE96A(uint32_t startLine);   // 0x009BF3E0
	uint32_t StripNewlines_009BE96A(char *str, uint32_t *length);   // 0x009BF335
	void EnsureFirstLine_009BE96A();                    // 0x009BE9ED
	void UpdateScrollbars_009BE96A(bool full);        // 0x009BDCD1
	void RefreshView_009BE96A();                      // 0x009BE945
	virtual uint32_t FindText(const char *needle, uint32_t length, uint32_t position, bool forward);   // 0x009BE96A

protected:
	cRZString text;                  // +0xDC
	uint8_t pad_0xF0[0x108 - 0xF0];
	std::vector<uint32_t> lines;     // +0x108
	uint32_t selLine;                // +0x114
	uint32_t selColumn;              // +0x118
	uint32_t selIndex;               // +0x11C
	uint32_t anchorLine;             // +0x120
	uint32_t anchorColumn;           // +0x124
	uint32_t editFlags;              // +0x128
	int32_t characterSet;            // +0x12C
	uint8_t pad_0x130[0x1D0 - 0x130];
	uint32_t maxLength;              // +0x1D0
};

#pragma code_seg(".text$009BE96A")
uint32_t cGZWinTextEdit_009BE96A::FindText(const char *needle, uint32_t length, uint32_t position, bool forward)
{
	if (forward)
	{
		uint32_t found = text.find(needle, position, length);
		return found < text.size() ? found : (uint32_t)-1;
	}
	uint32_t found = text.rfind(needle, position, length);
	return found < text.size() ? found : (uint32_t)-1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
