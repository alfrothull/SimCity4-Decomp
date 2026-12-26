// flags: icl
// Gimex cmn\tgaread.cpp: builds the frame info of a TGA from its file header and colour map.
#include <string.h>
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

#define GMAKEID(a, b, c, d) (((int)(a) << 24) | ((int)(b) << 16) | ((int)(c) << 8) | (int)(d))
enum { GIMEX_VERSION = 345 };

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

#define SC4_ASSERT(name, c) typedef char sc4_assert_##name[(c) ? 1 : -1]
SC4_ASSERT(header, sizeof(TGAHEADER) == 0x12);
SC4_ASSERT(info, sizeof(GINFO) == 0x2a70);

// TGAHEADER::imagetype: the low three bits, and the run-length flag
enum { TGA_MAPPED = 1, TGA_GREY = 3, TGA_TYPEMASK = 7, TGA_RLE = 8 };
// TGAHEADER::descriptor
enum { TGA_ALPHAMASK = 0x0f, TGA_RIGHTTOLEFT = 0x10, TGA_TOPDOWN = 0x20 };

extern "C" {
void *__stdcall Gimex_Alloc_90CD3D(int size);
bool __stdcall Gimex_Free_90CD4A(void *block);
int __stdcall Gimex_Read_90CD65(void *stream, void *dst, int size);
bool __stdcall Gimex_Seek_90CDB3(void *stream, __int64 offset);
__int64 __stdcall Gimex_Length_90CDCC(void *stream);
}
#pragma code_seg(".text$00A09D80")
GINFO *__stdcall TGA_info_00A09D80(GINSTANCE *instance, int framenum)
{
	GINFO *info = 0;
	int i;
	TGAHEADER header;
	union {
		unsigned char bytes[256 * 4];
		unsigned short words[256 * 2];
	} palette;

	Gimex_Seek_90CDB3(instance->gstream, 0);
	int framesize = static_cast<int>(Gimex_Length_90CDCC(instance->gstream));
	int ok = Gimex_Read_90CD65(instance->gstream, &header, sizeof(header));
	if (ok) {
		int width = header.width;
		int height = header.height;
		int bpp = header.bpp;
		unsigned char imagetype = header.imagetype;
		int packed;
		if (imagetype & TGA_RLE)
			packed = 1;
		else
			packed = 0;
		int cmapstart = header.cmapstart;
		int cmaplength = header.cmaplength;
		unsigned char cmapdepth = header.cmapdepth;
		int idlength = header.idlength;
		unsigned char descriptor = header.descriptor;
		int xorigin = header.xorigin;
		int yorigin = header.yorigin;
		if (!(descriptor & TGA_TOPDOWN))
			yorigin = -yorigin;
		if (descriptor & TGA_RIGHTTOLEFT)
			xorigin = -xorigin;

		int alphabits = bpp - 24;
		if (bpp == 15 || bpp == 16 || (bpp == 8 && header.cmaptype && (cmapdepth == 15 || cmapdepth == 16))) {
			if ((descriptor & TGA_ALPHAMASK) == 1)
				alphabits = 1;
			else
				alphabits = 0;
		}
		if (alphabits <= 0)
			alphabits = 0;
		else if (alphabits > 8)
			alphabits = 8;

		ok = Gimex_Seek_90CDB3(instance->gstream, sizeof(header) + idlength);
		int numcolours = 0;
		imagetype &= TGA_TYPEMASK;
		if (imagetype == TGA_MAPPED)
			numcolours = cmaplength;
		else if (imagetype == TGA_GREY)
			numcolours = 256;

		info = static_cast<GINFO *>(Gimex_Alloc_90CD3D(sizeof(GINFO)));
		if (info) {
			memset(info, 0, sizeof(GINFO));
			info->signature = GMAKEID('.', 'T', 'G', 'A');
			info->size = sizeof(GINFO);
			info->version = GIMEX_VERSION;
			info->framenum = 0;
			info->width = width;
			info->height = height;
			info->framesize = framesize;
			info->subtype = 0;
			info->packed = packed;
			info->quality = 100;
			info->centerx = 0;
			info->centery = 0;
			info->defaultx = xorigin;
			info->defaulty = yorigin;
			info->numhotspots = 0;
			info->framename[0] = 0;
			if (bpp >= 15) {
				if (bpp == 16)
					bpp = 15;
				info->bpp = 32;
				info->originalbpp = bpp;
				info->numcolours = 0;
				if (bpp <= 16)
					info->redbits = info->greenbits = info->bluebits = 5;
				else
					info->redbits = info->greenbits = info->bluebits = 8;
				if (bpp < 32)
					info->alphabits = 0;
				else
					info->alphabits = alphabits;
			} else {
				if (bpp == 0)
					bpp = 8;
				if (numcolours == 0)
					numcolours = 1 << bpp;
				if (numcolours > 256)
					numcolours = 256;
				info->bpp = 8;
				info->originalbpp = bpp;
				info->numcolours = numcolours;
				info->startcolour = cmapstart;
				if (header.cmaptype) {
					// the read is limited to 256 colours, the loops use the length in the header
					switch (cmapdepth) {
					case 32:
						info->redbits = info->greenbits = info->bluebits = 8;
						info->alphabits = 8;
						ok = Gimex_Read_90CD65(instance->gstream, palette.bytes, numcolours * 4);
						for (i = 0; i < cmaplength; i++) {
							info->colourtbl[cmapstart + i].a = palette.bytes[i * 4 + 3];
							info->colourtbl[cmapstart + i].r = palette.bytes[i * 4 + 2];
							info->colourtbl[cmapstart + i].g = palette.bytes[i * 4 + 1];
							info->colourtbl[cmapstart + i].b = palette.bytes[i * 4];
						}
						break;
					case 24:
						info->redbits = info->greenbits = info->bluebits = 8;
						info->alphabits = 0;
						ok = Gimex_Read_90CD65(instance->gstream, palette.bytes, numcolours * 3);
						for (i = 0; i < cmaplength; i++) {
							info->colourtbl[cmapstart + i].a = 255;
							info->colourtbl[cmapstart + i].r = palette.bytes[i * 3 + 2];
							info->colourtbl[cmapstart + i].g = palette.bytes[i * 3 + 1];
							info->colourtbl[cmapstart + i].b = palette.bytes[i * 3];
						}
						break;
					case 15:
					case 16:
						info->redbits = info->greenbits = info->bluebits = 5;
						info->alphabits = 0;
						ok = Gimex_Read_90CD65(instance->gstream, palette.words, numcolours * 2);
						for (i = 0; i < cmaplength; i++) {
							unsigned int colour = palette.words[i];
							if (alphabits)
								info->colourtbl[cmapstart + i].a = ((colour >> 15) & 1) * 255;
							else
								info->colourtbl[cmapstart + i].a = 255;
							info->colourtbl[cmapstart + i].r = ((colour >> 10) & 31) * 255 / 31;
							info->colourtbl[cmapstart + i].g = ((colour >> 5) & 31) * 255 / 31;
							info->colourtbl[cmapstart + i].b = (colour & 31) * 255 / 31;
						}
						break;
					default:
						info->redbits = info->greenbits = info->bluebits = 8;
						info->alphabits = alphabits;
						break;
					}
				} else {
					info->redbits = info->greenbits = info->bluebits = 8;
					info->alphabits = 0;
					for (i = 0; i < 256; i++) {
						info->colourtbl[i].a = 255;
						info->colourtbl[i].r = i;
						info->colourtbl[i].g = i;
						info->colourtbl[i].b = i;
					}
				}
			}
		}
	}
	if (info && !ok) {
		Gimex_Free_90CD4A(info);
		info = 0;
	}
	return info;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A09D80
