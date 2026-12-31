#include "cIGZIStream.h"

bool ReadObject_007C3180(cIGZIStream &stream, unsigned int id, void *object, int flags);   // 0x005D9730

class cSC43DRender_007C3180
{
public:
	bool Read(cIGZIStream &stream);

private:
	char pad_0x00[0x60];
	int field_0x60, field_0x64;
	int field_0x68[4];
	int field_0x78[3];
	int object;                      // +0x84
	unsigned int field_0x88, field_0x8c;
	char pad_0x90[0x44];
	int field_0xd4;
};

#pragma code_seg(".text$007C3180")
bool cSC43DRender_007C3180::Read(cIGZIStream &stream)
{
	unsigned short version;
	stream.GetUint16(version);
	if (version != 2)
		return false;
	stream.GetSint32(field_0x60);
	stream.GetSint32(field_0x64);
	for (int i = 0; i < 4; ++i)
		stream.GetSint32(field_0x68[i]);
	ReadObject_007C3180(stream, 0xc9c628ec, &object, 0);
	stream.GetUint32(field_0x88);
	stream.GetUint32(field_0x8c);
	stream.GetSint32(field_0xd4);
	return !stream.GetError();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
