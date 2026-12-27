// flags: icl
extern "C" double cos(double);
extern float g_c1, g_c2, g_c3, g_c4;
extern float g_tab[8][8];
#define PI 3.14159265f
#define SQRT_1_8 0.35355338f	// 1 / sqrt(8), the factor of row and column 0
#pragma code_seg(".text$00A3E040")
// Fills the constants and the 8x8 scale table of the fast DCT.
void lib_A3E040()
{
	int i, j;
	float rowScale;
	g_c1 = cos(PI / 4);
	g_c3 = cos(PI / 8) - cos(3.0 * PI / 8.0);
	g_c4 = cos(PI / 8) + cos(3.0 * PI / 8.0);
	g_c2 = cos(3.0 * PI / 8.0);
	for (i = 0; i < 8; i++) {
		for (j = 0; j < 8; j++) {
			if (i == 0)
				rowScale = SQRT_1_8;
			else
				rowScale = 1.0f / (cos(i * (double)(PI / 16)) * 4.0);
			g_tab[i][j] = j == 0 ? rowScale * SQRT_1_8 : rowScale / (cos(j * (double)(PI / 16)) * 4.0);
		}
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// fixes-bug: wrong constant: 3 * PI / 8 is 0x3FF2D97C88000000 in the original, the old draft had 0x3FF2D97C80000000
// improves: 00A3E040
