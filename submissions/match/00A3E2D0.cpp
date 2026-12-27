// flags: icl
extern unsigned g_bitpos;	// bits already in g_acc (0..7)
extern int g_acc;		// bits of the byte being built
extern int g_idx;		// next byte of g_buf
extern unsigned char *g_buf;	// output
extern int g_dcPredY;		// previous DC value of the four luminance blocks
extern int g_dcPredC[2];	// the same for Cb and Cr
extern int g_dctReady;		// the DCT constants are computed

struct PictureHeader {
	unsigned short magic;		// 'GM'
	unsigned char mbWidth;		// in macroblocks of 16 pixels
	unsigned char mbHeight;
	unsigned size : 20;		// of the whole picture with this header, in bytes
	unsigned alphaMode : 2;		// 0: 8 bits per pixel, 1: 4 bits
	unsigned quant : 5;
	unsigned hasAlpha : 5;
};

void lib_A3E040();
void lib_A3CC60(const unsigned *src, int pitch, int block, int chromaRow, int chromaCol);
void lib_A3E120(int first, int quant);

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

__forceinline void initbits(unsigned char *dst)
{
	g_buf = dst;
	g_acc = 0;
	g_idx = 0;
	g_bitpos = 0;
}

__forceinline int bitcount()	// bits written so far
{
	return g_idx * 8 + g_bitpos;
}

// Computes the constants and the scale table of the forward DCT, once.
__forceinline void initDct()
{
	lib_A3E040();
	g_dctReady = 1;
}

// Compresses a 32-bit picture (EA's intra-frame DCT codec) and returns the size in bytes.
// The width and height are rounded up to whole macroblocks, which are coded column by column. The rows of a
// macroblock are read width pixels apart (the rounded width), but the macroblocks and the alpha rows by stride.
#pragma code_seg(".text$00A3E2D0")
int lib_A3E2D0(const unsigned *src, unsigned char *dst, int width, int height, int stride /* bytes */, int hasAlpha,
	int quant, int alphaMode)
{
	int first;	// the next macroblock is the first one: it carries the quantiser
	int x, y, n;
	PictureHeader *header;
	if (!g_dctReady)
		initDct();
	width = (width + 15) & ~15;
	height = (height + 15) & ~15;
	initbits(dst);
	putbits(0, 32);		// room for the header
	putbits(0, 32);
	g_dcPredY = g_dcPredC[0] = g_dcPredC[1] = 0;
	first = 1;
	for (x = 0; x < width; x += 16) {
		for (y = 0; y < height; y += 16) {
			const unsigned *p = src + (stride >> 2) * y + x;
			lib_A3CC60(p, width, 0, 0, 0);
			lib_A3CC60(p + 8, width, 1, 0, 4);
			lib_A3CC60(p + width * 8, width, 2, 4, 0);
			lib_A3CC60(p + width * 8 + 8, width, 3, 4, 4);
			lib_A3E120(first, quant);
			first = 0;
		}
	}
	if (g_bitpos)		// end code, byte aligned
		putbits(0, 8 - g_bitpos);
	putbits(0x134, 32);
	for (n = bitcount() / 8; n & 15; n++)	// 16-byte aligned alpha plane
		putbits(0, 8);
	if (hasAlpha & 1) {
		for (y = 0; y < height; y++) {
			const unsigned char *row = (const unsigned char *)(src + (stride >> 2) * y);
			for (x = 0; x < width; x++) {
				if (alphaMode == 0)
					putbits(row[x * 4 + 3], 8);
				else if (alphaMode == 1)
					putbits((unsigned)row[x * 4 + 3] >> 4, 4);
			}
		}
	}
	putbits(0, 32);
	putbits(0, 32);
	putbits(0, 32);
	putbits(0, 32);
	n = (bitcount() + 7) / 8;
	header = (PictureHeader *)dst;
	header->magic = 'MG';
	header->size = n;
	header->hasAlpha = hasAlpha;
	header->alphaMode = alphaMode;
	header->quant = quant;
	header->mbWidth = width >> 4;
	header->mbHeight = height >> 4;
	return n;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
