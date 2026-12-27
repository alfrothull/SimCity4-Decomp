// flags: icl
extern float g_dctC4_BAE3A0;		// cos(pi / 4)
extern float g_dctC6_BAE3A4;		// cos(3 pi / 8)
extern float g_dctC2minusC6_BAE3A8;	// cos(pi / 8) - cos(3 pi / 8)
extern float g_dctC2plusC6_BAE3AC;	// cos(pi / 8) + cos(3 pi / 8)
extern float g_dctScale_BAE2A0[8][8];

// Fast forward DCT of 8 values that are s floats apart: 5 multiplications; the results still need the scale factors.
#define FDCT8(in, out, s) \
	float tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7, tmp10, tmp11, tmp12, tmp13; \
	float z1, z2, z4, z5, z11, z13; \
	tmp0 = (in)[0 * (s)] + (in)[7 * (s)]; \
	tmp1 = (in)[1 * (s)] + (in)[6 * (s)]; \
	tmp2 = (in)[2 * (s)] + (in)[5 * (s)]; \
	tmp3 = (in)[3 * (s)] + (in)[4 * (s)]; \
	tmp10 = tmp0 + tmp3; \
	tmp11 = tmp1 + tmp2; \
	tmp12 = tmp1 - tmp2; \
	tmp13 = tmp0 - tmp3; \
	z1 = (tmp12 + tmp13) * g_dctC4_BAE3A0; \
	(out)[0 * (s)] = tmp10 + tmp11; \
	(out)[4 * (s)] = tmp10 - tmp11; \
	(out)[2 * (s)] = tmp13 + z1; \
	(out)[6 * (s)] = tmp13 - z1; \
	tmp4 = (in)[3 * (s)] - (in)[4 * (s)]; \
	tmp5 = (in)[2 * (s)] - (in)[5 * (s)]; \
	tmp6 = (in)[1 * (s)] - (in)[6 * (s)]; \
	tmp7 = (in)[0 * (s)] - (in)[7 * (s)]; \
	tmp10 = tmp4 + tmp5; \
	tmp11 = tmp5 + tmp6; \
	tmp12 = tmp6 + tmp7; \
	z5 = g_dctC6_BAE3A4 * (tmp10 - tmp12); \
	z2 = g_dctC2minusC6_BAE3A8 * tmp10 + z5; \
	z1 = tmp11 * g_dctC4_BAE3A0; \
	z4 = g_dctC2plusC6_BAE3AC * tmp12 + z5; \
	z11 = tmp7 + z1; \
	z13 = tmp7 - z1; \
	(out)[5 * (s)] = z13 + z2; \
	(out)[1 * (s)] = z11 + z4; \
	(out)[7 * (s)] = z11 - z4; \
	(out)[3 * (s)] = z13 - z2;

// Column pass. inline, not forced: the compiler expands only the last five of the eight calls below.
inline void lib_A407F0(float *in, float *out)
{
	FDCT8(in, out, 8)
}

__forceinline void fdctRow(float *in, float *out)
{
	FDCT8(in, out, 1)
}

// Forward DCT of an 8x8 block: columns, rows, then scaling and rounding to int (the cast truncates).
#pragma code_seg(".text$00A3BA50")
void lib_A3BA50(float *in, int *out)
{
	float cols[8][8];
	float freq[8][8];
	int i, j;
	lib_A407F0(in + 0, cols[0] + 0);
	lib_A407F0(in + 1, cols[0] + 1);
	lib_A407F0(in + 2, cols[0] + 2);
	lib_A407F0(in + 3, cols[0] + 3);
	lib_A407F0(in + 4, cols[0] + 4);
	lib_A407F0(in + 5, cols[0] + 5);
	lib_A407F0(in + 6, cols[0] + 6);
	lib_A407F0(in + 7, cols[0] + 7);
	fdctRow(cols[0], freq[0]);
	fdctRow(cols[1], freq[1]);
	fdctRow(cols[2], freq[2]);
	fdctRow(cols[3], freq[3]);
	fdctRow(cols[4], freq[4]);
	fdctRow(cols[5], freq[5]);
	fdctRow(cols[6], freq[6]);
	fdctRow(cols[7], freq[7]);
	for (i = 0; i < 8; i++) {
		int *row = out + i * 8;
		for (j = 0; j < 8; j++)
			row[j] = (int)(freq[i][j] * g_dctScale_BAE2A0[i][j] + 0.5f);
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
