// flags: icl
// Gimex cmn\bmpread.cpp: reads one row of a BMP and converts it to 8-bit indices or 32-bit colours.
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
int BMP_MaskShift_A0C100(unsigned int mask);

#pragma code_seg(".text$00A0C120")
// Bytes of a 15, 16 or 32-bit pixel.
__forceinline int BMP_PixelBytes(int bpp)
{
	if (bpp <= 16)
		return 2;
	return 4;
}

int BMP_ReadRow_00A0C120(void *stream, unsigned char *dst, unsigned char *rowbuf, int bpp, const GINFO *info,
	int alphamask, int redmask, int greenmask, int bluemask)
{
	int i;
	int x = 0;
	int bytesread = 0;
	unsigned char *src = rowbuf;
	int ok;
	int width = info->width;
	int packed = info->packed;
	int filebpp = bpp;
	if (filebpp == 15)
		filebpp = 16;

	if (!packed) {
		bytesread = ((filebpp * width + 31) & ~31) >> 3;
		ok = Gimex_Read_90CD65(stream, rowbuf, bytesread);
		switch (bpp) {
		case 1:
			for (i = 0; i < width; i++) {
				int bit = i & 7;
				*dst++ = (*src >> (7 - bit)) & 1;
				if (bit == 7)
					src++;
			}
			break;
		case 4:
			for (i = 0; i < width; i++) {
				if (i & 1)
					*dst++ = *src++ & 15;
				else
					*dst++ = *src >> 4;
			}
			break;
		case 8:
			for (i = 0; i < width; i++)
				*dst++ = *src++;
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
		case 15:
		case 16:
		case 32:
			int alphalevels = 1 << info->alphabits;
			int redlevels = 1 << info->redbits;
			int greenlevels = 1 << info->greenbits;
			int bluelevels = 1 << info->bluebits;
			int pixelbytes = BMP_PixelBytes(bpp);
			int alphashift = BMP_MaskShift_A0C100(alphamask);
			int redshift = BMP_MaskShift_A0C100(redmask);
			int greenshift = BMP_MaskShift_A0C100(greenmask);
			int blueshift = BMP_MaskShift_A0C100(bluemask);
			for (i = 0; i < width; i++) {
				if (alphamask) {
					if (alphalevels == 1)
						reinterpret_cast<ARGB *>(dst)->a = ((*reinterpret_cast<unsigned int *>(src) & alphamask) >> alphashift) * 255;
					else
						reinterpret_cast<ARGB *>(dst)->a = (((*reinterpret_cast<unsigned int *>(src) & alphamask) >> alphashift) * 255 + (alphalevels >> 1)) / (alphalevels - 1);
				} else {
					reinterpret_cast<ARGB *>(dst)->a = 255;
				}
				reinterpret_cast<ARGB *>(dst)->r = (((*reinterpret_cast<unsigned int *>(src) & redmask) >> redshift) * 255 + (redlevels >> 1)) / (redlevels - 1);
				reinterpret_cast<ARGB *>(dst)->g = (((*reinterpret_cast<unsigned int *>(src) & greenmask) >> greenshift) * 255 + (greenlevels >> 1)) / (greenlevels - 1);
				reinterpret_cast<ARGB *>(dst)->b = (((*reinterpret_cast<unsigned int *>(src) & bluemask) >> blueshift) * 255 + (bluelevels >> 1)) / (bluelevels - 1);
				src += pixelbytes;
				dst += 4;
			}
			break;
		}
	} else {
		do {
			ok = Gimex_Read_90CD65(stream, src, 1);
			int count = *src;
			src = rowbuf;
			if (count) {
				// one byte or colour, repeated
				x += count;
				ok = Gimex_Read_90CD65(stream, rowbuf, 1);
				bytesread += 2;
				int value = *rowbuf;
				switch (bpp) {
				case 1:
					for (i = 0; i < count; i++)
						*dst++ = (value >> (7 - (i & 7))) & 1;
					break;
				case 4:
					for (i = 0; i < count; i++) {
						if (i & 1)
							*dst++ = value & 15;
						else
							*dst++ = value >> 4;
					}
					break;
				case 8:
					for (i = 0; i < count; i++)
						*dst++ = value;
					break;
				case 24:
					ok = Gimex_Read_90CD65(stream, rowbuf + 1, 2);
					bytesread += 2;
					unsigned int colour = (rowbuf[2] << 16) | (rowbuf[1] << 8) | rowbuf[0] | 0xff000000;
					for (i = 0; i < count; i++) {
						*reinterpret_cast<unsigned int *>(dst) = colour;
						dst += 4;
					}
					break;
				}
			} else {
				ok = Gimex_Read_90CD65(stream, rowbuf, 1);
				bytesread += 2;
				int code = *rowbuf;
				if (code < 3) {
					// end of the row, unless nothing has been read yet
					if (x == 0)
						continue;
					break;
				} else {
					// that many pixels follow, padded to 16 bits
					x += code;
					int size = ((bpp * code + 15) & ~15) >> 3;
					ok = Gimex_Read_90CD65(stream, rowbuf, size);
					bytesread += size;
					switch (bpp) {
					case 1:
						for (i = 0; i < code; i++) {
							int bit = i & 7;
							*dst++ = (*src >> (7 - bit)) & 1;
							if (bit == 7)
								src++;
						}
						break;
					case 4:
						for (i = 0; i < code; i++) {
							if (i & 1)
								*dst++ = *src++ & 15;
							else
								*dst++ = *src >> 4;
						}
						break;
					case 8:
						for (i = 0; i < code; i++)
							*dst++ = *src++;
						break;
					case 24:
						for (i = 0; i < code; i++) {
							dst[3] = 255;
							dst[2] = src[2];
							dst[1] = src[1];
							dst[0] = src[0];
							src += 3;
							dst += 4;
						}
						break;
					}
				}
			}
		} while (x < width);
	}
	// rows are padded to 32 bits
	if (bytesread & 3)
		Gimex_Read_90CD65(stream, src, -bytesread & 3);
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A0C120
