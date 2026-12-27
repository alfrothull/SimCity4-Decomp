// flags: o2
// MMX pxor register, register emitter; a register combined with itself reads nothing.
// Declarations as in SWJit_jit24.cpp (names inferred).
#include <deque>
#include <string.h>
typedef unsigned char u8_008EE900;
typedef unsigned int u32_008EE900;

struct sCell_008EE900 { u8_008EE900 v; sCell_008EE900 &operator=(const sCell_008EE900 &o) { v = o.v; return *this; } sCell_008EE900 &operator=(u8_008EE900 b) { v = b; return *this; } };
struct sInst_008EE900
{
	u32_008EE900 len;
	u32_008EE900 id;
	sCell_008EE900 code[16];
	u32_008EE900 x0, x1, x2, x3;
	void Reset() { len = 0; id++; }
};

class cAsm_008EE900
{
public:
	u32_008EE900 pad0, pad1;
	sInst_008EE900 cur;
	std::deque<sInst_008EE900> q;
	// the 18 integrated register, register emitters (SWJit_jit24.cpp) write this byte the same way
	// and stay byte-identical with this helper (name inferred)
	void PutModRM_008EE900(int reg, int rm) { Put(((reg - 8) << 3) + rm); }
	void Put(u8_008EE900 b) { sInst_008EE900 *c = &cur; c->code[c->len] = b; c->len++; }
	void Mmx0FEF_8EE900(int a, int b);  // 0x008EE900
};

#pragma code_seg(".text$008EE900")
void cAsm_008EE900::Mmx0FEF_8EE900(int a, int b)
{
	cur.Reset();
	Put(0xf);
	Put(0xef);
	PutModRM_008EE900(a, b);
	cur.x0 = 0;
	cur.x3 = 1;
	u32_008EE900 &rd = cur.x1;
	u32_008EE900 &wr = cur.x2;
	if (b == a)
	{
		rd = 0;
		wr = 0x100 << a;
		q.push_back(cur);
	}
	else
	{
		rd = (0x100 << b) | (0x100 << a);
		wr = 0x100 << a;
		q.push_back(cur);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
