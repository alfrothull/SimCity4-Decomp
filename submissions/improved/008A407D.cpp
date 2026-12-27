// flags: o1
// T1_ApplyHints: scales the first..first+count points of a Type 1 glyph, then scales the
// outline points before them through the hint zones (or by the plain scale where there are none), then
// frees the zone tables and resets the hint state.
// (names inferred from use)
#include <string.h>
struct Glyph { char pad_0x00[0x44]; short *oox, *ooy; char pad_0x4c[4]; long *x, *y; };
struct tsiMemObject;
// first entry of a zone start list that has a single zone (X: one X zone; Y: zoneCount is 1); set by
// T1HintDriver, 0x008A489C
const short kSingleZone = -999;
// per zone: the upper bounds of its bands (font units), with a scale and an offset for each band
struct ZoneTable { void *data_0x00; short capacity, count; void *data_0x08; long *offsets; short *tops; long *scales; };
struct ZoneBuffers { void *data_0x00, *data_0x04, *data_0x08; short capacity, count; };
struct ZoneBuffer { void *data; short capacity, count; };
void ReverseContours(Glyph *g, short flag);
extern "C" int FixMul16(int a, int b);
void tsi_DeAllocMem(tsiMemObject *t, void *p);
struct T1H {
	tsiMemObject *mem;
	char pad_0x04[8];
	long scaleX;
	long scaleY;
	char pad_0x14[640];
	long field_0x294;
	long field_0x298;
	long field_0x29c;
	long field_0x2a0;
	char pad_0x2a4[8];
	short zoneCount;
	char pad_0x2ae[2];
	short *zoneStartX;
	char pad_0x2b4[4];
	short *zoneStartY;
	char pad_0x2bc[4];
	void *values_0x2c0;
	char pad_0x2c4[4];
	void *values_0x2c8;
	char pad_0x2cc[4];
	void *values_0x2d0;
	char pad_0x2d4[2];
	short field_0x2d6;
	void *values_0x2d8;
	char pad_0x2dc[2];
	short field_0x2de;
	char pad_0x2e0[6];
	short field_0x2e6;
	char pad_0x2e8[6];
	short field_0x2ee;
	short *topCountX;
	char pad_0x2f4[4];
	short *topCountY;
	char pad_0x2fc[4];
	ZoneTable *zonesX;
	ZoneTable *zonesY;
	ZoneBuffer *bufferA;
	ZoneBuffer *bufferB;
	char pad_0x310[4];
	ZoneBuffers *buffersC;
	ZoneBuffers *buffersD;
	char pad_0x31c[22];
	short field_0x332;
	char pad_0x334[6];
	short field_0x33a;
	char pad_0x33c[16];
	short field_0x34c;
	short field_0x34e;
	short field_0x350;
};
#pragma code_seg(".text$008A407D")
void T1_ApplyHints(T1H *hints, short first, short count, Glyph *g)
{
    long *x, *y;
    short topCount;
    short *oox, *ooy;
    int i, zone, top, start, end;
    if (hints == 0)
    {
        return;
    }
    ReverseContours(g, 0);
    x = g->x;
    y = g->y;
    oox = g->oox;
    ooy = g->ooy;
    start = first;
    end = start + count;
    for (int point = start; point < end; point++)
    {
        x[point] = FixMul16(oox[point], hints->scaleX);
        y[point] = FixMul16(ooy[point], hints->scaleY);
    }
    if (hints->zoneCount == 0)
    {
        for (int point = 0; point < start; point++)
        {
            x[point] = FixMul16(oox[point], hints->scaleX);
            y[point] = FixMul16(ooy[point], hints->scaleY);
        }
    }
    else
    {
        if (hints->zoneStartX[0] == kSingleZone)
        {
            hints->zoneStartX[0] = first;
            hints->zoneStartX[1] = first;
        }
        else
        {
            hints->zoneStartX[hints->zoneCount] = first;
        }
        zone = 0;
        for (i = 0; i < start; i++)
        {
            if (i < hints->zoneStartX[zone + 1])
            {
                if (hints->topCountX[zone] > 0)
                {
                    topCount = hints->topCountX[zone];
                    for (top = 0; top < hints->topCountX[zone]; top++)
                    {
                        if (oox[i] <= hints->zonesX[zone].tops[top])
                        {
                            break;
                        }
                    }
                    if (top != topCount)
                    {
                        x[i] = FixMul16(oox[i], hints->zonesX[zone].scales[top]) +
                            hints->zonesX[zone].offsets[top];
                    }
                    else
                    {
                        x[i] = FixMul16(oox[i], hints->zonesX[zone].scales[topCount]) +
                            hints->zonesX[zone].offsets[hints->topCountX[zone]];
                    }
                }
                else
                {
                    x[i] = FixMul16(oox[i], hints->scaleX);
                }
            }
            else
            {
                zone++;
                i--;
            }
        }
        if (hints->zoneStartY[0] == kSingleZone)
        {
            hints->zoneStartY[0] = first;
            hints->zoneStartY[1] = first;
        }
        else
        {
            hints->zoneStartY[hints->zoneCount] = first;
        }
        zone = 0;
        for (i = 0; i < start; i++)
        {
            if (i < hints->zoneStartY[zone + 1])
            {
                if (hints->topCountY[zone] > 0)
                {
                    topCount = hints->topCountY[zone];
                    for (top = 0; top < hints->topCountY[zone]; top++)
                    {
                        if (ooy[i] <= hints->zonesY[zone].tops[top])
                        {
                            break;
                        }
                    }
                    if (top != topCount)
                    {
                        y[i] = FixMul16(ooy[i], hints->zonesY[zone].scales[top]) +
                            hints->zonesY[zone].offsets[top];
                    }
                    else
                    {
                        y[i] = FixMul16(ooy[i], hints->zonesY[zone].scales[topCount]) +
                            hints->zonesY[zone].offsets[hints->topCountY[zone]];
                    }
                }
                else
                {
                    y[i] = FixMul16(ooy[i], hints->scaleY);
                }
            }
            else
            {
                zone++;
                i--;
            }
        }
    }
    hints->field_0x294 = 0;
    hints->field_0x298 = 0;
    hints->field_0x29c = 0;
    hints->field_0x2a0 = 0;
    hints->field_0x2e6 = 0;
    hints->field_0x2ee = 0;
    hints->field_0x2d6 = 0;
    hints->field_0x2de = 0;
    hints->field_0x34c = 0;
    hints->field_0x332 = 0;
    hints->field_0x33a = 0;
    hints->field_0x34e = 0;
    hints->field_0x350 = 0;
    memset(hints->values_0x2d8, 0, 0x28);
    memset(hints->values_0x2d0, 0, 0x28);
    memset(hints->values_0x2c8, 0, 0x28);
    memset(hints->values_0x2c0, 0, 0x28);
    tsi_DeAllocMem(hints->mem, hints->zoneStartX);
    tsi_DeAllocMem(hints->mem, hints->zoneStartY);
    tsi_DeAllocMem(hints->mem, hints->topCountX);
    tsi_DeAllocMem(hints->mem, hints->topCountY);
    for (int freed = 0; freed < hints->zoneCount; freed++) {
        tsi_DeAllocMem(hints->mem, hints->zonesX[freed].data_0x00);
        tsi_DeAllocMem(hints->mem, hints->zonesX[freed].data_0x08);
        tsi_DeAllocMem(hints->mem, hints->zonesX[freed].offsets);
        tsi_DeAllocMem(hints->mem, hints->zonesX[freed].tops);
        tsi_DeAllocMem(hints->mem, hints->zonesX[freed].scales);
        tsi_DeAllocMem(hints->mem, hints->zonesY[freed].data_0x00);
        tsi_DeAllocMem(hints->mem, hints->zonesY[freed].data_0x08);
        tsi_DeAllocMem(hints->mem, hints->zonesY[freed].offsets);
        tsi_DeAllocMem(hints->mem, hints->zonesY[freed].tops);
        tsi_DeAllocMem(hints->mem, hints->zonesY[freed].scales);
        if (hints->bufferA[freed].count)
            tsi_DeAllocMem(hints->mem, hints->bufferA[freed].data);
        if (hints->bufferB[freed].count)
            tsi_DeAllocMem(hints->mem, hints->bufferB[freed].data);
        if (hints->buffersC[freed].count) {
            tsi_DeAllocMem(hints->mem, hints->buffersC[freed].data_0x00);
            tsi_DeAllocMem(hints->mem, hints->buffersC[freed].data_0x04);
            tsi_DeAllocMem(hints->mem, hints->buffersC[freed].data_0x08);
        }
        if (hints->buffersD[freed].count) {
            tsi_DeAllocMem(hints->mem, hints->buffersD[freed].data_0x00);
            tsi_DeAllocMem(hints->mem, hints->buffersD[freed].data_0x04);
            tsi_DeAllocMem(hints->mem, hints->buffersD[freed].data_0x08);
        }
    }
    hints->zoneCount = 0;
    tsi_DeAllocMem(hints->mem, hints->zonesX);
    tsi_DeAllocMem(hints->mem, hints->zonesY);
    tsi_DeAllocMem(hints->mem, hints->bufferA);
    tsi_DeAllocMem(hints->mem, hints->bufferB);
    tsi_DeAllocMem(hints->mem, hints->buffersC);
    tsi_DeAllocMem(hints->mem, hints->buffersD);
    ReverseContours(g, 1);
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 008A407D
