// flags: icl
#include <string.h>

#define HEADER_BYTES       8
#define LARGE_SHAPE_BYTES  0x800000
#define PLATFORM_ROTATED   3
#define SHAPE_COMPRESSED   0x80

struct Block_00A1E9C0 {
	unsigned char *data;
	int bytes;
};

struct ShapeEntry_00A1E9C0 {
	int id;
	Block_00A1E9C0 shape;
	int field_0x0c;
	Block_00A1E9C0 block_0x10;
	Block_00A1E9C0 block_0x18;
	Block_00A1E9C0 block_0x20;
	Block_00A1E9C0 block_0x28;
	Block_00A1E9C0 block_0x30;
	Block_00A1E9C0 block_0x38;
	Block_00A1E9C0 block_0x40;
	int flags;
	char pad_0x4c[8];
	int alignMask;
};

struct ShapeSet_00A1E9C0 {
	int count;
	ShapeEntry_00A1E9C0 entries[1];
};

// Stores bytes in the 3-byte "next" field of the block before (when there is one), clears that field of the given block
// and makes it the block before. Does nothing without a block.
void lib_A1D500_00A1E9C0(unsigned char **previous, int *previousBytes, unsigned char *data, int bytes, int platform);
#define LINK(block) lib_A1D500_00A1E9C0(&previous, &previousBytes, (block).data, (block).bytes, platform)
#define LINK_AND_COUNT(block) \
	LINK(block); \
	if (previousBytes == (block).bytes) \
		attachmentBytes += previousBytes;

// Moves the first four bytes of a block behind the next twelve.
__forceinline void rotateHeader_00A1E9C0(unsigned char *data)
{
	unsigned int first = (data[0] << 24) | (data[1] << 16) | (data[2] << 8) | data[3];

	memcpy(data, data + 4, 12);
	data[12] = (unsigned char)(first >> 24);
	data[13] = (unsigned char)(first >> 16);
	data[14] = (unsigned char)(first >> 8);
	data[15] = (unsigned char)first;
}

#pragma code_seg(".text$00A1E9C0")
// Links the blocks of every shape in the set. A large shape goes last, after padding that aligns its pixels. Returns the
// padding of the last large shape.
int lib_A1E9C0_00A1E9C0(ShapeSet_00A1E9C0 *set, int platform, int compressedMask, int mask)
{
	int padding = 0;
	int i;

	for (i = 0; i < set->count; i++) {
		unsigned char *previous = 0;
		int previousBytes = 0;
		int attachmentBytes = 0;

		if (set->entries[i].shape.bytes < LARGE_SHAPE_BYTES) {
			LINK(set->entries[i].shape);
			LINK(set->entries[i].block_0x10);
			LINK(set->entries[i].block_0x40);
			LINK(set->entries[i].block_0x18);
			LINK(set->entries[i].block_0x30);
			LINK(set->entries[i].block_0x28);
			LINK(set->entries[i].block_0x20);
			LINK(set->entries[i].block_0x38);
		} else {
			LINK_AND_COUNT(set->entries[i].block_0x10)
			LINK_AND_COUNT(set->entries[i].block_0x40)
			LINK_AND_COUNT(set->entries[i].block_0x18)
			LINK_AND_COUNT(set->entries[i].block_0x30)
			LINK_AND_COUNT(set->entries[i].block_0x28)
			LINK_AND_COUNT(set->entries[i].block_0x20)
			LINK_AND_COUNT(set->entries[i].block_0x38)
			if (set->entries[i].alignMask)
				mask = set->entries[i].alignMask;
			if (set->entries[i].shape.data && (set->entries[i].shape.data[0] & SHAPE_COMPRESSED))
				padding = ((attachmentBytes + compressedMask + HEADER_BYTES) & ~compressedMask) - attachmentBytes - HEADER_BYTES;
			else
				padding = ((attachmentBytes + mask) & ~mask) - attachmentBytes;
			previousBytes += padding;
			LINK(set->entries[i].shape);
		}
		if (platform == PLATFORM_ROTATED) {
			if (set->entries[i].shape.data)
				rotateHeader_00A1E9C0(set->entries[i].shape.data);
			else if (set->entries[i].block_0x10.data)
				rotateHeader_00A1E9C0(set->entries[i].block_0x10.data);
		}
	}
	return padding;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
