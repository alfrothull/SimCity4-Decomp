// flags: icl
// Gimex GIF reader: opens a GIF on a stream. Allocates the file record and its private decoder state, checks the
// six-byte signature and reads the screen descriptor. Returns 0 on failure.
#include <string.h>
typedef unsigned int u32;
typedef struct GifDPriv {
	u32 Flags; int f1; int BitsPerPixel, ClearCode, EOFCode, RunningCode, RunningBits, MaxCode1, LastCode, f9, StackPtr,
		CrntShiftState; u32 CrntShiftDWord; int PixelCount; void *File; unsigned CodeMasks[13];
	unsigned char Buf[256]; unsigned char Stack[4095]; unsigned char Suffix[4096]; unsigned Prefix[4096];
} GifDPriv;
typedef struct GifFile {
	int SWidth, SHeight, SColorRes, SBpp, SBg; int ImgLeft, ImgTop, ImgW, ImgH, ImgInterlace, ImgBpp; int Trans, i12, i13, i14;
	void *ColorMap; void *ImgColorMap; int i17; GifDPriv *Private;
} GifFile;
extern "C" {
void *__stdcall gen1_Alloc_90CD3D(int n);
unsigned char __stdcall gen1_Free_90CD4A(void *p);
int __stdcall gen1_Rd_90CD65(void *h, void *buf, int n);
}
int gen1_A07180(GifFile *f);
#pragma code_seg(".text$00A07000")
GifFile *gen2_A07000(void *h)
{
	char stamp[7];
	GifFile *f = (GifFile *)gen1_Alloc_90CD3D(sizeof(GifFile));
	if (f == 0) return 0;
	GifDPriv *p = (GifDPriv *)gen1_Alloc_90CD3D(sizeof(GifDPriv));
	if (p == 0) {
		gen1_Free_90CD4A(f);
		return 0;
	}
	f->Private = p;
	f->ImgColorMap = 0;
	f->ColorMap = 0;
	p->f1 = 0;
	p->File = h;
	p->Flags = 0;
	p->CodeMasks[0] = 0; p->CodeMasks[1] = 1; p->CodeMasks[2] = 3; p->CodeMasks[3] = 7;
	p->CodeMasks[4] = 0xf; p->CodeMasks[5] = 0x1f; p->CodeMasks[6] = 0x3f; p->CodeMasks[7] = 0x7f;
	p->CodeMasks[8] = 0xff; p->CodeMasks[9] = 0x1ff; p->CodeMasks[10] = 0x3ff; p->CodeMasks[11] = 0x7ff;
	p->CodeMasks[12] = 0xfff;
	if (gen1_Rd_90CD65(h, stamp, 6) == 0) {
		gen1_Free_90CD4A(p);
		gen1_Free_90CD4A(f);
		return 0;
	}
	stamp[6] = 0;
	if (strcmp("GIF87a", stamp) == 0 ? 0 : strcmp("GIF89a", stamp)) {
		gen1_Free_90CD4A(p);
		gen1_Free_90CD4A(f);
		return 0;
	}
	if (gen1_A07180(f) == 0) {
		gen1_Free_90CD4A(p);
		gen1_Free_90CD4A(f);
		return 0;
	}
	return f;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
