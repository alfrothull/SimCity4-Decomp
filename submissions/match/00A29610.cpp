// flags: icl
void lib_A29590_00A29610(float *r, float *g, float *b, float y, float cb, float cr);
__forceinline int RoundToByte_00A29610(float value)
{
	int i = (int)(value + 0.5f);
	if (i < 0)
		i = 0;
	else if (i > 255)
		i = 255;
	return i;
}
#pragma code_seg(".text$00A29610")
void lib_A29610_00A29610(unsigned char *bgra, const unsigned char *yuyv)
{
	float y0 = yuyv[0];
	float cb = yuyv[1];
	float y1 = yuyv[2];
	float cr = yuyv[3];
	float r, g, b;

	lib_A29590_00A29610(&r, &g, &b, y0, cb, cr);
	bgra[3] = 255;
	bgra[2] = RoundToByte_00A29610(r);
	bgra[1] = RoundToByte_00A29610(g);
	bgra[0] = RoundToByte_00A29610(b);
	lib_A29590_00A29610(&r, &g, &b, y1, cb, cr);
	bgra[7] = 255;
	bgra[6] = RoundToByte_00A29610(r);
	bgra[5] = RoundToByte_00A29610(g);
	bgra[4] = RoundToByte_00A29610(b);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
