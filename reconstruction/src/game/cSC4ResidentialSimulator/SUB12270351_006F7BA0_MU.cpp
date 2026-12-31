#include "cIGZIStream.h"
// Reads the saved data of one budget department (006F7BA0). Member names are inferred from use;
// before version 5 (member +0x10: version 6) the fractions were saved as percentages.
class cIGZSerializable_006F7BA0;
bool __cdecl SC4ReadGZSerializable_006F7BA0(cIGZIStream *stream, unsigned int interfaceId, cIGZSerializable_006F7BA0 **object, int);   // 0x005D9730

struct cDepartmentData_006F7BA0
{
	float fraction_0x00;
	float fraction_0x04;
	float fraction_0x08;
	int value_0x0c;
	float fraction_0x10;
	char pad_0x14[0x44 - 0x14];
	unsigned char flag_0x44;
	int value_0x48;
	cIGZSerializable_006F7BA0 *object_0x4c;
	cIGZSerializable_006F7BA0 *object_0x50;
	float fraction_0x54;
	float value_0x58;
	unsigned int value_0x5c;
};
#pragma code_seg(".text$006F7BA0")
bool __stdcall ReadDepartmentData_006F7BA0(cIGZIStream *stream, cDepartmentData_006F7BA0 *data, unsigned short version)
{
	float value;
	if (version >= 5)
	{
		stream->GetFloat32(value);
		data->fraction_0x00 = value;
		stream->GetFloat32(value);
		data->fraction_0x04 = value;
		stream->GetFloat32(value);
		data->fraction_0x08 = value;
	}
	else
	{
		stream->GetFloat32(value);
		data->fraction_0x00 = value * 0.01f;
		stream->GetFloat32(value);
		data->fraction_0x04 = value * 0.01f;
		stream->GetFloat32(value);
		data->fraction_0x08 = value * 0.01f;
	}
	stream->GetSint32(data->value_0x0c);
	if (version >= 6)
	{
		stream->GetFloat32(value);
		data->fraction_0x10 = value;
	}
	else
	{
		stream->GetFloat32(value);
		data->fraction_0x10 = value * 0.01f;
	}
	stream->GetUint8(data->flag_0x44);
	stream->GetSint32(data->value_0x48);
	SC4ReadGZSerializable_006F7BA0(stream, 0x223e2b67, &data->object_0x4c, 0);
	SC4ReadGZSerializable_006F7BA0(stream, 0x223e2b67, &data->object_0x50, 0);
	if (version >= 5)
	{
		stream->GetFloat32(value);
		data->fraction_0x54 = value;
	}
	else
	{
		stream->GetFloat32(value);
		data->fraction_0x54 = value * 0.01f;
	}
	stream->GetFloat32(data->value_0x58);
	stream->GetUint32(data->value_0x5c);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
