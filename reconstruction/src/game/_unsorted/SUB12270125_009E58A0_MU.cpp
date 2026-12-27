// num_put<char> helper: formats a floating-point value into a buffer, then writes it with the
// decimal point, thousands separator and grouping of the stream (0x009E5940); /O2.
// Stand-in types written from the binary.

struct StreamBuf_009E58A0;
struct OStreambufIter_009E58A0
{
	StreamBuf_009E58A0 *buf;      // 0x0
	bool failed;         // 0x4
	OStreambufIter_009E58A0(StreamBuf_009E58A0 *b);
};

// a string from the node allocator
struct GroupString_009E58A0
{
	char *start;
	char *finish;
	char *endOfStorage;
};

struct NumPunctChar_009E58A0
{
	virtual ~NumPunctChar_009E58A0();
	virtual char decimal_point() const;     // 0x4
	virtual char thousands_sep() const;     // 0x8
};

struct IosBase_009E58A0                              // TODO(layout)
{
	int pad_0x0;
	int flags;                              // 0x04
	char pad_0x8[0x10];
	int precision;                          // 0x18
	int width;                              // 0x1c
	char pad_0x20[0x24];
	NumPunctChar_009E58A0 *numpunct;                 // 0x44, cached numpunct<char> facet
	GroupString_009E58A0 grouping;                   // 0x48, cached grouping
};

// codegen-only: a struct that holds the double, as in the integrated twin 0x009E5C40, because the binary
// copies the 8-byte argument through integer registers; a plain double parameter gives fld/fstp (7 lines).
struct DoubleArg_009E58A0 { double value; };

// writes x as text into buf, returns the end of the text
char *__cdecl WriteFloat_009E58A0(char *buf, int flags, int precision, DoubleArg_009E58A0 x);                 // 0x009EE780
OStreambufIter_009E58A0 __cdecl PutFloatDigits_009E58A0(char *first, char *last, OStreambufIter_009E58A0 out, IosBase_009E58A0 &str,
	char fill, char point, char sep, const GroupString_009E58A0 &grouping);                        // 0x009E5940

#pragma code_seg(".text$009E58A0")
OStreambufIter_009E58A0 __cdecl PutFloat_009E58A0(OStreambufIter_009E58A0 out, IosBase_009E58A0 &str, char fill, DoubleArg_009E58A0 x)
{
	char buf[128];
	int precision = str.precision;
	int flags = str.flags;
	char *last = WriteFloat_009E58A0(buf, flags, precision, x);
	NumPunctChar_009E58A0 *np = str.numpunct;
	char point = np->decimal_point();
	return PutFloatDigits_009E58A0(buf, last, out, str, fill, point, np->thousands_sep(), str.grouping);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
