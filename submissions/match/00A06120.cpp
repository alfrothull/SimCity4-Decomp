// flags: icl
// gen1: Gimex GIF handler (giflib 2.x/3.x style EGif*/DGif* adapted to EA streams); structs reconstructed.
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
int __stdcall gen1_Wr_90CD8C(void *h, const void *buf, int n);
}
int gen1_A060B0(void *h);
int gen1_A06660(int v, void *h);
#pragma code_seg(".text$00A06120")
int gen1_A06120(GifFile *f, int w, int h, int res, int bg, int bpp, unsigned char *cmap)
{
	GifPriv *p = f->Private;
	unsigned char buf[3];
	int n, i;
	if ((p->Flags & 2) != 0) return 0;
	if ((p->Flags & 1) == 0) goto fail;
	f->SWidth = w;
	f->SHeight = h;
	f->SColorRes = res;
	f->SBpp = bpp;
	f->SBg = bg;
	if (cmap != 0) {
		n = (1 << bpp) * 3;
		f->ColorMap = gen1_Alloc_90CD3D(n);
		memcpy(f->ColorMap, cmap, n);
	}
	gen1_A06660(w, p->File);
	gen1_A06660(h, p->File);
	buf[0] = (cmap ? 0x80 : 0) | ((res - 1) << 4) | (bpp - 1);
	buf[1] = (unsigned char)bg;
	buf[2] = 0;
	gen1_Wr_90CD8C(p->File, buf, 3);
	if (cmap != 0) {
		for (i = 0; i < (1 << bpp); i++) {
			buf[0] = cmap[i * 3]; buf[1] = cmap[i * 3 + 1]; buf[2] = cmap[i * 3 + 2];
			if (gen1_Wr_90CD8C(p->File, buf, 3) == 0) return 0;
		}
	}
	if (gen1_A060B0(p->File) == 0) return 0;
	p->Flags |= 2;
	return 1;
fail:
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
