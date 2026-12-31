// flags: o1 eh
// A wave file stream (class name inferred; 0x1104 bytes, vtable 0x00AD4ED8):
// reads PCM data out of a RIFF file through a cRZFile and a decoder. Created
// by the director 0x1CEC20BE (class 0x3CEC2B47). Destructor and
// SetName (exception handling functions).
#include <windows.h>
#include <new>
#include <string.h>
#include <string>
#include "gzcom.h"

#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZFile.h"

class cIGZPersistResMan : public cIGZUnknown
{
public:
	virtual void U03() = 0; virtual void U04() = 0; virtual void U05() = 0; virtual void U06() = 0;
	virtual void U07() = 0; virtual void U08() = 0; virtual void U09() = 0; virtual void U10() = 0;
	virtual void U11() = 0; virtual void U12() = 0; virtual void U13() = 0; virtual void U14() = 0;
	virtual void U15() = 0; virtual void U16() = 0; virtual void U17() = 0; virtual void U18() = 0;
	virtual void U19() = 0; virtual void U20() = 0; virtual void U21() = 0; virtual void U22() = 0;
	virtual void U23() = 0; virtual void U24() = 0; virtual void U25() = 0; virtual void U26() = 0;
	virtual void U27() = 0; virtual void U28() = 0; virtual void U29() = 0; virtual void U30() = 0;
	virtual void U31() = 0;
	virtual bool FindFileSource(const cIGZString &name, cIGZUnknown **source) = 0;   // +0x80
};

class cIGZFileSource : public cIGZUnknown
{
public:
	virtual void U03() = 0; virtual void U04() = 0; virtual void U05() = 0; virtual void U06() = 0;
	virtual void U07() = 0; virtual void U08() = 0; virtual void U09() = 0; virtual void U10() = 0;
	virtual void U11() = 0; virtual void U12() = 0; virtual void U13() = 0; virtual void U14() = 0;
	virtual void U15() = 0; virtual void U16() = 0; virtual void U17() = 0;
	virtual bool ResolvePath(const cIGZString &name, cRZString &path) = 0;   // +0x48
};

// the resource manager service pointer (constructor 0x004496C0, destructor 0x004495C0)
class cResManPtrWS
{
public:
	cResManPtrWS();
	~cResManPtrWS();
	cIGZPersistResMan *operator->() const { return p; }
private:
	cIGZPersistResMan *p;
};

extern "C" void __cdecl free(void *);
extern "C" void *__cdecl malloc(unsigned int);

// the MP3 decoder (0x4A60 bytes; core constructor 0x00A667B4, destructor 0x00A66BBE)
class cMp3Core
{
public:
	cMp3Core();
	~cMp3Core();
	uint8_t data[0x4A60];
};

class cMp3Decoder : public cMp3Core
{
public:
	cMp3Decoder() { Reset(); }
	static void *operator new(unsigned int size) { return malloc(size); }
	static void operator delete(void *p) { free(p); }
	~cMp3Decoder();   // 0x0094A972 (jumps to the core destructor)
	void Reset();   // 0x0094A2AB
	void Decode(const uint8_t *frame, uint32_t size, int32_t flags);   // 0x0094A079
	int Synth(void **buffers, uint32_t channels);   // 0x0094A0E4
};

class cWaveStream : public cIGZUnknown
{
public:
	cWaveStream();   // 0x0094A4D8
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool SetName(const char *name);
	virtual void Slot4();
	virtual bool Slot5(const cIGZString &name);
	virtual void Slot6();
	virtual bool Open();
	virtual bool Close();
	virtual bool Slot9();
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
	virtual ~cWaveStream();
	virtual void ClearFlag();

protected:
	uint32_t refCount;           // +0x04
	int32_t frame[6];           // +0x08: parsed header (valid, size, ?, channels, sample rate, bitrate)
	cRZFile file;                // +0x20
	cMp3Decoder *decoder;        // +0xA0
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
	struct Format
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

#pragma code_seg(".text$0094A3F8")
int ParseId3Size(const uint8_t *p)
{
	if (p[0] == 'I' && p[1] == 'D' && p[2] == '3')
		return (((((p[6] << 7) + p[7]) << 7) + p[8]) << 7) + p[9] + 10;
	return 0;
}

#pragma code_seg(".text$0094A5C0")
uint32_t cWaveStream::Release()
{
	if (refCount == 1)
	{
		refCount = 0;
		delete this;
		return 0;
	}
	return --refCount;
}

#pragma code_seg(".text$0094A5DB")
bool cWaveStream::Slot9()
{
	return file.IsOpen();
}

#pragma code_seg(".text$0094A5E3")
uint32_t cWaveStream::Slot10()
{
	return field1100;
}

#pragma code_seg(".text$0094A81A")
bool cWaveStream::Slot15()
{
	field10C0 = 0;
	field10BC = 0;
	file.SeekToBegin();
	if (!file.Read(header, 10))
		return false;
	field10B8 = ParseId3Size(header);
	if (field10B8)
	{
		int skip;
		for (int i = 0; i < (int)field10B8 - 10; i++)
			file.Read(&skip, 1);
	}
	else
		file.SeekToBegin();
	return true;
}

#pragma code_seg(".text$0094A892")
void *cWaveStream::Slot16()
{
	return &format;
}

#pragma code_seg(".text$0094A899")
bool cWaveStream::Slot17()
{
	if (!flag10E9)
		return false;
	return flag10E8;
}

#pragma code_seg(".text$0094A8AC")
bool cWaveStream::Slot18(bool v)
{
	flag10E8 = v;
	flag10E9 = true;
	return true;
}

#pragma code_seg(".text$0094A8C2")
void cWaveStream::ClearFlag()
{
	flag10E9 = false;
}

#pragma code_seg(".text$0094A8CA")
int32_t cWaveStream::Slot19()
{
	return file.Position();
}

#pragma code_seg(".text$0094A8D2")
bool cWaveStream::Slot20(uint32_t v)
{
	if (v)
	{
		if (file.IsOpen())
			return (uint32_t)file.SeekToPosition(v) == v;
	}
	else
		Slot15();
	return false;
}

#pragma code_seg(".text$0094A907")
bool cWaveStream::Close()
{
	if (opened)
	{
		file.Close();
		if (buffer1)
		{
			free(buffer1);
			buffer1 = 0;
		}
		if (buffer2)
		{
			free(buffer2);
			buffer2 = 0;
		}
		cMp3Decoder *d = decoder;
		if (d)
		{
			d->~cMp3Decoder();
			free(d);
			decoder = 0;
		}
		opened = false;
	}
	return true;
}

#pragma code_seg(".text$0094A977")
bool cWaveStream::Slot5(const cIGZString &name)
{
	cResManPtrWS resMan;
	cRZAutoRefCount<cIGZUnknown> source;
	if (resMan->FindFileSource(name, &source.p))
	{
		cRZAutoRefCount<cIGZFileSource> fileSource;
		if (source->QueryInterface(0x856C8CF7, (void **)&fileSource.p))
		{
			cRZString path;
			if (fileSource->ResolvePath(name, path))
				return SetName(path.ToChar());
		}
	}
	return false;
}

#pragma code_seg(".text$0094AAB8")
cWaveStream::~cWaveStream()
{
	Close();
}


#pragma code_seg()
