// flags: icl
#include <setjmp.h>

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

jpeg_error_mgr *jpeg_std_error_A1BEC0_00A10640(jpeg_error_mgr *err);
void jpeg_destroy_A1BFD0_00A10640(jpeg_decompress_struct *cinfo);
void jpeg_CreateDecompress_A1CC30_00A10640(jpeg_decompress_struct *cinfo, int version, unsigned int structsize);
void jpeg_set_marker_processor_A1CD20_00A10640(jpeg_decompress_struct *cinfo, int marker_code, int (*routine)(jpeg_decompress_struct *cinfo));
int jpeg_read_header_A1CF60_00A10640(jpeg_decompress_struct *cinfo, int require_image);
int jpeg_finish_decompress_A1D070_00A10640(jpeg_decompress_struct *cinfo);
void jpeg_stdio_src_A1D220_00A10640(jpeg_decompress_struct *cinfo, void *stream);
int jpeg_start_decompress_A1D290_00A10640(jpeg_decompress_struct *cinfo);
unsigned int jpeg_read_scanlines_A1D470_00A10640(jpeg_decompress_struct *cinfo, unsigned char **scanlines, unsigned int max_lines);
int __stdcall Gimex_Seek_90CDB3_00A10640(void *stream, int offset, int whence);
// Chooses the output colour space: RGB for YCbCr images, CMYK for YCCK ones.
void lib_A0FF80_00A10640(jpeg_decompress_struct *cinfo);
// Converts one row of samples to the image's pixels.
void lib_A0FDA0_00A10640(unsigned char *src, unsigned char *dst, int width, int components, int colorSpace, int isArgb);

// Reads the APP13 marker with Gimex's signature and sets the flag below.
int lib_A0FFB0_00A10640(jpeg_decompress_struct *cinfo);
extern int isGimexArgb_BAE288_00A10640;

void lib_A10820_00A10640(jpeg_decompress_struct *cinfo);

#pragma code_seg(".text$00A10640")
// Reads the JPEG file at the instance's stream into 'dst'. Returns 0 if libjpeg reports an error.
int __stdcall lib_A10640_00A10640(GimexInstance *instance, GimexInfo *info, unsigned char *dst, int pitch)
{
	jpeg_decompress_struct cinfo;
	int ok = 1;
	int isArgb = 0;
	JpegErrorMgr jerr;
	int stride;
	int width;
	int height;
	int components;
	unsigned char **buffer;
	int row;

	cinfo.err = jpeg_std_error_A1BEC0_00A10640(&jerr.pub);
	jerr.pub.error_exit = lib_A10820_00A10640;
	if (setjmp(jerr.setjmpBuffer)) {
		jpeg_destroy_A1BFD0_00A10640(&cinfo);
		return 0;
	}
	jpeg_CreateDecompress_A1CC30_00A10640(&cinfo, JPEG_LIB_VERSION, sizeof(cinfo));
	jpeg_set_marker_processor_A1CD20_00A10640(&cinfo, JPEG_APP0 + 13, lib_A0FFB0_00A10640);
	Gimex_Seek_90CDB3_00A10640(instance->stream, 0, 0);
	jpeg_stdio_src_A1D220_00A10640(&cinfo, instance->stream);
	isGimexArgb_BAE288_00A10640 = 0;
	jpeg_read_header_A1CF60_00A10640(&cinfo, 1);
	isArgb = isGimexArgb_BAE288_00A10640;
	lib_A0FF80_00A10640(&cinfo);
	jpeg_start_decompress_A1D290_00A10640(&cinfo);
	stride = cinfo.output_width * cinfo.output_components;
	width = cinfo.output_width;
	height = cinfo.output_height;
	components = cinfo.output_components;
	buffer = cinfo.mem->alloc_sarray(&cinfo, JPOOL_IMAGE, stride, 1);
	for (row = 0; row < static_cast<int>(cinfo.output_height); row++) {
		jpeg_read_scanlines_A1D470_00A10640(&cinfo, buffer, 1);
		if (row < info->height) {
			lib_A0FDA0_00A10640(*buffer, dst, width, components, cinfo.out_color_space, isArgb);
			dst += pitch;
		}
	}
	jpeg_finish_decompress_A1D070_00A10640(&cinfo);
	jpeg_destroy_A1BFD0_00A10640(&cinfo);
	return ok;
}

// libjpeg's error_exit: goes back to the setjmp of the reader instead of ending the program.
void lib_A10820_00A10640(jpeg_decompress_struct *cinfo)
{
	JpegErrorMgr *err = reinterpret_cast<JpegErrorMgr *>(cinfo->err);
	longjmp(err->setjmpBuffer, 1);
}
// submitted: alfrothull; model claude-opus-5-6
