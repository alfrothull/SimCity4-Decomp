// flags: icl
struct HCode { unsigned short code; signed char len; char pad; };	// DC tables, indexed by the size category
struct HEnt { unsigned char code; signed char len; };			// code for the last bits of len; len 0 = no code

extern "C" int printf(const char *, ...);
extern unsigned g_bitpos;	// bits already in g_acc (0..7)
extern int g_acc;		// bits of the byte being built
extern int g_idx;		// next byte of g_buf
extern unsigned char *g_buf;	// output
extern int g_dcPredY;			// previous DC value of the four luminance blocks
extern int g_dcPredC[2];		// the same for Cb and Cr
extern HCode g_dcTabY[12];
extern HCode g_dcTabC[12];
extern unsigned char g_scan[64];	// zigzag order
extern HEnt g_acTabLowRun[2][40];	// runs 0..1, levels 1..40
extern HEnt g_acTabHighRun[30][5];	// runs 2..31, levels 1..5
void lib_A3D140(HCode *tab, int diff);

// Appends the low len bits of code to the output, highest bit first.
__forceinline void putbits(int code, int len)
{
	unsigned mask = 1 << (len - 1);
	int i;
	for (i = 0; i < len; i++) {
		g_acc *= 2;
		if (code & mask)
			g_acc |= 1;
		mask >>= 1;
		g_bitpos++;
		if (g_bitpos == 8) {
			g_buf[g_idx++] = (unsigned char)g_acc;
			g_bitpos = 0;
		}
	}
}

// Writes one run/level pair: a table code and the sign, or an escape (6-bit code, 6-bit run, 8- or 16-bit level).
__forceinline void putAC(int run, int signedLevel)
{
	int level = signedLevel < 0 ? -signedLevel : signedLevel;
	const HEnt *entry;
	int len = 0;
	if (run < 0 || run > 63 || level == 0 || level > 255) {
		printf("warning:: AC value out of range (run=%d, signed_level=%d)\n", run, signedLevel);
		level = 255;
	}
	if (run < 2 && level < 41) {
		entry = &g_acTabLowRun[run][level - 1];
		len = entry->len;
	} else if (run < 32 && level < 6) {
		entry = &g_acTabHighRun[run - 2][level - 1];
		len = entry->len;
	}
	if (len) {
		putbits(entry->code, len);
		putbits(signedLevel < 0, 1);
	} else {
		putbits(1, 6);
		putbits(run, 6);
		if (signedLevel > 127)
			putbits(0, 8);
		else if (signedLevel < -127)
			putbits(128, 8);
		putbits(signedLevel, 8);
	}
}

// Entropy-codes one quantised 8x8 block of an intra macroblock: DC difference, AC run/level pairs, end of block.
// comp: 0..3 luminance, 4 Cb, 5 Cr.
#pragma code_seg(".text$00A3D2D0")
void lib_A3D2D0(int *blk, int comp)
{
	int run = 0;
	int i;
	int dc = blk[0];
	if (comp <= 3) {
		int diff = dc - g_dcPredY;
		g_dcPredY = dc;
		lib_A3D140(g_dcTabY, diff);
	} else {
		int diff = dc - g_dcPredC[comp & 1];
		g_dcPredC[comp & 1] = dc;
		lib_A3D140(g_dcTabC, diff);
	}
	for (i = 1; i < 64; i++) {
		int level = blk[g_scan[i]];
		if (level) {
			putAC(run, level);
			run = 0;
		} else {
			run++;
		}
	}
	putbits(2, 2);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
