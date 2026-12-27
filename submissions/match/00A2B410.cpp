// flags: icl
typedef struct { unsigned char b, g, r, a; } ARGB;

__forceinline int Round(double value)
{
	int whole = (int)value;
	if (value - (double)whole >= 0.5)
		return whole + 1;
	return whole;
}

// Luma of a pixel, rounded, in the low byte; its alpha in the high byte.
#pragma code_seg(".text$00A2B410")
unsigned short lib_A2B410(const ARGB *pixel)
{
	double luma = pixel->r * 0.299;
	luma += pixel->g * 0.587;
	luma += pixel->b * 0.114;
	return (unsigned short)(Round(luma) | (pixel->a << 8));
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
