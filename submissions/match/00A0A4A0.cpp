// flags: icl
// Gimex cmn\tgaread.cpp: reads the pixels of a TGA into the caller's buffer, top row first.
struct ARGB { unsigned char b, g, r, a; };
struct GINFO {
	int signature, size, version, framenum, width, height, bpp, originalbpp, startcolour, numcolours;
	ARGB colourtbl[256];
	int subtype, packed, quality, framesize, alphabits, redbits, greenbits, bluebits;
	int centerx, centery, defaultx, defaulty, numhotspots;
	char framename[512];
	char comment[1024];
	int hotspottbl[1024][2];
	float dpi, fps;
	int reserved[3];
};
struct GINSTANCE { int signature, size, frames, framenum; void *gstream; void *gref; };

#pragma pack(push, 1)
struct TGAHEADER {
	unsigned char idlength, cmaptype, imagetype;
	unsigned short cmapstart, cmaplength;
	unsigned char cmapdepth;
	short xorigin, yorigin;
	unsigned short width, height;
	unsigned char bpp, descriptor;
};
#pragma pack(pop)

#define SC4_ASSERT(c) typedef char sc4_assert_[(c) ? 1 : -1]
SC4_ASSERT(sizeof(TGAHEADER) == 0x12);

// TGAHEADER::descriptor
enum { TGA_RIGHTTOLEFT = 0x10, TGA_TOPDOWN = 0x20 };

extern "C" {
void *__stdcall Gimex_Alloc_90CD3D(int size);
bool __stdcall Gimex_Free_90CD4A(void *block);
int __stdcall Gimex_Read_90CD65(void *stream, void *dst, int size);
bool __stdcall Gimex_Seek_90CDB3(void *stream, __int64 offset);
void TGA_FlipRow_A09960(unsigned char *row, int width, int bpp);
int TGA_ReadRow_A0A600(void *stream, unsigned char *dst, unsigned char *rowbuf, const GINFO *info);
}
#pragma code_seg(".text$00A0A4A0")
// Position of the pixels in the file: they follow the header, the id text and the colour map.
__forceinline int TGA_PixelOffset(const TGAHEADER &header, int idlength, int cmapdepth, int cmaplength)
{
	int offset = sizeof(header) + idlength;
	if (header.cmaptype) {
		int cmapsize = (cmapdepth + 7) / 8;
		cmapsize *= cmaplength;
		offset += cmapsize;
	}
	return offset;
}

int __stdcall TGA_read_00A0A4A0(GINSTANCE *instance, const GINFO *info, unsigned char *dst, int rowbytes)
{
	TGAHEADER header;
	int stride = rowbytes;
	Gimex_Seek_90CDB3(instance->gstream, 0);
	int ok = Gimex_Read_90CD65(instance->gstream, &header, sizeof(header));
	if (ok) {
		int width = info->width;
		int height = info->height;
		int bpp = info->originalbpp;
		int idlength = header.idlength;
		int cmapdepth = header.cmapdepth;
		int cmaplength = header.cmaplength;
		unsigned char descriptor = header.descriptor;
		int offset = TGA_PixelOffset(header, idlength, cmapdepth, cmaplength);
		ok = Gimex_Seek_90CDB3(instance->gstream, offset);
		if (!(descriptor & TGA_TOPDOWN)) {
			// stored bottom row first
			dst += (height - 1) * stride;
			stride = -stride;
		}
		unsigned char *rowbuf = static_cast<unsigned char *>(Gimex_Alloc_90CD3D((((bpp + 7) & ~7) * width) >> 3));
		if (rowbuf) {
			for (int row = 0; row < height; row++) {
				if (!ok)
					break;
				ok = TGA_ReadRow_A0A600(instance->gstream, dst, rowbuf, info);
				if (descriptor & TGA_RIGHTTOLEFT)
					TGA_FlipRow_A09960(dst, width, info->bpp);
				dst += stride;
			}
			Gimex_Free_90CD4A(rowbuf);
		}
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
