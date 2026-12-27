// flags: icl
struct HEnt { unsigned char code; signed char len; };
extern HEnt g_mbIncrement[33];	// codes for increments 1..33
extern unsigned g_bitpos;	// bits already in g_acc (0..7)
extern int g_acc;		// bits of the byte being built
extern int g_idx;		// next byte of g_buf
extern unsigned char *g_buf;	// output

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

// Writes a macroblock address increment: an 11-bit escape for every 33 above 33, then the code of the rest.
#pragma code_seg(".text$00A3DCA0")
void lib_A3DCA0(int increment)
{
	while (increment > 33) {
		putbits(8, 11);
		increment -= 33;
	}
	putbits(g_mbIncrement[increment - 1].code, g_mbIncrement[increment - 1].len);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
