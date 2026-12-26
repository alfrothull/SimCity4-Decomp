// flags: icl
#define max(a, b) (((a) > (b)) ? (a) : (b))
#define min(a, b) (((a) < (b)) ? (a) : (b))
#pragma code_seg(".text$00A299B0")
void lib_A299B0_00A299B0(const int *ycc, int *rgb)
{
	int y = ((ycc[0] - 16) * 255 + 109) / 219;
	int cb = ycc[1] - 128;
	int cr = ycc[2] - 128;
	int r, g, b;

	r = (int)max(0.0, min(255.0, y + 1.402 * cr));
	g = (int)max(0.0, min(255.0, y - 0.3441 * cb - 0.7141 * cr));
	b = (int)max(0.0, min(255.0, y + 1.772 * cb));
	rgb[0] = r;
	rgb[1] = g;
	rgb[2] = b;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
