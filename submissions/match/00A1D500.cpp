// flags: icl
// GIMEX (EA image library), names are guesses from what the code does. The blocks of a shape form a chain; the 3 bytes behind a
// block's first byte hold the distance to the next one.
void lib_A2DDE0_00A1D500(unsigned char *p, unsigned int value, int n, int platform);   // stores n bytes in the platform's order
// Links the block before to a new block: its distance is the size of the block before, or 0 if that is above 0x7fffff.
// The new block ends the chain and is remembered.
#pragma code_seg(".text$00A1D500")
void lib_A1D500(unsigned char **previous, int *previousBytes, unsigned char *data, int bytes, int platform)
{
	if (data) {
		if (*previous) {
			int distance = *previousBytes;
			if (distance > 0x7fffff)
				distance = 0;
			lib_A2DDE0_00A1D500(*previous + 1, distance, 3, platform);
		}
		lib_A2DDE0_00A1D500(data + 1, 0, 3, platform);
		*previous = data;
		*previousBytes = bytes;
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
