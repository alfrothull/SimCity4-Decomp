// flags: o1
// T1AddZones (T2K Type 1 hinting): scales a list of stem snap values into zones
// that do not overlap, then merges in the zone of the standard stem width x.

struct Zone
{
	long lo, hi, v;
};

struct T1Cache   // TODO(layout): only the fields used here (same object as New_T1Cache's)
{
	char pad_0x0[0x31c];
	long snapThreshold;         // +0x31c
	long snapRound;             // +0x320
	long snapMask;              // +0x324
};

long FixMul16(long a, long b);   // 0x008A1C52

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#pragma code_seg(".text$008A35EA")
void T1AddZones(T1Cache *t, long scale, long *vals, int n, long x, Zone *z, int *outN)
{
	int i, j, k;
	long v, lo, hi, snap;
	for (i = 0; i < n; i++)
	{
		v = FixMul16(vals[i], scale);
		lo = v - 0x10;
		hi = v + 0x10;
		if (i > 0 && z[i - 1].hi > lo)
		{
			if (z[i - 1].hi > v)
				z[i - 1].hi = v;
			if (lo < z[i - 1].v)
				lo = z[i - 1].v;
			z[i - 1].hi = (z[i - 1].hi + lo) >> 1;
			lo = z[i - 1].hi;
		}
		z[i].hi = hi;
		z[i].lo = lo;
		z[i].v = v;
	}
	if (x <= 0)
	{
		*outN = n;
		return;
	}
	v = FixMul16(x, scale);
	snap = t->snapThreshold;
	if (v >= snap)
		snap = (t->snapRound + v) & t->snapMask;
	long bottom = v - 0x17, limit = snap - 0x2e;
	lo = MAX(bottom, limit);
	if (lo > v)
		lo = v;
	hi = v + 0x46 < snap + 0x58 ? v + 0x46 : snap + 0x58;
	if (hi < v)
		hi = v;
	k = 0;
	for (j = 0; j < n; j++)
	{
		if (z[j].v >= lo && z[j].v <= hi)
		{
			if (z[j].lo < lo)
				lo = z[j].lo;
			if (z[j].hi > hi)
				hi = z[j].hi;
		}
		else
		{
			z[k] = z[j];
			k++;
		}
	}
	j = k - 1;
	while (j >= 0 && z[j].v > v)
	{
		z[j + 1] = z[j];
		j--;
	}
	if (j >= 0 && lo < z[j].hi)
		lo = z[j].hi;
	j++;
	if (j < k && hi > z[j].lo)
		hi = z[j].hi;
	z[j].lo = lo;
	z[j].hi = hi;
	z[j].v = v;
	*outN = k + 1;
}
#pragma code_seg()
// submitted: alfrothull; model Claude Opus 5.6
