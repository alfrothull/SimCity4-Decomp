// flags: vc6 /O2 /MT /Zl
// LPC synthesis filter of the speech decoder: adds the prediction from the last 12
// output samples to each sample, 12 samples per block.
struct MssDecoder {
	char pad_0x00[0x110];
	float reflection[12];  // 0x110
	float history[12];     // 0x140  newest first
	char pad_0x170[0x510];
	float samples[432];    // 0x680  one frame
};
void MssLpcCoefficients(float *reflection, float *coefficients);   // 0x00871DB0

#pragma code_seg(".text$00871630")
void MssSynthesize(MssDecoder *self, int start, int blocks)
{
	float t[12];
	float *out = &self->samples[start];
	MssLpcCoefficients(self->reflection, t);
	if (blocks <= 0)
		return;
	do {
		out[0] = self->history[11] = t[0] * self->history[0] + t[1] * self->history[1] + t[2] * self->history[2] + t[3] * self->history[3]
			+ t[4] * self->history[4] + t[5] * self->history[5] + t[6] * self->history[6] + t[7] * self->history[7]
			+ t[8] * self->history[8] + t[9] * self->history[9] + t[10] * self->history[10] + t[11] * self->history[11] + out[0];
		out[1] = self->history[10] = t[1] * self->history[0] + t[2] * self->history[1] + t[3] * self->history[2] + t[4] * self->history[3]
			+ t[5] * self->history[4] + t[6] * self->history[5] + t[7] * self->history[6] + t[8] * self->history[7]
			+ t[9] * self->history[8] + t[10] * self->history[9] + t[11] * self->history[10] + t[0] * self->history[11] + out[1];
		out[2] = self->history[9] = t[2] * self->history[0] + t[3] * self->history[1] + t[4] * self->history[2] + t[5] * self->history[3]
			+ t[6] * self->history[4] + t[7] * self->history[5] + t[8] * self->history[6] + t[9] * self->history[7]
			+ t[10] * self->history[8] + t[11] * self->history[9] + t[0] * self->history[10] + t[1] * self->history[11] + out[2];
		out[3] = self->history[8] = t[3] * self->history[0] + t[4] * self->history[1] + t[5] * self->history[2] + t[6] * self->history[3]
			+ t[7] * self->history[4] + t[8] * self->history[5] + t[9] * self->history[6] + t[10] * self->history[7]
			+ t[11] * self->history[8] + t[0] * self->history[9] + t[1] * self->history[10] + t[2] * self->history[11] + out[3];
		out[4] = self->history[7] = t[4] * self->history[0] + t[5] * self->history[1] + t[6] * self->history[2] + t[7] * self->history[3]
			+ t[8] * self->history[4] + t[9] * self->history[5] + t[10] * self->history[6] + t[11] * self->history[7]
			+ t[0] * self->history[8] + t[1] * self->history[9] + t[2] * self->history[10] + t[3] * self->history[11] + out[4];
		out[5] = self->history[6] = t[5] * self->history[0] + t[6] * self->history[1] + t[7] * self->history[2] + t[8] * self->history[3]
			+ t[9] * self->history[4] + t[10] * self->history[5] + t[11] * self->history[6] + t[0] * self->history[7]
			+ t[1] * self->history[8] + t[2] * self->history[9] + t[3] * self->history[10] + t[4] * self->history[11] + out[5];
		out[6] = self->history[5] = t[6] * self->history[0] + t[7] * self->history[1] + t[8] * self->history[2] + t[9] * self->history[3]
			+ t[10] * self->history[4] + t[11] * self->history[5] + t[0] * self->history[6] + t[1] * self->history[7]
			+ t[2] * self->history[8] + t[3] * self->history[9] + t[4] * self->history[10] + t[5] * self->history[11] + out[6];
		out[7] = self->history[4] = t[7] * self->history[0] + t[8] * self->history[1] + t[9] * self->history[2] + t[10] * self->history[3]
			+ t[11] * self->history[4] + t[0] * self->history[5] + t[1] * self->history[6] + t[2] * self->history[7]
			+ t[3] * self->history[8] + t[4] * self->history[9] + t[5] * self->history[10] + t[6] * self->history[11] + out[7];
		out[8] = self->history[3] = t[8] * self->history[0] + t[9] * self->history[1] + t[10] * self->history[2] + t[11] * self->history[3]
			+ t[0] * self->history[4] + t[1] * self->history[5] + t[2] * self->history[6] + t[3] * self->history[7]
			+ t[4] * self->history[8] + t[5] * self->history[9] + t[6] * self->history[10] + t[7] * self->history[11] + out[8];
		out[9] = self->history[2] = t[9] * self->history[0] + t[10] * self->history[1] + t[11] * self->history[2] + t[0] * self->history[3]
			+ t[1] * self->history[4] + t[2] * self->history[5] + t[3] * self->history[6] + t[4] * self->history[7]
			+ t[5] * self->history[8] + t[6] * self->history[9] + t[7] * self->history[10] + t[8] * self->history[11] + out[9];
		out[10] = self->history[1] = t[10] * self->history[0] + t[11] * self->history[1] + t[0] * self->history[2] + t[1] * self->history[3]
			+ t[2] * self->history[4] + t[3] * self->history[5] + t[4] * self->history[6] + t[5] * self->history[7]
			+ t[6] * self->history[8] + t[7] * self->history[9] + t[8] * self->history[10] + t[9] * self->history[11] + out[10];
		out[11] = self->history[0] = t[11] * self->history[0] + t[0] * self->history[1] + t[1] * self->history[2] + t[2] * self->history[3]
			+ t[3] * self->history[4] + t[4] * self->history[5] + t[5] * self->history[6] + t[6] * self->history[7]
			+ t[7] * self->history[8] + t[8] * self->history[9] + t[9] * self->history[10] + t[10] * self->history[11] + out[11];
		out += 12;
	} while (--blocks);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
