// flags: icl
extern unsigned g_bitpos;
extern int g_acc;
extern int g_idx;
extern unsigned char *g_buf;
extern float g_block[6][8][8];
extern int g_blkout[6][64];
extern unsigned char g_qtab[64];
void lib_A3DF80(int pictureType, int macroblockType);  // writes the code of the type
void lib_A3DCA0(int increment);
void lib_A3BA50(float *in, int *out);
void lib_A3D080(int *in, int *out, int shift, unsigned char *table, int scale);
void lib_A3D2D0(int *block, int index);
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
#pragma code_seg(".text$00A3E120")
// Writes one macroblock: its type, followed by the quantiser scale for the first one of a picture and by the address increment 1 for
// the others, then its six blocks.
void lib_A3E120(int first, int scale)
{
	int i;

	if (first) {
		lib_A3DF80(1, 17);
		putbits(scale, 5);
	} else {
		lib_A3DF80(1, 1);
		lib_A3DCA0(1);
	}
	for (i = 0; i < 6; i++) {
		lib_A3BA50(g_block[i][0], g_blkout[i]);
		lib_A3D080(g_blkout[i], g_blkout[i], 0, g_qtab, scale * 2);
		lib_A3D2D0(g_blkout[i], i);
	}
}
// submitted: alfrothull; model claude-opus-5-6
