// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
struct Ramp { int current; int target; };
struct Em {
	unsigned char on;
	unsigned char b1;
	char pad_0x2[2];
	float level[4];			// +0x04, one per output channel
	float targetLevel[4];	// +0x14
	Ramp ramp_0x24;			// +0x24
	int f2c;
	void *list;
	char pad_0x34[0x1c];
};
struct MG { char x; unsigned char channels; };
extern Em *g_b52a78;
extern MG g_b52884;
#pragma code_seg(".text$0086BE20")
void G127_Reset_0086BE20(int i)
{
	Em *e = &g_b52a78[i];
	Ramp *ramp = &e->ramp_0x24;
	int j;
	e->f2c = 0;
	e->b1 = 0;
	ramp->current = ramp->target;
	for (j = 0; j < g_b52884.channels; j++)
		e->level[j] = e->targetLevel[j];
	e->on = 2;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
