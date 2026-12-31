// flags: o1 eh
// A wave file stream (class name inferred; 0x1104 bytes, vtable 0x00AD4ED8):
// reads PCM data out of a RIFF file through a cRZFile and a decoder. Created
// by the director 0x1CEC20BE (class 0x3CEC2B47). Destructor and
// SetName_0094A5ED (exception handling functions).
#include <windows.h>
#include <new>
#include <string.h>
#include <string>
#include "gzcom.h"

#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZFile.h"

extern "C" void __cdecl free(void *);
extern "C" void *__cdecl malloc(unsigned int);

// the MP3 decoder (0x4A60 bytes; core constructor 0x00A667B4, destructor 0x00A66BBE)
class cMp3Core_0094A5ED
{
public:
	cMp3Core_0094A5ED();
	~cMp3Core_0094A5ED();
	uint8_t data[0x4A60];
};

class cMp3Decoder_0094A5ED : public cMp3Core_0094A5ED
{
public:
	cMp3Decoder_0094A5ED() { Reset(); }
	static void *operator new(unsigned int size) { return malloc(size); }
	static void operator delete(void *p) { free(p); }
	~cMp3Decoder_0094A5ED();   // 0x0094A972 (jumps to the core destructor)
	void Reset();   // 0x0094A2AB
	void Decode(const uint8_t *frame, uint32_t size, int32_t flags);   // 0x0094A079
	int Synth(void **buffers, uint32_t channels);   // 0x0094A0E4
};

// 0x0094A2C1: parse an MP3 frame header (4 bytes) into the frame description at out
void ParseMp3Header_0094A5ED(const uint8_t *header, int32_t *out);

class cWaveStream_0094A5ED : public cIGZUnknown
{
public:
	cWaveStream_0094A5ED();   // 0x0094A4D8
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool SetName_0094A5ED(const char *name);
	virtual void Slot4_0094A5ED();
	virtual bool Slot5_0094A5ED(const cIGZString &name);
	virtual void Slot6_0094A5ED();
	virtual bool Open();
	virtual bool Close();
	virtual bool Slot9_0094A5ED();
	virtual uint32_t Slot10();
	virtual void Slot11();
	virtual bool Slot12();
	virtual bool Slot13();
	virtual uint32_t Slot14(void *dest, int32_t size);
	virtual bool Slot15();
	virtual void *Slot16();
	virtual bool Slot17();
	virtual bool Slot18(bool v);
	virtual int32_t Slot19();
	virtual bool Slot20(uint32_t v);
	virtual ~cWaveStream_0094A5ED();
	virtual void ClearFlag_0094A5ED();

protected:
	uint32_t refCount;           // +0x04
	int32_t frame[6];           // +0x08: parsed header (valid, size, ?, channels, sample rate, bitrate)
	cRZFile file;                // +0x20
	cMp3Decoder_0094A5ED *decoder;        // +0xA0
	void *buffer1;               // +0xA4
	void *buffer2;               // +0xA8
	void *ptrAC;
	void *ptrB0;
	uint8_t header[0x1000];      // +0xB4
	uint32_t field10B4;
	uint32_t field10B8;
	uint32_t field10BC;
	uint32_t field10C0;
	uint8_t pad10C4[4];
	uint16_t *field10C8;
	uint16_t *field10CC;
	bool opened;                 // +0x10D0
	cRZString name;              // +0x10D4
	bool flag10E8;
	bool flag10E9;
	uint8_t pad10EA[2];
	struct Format_0094A5ED
	{
		uint16_t formatTag;          // +0x10EC
		uint16_t channels;           // +0x10EE
		uint32_t sampleRate;         // +0x10F0
		uint32_t avgBytesPerSec;     // +0x10F4
		uint16_t blockAlign;         // +0x10F8
		uint16_t bitsPerSample;      // +0x10FA
	} format;
	uint32_t field10FC;
	uint32_t field1100;
};

#pragma code_seg(".text$0094A5ED")
uint32_t cWaveStream_0094A5ED::Slot14(void *dest, int32_t size)
{
	uint16_t *out = (uint16_t *)dest;
	size = size / (format.bitsPerSample * format.channels / 8);
	for (field10C0 = 0; field10C0 < field10BC && field10C0 < (uint32_t)size; field10C0++)
	{
		*out++ = *field10C8++;
		if (format.channels == 2)
			*out++ = *field10CC++;
	}
	uint32_t total = field10BC;
	while (field10C0 < (uint32_t)size)
	{
		if (!file.Read(header, 4))
			break;
		ParseMp3Header_0094A5ED(header, frame);
		if (!frame[0])
			break;
		if (!file.Read(header + 4, frame[1] - 4))
			break;
		decoder->Decode(header, frame[1], -1);
		ptrAC = buffer1;
		ptrB0 = buffer2;
		int n = decoder->Synth(&ptrAC, frame[2]);
		total += n;
		field10BC = n;
		field10C8 = (uint16_t *)buffer1;
		field10CC = (uint16_t *)buffer2;
		if (frame[3] == 1)
			field10CC = field10C8;
		while (field10C8 < (uint16_t *)buffer1 + field10BC && field10C0 < (uint32_t)size)
		{
			*out++ = *field10C8++;
			if (frame[3] == 2)
				*out++ = *field10CC++;
			field10C0++;
		}
	}
	format.channels = frame[3];
	field10BC = total - field10C0;
	field10FC = 0;
	format.sampleRate = frame[4];
	format.bitsPerSample = 16;
	format.formatTag = 1;
	format.blockAlign = format.channels * format.bitsPerSample / 8;
	format.avgBytesPerSec = format.channels * format.bitsPerSample / 8 * format.sampleRate;
	return format.channels * format.bitsPerSample / 8 * field10C0;
}














#pragma code_seg()
// submitted: noratheexplora
// improves: 0094A5ED
// needs-merge-with: src/o1eh/cWaveStream_0094A5ED/WaveStreamDtor.cpp
// submitted: noratheexplora
// improves: 0094A5ED
// needs-merge-with: src/o1eh/cWaveStream_0094A5ED/WaveStreamDtor.cpp
// submitted: noratheexplora
