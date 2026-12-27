// flags: o1
// T2K font scaler: set-up of a scale record (names inferred).
extern "C" int FixDiv16(int a, int b);   // 0x008A1D6C
struct FixRec {
	short num;       // +0, reduced numerator (valid when it fits in 16 bits)
	short shift;     // +2, position of the lowest set bit of the denominator
	int den;         // +4
	int halfDen;     // +8, for rounding
	int quotient;    // +0xc, 16.16
	short mode;      // +0x10, 0: den is a power of two, 1: general division, 2: use the quotient
};

// Prepares the scale factor (a * 64) / b: removes common factors of two and picks the cheapest way to apply it.
#pragma code_seg(".text$0089AF4E")
void MakeFixRec(int a, int b, FixRec *rec)
{
	int num = a << 6;
	int bits = num | b;
	while (!(bits & 1)) {
		bits = b >> 1;
		b = bits;
		num >>= 1;
		bits |= num;
	}
	int halfDen = b >> 1;
	rec->mode = 2;
	rec->quotient = FixDiv16(num, b);
	if (num > -0x8000 && num < 0x8000) {
		rec->num = num;
		int shift;
		for (shift = 0; !((b >> (short)shift) & 1); shift++)
			;
		rec->shift = shift;
		rec->mode = (b >> shift) != 1;
		rec->den = b;
		rec->halfDen = halfDen;
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
