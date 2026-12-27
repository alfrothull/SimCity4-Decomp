// flags: icl
typedef struct { unsigned char b, g, r, a; } ARGB;

__forceinline int Round(double value)
{
	int whole = (int)value;
	if (value - (double)whole >= 0.5)
		return whole + 1;
	return whole;
}

// The upper four bits of the rounded luma of a pixel in the low nibble; the upper four bits of its alpha in the high nibble.
#pragma code_seg(".text$00A2B4C0")
unsigned char lib_A2B4C0(const ARGB *pixel)
{
	double luma = pixel->r * 0.299;
	luma += pixel->g * 0.587;
	luma += pixel->b * 0.114;
	return (unsigned char)((pixel->a & 0xf0) | ((Round(luma) >> 4) & 0xf));
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
