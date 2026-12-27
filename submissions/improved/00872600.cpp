// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
// Mixer pipeline stage: feedback delay line (comb filter), four samples at a time.
typedef struct STAGE STAGE;
typedef int (*STAGEPROC)(STAGE *s, int n, void *a, void *b, int flag);
typedef void (*STAGEREL)(STAGE *s);
struct STAGE {
	STAGEPROC proc;          // +0x00
	STAGEREL rel;            // +0x04
	STAGE *up;               // +0x08
	int f0c, f10, f14;       // +0x0c..
	char c18, c19;
	unsigned char c1a;       // +0x1a
	char c1b;                // +0x1b
};
typedef struct CombStage {
	STAGE b;
	float *hist;             // +0x1c
	int f20;                 // +0x20
	int pos;                 // +0x24
	int len;                 // +0x28
	float fb;                // +0x2c
	float gain;              // +0x30
} CombStage;
#pragma code_seg(".text$00872600")
int MssProc_872600(CombStage *s, int n, float *src, float *dst, int flag)
{
	int rem;
	int chunk;
	if (s->b.up != 0) {
		int got = s->b.up->proc(s->b.up, n, dst, src, s->b.c1a);
		if (got <= 0)
			return got;
	}
	for (rem = n; rem > 0; rem -= chunk) {
		float *end;
		if (s->pos >= s->len)
			s->pos = 0;
		chunk = s->len - s->pos;
		if (chunk > rem)
			chunk = rem;
		end = dst + chunk;
		if (dst < end) {
			float *h = s->hist + s->pos;
			float *in = src;
			do {
				float f0 = s->fb * h[0] + in[0] + 1e-20f;
				float f1 = h[1] * s->fb + in[1] + 1e-20f;
				float f2 = s->fb * h[2] + in[2] + 1e-20f;
				float f3 = s->fb * h[3] + in[3] + 1e-20f;
				dst[0] = f0 * s->gain + h[0];
				dst[1] = f1 * s->gain + h[1];
				dst[2] = f2 * s->gain + h[2];
				dst[3] = f3 * s->gain + h[3];
				h[0] = f0;
				h[2] = f2;
				h[1] = f1;
				h[3] = f3;
				in += 4;
				dst += 4;
				h += 4;
			} while (dst < end);
		}
		src += chunk;
		s->pos += chunk;
		dst = end;
	}
	return n;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00872600
