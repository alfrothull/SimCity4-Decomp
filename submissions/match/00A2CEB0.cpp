// flags: icl
// Byte offset of a pixel in an image stored as 32-byte tiles (64 bytes for 32 bit):
// 4x4 pixels at 32/16/15 bit, 8x4 at 8 bit and 8x8 at 4 bit.
#pragma code_seg(".text$00A2CEB0")
int TiledPixelOffset_00A2CEB0(int x, int y, int width, int bitsPerPixel)
{
	int tilesPerRow, tileY, pixelX, pixelY;
	int offset; // tile column first, then the byte offset

	switch (bitsPerPixel) {
	case 32:
		tilesPerRow = (width + 3) >> 2;
		offset = x >> 2;
		tileY = y >> 2;
		pixelX = x & 3;
		pixelY = y & 3;
		offset = (offset + tileY * tilesPerRow) << 6;
		offset += pixelX * 2;
		return offset + pixelY * 8;
	case 15:
	case 16:
		tilesPerRow = (width + 3) >> 2;
		offset = x >> 2;
		tileY = y >> 2;
		pixelX = x & 3;
		pixelY = y & 3;
		offset = (offset + tileY * tilesPerRow) << 5;
		offset += pixelX * 2;
		return offset + pixelY * 8;
	case 8:
		tilesPerRow = (width + 7) >> 3;
		offset = x >> 3;
		tileY = y >> 2;
		pixelX = x & 7;
		pixelY = y & 3;
		offset = (offset + tileY * tilesPerRow) << 5;
		offset += pixelX;
		return offset + pixelY * 8;
	case 4:
		tilesPerRow = (width + 7) >> 3;
		offset = x >> 3;
		tileY = y >> 3;
		pixelX = x & 7;
		pixelY = y & 7;
		offset = (offset + tileY * tilesPerRow) << 5;
		offset += pixelX >> 1;
		return offset + pixelY * 4;
	}
	return 0;
}
// submitted: alfrothull; model claude-opus-5-6
