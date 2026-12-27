// flags: icl
// Origin: Gimex, the EA image library that is linked into the game; the GIF file record follows giflib (gif_lib.h), which Gimex adapts.
// GIFgetinfo (cmn\gifread.cpp): walks the records of a GIF stream up to the wanted frame. Without an image the frames are only
// counted; with one, the background is filled in and earlier frames are drawn or cleared as their disposal says.
#include <string.h>
struct GifFile {
	int width, height, colorRes, bpp, background;
	int left, top, imageWidth, imageHeight, interlace, imageBpp;
	int transparent, delay, disposal, streamPos;
	void *colorMap, *imageColorMap;
	int frames;
	void *reader;
};
enum { kGifImage = 2, kGifExtension = 3, kGifEnd = 4 };
extern "C" {
int __stdcall Gimex_Seek_90CDB3_00A07D30(void *stream, long long pos);
GifFile *lib_A07000_00A07D30(void *stream);
int lib_A07280_00A07D30(GifFile *gif, int *type);
int lib_A07490_00A07D30(GifFile *gif, int *code, unsigned char **ext);
int lib_A074D0_00A07D30(GifFile *gif, unsigned char **ext);
int lib_A072E0_00A07D30(GifFile *gif);
int lib_A07BE0_00A07D30(GifFile *gif, unsigned char *image, int stride);
int lib_A07CD0_00A07D30(void *stream);
int lib_A07530_00A07D30(GifFile *gif);
}
#pragma code_seg(".text$00A07D30")
GifFile *GIF_getinfo_A07D30(void *stream, int wanted, unsigned char *image, int stride)
{
	bool ok = true;
	int frame = -1;
	int type, code;
	unsigned char *ext;
	Gimex_Seek_90CDB3_00A07D30(stream, 0);
	GifFile *gif = lib_A07000_00A07D30(stream);
	if (!gif) return 0;
	gif->transparent = -1;
	gif->disposal = 0;
	do {
		if (!lib_A07280_00A07D30(gif, &type)) ok = false;
		switch (type) {
		case kGifImage:
			if (!lib_A072E0_00A07D30(gif)) ok = false;
			frame++;
			if (image) {
				if (frame == 0) {
					int fill;
					if (gif->transparent < 0) fill = gif->background;
					else fill = gif->transparent;
					for (int y = 0; y < gif->height; y++)
						memset(image + y * stride, fill, gif->width);
				}
				if (frame < wanted) {
					switch (gif->disposal) {
					case 4:
						if (!lib_A07BE0_00A07D30(gif, image, stride)) ok = false;
						break;
					case 8:
						for (int y = gif->top; y < gif->top + gif->imageHeight; y++) {
							if (y >= 0 && y < gif->height) {
								int x = gif->left;
								int w = gif->imageWidth;
								if (x < 0) { w += x; x = 0; }
								if (x + w > gif->width) w -= x - gif->width + w;
								if (gif->transparent < 0)
									memset(image + y * stride + x, gif->background, w);
								else
									memset(image + y * stride + x, gif->transparent, w);
							}
						}
						// fall through
					default:
						if (!lib_A07CD0_00A07D30(stream)) ok = false;
						break;
					}
				} else {
					if (!lib_A07BE0_00A07D30(gif, image, stride)) ok = false;
				}
			} else {
				if (!lib_A07CD0_00A07D30(stream)) ok = false;
			}
			break;
		case kGifExtension:
			if (!lib_A07490_00A07D30(gif, &code, &ext)) ok = false;
			if (code == 0xf9) {
				gif->disposal = ext[1] & 0x1c;
				gif->delay = *(unsigned short *)(ext + 2);
				if (ext[1] & 1) gif->transparent = ext[4];
			}
			// Never ends when the stream is cut inside an extension (ext then keeps its value): a bug of the original.
			while (ext) {
				if (!lib_A074D0_00A07D30(gif, &ext)) ok = false;
			}
			break;
		case kGifEnd:
			break;
		}
		if (!ok) {
			lib_A07530_00A07D30(gif);
			return 0;
		}
		switch (type) {
		case kGifEnd:
			if (!image) gif->frames = frame + 1;
			return gif;
		default:
			if (image && wanted <= frame) return gif;
			break;
		}
	} while (true);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A07D30
