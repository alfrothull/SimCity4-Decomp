// flags: icl
#include <setjmp.h>
#include <string.h>

// From libjpeg 6a's jpeglib.h: the fields up to the last one used here, then padding.
struct jpeg_decompress_struct;
struct jpeg_error_mgr {
	void (*error_exit)(jpeg_decompress_struct *cinfo);
	unsigned char pad_0x04[0x80];
};
struct jpeg_memory_mgr {
	void *(*alloc_small)(jpeg_decompress_struct *cinfo, int pool_id, unsigned int sizeofobject);
	void *(*alloc_large)(jpeg_decompress_struct *cinfo, int pool_id, unsigned int sizeofobject);
	unsigned char **(*alloc_sarray)(jpeg_decompress_struct *cinfo, int pool_id, unsigned int samplesperrow, unsigned int numrows);
};
struct jpeg_decompress_struct {
	jpeg_error_mgr *err;
	jpeg_memory_mgr *mem;
	void *progress;
	int is_decompressor;
	int global_state;
	void *src;
	unsigned int image_width;
	unsigned int image_height;
	int num_components;
	int jpeg_color_space;
	int out_color_space;
	unsigned int scale_num;
	unsigned int scale_denom;
	double output_gamma;
	unsigned char pad_0x40[0x30];
	unsigned int output_width;
	unsigned int output_height;
	int out_color_components;
	int output_components;
	unsigned char pad_0x80[0x0c];
	unsigned int output_scanline;
	unsigned char pad_0x90[0x8c];
	unsigned char density_unit;
	unsigned short X_density;
	unsigned short Y_density;
	unsigned char pad_0x122[0xae];
};
#define JPEG_LIB_VERSION 61
#define JPOOL_IMAGE 1
#define JPEG_APP0 0xe0

// libjpeg's error manager, with the place to return to after a fatal error.
struct JpegErrorMgr {
	jpeg_error_mgr pub;
	jmp_buf setjmpBuffer;
};

struct GimexInstance {
	unsigned char pad_0x00[0x10];
	void *stream;
};

struct GimexColor {
	unsigned char blue;
	unsigned char green;
	unsigned char red;
	unsigned char alpha;
};

struct GimexInfo {
	int signature;
	int size;
	int version;
	int frameNumber;
	int width;
	int height;
	int bpp;
	int originalBpp;
	int startColor;
	int numColors;
	GimexColor palette[256];
	int subtype;
	int packed;
	int quality;
	int frameSize;
	int alphaBits;
	int redBits;
	int greenBits;
	int blueBits;
	int centerX;
	int centerY;
	int defaultX;
	int defaultY;
	int numHotspots;
	char comment[0x2600];
	float dpi;
	unsigned char pad_0x2a60[0x10];
};

jpeg_error_mgr *jpeg_std_error_A1BEC0_00A102B0(jpeg_error_mgr *err);
void jpeg_destroy_A1BFD0_00A102B0(jpeg_decompress_struct *cinfo);
void jpeg_CreateDecompress_A1CC30_00A102B0(jpeg_decompress_struct *cinfo, int version, unsigned int structsize);
void jpeg_set_marker_processor_A1CD20_00A102B0(jpeg_decompress_struct *cinfo, int marker_code, int (*routine)(jpeg_decompress_struct *cinfo));
int jpeg_read_header_A1CF60_00A102B0(jpeg_decompress_struct *cinfo, int require_image);
int jpeg_finish_decompress_A1D070_00A102B0(jpeg_decompress_struct *cinfo);
void jpeg_stdio_src_A1D220_00A102B0(jpeg_decompress_struct *cinfo, void *stream);
int jpeg_start_decompress_A1D290_00A102B0(jpeg_decompress_struct *cinfo);
unsigned int jpeg_read_scanlines_A1D470_00A102B0(jpeg_decompress_struct *cinfo, unsigned char **scanlines, unsigned int max_lines);
int __stdcall Gimex_Seek_90CDB3_00A102B0(void *stream, int offset, int whence);
void *__stdcall Gimex_Alloc_90CD3D_00A102B0(unsigned int size);
int __stdcall Gimex_Free_90CD4A_00A102B0(void *memory);

// Reads the APP13 marker with Gimex's signature and sets the flag below.
int lib_A0FFB0_00A102B0(jpeg_decompress_struct *cinfo);
extern int isGimexArgb_BAE288_00A102B0;
void lib_A10820_00A102B0(jpeg_decompress_struct *cinfo);

#pragma code_seg(".text$00A102B0")
// Reads through the JPEG file at the instance's stream and returns a new description of the image, or 0.
GimexInfo *__stdcall lib_A102B0_00A102B0(GimexInstance *instance, int frame)
{
	jpeg_decompress_struct cinfo;
	GimexInfo *info = 0;
	int ok = 1;
	int isArgb = 0;
	JpegErrorMgr jerr;
	int stride;
	int width;
	int height;
	int dpi;
	int components;
	unsigned char **buffer;
	int bpp;
	int alphaBits;
	int i;

	cinfo.err = jpeg_std_error_A1BEC0_00A102B0(&jerr.pub);
	jerr.pub.error_exit = lib_A10820_00A102B0;
	if (setjmp(jerr.setjmpBuffer)) {
		jpeg_destroy_A1BFD0_00A102B0(&cinfo);
		return 0;
	}
	jpeg_CreateDecompress_A1CC30_00A102B0(&cinfo, JPEG_LIB_VERSION, sizeof(cinfo));
	jpeg_set_marker_processor_A1CD20_00A102B0(&cinfo, JPEG_APP0 + 13, lib_A0FFB0_00A102B0);
	Gimex_Seek_90CDB3_00A102B0(instance->stream, 0, 0);
	jpeg_stdio_src_A1D220_00A102B0(&cinfo, instance->stream);
	isGimexArgb_BAE288_00A102B0 = 0;
	jpeg_read_header_A1CF60_00A102B0(&cinfo, 1);
	isArgb = isGimexArgb_BAE288_00A102B0;
	jpeg_start_decompress_A1D290_00A102B0(&cinfo);
	stride = cinfo.output_width * cinfo.output_components;
	width = cinfo.output_width;
	height = cinfo.output_height;
	dpi = 0;
	if (cinfo.density_unit)
		dpi = cinfo.X_density;
	components = cinfo.output_components;
	buffer = cinfo.mem->alloc_sarray(&cinfo, JPOOL_IMAGE, stride, 1);
	while (cinfo.output_scanline < cinfo.output_height)
		jpeg_read_scanlines_A1D470_00A102B0(&cinfo, buffer, 1);
	jpeg_finish_decompress_A1D070_00A102B0(&cinfo);
	jpeg_destroy_A1BFD0_00A102B0(&cinfo);
	if (ok) {
		switch (components) {
		case 4:
			bpp = 24;
			alphaBits = 0;
			break;
		case 1:
			bpp = 8;
			alphaBits = 0;
			break;
		default:
			bpp = 24;
			alphaBits = 0;
			break;
		}
		info = static_cast<GimexInfo *>(Gimex_Alloc_90CD3D_00A102B0(sizeof(GimexInfo)));
		if (info) {
			memset(info, 0, sizeof(GimexInfo));
			info->signature = 'JPEG';
			info->size = sizeof(GimexInfo);
			info->version = 0x159;
			info->frameNumber = 0;
			info->width = width;
			info->height = height;
			info->subtype = isArgb ? 1 : 0;
			info->packed = 1;
			info->quality = 70;
			info->alphaBits = alphaBits;
			info->redBits = 8;
			info->greenBits = 8;
			info->blueBits = 8;
			info->centerX = 0;
			info->centerY = 0;
			info->defaultX = 0;
			info->defaultY = 0;
			info->numHotspots = 0;
			info->dpi = static_cast<float>(dpi);
			info->comment[0] = 0;
			if (bpp >= 15) {
				info->bpp = 32;
				info->originalBpp = bpp;
				info->numColors = 0;
			} else {
				info->bpp = 8;
				info->originalBpp = 8;
				info->numColors = 256;
				for (i = 0; i < 256; i++) {
					info->palette[i].alpha = 0xff;
					info->palette[i].red = i;
					info->palette[i].green = i;
					info->palette[i].blue = i;
				}
			}
		}
		if (info && !ok) {
			Gimex_Free_90CD4A_00A102B0(info);
			info = 0;
		}
	}
	return info;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
