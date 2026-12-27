// flags: icl
// From libjpeg 6a's jpeglib.h: the fields up to the last one used here, then padding.
struct jpeg_error_mgr {
	void (*error_exit)(void *cinfo);
	unsigned char pad_0x04[0x80];
};
struct jpeg_compress_struct {
	jpeg_error_mgr *err;
	void *mem;
	void *progress;
	int is_decompressor;
	int global_state;
	void *dest;
	unsigned int image_width;
	unsigned int image_height;
	int input_components;
	int in_color_space;
	double input_gamma;
	unsigned char pad_0x30[0x9c];
	unsigned char density_unit;
	unsigned short X_density;
	unsigned short Y_density;
	unsigned char pad_0xd2[0x96];
};
#define JPEG_LIB_VERSION 61
#define JPEG_APP0 0xe0
#define JCS_UNKNOWN 0
#define JCS_GRAYSCALE 1
#define JCS_RGB 2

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
	unsigned char pad_0x00[0x10];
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
	unsigned char pad_0x434[0x2628];
	float dpi;
	unsigned char pad_0x2a60[0x10];
};

jpeg_error_mgr *jpeg_std_error_A1BEC0_00A0FAA0(jpeg_error_mgr *err);
void jpeg_CreateCompress_A1BF10_00A0FAA0(jpeg_compress_struct *cinfo, int version, unsigned int structsize);
void jpeg_destroy_A1BFD0_00A0FAA0(jpeg_compress_struct *cinfo);
void jpeg_finish_compress_A1C090_00A0FAA0(jpeg_compress_struct *cinfo);
void jpeg_write_marker_A1C1A0_00A0FAA0(jpeg_compress_struct *cinfo, int marker, const char *dataptr, unsigned int datalen);
void jpeg_stdio_dest_A1C2C0_00A0FAA0(jpeg_compress_struct *cinfo, void *stream);
void jpeg_set_quality_A1C470_00A0FAA0(jpeg_compress_struct *cinfo, int quality, int force_baseline);
void jpeg_set_defaults_A1C550_00A0FAA0(jpeg_compress_struct *cinfo);
void jpeg_start_compress_A1CAF0_00A0FAA0(jpeg_compress_struct *cinfo, int write_all_tables);
unsigned int jpeg_write_scanlines_A1CB70_00A0FAA0(jpeg_compress_struct *cinfo, unsigned char **scanlines, unsigned int num_lines);
void *__stdcall Gimex_Alloc_90CD3D_00A0FAA0(unsigned int size);
int __stdcall Gimex_Free_90CD4A_00A0FAA0(void *memory);
// Returns 1 if every colour of the palette is a grey.
int lib_A0F6F0_00A0FAA0(GimexColor *palette, int numColors);
// Converts one row of the image to samples of the given colour space.
void lib_A0F730_00A0FAA0(unsigned char *src, unsigned char *dst, int width, int colorSpace, GimexInfo *info);

#pragma code_seg(".text$00A0FAA0")
// Writes the image at 'src' as a JPEG file to the instance's stream. Returns 0 if there is no memory for a row.
int __stdcall lib_A0FAA0_00A0FAA0(GimexInstance *instance, GimexInfo *info, unsigned char *src, int pitch)
{
	jpeg_compress_struct cinfo;
	jpeg_error_mgr jerr;
	int quality;
	int width;
	int height;
	int components;
	int colorSpace;
	unsigned char *buffer;
	unsigned char *row;
	int ok;
	int y;

	if (info->packed)
		quality = info->quality;
	else
		quality = 100;
	width = info->width;
	height = info->height;
	ok = 0;
	components = 3;
	colorSpace = JCS_RGB;
	if (info->subtype & 1) {
		components = 4;
		colorSpace = JCS_UNKNOWN;
	} else if (info->bpp == 8) {
		if (lib_A0F6F0_00A0FAA0(info->palette, info->numColors)) {
			components = 1;
			colorSpace = JCS_GRAYSCALE;
		}
	}
	cinfo.err = jpeg_std_error_A1BEC0_00A0FAA0(&jerr);
	jpeg_CreateCompress_A1BF10_00A0FAA0(&cinfo, JPEG_LIB_VERSION, sizeof(cinfo));
	jpeg_stdio_dest_A1C2C0_00A0FAA0(&cinfo, instance->stream);
	cinfo.image_width = width;
	cinfo.image_height = height;
	cinfo.input_components = components;
	cinfo.in_color_space = colorSpace;
	jpeg_set_defaults_A1C550_00A0FAA0(&cinfo);
	jpeg_set_quality_A1C470_00A0FAA0(&cinfo, quality, 1);
	if (info->dpi != 0.0f) {
		cinfo.density_unit = 1;
		cinfo.X_density = static_cast<unsigned short>(info->dpi);
		cinfo.Y_density = static_cast<unsigned short>(info->dpi);
	} else {
		cinfo.density_unit = 0;
		cinfo.X_density = 1;
		cinfo.Y_density = 1;
	}
	jpeg_start_compress_A1CAF0_00A0FAA0(&cinfo, 1);
	if (info->subtype & 1)
		jpeg_write_marker_A1C1A0_00A0FAA0(&cinfo, JPEG_APP0 + 13, "GIMEXARGB", 9);
	buffer = static_cast<unsigned char *>(Gimex_Alloc_90CD3D_00A0FAA0(width * components));
	if (buffer) {
		for (y = 0; y < static_cast<int>(cinfo.image_height); y++) {
			lib_A0F730_00A0FAA0(src + y * pitch, buffer, width, colorSpace, info);
			row = buffer;
			jpeg_write_scanlines_A1CB70_00A0FAA0(&cinfo, &row, 1);
		}
		Gimex_Free_90CD4A_00A0FAA0(buffer);
		ok = 1;
	}
	jpeg_finish_compress_A1C090_00A0FAA0(&cinfo);
	jpeg_destroy_A1BFD0_00A0FAA0(&cinfo);
	return ok;
}
// submitted: alfrothull; model claude-opus-5-6
