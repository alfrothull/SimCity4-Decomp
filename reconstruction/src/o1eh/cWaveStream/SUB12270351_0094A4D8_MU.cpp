// flags: o1 eh
// A wave file stream (class name inferred; 0x1104 bytes, vtable 0x00AD4ED8):
// reads PCM data out of a RIFF file through a cRZFile and a decoder_0094A4D8. Created
// by the director 0x1CEC20BE (class 0x3CEC2B47). Destructor and
// SetName_0094A4D8 (exception handling functions).
#include <windows.h>
#include <new>
#include <string.h>
#include <string>
#include "gzcom.h"

#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"

class cIGZFile : public cIGZUnknown
{
public:
	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags) = 0;
	virtual bool IsOpen() const = 0;
	virtual bool Close() = 0;
	virtual int32_t Position() = 0;
	virtual int32_t Length() = 0;
	virtual bool SetLength(uint32_t length) = 0;
	virtual int32_t SeekToBegin() = 0;
	virtual int32_t SeekToEnd() = 0;
	virtual int32_t SeekToRelativePosition(int32_t offset) = 0;
	virtual int32_t SeekToPosition(int32_t position) = 0;
	virtual int32_t Seek(int32_t offset, int32_t mode) = 0;
	virtual bool Read(void *data, uint32_t byteCount) = 0;
	virtual bool ReadWithCount(void *data, uint32_t &byteCount) = 0;
	virtual bool Write(const void *data, uint32_t byteCount) = 0;
	virtual bool WriteWithCount(const void *data, uint32_t &byteCount) = 0;
	virtual bool Flush() = 0;
	virtual bool Remove() = 0;
	virtual bool Rename(const cIGZString &newName) = 0;
	virtual bool Exists() = 0;
	virtual bool Copy(const cIGZString &srcName, bool overwrite) = 0;
	virtual bool Copy(const cIGZFile &srcFile, bool overwrite) = 0;
	virtual void GetPath(cIGZString &path) const = 0;
	virtual const cIGZString &GetPath() const = 0;
	virtual const char *GetPathCStr() const = 0;
	virtual void SetPath(const cIGZString &path) = 0;
	virtual void SetPath(const char *path) = 0;
	virtual bool GetOpenModes(uint32_t &accessFlags, uint32_t &createMode, uint32_t &shareFlags) = 0;
	virtual void GetBuffering(uint32_t &readBufferSize, uint32_t &writeBufferSize) = 0;
	virtual bool SetBuffering(uint32_t readBufferSize, uint32_t writeBufferSize) = 0;
};

class cRZFile : public cIGZFile
{
public:
	cRZFile();   // 0x00918B96
	virtual ~cRZFile();   // 0x00918C70

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual int32_t Position();
	virtual int32_t Length();
	virtual bool SetLength(uint32_t length);
	virtual int32_t SeekToBegin();
	virtual int32_t SeekToEnd();
	virtual int32_t SeekToRelativePosition(int32_t offset);
	virtual int32_t SeekToPosition(int32_t position);
	virtual int32_t Seek(int32_t offset, int32_t mode);
	virtual bool Read(void *data, uint32_t byteCount);
	virtual bool ReadWithCount(void *data, uint32_t &byteCount);
	virtual bool Write(const void *data, uint32_t byteCount);
	virtual bool WriteWithCount(const void *data, uint32_t &byteCount);
	virtual bool Flush();
	virtual bool Remove();
	virtual bool Rename(const cIGZString &newName);
	virtual bool Exists();
	virtual bool Copy(const cIGZString &srcName, bool overwrite);
	virtual bool Copy(const cIGZFile &srcFile, bool overwrite);
	virtual void GetPath(cIGZString &path) const;
	virtual const cIGZString &GetPath() const;
	virtual const char *GetPathCStr() const;
	virtual void SetPath(const cIGZString &path);
	virtual void SetPath(const char *path);
	virtual bool GetOpenModes(uint32_t &accessFlags, uint32_t &createMode, uint32_t &shareFlags);
	virtual void GetBuffering(uint32_t &readBufferSize, uint32_t &writeBufferSize);
	virtual bool SetBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);

private:
	uint8_t data[0x80 - 4];
};

extern "C" void __cdecl free(void *);
extern "C" void *__cdecl malloc(unsigned int);

// the MP3 decoder_0094A4D8 (0x4A60 bytes; core constructor 0x00A667B4, destructor 0x00A66BBE)
class cMp3Core_0094A4D8
{
public:
	cMp3Core_0094A4D8();
	~cMp3Core_0094A4D8();
	uint8_t data[0x4A60];
};

class cMp3Decoder_0094A4D8 : public cMp3Core_0094A4D8
{
public:
	cMp3Decoder_0094A4D8() { Reset(); }
	static void *operator new(unsigned int size) { return malloc(size); }
	static void operator delete(void *p) { free(p); }
	~cMp3Decoder_0094A4D8();   // 0x0094A972 (jumps to the core destructor)
	void Reset();   // 0x0094A2AB
	void Decode_0094A4D8(const uint8_t *frame, uint32_t size, int32_t flags);   // 0x0094A079
	int Synth_0094A4D8(void **buffers, uint32_t channels);   // 0x0094A0E4
};

class cWaveStream_0094A4D8 : public cIGZUnknown
{
public:
	cWaveStream_0094A4D8();   // 0x0094A4D8
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool SetName_0094A4D8(const char *name);
	virtual void Slot4_0094A4D8();
	virtual bool Slot5_0094A4D8(const cIGZString &name);
	virtual void Slot6_0094A4D8();
	virtual bool Open();
	virtual bool Close();
	virtual bool Slot9_0094A4D8();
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
	virtual ~cWaveStream_0094A4D8();
	virtual void ClearFlag_0094A4D8();

protected:
	uint32_t refCount;           // +0x04
	int32_t frame[6];           // +0x08: parsed header (valid, size, ?, channels, sample rate, bitrate)
	cRZFile file;                // +0x20
	cMp3Decoder_0094A4D8 *decoder_0094A4D8;        // +0xA0
	void *buffer1_0094A4D8;               // +0xA4
	void *buffer2_0094A4D8;               // +0xA8
	void *ptrAC;
	void *ptrB0;
	uint8_t header[0x1000];      // +0xB4
	uint32_t field10B4_0094A4D8;
	uint32_t field10B8_0094A4D8;
	uint32_t field10BC_0094A4D8;
	uint32_t field10C0_0094A4D8;
	uint8_t pad10C4[4];
	uint16_t *field10C8_0094A4D8;
	uint16_t *field10CC_0094A4D8;
	bool opened_0094A4D8;                 // +0x10D0
	cRZString name;              // +0x10D4
	bool flag10E8;
	char flag10E9;
	uint8_t pad10EA[2];
	struct Format_0094A4D8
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

#pragma code_seg(".text$0094A4D8")
cWaveStream_0094A4D8::cWaveStream_0094A4D8() : refCount(0), decoder_0094A4D8(0), buffer1_0094A4D8(0), buffer2_0094A4D8(0), field10B4_0094A4D8(0), field10B8_0094A4D8(0), field10BC_0094A4D8(0), field10C0_0094A4D8(0), field10C8_0094A4D8(0), field10CC_0094A4D8(0), opened_0094A4D8(false)
{
    // (the original reads bitsPerSample before it is set)
    uint16_t blockAlign = 2 * format.bitsPerSample / 8;
    flag10E8 = false;
    flag10E9 = false;
    field1100 = 0;
    ptrAC = 0;
    ptrB0 = 0;
    field10FC = 0;
    format.formatTag = 1;
    format.channels = 2;
    format.sampleRate = 44100;
    format.avgBytesPerSec = 176400;
    format.blockAlign = blockAlign;
    format.bitsPerSample = 16;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
