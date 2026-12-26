// flags: icl
// Gimex cmn\tgaread.cpp: reads one row of a TGA and converts it to 8-bit indices or 32-bit colours.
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

extern "C" int __stdcall Gimex_Read_90CD65(void *stream, void *dst, int size);

#pragma code_seg(".text$00A0A600")
int TGA_ReadRow_00A0A600(void *stream, unsigned char *dst, unsigned char *rowbuf, const GINFO *info)
{
	int i;
	int x = 0;
	unsigned char *src = rowbuf;
	int ok = 0;
	int width = info->width;
	int bpp = info->originalbpp;
	int packed = info->packed;
	int alphabits = info->alphabits;

	if (packed) {
		do {
			ok = Gimex_Read_90CD65(stream, src, 1);
			int control = *src;
			src = rowbuf;
			if (control & 0x80) {
				// one pixel, repeated
				int count = (control & 0x7f) + 1;
				x += count;
				switch (bpp) {
				case 8:
					ok = Gimex_Read_90CD65(stream, rowbuf, 1);
					for (i = 0; i < count; i++)
						*dst++ = *rowbuf;
					break;
				case 15:
				case 16:
					ok = Gimex_Read_90CD65(stream, rowbuf, 2);
					for (i = 0; i < count; i++) {
						if (alphabits)
							reinterpret_cast<ARGB *>(dst)->a = ((rowbuf[1] >> 7) & 1) * 255;
						else
							reinterpret_cast<ARGB *>(dst)->a = 255;
						reinterpret_cast<ARGB *>(dst)->r = ((rowbuf[1] >> 2) & 31) * 255 / 31;
						reinterpret_cast<ARGB *>(dst)->g = (((rowbuf[1] & 3) << 3) | ((rowbuf[0] >> 5) & 7)) * 255 / 31;
						reinterpret_cast<ARGB *>(dst)->b = (rowbuf[0] & 31) * 255 / 31;
						dst += 4;
					}
					break;
				case 24:
					ok = Gimex_Read_90CD65(stream, rowbuf, 3);
					for (i = 0; i < count; i++) {
						dst[3] = 255;
						dst[2] = rowbuf[2];
						dst[1] = rowbuf[1];
						dst[0] = rowbuf[0];
						dst += 4;
					}
					break;
				case 32:
					ok = Gimex_Read_90CD65(stream, rowbuf, 4);
					for (i = 0; i < count; i++) {
						dst[3] = rowbuf[3];
						dst[2] = rowbuf[2];
						dst[1] = rowbuf[1];
						dst[0] = rowbuf[0];
						dst += 4;
					}
					break;
				}
			} else {
				int count = (control & 0x7f) + 1;
				x += count;
				ok = Gimex_Read_90CD65(stream, rowbuf, (((bpp + 7) & ~7) * count) >> 3);
				switch (bpp) {
				case 8:
					for (i = 0; i < count; i++)
						*dst++ = *src++;
					break;
				case 15:
				case 16:
					for (i = 0; i < count; i++) {
						if (alphabits)
							reinterpret_cast<ARGB *>(dst)->a = ((src[1] >> 7) & 1) * 255;
						else
							reinterpret_cast<ARGB *>(dst)->a = 255;
						reinterpret_cast<ARGB *>(dst)->r = ((src[1] >> 2) & 31) * 255 / 31;
						reinterpret_cast<ARGB *>(dst)->g = (((src[1] & 3) << 3) | ((src[0] >> 5) & 7)) * 255 / 31;
						reinterpret_cast<ARGB *>(dst)->b = (src[0] & 31) * 255 / 31;
						src += 2;
						dst += 4;
					}
					break;
				case 24:
					for (i = 0; i < count; i++) {
						dst[3] = 255;
						dst[2] = src[2];
						dst[1] = src[1];
						dst[0] = src[0];
						src += 3;
						dst += 4;
					}
					break;
				case 32:
					for (i = 0; i < count; i++) {
						dst[3] = src[3];
						dst[2] = src[2];
						dst[1] = src[1];
						dst[0] = src[0];
						src += 4;
						dst += 4;
					}
					break;
				}
			}
		} while (x < width);
	} else {
		ok = Gimex_Read_90CD65(stream, rowbuf, (((bpp + 7) & ~7) * width) >> 3);
		switch (bpp) {
		case 8:
			for (i = 0; i < width; i++)
				*dst++ = *src++;
			break;
		case 15:
		case 16:
			for (i = 0; i < width; i++) {
				if (alphabits)
					reinterpret_cast<ARGB *>(dst)->a = ((src[1] >> 7) & 1) * 255;
				else
					reinterpret_cast<ARGB *>(dst)->a = 255;
				reinterpret_cast<ARGB *>(dst)->r = ((src[1] >> 2) & 31) * 255 / 31;
				reinterpret_cast<ARGB *>(dst)->g = (((src[1] & 3) << 3) | ((src[0] >> 5) & 7)) * 255 / 31;
				reinterpret_cast<ARGB *>(dst)->b = (src[0] & 31) * 255 / 31;
				src += 2;
				dst += 4;
			}
			break;
		case 24:
			for (i = 0; i < width; i++) {
				dst[3] = 255;
				dst[2] = src[2];
				dst[1] = src[1];
				dst[0] = src[0];
				src += 3;
				dst += 4;
			}
			break;
		case 32:
			for (i = 0; i < width; i++) {
				dst[3] = src[3];
				dst[2] = src[2];
				dst[1] = src[1];
				dst[0] = src[0];
				src += 4;
				dst += 4;
			}
			break;
		}
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A0A600
