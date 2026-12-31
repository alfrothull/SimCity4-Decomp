#include "cIGZIStream.h"
#include "cRZTimer.h"

void ReadFlag_00702340(cIGZIStream &stream, void *flag);              // 0x005D9FA0
void ReadOldBlock_00702340(cIGZIStream &stream, cRZTimer &block);  // 0x005DA1C0
void ReadDate_00702340(cIGZIStream &stream, void *date);              // 0x005DA170

class cSC4Simulator_00702340
{
public:
	bool Read(cIGZIStream &stream);

private:
	char pad_0x00[0x29];
	unsigned char field_0x29, field_0x2a, field_0x2b;
	int field_0x2c;
	char pad_0x30[8];
	int field_0x38, field_0x3c;
	char pad_0x40[0x34];
	unsigned int field_0x74;
	char pad_0x78[0x34];
	unsigned int field_0xac[11];
	unsigned char field_0xd8[11];
	int field_0xe4;
};

#pragma code_seg(".text$00702340")
bool cSC4Simulator_00702340::Read(cIGZIStream &stream)
{
	unsigned short version;
	stream.GetUint16(version);
	if (version > 4)
		return false;
	stream.GetUint8(field_0x29);
	stream.GetUint8(field_0x2a);
	stream.GetSint32(field_0x2c);
	stream.GetSint32(field_0x38);
	stream.GetSint32(field_0x3c);
	stream.GetUint32(field_0x74);
	for (int i = 0; i < 11; i++)
	{
		stream.GetUint32(field_0xac[i]);
		ReadFlag_00702340(stream, &field_0xd8[i]);
	}
	if (version < 4)
	{
		cRZTimer oldBlock(4);
		ReadOldBlock_00702340(stream, oldBlock);
	}
	ReadDate_00702340(stream, &field_0xe4);
	return !stream.GetError();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
