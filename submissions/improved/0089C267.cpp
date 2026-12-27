// flags: o1
// T2K font scaler: finds a name in the font's name table (names inferred from the public T2K source).
#include <setjmp.h>
typedef unsigned long uint32;
struct tsiMemObject {
	uint32 stamp1; long numPointers; long maxPointers; void **base; jmp_buf env;
	void *cache[7]; unsigned long cacheSize[7]; int cacheInUse[7]; long nextSlot; uint32 stamp2; uint32 stamp3;
};
typedef int (*ReadDataProc)(void *id, unsigned char *dst, unsigned long pos, unsigned long n);
struct InputStream {
	unsigned char *privateBase;     // +0
	ReadDataProc ReadToRamFunc;     // +4
	void *nonRamID;                 // +8
	unsigned char byteBuf;          // +0xC
	unsigned char cache[512];       // +0xD
	unsigned char pad20D[3];
	unsigned long cacheRemaining;   // +0x210
	unsigned long cacheCount;       // +0x214
	unsigned long cachePos;         // +0x218
	unsigned long pos;              // +0x21C
	unsigned long maxPos;           // +0x220
	unsigned long baseAddr;         // +0x224
	unsigned char flag;             // +0x228
	tsiMemObject *mem;              // +0x22C
	unsigned long f230, f234;
	unsigned char f238;
};
unsigned tsi_Assert(tsiMemObject *t, int err);
void *tsi_AllocMem(tsiMemObject *t, size_t size);
int PRIVATE_Refill(InputStream *in);
// The real functions are `short ReadInt16` (0x0089A9FA) and `void tsi_Assert` (0x0089A578); declared this way
// the code comes out slightly closer. Every use takes 16 bits.
long ReadInt16(InputStream *in);
long Tell_InputStream(InputStream *in);
void Seek_InputStream(InputStream *in, long offset);

__forceinline int RUB(InputStream *in)
{
	int v;
	if (in->privateBase) {
		if (in->ReadToRamFunc) {
			if (in->pos - in->cachePos + 1 > in->cacheCount) PRIVATE_Refill(in);
			v = in->privateBase[in->pos++ - in->cachePos];
		} else
			v = in->privateBase[in->pos++];
	} else {
		if (in->ReadToRamFunc(in->nonRamID, &in->byteBuf, in->pos++, 1) < 0) { tsi_Assert(in->mem, 0x2728); v = 0; }
		else v = in->byteBuf;
	}
	return v;
}
InputStream *New_InputStream3a(tsiMemObject *mem, InputStream *src, long offset, long size, int zero, int *errCode);   // 0x0089ABAD
void Delete_InputStream(InputStream *in, int *errCode);   // 0x0089AE0C
struct DirEntry { tsiMemObject *mem; long tag; long checkSum; long offset; long length; };
struct sfntClass {
	char pad00[0x74];
	unsigned short platformID;      // +0x74
	unsigned short specificID;      // +0x76
	char pad78[0xbc - 0x78];
	InputStream *in;                // +0xBC
	char padc0[8];
	tsiMemObject *mem;              // +0xC8
};
DirEntry *FindTable(sfntClass *t, long tag);   // 0x0089C233

__forceinline unsigned char RUB8(InputStream *in)
{
	unsigned char v;
	if (in->privateBase) {
		if (in->ReadToRamFunc) {
			if (in->pos - in->cachePos + 1 > in->cacheCount) PRIVATE_Refill(in);
			v = in->privateBase[in->pos++ - in->cachePos];
		} else
			v = in->privateBase[in->pos++];
	} else {
		if (in->ReadToRamFunc(in->nonRamID, &in->byteBuf, in->pos++, 1) < 0) { tsi_Assert(in->mem, 0x2728); v = 0; }
		else v = in->byteBuf;
	}
	return v;
}
// Reads the string of the 'name' table that fits the font's platform and the given language and name IDs.
// The new zero-terminated buffer goes to *outWide (big-endian words converted) or *outAscii.
#pragma code_seg(".text$0089C267")
void sfnt_GetNameString(sfntClass *t, long langID, long nameID, void **outAscii, void **outWide)
{
	unsigned short platformID = t->platformID;
	InputStream *source = t->in;
	unsigned short specificID = t->specificID;
	*outAscii = 0;
	*outWide = 0;
	DirEntry *entry = FindTable(t, 0x6E616D65);   // 'name'
	if (entry)
	{
		int isWide = 0;
		InputStream *in = New_InputStream3a(t->mem, source, entry->offset, entry->length, 0, 0);
		ReadInt16(in);
		long count = (unsigned short)ReadInt16(in);
		long stringPos = ReadInt16(in);
		for (long i = 0; i < count; i++)
		{
			long recordPos = Tell_InputStream(in);
			unsigned short platform = (unsigned short)ReadInt16(in);
			unsigned short specific = (unsigned short)ReadInt16(in);
			short language = ReadInt16(in);
			short name = ReadInt16(in);
			if (platform == platformID && specific == specificID && language == (short)langID && name == (short)nameID)
			{
				unsigned short length = ReadInt16(in);
				long offset = ReadInt16(in);
				long j;
				stringPos = (unsigned short)stringPos + (unsigned short)offset;
				Seek_InputStream(in, stringPos);
				unsigned char *buf = (unsigned char *)tsi_AllocMem(t->mem, length + 2);
				if ((length & 1) == 0)
				{
					// A zero among the first ten bytes means 16-bit characters.
					long probe = length;
					if (probe > 10)
						probe = 10;
					while (probe > 0)
					{
						probe--;
						unsigned char b = RUB8(in);
						if (b == 0)
						{
							isWide = 1;
							break;
						}
					}
					Seek_InputStream(in, stringPos);
					if (isWide)
					{
						short *wide = (short *)buf;
						long k;
						*outWide = buf;
						for (j = 0, k = 0; j < length; j += 2, k++)
							wide[k] = ReadInt16(in);
						goto terminate;
					}
				}
				*outAscii = buf;
				for (j = 0; j < length; j++)
					buf[j] = (unsigned char)RUB(in);
			terminate:
				buf[j] = 0;
				buf[j + 1] = 0;
				break;
			}
			Seek_InputStream(in, recordPos + 12);
		}
		Delete_InputStream(in, 0);
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0089C267
