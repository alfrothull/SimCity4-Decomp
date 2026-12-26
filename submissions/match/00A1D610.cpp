// flags: icl

// Files of this platform use only the two 24-bit codes tested below; everything else is 8-bit.
#define PLATFORM_3 3

// The high bit of a shape's code marks a compressed shape.
#define SHAPE_CODE_MASK 0x7f

#pragma code_seg(".text$00A1D610")
// Bits per pixel of the image or palette whose header starts at shape. The first header byte is its
// pixel code; unknown codes count as 8 bits.
int lib_A1D610_00A1D610(unsigned char *shape, int platform)
{
	int bpp;

	if (platform != PLATFORM_3) {
		switch (shape[0] & SHAPE_CODE_MASK) {
		case 0x01: bpp = 4; break;
		case 0x02: bpp = 8; break;
		case 0x03: bpp = 15; break;
		case 0x04: bpp = 24; break;
		case 0x05: bpp = 32; break;
		case 0x10: bpp = 4; break;
		case 0x11: bpp = 8; break;
		case 0x12: bpp = 8; break;
		case 0x13: bpp = 16; break;
		case 0x14: bpp = 16; break;
		case 0x15: bpp = 15; break;
		case 0x16: bpp = 32; break;
		case 0x18: bpp = 4; break;
		case 0x19: bpp = 8; break;
		case 0x1a: bpp = 16; break;
		case 0x1c: bpp = 12; break;
		case 0x1e: bpp = 4; break;
		case 0x20: bpp = 15; break;
		case 0x21: bpp = 32; break;
		case 0x22: bpp = 24; break;
		case 0x23: bpp = 16; break;
		case 0x24: bpp = 24; break;
		case 0x27: bpp = 16; break;
		case 0x28: bpp = 16; break;
		case 0x29: bpp = 16; break;
		case 0x2a: bpp = 32; break;
		case 0x2c: bpp = 32; break;
		case 0x2d: bpp = 16; break;
		case 0x2e: bpp = 32; break;
		case 0x30: bpp = 16; break;
		case 0x31: bpp = 16; break;
		case 0x32: bpp = 15; break;
		case 0x38: bpp = 32; break;
		case 0x39: bpp = 15; break;
		case 0x40: bpp = 4; break;
		case 0x41: bpp = 8; break;
		case 0x42: bpp = 16; break;
		case 0x43: bpp = 24; break;
		case 0x44: bpp = 1; break;
		case 0x58: bpp = 4; break;
		case 0x59: bpp = 8; break;
		case 0x5a: bpp = 15; break;
		case 0x5b: bpp = 16; break;
		case 0x5c: bpp = 16; break;
		case 0x5d: bpp = 24; break;
		case 0x5e: bpp = 32; break;
		case 0x60: bpp = 4; break;
		case 0x61: bpp = 8; break;
		case 0x62: bpp = 8; break;
		case 0x63: bpp = 4; break;
		case 0x64: bpp = 8; break;
		case 0x65: bpp = 16; break;
		case 0x66: bpp = 24; break;
		case 0x67: bpp = 16; break;
		case 0x68: bpp = 16; break;
		case 0x6a: bpp = 32; break;
		case 0x6c: bpp = 12; break;
		case 0x6d: bpp = 16; break;
		case 0x78: bpp = 16; break;
		case 0x79: bpp = 4; break;
		case 0x7a: bpp = 4; break;
		case 0x7b: bpp = 8; break;
		case 0x7d: bpp = 32; break;
		case 0x7e: bpp = 15; break;
		case 0x7f: bpp = 24; break;
		default: bpp = 8; break;
		}
	} else {
		switch (shape[0]) {
		case 0x22: bpp = 24; break;
		case 0x24: bpp = 24; break;
		default: bpp = 8; break;
		}
	}
	return bpp;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
