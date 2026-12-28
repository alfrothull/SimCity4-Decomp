// flags: o1
// T2K font scaler: reads one glyph with delta-coded points (names follow the public T2K source where known).
#include <setjmp.h>
#include <string.h>

typedef unsigned long uint32;
struct tsiMemObject {
	uint32 stamp1; long numPointers; long maxPointers; void **base; jmp_buf env;
	void *cache[7]; unsigned long cacheSize[7]; int cacheInUse[7]; long nextSlot; uint32 stamp2; uint32 stamp3;
};
struct InputStream;
struct GlyphClass {
	tsiMemObject *mem;      // +0
	short contourCount4;    // +4
	int pointCount8;        // +8
	int f0c, f10;
	short sp0[8], ep0[8];   // +0x14 inline start/end point storage (small glyphs)
	short f34, numContours; // +0x34, +0x36
	short numPoints;        // +0x38
	short *sp, *ep;         // +0x3c, +0x40
	short *x, *y;           // +0x44, +0x48
	unsigned char *onCurve; // +0x4c
	int f50, f54;
	unsigned short *compData; // +0x58
	int compLen;            // +0x5c
	int compCap;            // +0x60
	unsigned char *hints;   // +0x64
	int hintLen;            // +0x68
	short xmin, ymin, xmax, ymax; // +0x6c..+0x72
	short f74;
	unsigned short index;   // +0x76
};

void *tsi_AllocMem(tsiMemObject *t, size_t size);                        // 0x0089A670
void *tsi_ReAllocMem(tsiMemObject *t, void *p, size_t size);             // 0x0089A714
void *tsi_AllocCache(tsiMemObject *t, size_t size, int slot);            // 0x0089A822
short ReadInt16(InputStream *in);                                        // 0x0089A9FA
unsigned short Read255UShort(InputStream *in);                           // 0x0089AE94
void GlyphAllocPoints(GlyphClass *glyph, long pointCount);               // 0x008A2C3A
unsigned char ReadDeltaXY(InputStream *in, short *dx, short *dy);        // 0x008A2180

#pragma code_seg(".text$008A2EBE")
GlyphClass *NewCompoundGlyph(tsiMemObject *mem, InputStream *in, char readHints, short lsb, short advanceWidth, short topBearing, short advanceHeight, long fcc)   // fcc: passed by 0089C590, not read here
{
	short flags, *components;
	GlyphClass *glyph = (GlyphClass *)tsi_AllocCache(mem, 0x78, 0);
	glyph->mem = mem;
	int pointCount = 0, count = 0, i;
	short *xs = 0, *ys;
	glyph->ep = 0;
	glyph->sp = 0;
	glyph->compData = 0;
	glyph->f54 = 0;
	glyph->f50 = 0;
	glyph->f0c = 0;
	glyph->f10 = 0;
	glyph->f34 = 2;
	glyph->contourCount4 = 0;
	glyph->pointCount8 = 0;
	short contourCount = ReadInt16(in);
	glyph->numContours = contourCount;
	glyph->xmin = 0;
	glyph->ymin = 0;
	glyph->xmax = 0;
	glyph->ymax = 0;
	glyph->compLen = 0;
	glyph->hintLen = 0;
	glyph->hints = 0;
	if (contourCount < 0)
	{
		glyph->compCap = 0x400;
		components = (short *)tsi_AllocMem(glyph->mem, glyph->compCap * 2);
		do
		{
			if (count >= glyph->compCap - 10)
			{
				glyph->compCap = glyph->compCap / 2 + glyph->compCap;
				components = (short *)tsi_ReAllocMem(glyph->mem, components, glyph->compCap * 2);
			}
			flags = ReadInt16(in);
			components[count++] = flags;
			components[count++] = ReadInt16(in);
			if (flags & 1)
			{
				components[count++] = ReadInt16(in);
				components[count++] = ReadInt16(in);
			}
			else
			{
				components[count++] = ReadInt16(in);
			}
			if (flags & 8)
			{
				components[count++] = ReadInt16(in);
			}
			else if (flags & 0x40)
			{
				components[count++] = ReadInt16(in);
				components[count++] = ReadInt16(in);
			}
			else if (flags & 0x80)
			{
				components[count++] = ReadInt16(in);
				components[count++] = ReadInt16(in);
				components[count++] = ReadInt16(in);
				components[count++] = ReadInt16(in);
			}
		} while (flags & 0x20);
		glyph->hintLen = 0;
		GlyphAllocPoints(glyph, 0);
		xs = glyph->x;
		ys = glyph->y;
		glyph->compData = (unsigned short *)components;
		glyph->compLen = count;
	}
	else if (contourCount > 0)
	{
		short start = 0;
		if (contourCount <= 8)
		{
			glyph->sp = glyph->sp0;
			glyph->ep = glyph->sp + 8;
		}
		else
		{
			glyph->sp = (short *)tsi_AllocMem(glyph->mem, contourCount * 4);
			glyph->ep = glyph->sp + glyph->numContours;
		}
		for (i = 0; i < glyph->numContours; i++)
		{
			glyph->sp[i] = start;
			glyph->ep[i] = Read255UShort(in) + start;
			start = glyph->ep[i];
			start++;
		}
		glyph->hintLen = 0;
		pointCount = (short)start;
		GlyphAllocPoints(glyph, pointCount);
		xs = glyph->x;
		ys = glyph->y;
		unsigned char *pointFlags = glyph->onCurve;
		glyph->contourCount4 = glyph->numContours;
		glyph->pointCount8 = (short)pointCount;
		short dx, dy;
		short y = 0, x = 0;
		short minX = 0x7fff, maxY = -0x7fff;
		for (i = 0; i < pointCount; i++)
		{
			pointFlags[i] = ReadDeltaXY(in, &dx, &dy);
			x += dx;
			y += dy;
			if (x < minX)
				minX = x;
			if (y > maxY)
				maxY = y;
			xs[i] = x;
			ys[i] = y;
		}
		glyph->xmin = minX;
		glyph->ymax = maxY;
	}
	ys[pointCount] = 0;
	xs[pointCount] = glyph->xmin - lsb;
	ys[pointCount + 1] = 0;
	xs[pointCount + 1] = xs[pointCount] + advanceWidth;
	short middle = (xs[pointCount] + xs[pointCount + 1]) >> 1;
	ys[pointCount + 2] = glyph->ymax + topBearing;
	xs[pointCount + 2] = middle;
	ys[pointCount + 3] = ys[pointCount + 2] - advanceHeight;
	xs[pointCount + 3] = middle;
	glyph->numPoints = pointCount;
	return glyph;
}
#pragma code_seg()
// submitted: alfrothull; model Claude Opus 5.6
// improves: 008A2EBE
