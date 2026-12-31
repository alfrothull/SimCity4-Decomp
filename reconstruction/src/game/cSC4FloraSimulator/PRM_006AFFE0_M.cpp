#include "cIGZIStream.h"

void ReadByte_006AFFE0(cIGZIStream *stream, unsigned char *value);
void ReadBlock1_006AFFE0(cIGZIStream *stream, int *block);
void ReadBlock2_006AFFE0(cIGZIStream *stream, int *block);
void ReadBlock3_006AFFE0(cIGZIStream *stream, int *block);

// Offsets are counted from the interface part at +8 of the object, where "this" points.
class cSC4FloraSimulator_006AFFE0
{
public:
	bool Read(cIGZIStream *stream);

private:
	char pad_0x00[0x24];
	unsigned char f24, f25, f26, f27;
	float f28, f2c;
	int f30, f34;
	unsigned int f38, f3c, f40, f44;
	unsigned char f48;
	int f4c;
	char pad_0x50[0x30];
	int f80;
	char pad_0x84[0x18];
	int f9c;
	float fa0, fa4;
};

#pragma code_seg(".text$006AFFE0")
bool cSC4FloraSimulator_006AFFE0::Read(cIGZIStream *stream)
{
	uint16_t version;
	stream->GetUint16(version);
	if (version != 2)
		return false;

	ReadByte_006AFFE0(stream, &f24);
	ReadByte_006AFFE0(stream, &f25);
	ReadByte_006AFFE0(stream, &f26);
	ReadByte_006AFFE0(stream, &f27);
	stream->GetFloat32(f28);
	stream->GetFloat32(f2c);
	stream->GetSint32(f30);
	stream->GetSint32(f34);
	stream->GetUint32(f38);
	stream->GetUint32(f3c);
	stream->GetUint32(f40);
	stream->GetUint32(f44);
	stream->GetUint8(f48);
	ReadBlock1_006AFFE0(stream, &f4c);
	ReadBlock2_006AFFE0(stream, &f80);
	ReadBlock3_006AFFE0(stream, &f9c);
	stream->GetFloat32(fa0);
	stream->GetFloat32(fa4);
	return stream->GetError() == 0;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
