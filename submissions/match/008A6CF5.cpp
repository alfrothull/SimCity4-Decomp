// flags: o1
// T2K font scaler: create the TrueType hinting context of a font: storage, control values,
// the font's two set-up programs, the twilight zone; then run the font program.
// Names inferred; only the fields used here are known.

struct Memory;              // allocator of the font scaler
struct InputStream;

struct DirEntry
{
	Memory *mem;            // +0x00
	long tag;               // +0x04
	long checkSum;          // +0x08
	long offset;            // +0x0C
	long length;            // +0x10
};

struct MaxProfile           // the font's 'maxp' table
{
	char pad_0x0[0xa];
	unsigned short maxPoints;               // +0x0A
	unsigned short maxContours;             // +0x0C
	unsigned short maxCompositePoints;      // +0x0E
	unsigned short maxCompositeContours;    // +0x10
	unsigned short maxZones;                // +0x12
	short maxTwilightPoints;                // +0x14
	unsigned short maxStorage;              // +0x16
	unsigned short maxFunctionDefs;         // +0x18
	unsigned short maxInstructionDefs;      // +0x1A
	unsigned short maxStackElements;        // +0x1C
};

struct Font
{
	char pad_0x0[0x40];
	MaxProfile *maxp;       // +0x40
};

struct Zone                 // point zone of the TrueType interpreter
{
	long *curX;             // +0x00
	long *curY;             // +0x04
	long *orgX;             // +0x08
	long *orgY;             // +0x0C
	short *orusX;           // +0x10
	short *orusY;           // +0x14
	unsigned char *flags;   // +0x18
	short contourCount;     // +0x1C
	short firstContour;     // +0x1E
	short *startPoints;     // +0x20
	short *endPoints;       // +0x24
	unsigned char *touch;   // +0x28
};

struct GraphicsState        // 0x34 bytes
{
	long minimumDistance;   // +0x00
	long field_0x04;
	long field_0x08;
	long scanControl;       // +0x0C
	long field_0x10;
	long field_0x14;
	long (*round)(long);    // +0x18
	char pad_0x1c[0x2a - 0x1c];
	short deltaBase;        // +0x2A
	short deltaShift;       // +0x2C
	short field_0x2e;
	short field_0x30;
	unsigned char autoFlip; // +0x32
};

struct GlobalGS
{
	long *stack;                  // +0x00
	long *storage;                // +0x04
	long *cvt;                    // +0x08 (scaled)
	char pad_0xc[0x24 - 0xc];
	GraphicsState gs;             // +0x24
	GraphicsState defaultGS;      // +0x58
	void *interpreter;            // +0x8C
	void *functionDefs;           // +0x90
	void *instructionDefs;        // +0x94
	int (*scale)(char *, int);    // +0x98
	unsigned char *programs[2];   // +0x9C ('prep', 'fpgm')
	char pad_0xa4[0xc8 - 0xa4];
	unsigned char initDone;       // +0xC8
	unsigned char field_0xc9;     // +0xC9
	char pad_0xca[2];
	long cvtCount;                // +0xCC
	MaxProfile *maxp;             // +0xD0
};

struct HintCtx
{
	Memory *mem;                  // +0x00
	long xppem;                   // +0x04
	long yppem;                   // +0x08
	short *cvtIn;                 // +0x0C
	long cvtCount;                // +0x10
	char *work;                   // +0x14 (room for the unhinted points and the touch flags)
	GlobalGS g;                   // +0x18
	unsigned short unitsPerEm;    // +0xEC
	short twilightPoints;         // +0xEE
	long programLengths[2];       // +0xF0
	short twilightStart;          // +0xF8
	short twilightEnd;            // +0xFA
	Zone twilight;                // +0xFC
	char pad_0x128[0x154 - 0x128];
};

void *AllocMem(Memory *mem, unsigned int size);                 // 0x0089A670
unsigned short GetUnitsPerEm(Font *font);                       // 0x0089C1FF
DirEntry *FindTable(Font *font, long tag);                      // 0x0089C233
InputStream *NewInputStream(Memory *mem, InputStream *in, long offset, long length, int flag, int *error);   // 0x0089ABAD
void DeleteInputStream(InputStream *in, int *error);            // 0x0089AE0C
void SeekInputStream(InputStream *in, long offset);             // 0x0089ADD0
void ReadBytes(InputStream *in, void *dst, long count);         // 0x0089AA77
short ReadInt16(InputStream *in);                               // 0x0089A9FA
extern "C" {
void InitInterpreter(GlobalGS *g);                              // 0x008AE57B
long RoundToGrid(long value);                                   // 0x008AB5A6
int RunProgram(Zone *zones, unsigned char *ip, unsigned char *end, GlobalGS *g, void *trace);   // 0x008ABAB8
}

#pragma code_seg(".text$008A6CF5")
HintCtx *NewHintCtx(Memory *mem, InputStream *in, Font *font)
{
	HintCtx *hc = (HintCtx *)AllocMem(mem, sizeof(HintCtx));
	GlobalGS *g = &hc->g;
	MaxProfile *maxp = font->maxp;
	long i, n;
	DirEntry *entry;

	g->maxp = maxp;
	hc->mem = mem;
	hc->unitsPerEm = GetUnitsPerEm(font);
	hc->xppem = -1;
	hc->yppem = 0x7fffa55a;
	g->interpreter = AllocMem(mem, 0x4c8);
	InitInterpreter(g);
	g->stack = (long *)AllocMem(mem, maxp->maxStackElements * sizeof(long));
	g->storage = (long *)AllocMem(mem, maxp->maxStorage * sizeof(long));
	n = maxp->maxStorage;
	for (i = 0; i < n; i++)
		g->storage[i] = 0;
	n = maxp->maxPoints;
	if (maxp->maxCompositePoints > n)
		n = maxp->maxCompositePoints;
	hc->work = (char *)AllocMem(hc->mem, (n + 4) * (2 * sizeof(long) + 1));
	g->cvt = 0;
	hc->cvtIn = 0;
	hc->cvtCount = 0;
	entry = FindTable(font, 'cvt ');
	if (entry)
	{
		InputStream *cvtStream = NewInputStream(hc->mem, in, entry->offset, entry->length, 0, 0);
		long count = (unsigned long)entry->length / 2;
		g->cvtCount = count;
		g->cvt = (long *)AllocMem(mem, count * sizeof(long));
		short *cvt = (short *)AllocMem(mem, count * sizeof(short));
		hc->cvtIn = cvt;
		hc->cvtCount = count;
		for (i = count; i > 0; i--)
			*cvt++ = ReadInt16(cvtStream);
		DeleteInputStream(cvtStream, 0);
	}
	g->functionDefs = AllocMem(mem, maxp->maxFunctionDefs * 8);
	g->instructionDefs = AllocMem(mem, maxp->maxInstructionDefs * 8);
	for (i = 0; i < 2; i++)
	{
		g->programs[i] = 0;
		entry = FindTable(font, i ? 'fpgm' : 'prep');
		if (entry)
		{
			SeekInputStream(in, entry->offset);
			hc->programLengths[i] = entry->length;
			g->programs[i] = (unsigned char *)AllocMem(mem, hc->programLengths[i]);
			ReadBytes(in, g->programs[i], hc->programLengths[i]);
		}
	}

	GraphicsState *gs = &g->gs;
	gs->field_0x04 = 0;
	gs->field_0x30 = 0;
	gs->field_0x10 = 0;
	gs->round = RoundToGrid;
	gs->field_0x14 = 64;
	gs->minimumDistance = 68;
	gs->autoFlip = 1;
	gs->deltaBase = 9;
	gs->deltaShift = 3;
	gs->field_0x2e = 128;
	gs->scanControl = 0x307c0;

	hc->twilightPoints = maxp->maxTwilightPoints;
	n = hc->twilightPoints;
	char *block = (char *)AllocMem(mem, n * (4 * sizeof(long) + 2 * sizeof(short) + 2));
	hc->twilight.curX = (long *)block;
	block += n * sizeof(long);
	hc->twilight.curY = (long *)block;
	block += n * sizeof(long);
	hc->twilight.orgX = (long *)block;
	block += n * sizeof(long);
	hc->twilight.orgY = (long *)block;
	block += n * sizeof(long);
	hc->twilight.orusX = (short *)block;
	block += n * sizeof(short);
	hc->twilight.orusY = (short *)block;
	block += n * sizeof(short);
	hc->twilight.flags = (unsigned char *)block;
	block += n;
	hc->twilight.touch = (unsigned char *)block;
	// one contour without points
	hc->twilight.startPoints = &hc->twilightStart;
	hc->twilight.firstContour = 0;
	hc->twilightEnd = 0;
	hc->twilightStart = 0;
	hc->twilight.endPoints = &hc->twilightEnd;
	hc->twilight.contourCount = 1;
	g->defaultGS = g->gs;
	if (g->programs[1])
	{
		unsigned char **program = &g->programs[1];   // the pointer is needed for the original bytes (3 bytes shorter without it)
		g->field_0xc9 = 1;
		g->initDone = 1;
		RunProgram(&hc->twilight, *program, *program + hc->programLengths[1], g, 0);
	}
	return hc;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
