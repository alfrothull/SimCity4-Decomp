// flags: icl
struct HCode { unsigned short code; signed char len; char pad; };	// DC table, indexed by the size category
extern unsigned g_bitpos;	// bits already in g_acc (0..7)
extern int g_acc;		// bits of the byte being built
extern int g_idx;		// next byte of g_buf
extern unsigned char *g_buf;	// output
extern "C" int printf(const char *, ...);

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

// Writes a DC difference: the table code of its size in bits, then its low bits (a negative one is stored with 1 subtracted).
#pragma code_seg(".text$00A3D140")
void lib_A3D140(HCode *tab, int diff)
{
	int magnitude = diff < 0 ? -diff : diff;
	int size;

	if (magnitude > 255) {
		printf("warning:: DC value out of range (%d)\n", diff);
		magnitude = 255;
	}
	for (size = 0; magnitude; size++)
		magnitude >>= 1;
	putbits(tab[size].code, tab[size].len);
	if (size)
		putbits(diff >= 0 ? diff : diff + (1 << size) - 1, size);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
