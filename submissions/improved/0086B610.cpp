// Mixes 16 samples into the output while the volume ramps from `from` to `to` (steps of 1/17).
#pragma code_seg(".text$0086B610")
void FUN_0086b610(float from, float to, float *in, float *out)
{
	float step = (to - from) * 0.05882353f;
	out[0] += (from + step) * in[0];
	out[1] += (step + step + from) * in[1];
	out[2] += (3.0f * step + from) * in[2];
	out[3] += (4.0f * step + from) * in[3];
	out[4] += (5.0f * step + from) * in[4];
	out[5] += (6.0f * step + from) * in[5];
	out[6] += (7.0f * step + from) * in[6];
	out[7] += (8.0f * step + from) * in[7];
	out[8] += (9.0f * step + from) * in[8];
	out[9] += (10.0f * step + from) * in[9];
	out[10] += (11.0f * step + from) * in[10];
	out[11] += (12.0f * step + from) * in[11];
	out[12] += (13.0f * step + from) * in[12];
	out[13] += (14.0f * step + from) * in[13];
	out[14] += (15.0f * step + from) * in[14];
	out[15] += (16.0f * step + from) * in[15];
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0086B610
// cleaner: real parameter types and names, only this function, no generated types
