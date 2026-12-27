// flags: icl
// Converts one RGB colour to YCbCr (0..255 each, Cb and Cr around 128).
#pragma code_seg(".text$00A1FCA0")
void lib_A1FCA0(const int *rgb, int *ycc)
{
	double r = rgb[0], g = rgb[1], b = rgb[2];
	int y = (int)(0.299 * r + 0.587 * g + 0.114 * b);
	int cb = (int)(-0.1687 * r - 0.3313 * g + 0.5 * b);
	int cr = (int)(0.5 * r - 0.4187 * g - 0.0813 * b);

	ycc[0] = y;
	ycc[1] = cb + 128;
	ycc[2] = cr + 128;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
