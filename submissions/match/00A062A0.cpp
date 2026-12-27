// flags: icl
// Gimex GIF writer: starts one image. Stores the image rectangle and colour map in the file record, writes the
// image descriptor and its local colour map, then starts the compressor.
#include <string.h>
typedef unsigned int u32;
typedef struct GifPriv {
	u32 Flags; int f1; int BitsPerPixel, ClearCode, EOFCode, RunningCode, RunningBits, MaxCode1, CrntCode,
		CrntShiftState; u32 CrntShiftDWord; int PixelCount; void *File; unsigned char Buf[256];
	void *Hash; unsigned char CodeMask[9]; char pad2[3];
} GifPriv;
typedef struct GifFile {
	int SWidth, SHeight, SColorRes, SBpp, SBg; int ImgLeft, ImgTop, ImgW, ImgH, ImgInterlace, ImgBpp; int i11, i12, i13, i14;
	void *ColorMap; void *ImgColorMap; int i17; GifPriv *Private;
} GifFile;
extern "C" {
void *__stdcall gen1_Alloc_90CD3D(int n);
unsigned char __stdcall gen1_Free_90CD4A(void *p);
int __stdcall gen1_Wr_90CD8C(void *h, const void *buf, int n);
}
int gen1_A06660(int v, void *h);
int gen1_A066F0(GifFile *f);
#pragma code_seg(".text$00A062A0")
int gen1_A062A0(GifFile *f, int left, int top, int width, int height, int interlace, int bpp, unsigned char *cmap)
{
	GifPriv *p = f->Private;
	unsigned char buf[3];
	int n, i;
	if ((p->Flags & 4) != 0 && p->PixelCount > 0) return 0;
	if ((p->Flags & 1) == 0) goto fail;
	f->ImgLeft = left < 0 ? 0 : left;
	f->ImgTop = top < 0 ? 0 : top;
	f->ImgW = width;
	f->ImgH = height;
	f->ImgBpp = bpp;
	f->ImgInterlace = interlace;
	if (cmap != 0) {
		n = (1 << bpp) * 3;
		if (f->ImgColorMap != 0) gen1_Free_90CD4A(f->ImgColorMap);
		f->ImgColorMap = gen1_Alloc_90CD3D(n);
		memcpy(f->ImgColorMap, cmap, n);
	}
	buf[0] = 0x2c;
	gen1_Wr_90CD8C(p->File, buf, 1);
	gen1_A06660(left, p->File);
	gen1_A06660(top, p->File);
	gen1_A06660(width, p->File);
	gen1_A06660(height, p->File);
	buf[0] = (cmap ? 0x80 : 0) | (interlace ? 0x40 : 0) | (bpp - 1);
	gen1_Wr_90CD8C(p->File, buf, 1);
	if (cmap != 0) {
		for (i = 0; i < (1 << bpp); i++) {
			buf[0] = cmap[i * 3]; buf[1] = cmap[i * 3 + 1]; buf[2] = cmap[i * 3 + 2];
			if (gen1_Wr_90CD8C(p->File, buf, 3) == 0) return 0;
		}
	}
	if (f->ColorMap == 0 && f->ImgColorMap == 0) return 0;
	p->Flags |= 4;
	p->PixelCount = width * height;
	gen1_A066F0(f);
	return 1;
fail:
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
