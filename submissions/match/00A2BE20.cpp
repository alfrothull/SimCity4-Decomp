// flags: icl
#include <string.h>

#define PAGE8_PITCH        128
#define PAGE32_PITCH       256
#define BLOCK_BYTES        256
// A block is 16x16 8-bit pixels, or 8 rows of 32 bytes on the 32-bit side.
#define BLOCK8_SIZE        16
#define BLOCK32_ROW_BYTES  32
#define BLOCK32_HEIGHT     8
#define PAGE32_BLOCKS_HIGH 4
#define PAGE32_BLOCKS_WIDE 8

extern int lib_blockTable8_B1BC20[PAGE32_BLOCKS_HIGH * PAGE32_BLOCKS_WIDE];
extern int lib_blockTable32_B1BCA0[PAGE32_BLOCKS_HIGH * PAGE32_BLOCKS_WIDE];

void *__stdcall lib_Alloc_90CD3D(int size);
unsigned char __stdcall lib_Free_90CD4A(void *memory);
int lib_A2BD70_00A2BD70(unsigned char *src, unsigned char *dst);

#pragma code_seg(".text$00A2BE20")
// Converts one page of 8-bit pixels, block by block, to the 32-bit page layout.
int lib_A2BE20_00A2BE20(int width, int height, unsigned char *src, unsigned char *dst)
{
	unsigned char srcBlock[BLOCK_BYTES];
	unsigned char dstBlock[BLOCK_BYTES];
	int *blockColumn, *blockRow;
	int blocksWide, blocksHigh;
	int blockX, blockY, row, block, entry;
	unsigned char *from, *to;

	// Position in the 32-bit page of each block number.
	blockColumn = (int *)lib_Alloc_90CD3D(PAGE32_BLOCKS_HIGH * PAGE32_BLOCKS_WIDE * sizeof(int));
	blockRow = (int *)lib_Alloc_90CD3D(PAGE32_BLOCKS_HIGH * PAGE32_BLOCKS_WIDE * sizeof(int));
	entry = 0;
	for (blockY = 0; blockY < PAGE32_BLOCKS_HIGH; blockY++) {
		for (blockX = 0; blockX < PAGE32_BLOCKS_WIDE; blockX++) {
			block = lib_blockTable32_B1BCA0[entry++];
			blockColumn[block] = blockX;
			blockRow[block] = blockY;
		}
	}

	blocksWide = width / BLOCK8_SIZE;
	blocksHigh = height / BLOCK8_SIZE;

	memset(srcBlock, 0, BLOCK_BYTES);
	memset(dstBlock, 0, BLOCK_BYTES);

	for (blockY = 0; blockY < blocksHigh; blockY++) {
		for (blockX = 0; blockX < blocksWide; blockX++) {
			to = srcBlock;
			from = src + PAGE8_PITCH * BLOCK8_SIZE * blockY + BLOCK8_SIZE * blockX;
			block = lib_blockTable8_B1BC20[blockY * blocksWide + blockX];
			for (row = 0; row < BLOCK8_SIZE; row++) {
				memcpy(to, from, BLOCK8_SIZE);
				to += BLOCK8_SIZE;
				from += PAGE8_PITCH;
			}

			lib_A2BD70_00A2BD70(srcBlock, dstBlock);

			from = dstBlock;
			to = dst + PAGE32_PITCH * BLOCK32_HEIGHT * blockRow[block] + BLOCK32_ROW_BYTES * blockColumn[block];
			for (row = 0; row < BLOCK32_HEIGHT; row++) {
				memcpy(to, from, BLOCK32_ROW_BYTES);
				from += BLOCK32_ROW_BYTES;
				to += PAGE32_PITCH;
			}
		}
	}

	lib_Free_90CD4A(blockColumn);
	lib_Free_90CD4A(blockRow);
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
