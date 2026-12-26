// flags: icl
void lib_A1F770_00A1F800(float *y, float *u, float *v, float r, float g, float b);
__forceinline int RoundToByte_00A1F800(float value)
{
	int i = (int)(value + 0.5f);
	if (i < 0)
		i = 0;
	else if (i > 255)
		i = 255;
	return i;
}
#pragma code_seg(".text$00A1F800")
void lib_A1F800_00A1F800(unsigned char *yuyv, const unsigned char *previous, const unsigned char *left,
	const unsigned char *right, const unsigned char *next)
{
	float r0 = previous[2], g0 = previous[1], b0 = previous[0];
	float r1 = left[2], g1 = left[1], b1 = left[0];
	float r2 = right[2], g2 = right[1], b2 = right[0];
	float r3 = next[2], g3 = next[1], b3 = next[0];
	float y0, u0, v0;
	float y1, u1, v1;
	float y2, u2, v2;
	float y3, u3, v3;
	float u, v;

	lib_A1F770_00A1F800(&y0, &u0, &v0, r0, g0, b0);
	lib_A1F770_00A1F800(&y1, &u1, &v1, r1, g1, b1);
	lib_A1F770_00A1F800(&y2, &u2, &v2, r2, g2, b2);
	lib_A1F770_00A1F800(&y3, &u3, &v3, r3, g3, b3);
	u = (u1 + u2) * 0.5f;
	v = (v1 + v2) * 0.5f;
	yuyv[0] = RoundToByte_00A1F800(y1);
	yuyv[1] = RoundToByte_00A1F800(u);
	yuyv[2] = RoundToByte_00A1F800(y2);
	yuyv[3] = RoundToByte_00A1F800(v);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
