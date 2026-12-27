// flags: icl
struct HCode { unsigned short code; signed char len; char pad; };
extern int g_bitpos;
extern int g_acc;
extern int g_idx;
extern unsigned char *g_buf;
extern "C" int printf(const char *, ...);
__forceinline void putbits(int code, int len)
{
	unsigned mask = 1 << (len - 1);
	int i;
	for (i = 0; i < len; i++) {
		g_acc *= 2;
		if (code & mask)
			g_acc |= 1;
		mask >>= 1;
		if (++g_bitpos == 8) {
			g_buf[g_idx++] = (unsigned char)g_acc;
			g_bitpos = 0;
		}
	}
}
#pragma code_seg(".text$00A3D140")
void lib_A3D140(HCode *tab, int v)
{
	int a = v < 0 ? -v : v;
	int n;
	if (a > 255) {
		printf("warning:: DC value out of range (%d)\n", v);
		a = 255;
	}
	n = 0;
	if (a) {
		do {
			a >>= 1;
			n++;
		} while (a);
	}
	putbits(tab[n].code, tab[n].len);
	if (n) {
		v = v < 0 ? v + (1 << n) - 1 : v;
		putbits(v, n);
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A3D140
