// flags: icl

#define PLATFORM_3 3

// The high bit of a shape's code marks a compressed shape.
#define SHAPE_CODE_MASK 0x7f

// Kinds of chunk in a shape file; kinds 3 to 8 are attachments.
#define KIND_UNKNOWN 0
#define KIND_IMAGE   1
#define KIND_PALETTE 2

#pragma code_seg(".text$00A25BA0")
// Kind of the chunk whose header starts at shape, from the code in its first byte.
int lib_A25BA0_00A25BA0(unsigned char *shape, int platform)
{
	int kind;

	if (platform != PLATFORM_3) {
		switch (shape[0] & SHAPE_CODE_MASK) {
		case 0x01: kind = KIND_IMAGE; break;
		case 0x02: kind = KIND_IMAGE; break;
		case 0x03: kind = KIND_IMAGE; break;
		case 0x04: kind = KIND_IMAGE; break;
		case 0x05: kind = KIND_IMAGE; break;
		case 0x10: kind = KIND_IMAGE; break;
		case 0x11: kind = KIND_IMAGE; break;
		case 0x12: kind = KIND_IMAGE; break;
		case 0x13: kind = KIND_IMAGE; break;
		case 0x14: kind = KIND_IMAGE; break;
		case 0x15: kind = KIND_IMAGE; break;
		case 0x16: kind = KIND_IMAGE; break;
		case 0x18: kind = KIND_IMAGE; break;
		case 0x19: kind = KIND_IMAGE; break;
		case 0x1a: kind = KIND_IMAGE; break;
		case 0x1c: kind = KIND_IMAGE; break;
		case 0x1e: kind = KIND_IMAGE; break;
		case 0x20: kind = KIND_PALETTE; break;
		case 0x21: kind = KIND_PALETTE; break;
		case 0x22: kind = KIND_PALETTE; break;
		case 0x23: kind = KIND_PALETTE; break;
		case 0x24: kind = KIND_PALETTE; break;
		case 0x27: kind = KIND_PALETTE; break;
		case 0x28: kind = KIND_PALETTE; break;
		case 0x29: kind = KIND_PALETTE; break;
		case 0x2a: kind = KIND_PALETTE; break;
		case 0x2c: kind = KIND_PALETTE; break;
		case 0x2d: kind = KIND_PALETTE; break;
		case 0x2e: kind = KIND_PALETTE; break;
		case 0x30: kind = KIND_PALETTE; break;
		case 0x31: kind = KIND_PALETTE; break;
		case 0x32: kind = KIND_PALETTE; break;
		case 0x33: kind = KIND_PALETTE; break;
		case 0x38: kind = KIND_PALETTE; break;
		case 0x39: kind = KIND_PALETTE; break;
		case 0x40: kind = KIND_IMAGE; break;
		case 0x41: kind = KIND_IMAGE; break;
		case 0x42: kind = KIND_IMAGE; break;
		case 0x43: kind = KIND_IMAGE; break;
		case 0x44: kind = KIND_IMAGE; break;
		case 0x58: kind = KIND_IMAGE; break;
		case 0x59: kind = KIND_IMAGE; break;
		case 0x5a: kind = KIND_IMAGE; break;
		case 0x5b: kind = KIND_IMAGE; break;
		case 0x5c: kind = KIND_IMAGE; break;
		case 0x5d: kind = KIND_IMAGE; break;
		case 0x5e: kind = KIND_IMAGE; break;
		case 0x60: kind = KIND_IMAGE; break;
		case 0x61: kind = KIND_IMAGE; break;
		case 0x62: kind = KIND_IMAGE; break;
		case 0x63: kind = KIND_IMAGE; break;
		case 0x64: kind = KIND_IMAGE; break;
		case 0x65: kind = KIND_IMAGE; break;
		case 0x66: kind = KIND_IMAGE; break;
		case 0x67: kind = KIND_IMAGE; break;
		case 0x68: kind = KIND_IMAGE; break;
		case 0x69: kind = 8; break;
		case 0x6a: kind = KIND_IMAGE; break;
		case 0x6b: kind = 6; break;
		case 0x6c: kind = KIND_IMAGE; break;
		case 0x6d: kind = KIND_IMAGE; break;
		case 0x6e: kind = 5; break;
		case 0x6f: kind = 4; break;
		case 0x70: kind = 7; break;
		case 0x78: kind = KIND_IMAGE; break;
		case 0x79: kind = KIND_IMAGE; break;
		case 0x7a: kind = KIND_IMAGE; break;
		case 0x7b: kind = KIND_IMAGE; break;
		case 0x7c: kind = 3; break;
		case 0x7d: kind = KIND_IMAGE; break;
		case 0x7e: kind = KIND_IMAGE; break;
		case 0x7f: kind = KIND_IMAGE; break;
		default: kind = KIND_UNKNOWN; break;
		}
	} else {
		switch (shape[0]) {
		case 0x22: kind = KIND_PALETTE; break;
		case 0x6f: kind = 4; break;
		case 0x70: kind = 7; break;
		case 0x7c: kind = 3; break;
		default: kind = KIND_IMAGE; break;
		}
	}
	return kind;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
