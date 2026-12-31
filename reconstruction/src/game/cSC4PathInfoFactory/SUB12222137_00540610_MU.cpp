//@@block 00540610
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"
#include "cS3DVector3.h"

double __cdecl RZStringToDouble_00540610(const char *text);   // 0x910991
class cIGZIStream_00540610;
class cSC4PathInfoFactory_00540610
{
public:
	bool ReadString_00540610(cIGZIStream_00540610 *stream, cRZString *line, int *bytesLeft);              // 0x53DEB0
	bool ReadVector3(cIGZIStream_00540610 *stream, cS3DVector3 *vector, int *bytesLeft);
};
#pragma code_seg(".text$00540610")
bool cSC4PathInfoFactory_00540610::ReadVector3(cIGZIStream_00540610 *stream, cS3DVector3 *vector, int *bytesLeft)
{
	cRZString line;
	cRZString token;
	vector->x = 0.0f;
	vector->y = 0.0f;
	vector->z = 0.0f;
	bool read = ReadString_00540610(stream, &line, bytesLeft);
	if (read)
	{
		token = line.SplitToken(",");
		vector->x = (float)RZStringToDouble_00540610(token.ToChar());
		token = line.SplitToken(",");
		vector->z = (float)-RZStringToDouble_00540610(token.ToChar());
		vector->y = (float)RZStringToDouble_00540610(line.ToChar());
	}
	return read;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
