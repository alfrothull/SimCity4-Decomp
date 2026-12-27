// flags: icl

int CountRun_A0B1D0_00A0B270(unsigned char* pixels, int maxCount);

// Copies count bytes and moves both pointers behind them.
__forceinline void CopyPixels(unsigned char*& dst, unsigned char*& src, int count)
{
	while (count--)
		*dst++ = *src++;
}

#pragma code_seg(".text$00A0B270")
// Packs one scanline of a BMP file. Palettised lines come in as one byte per
// pixel, true-colour lines as BGRA. Returns the number of bytes written.
int PackBmpLine_00A0B270(unsigned char* src, unsigned char* line, int width, int bpp, int /*type*/, int compress,
                         int alphaBits, int redBits, int greenBits, int blueBits)
{
	unsigned char* dst = line;

	if (bpp == 15)
		bpp = 16;

	if (compress == 0)
	{
		for (int i = 0; i < width; i++)
		{
			if (bpp == 16 || bpp == 32)
			{
				int alpha = (src[3] * ((1 << alphaBits) - 1) + 128) / 255;
				int red = (src[2] * ((1 << redBits) - 1) + 128) / 255;
				int green = (src[1] * ((1 << greenBits) - 1) + 128) / 255;
				int blue = (src[0] * ((1 << blueBits) - 1) + 128) / 255;
				unsigned int pixel = (alpha << (32 - alphaBits)) | (red << (32 - alphaBits - redBits)) |
				                     (green << (32 - alphaBits - redBits - greenBits)) |
				                     (blue << (32 - alphaBits - redBits - greenBits - blueBits));
				unsigned char* bytes = reinterpret_cast<unsigned char*>(&pixel);
				if (bpp != 32)
				{
					dst[0] = bytes[2];
					dst[1] = bytes[3];
					dst += 2;
				}
				else
				{
					dst[0] = bytes[0];
					dst[1] = bytes[1];
					dst[2] = bytes[2];
					dst[3] = bytes[3];
					dst += 4;
				}
				src += 4;
			}
			else if (bpp == 24)
			{
				dst[0] = src[0];
				dst[1] = src[1];
				dst[2] = src[2];
				dst += 3;
				src += 4;
			}
			else if (bpp == 8)
			{
				*dst++ = *src++;
			}
			else if (bpp == 4)
			{
				if (i & 1)
				{
					*dst |= *src & 0xf;
					dst++;
				}
				else
				{
					*dst = (*src & 0xf) << 4;
					if (i == width - 1)
						dst++;
				}
				src++;
			}
			else if (bpp == 1)
			{
				if ((i & 7) == 0)
					*dst = 0;
				*dst |= (*src & 1) << (7 - (i & 7));
				if ((i & 7) == 7 || i == width - 1)
					dst++;
				src++;
			}
		}
		while (reinterpret_cast<int>(dst) & 3)
			*dst++ = 0;
	}
	else
	{
		while (width > 0)
		{
			int run = CountRun_A0B1D0_00A0B270(src, width);
			int next = CountRun_A0B1D0_00A0B270(src + run, width - run);

			if (width < 3 || run + next >= 4)
			{
				if (width < 3)
				{
					run = 1;
					if (width == 2 && src[0] == src[1])
						run = 2;
				}
				*dst++ = run;
				*dst++ = *src;
				src += run;
				width -= run;
			}
			else
			{
				int count = 4;
				for (;;)
				{
					if (count < width && count < 254)
					{
						int first = CountRun_A0B1D0_00A0B270(src + count, width - count);
						// Bug of the original: the second run should start at src + count + first.
						int second = CountRun_A0B1D0_00A0B270(src + first, width - (count + first));
						if ((first >= 3 && second >= 2) || first >= 5)
							break;
						count += 2;
					}
					else
						break;
				}
				if (count >= width - 2)
					count = width;
				if (count > 254)
					count = 254;
				if (count >= 3)
				{
					*dst++ = 0;
					*dst++ = count;
					width -= count;
					CopyPixels(dst, src, count);
					if (reinterpret_cast<int>(dst) & 1)
						*dst++ = 0;
				}
			}
		}
		*dst++ = 0;
		*dst++ = 0;
	}
	return dst - line;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
