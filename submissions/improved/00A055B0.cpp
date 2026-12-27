// flags: icl
// Gimex: picks the graphics driver for a file name by its extension. The name starts at the extension (a leading
// '-', '+' or '.' is skipped). Every driver's extension list is searched; the first extension of a driver counts more
// than its later ones, and a driver that can export counts more than one that cannot. Selects the best driver,
// stores the matching extension's index and returns the driver's index (0 if none fits).
struct GABOUT {                                         // driver description, allocated by the driver, 0x100 bytes
	unsigned int signature, size, version;              // 0x00
	unsigned int canimport : 1, canexport : 1, importpacked : 2, exportpacked : 2, flags_0x0c : 26; // 0x0c
	char pad_0x10[0x2c];
	char extensions[8][8];                              // 0x3c
	char pad_0x7c[0x84];
};
extern "C" unsigned char __stdcall gen1_Free_90CD4A(void *p);
GABOUT *__stdcall lib1_A05400(void);                    // describes the current driver
void __stdcall lib1_A05580(int driver);                 // selects a driver
int __stdcall lib1_A05770(void);                        // counts the drivers
int gen1_stricmp_A053A0(const char *a, const char *b);
#pragma code_seg(".text$00A055B0")
int __stdcall lib1_A055B0(const char *name, int *extindex)
{
	char ext[1024];
	int e = 0;                                          // index in a driver's extension list
	int best = 0;
	if (*name == '-' || *name == '+' || *name == '.') name++;
	ext[0] = '.';
	char *dst = ext + 1;
	if (*name > ' ') {
		int bestscore = 0;
		while (dst < ext + sizeof(ext) && *name > ' ' && *name != '?') *dst++ = *name++;
		*dst = 0;
		for (; e < 8 && bestscore < 4; e++) {
			for (int driver = 1; driver < lib1_A05770() && bestscore < 4; driver++) {
				lib1_A05580(driver);
				GABOUT *about = lib1_A05400();
				if (about) {
					if (gen1_stricmp_A053A0(ext, about->extensions[e]) == 0) {
						int score = e ? 1 : 2;
						if (about->canexport) score += 2;
						if (score > bestscore) {
							best = driver;
							if (extindex) *extindex = e;
							bestscore = score;
						}
					}
					gen1_Free_90CD4A(about);
				}
			}
		}
	}
	lib1_A05580(best);
	return best;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00A055B0
