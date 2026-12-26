struct PackedBytes_00621380
{
	unsigned value;
	__forceinline void SetByte(int index, unsigned char byteValue)
	{
		int shift = (index % 4) * 8;
		value = (value & ~(0xff << shift)) | ((unsigned)byteValue << shift);
	}
};
struct PackedColor_00621380
{
	unsigned value;
	void Pack(int firstByte, PackedBytes_00621380 *out);
};
#pragma code_seg(".text$00621380")
void PackedColor_00621380::Pack(int firstByte, PackedBytes_00621380 *out)
{
	out->value = 0;
	out->SetByte(firstByte, (unsigned char)(value));
	out->SetByte(firstByte + 1, (unsigned char)(value >> 8));
	out->SetByte(firstByte + 2, (unsigned char)(value >> 16));
	out->SetByte(firstByte + 3, (unsigned char)(value >> 24));
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 00621380
