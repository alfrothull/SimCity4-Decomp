// flags: o1
// cRZOFStream_0092CE7B (vtable 0x00AD19F8, names from the class tables): the output stream over a
// file, here its two constructors. The base classes' inline constructors set the byte
// order flag and the reference count.
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZAutoRefCount.h"

class cIGZOStream_0092CE7B : public cIGZUnknown
{
public:
	virtual bool Flush() = 0;
	virtual bool SetSint8_0092CE7B(int8_t value) = 0;
	virtual bool SetUint8_0092CE7B(uint8_t value) = 0;
	virtual bool SetSint16_0092CE7B(int16_t value) = 0;
	virtual bool SetUint16_0092CE7B(uint16_t value) = 0;
	virtual bool SetSint32_0092CE7B(int32_t value) = 0;
	virtual bool SetUint32_0092CE7B(uint32_t value) = 0;
	virtual bool SetSint64_0092CE7B(__int64 value) = 0;
	virtual bool SetUint64_0092CE7B(unsigned __int64 value) = 0;
	virtual bool SetFloat32_0092CE7B(float value) = 0;
	virtual bool SetFloat64_0092CE7B(double value) = 0;
	virtual bool SetRZCharStr_0092CE7B(const char *text) = 0;
	virtual bool SetGZStr_0092CE7B(const cIGZString &text) = 0;
	virtual bool vfn_0x40_0092CE7B() = 0;
	virtual bool SetVoid_0092CE7B(const void *data, uint32_t length) = 0;
	virtual int32_t GetError() const = 0;
	virtual bool vfn_0x4C_0092CE7B() = 0;
	virtual bool vfn_0x50_0092CE7B() = 0;
};

class cRZOStream_0092CE7B : public cIGZOStream_0092CE7B   // vtable 0x00AD1818, destructor 0x0092B62D
{
public:
	cRZOStream_0092CE7B(bool flag = true) : refCount(0), flag08_0092CE7B(flag) {}   // 0x0092BBDE
	virtual ~cRZOStream_0092CE7B();

protected:
	uint32_t refCount;      // +0x04
	bool flag08_0092CE7B;            // +0x08
	cRZAutoRefCount<cIGZUnknown> object;   // +0x0C
};

class cRZTextOStream_0092CE7B : public cRZOStream_0092CE7B   // vtable 0x00AD1998
{
public:
	virtual ~cRZTextOStream_0092CE7B();
};

// the standard library's file stream, declared as far as the constructors need
namespace _STL
{
template <class C> class char_traits;
template <class C, class T> class basic_ios { public: uint8_t pad_0x00[4]; };
template <class C, class T> class basic_ofstream : virtual public basic_ios<C, T>
{
public:
	basic_ofstream(const char *name, int mode);   // 0x0092CD8C
	uint8_t pad_0x04[0x110];
};
typedef basic_ofstream<char, char_traits<char> > ofstream;
enum { app = 0x01, binary = 0x04, out = 0x10, trunc = 0x20 };   // the open modes
}

class cRZOFStream_0092CE7B : public cRZTextOStream_0092CE7B
{
public:
	cRZOFStream_0092CE7B(const cIGZString *path, bool binary, bool flag08_0092CE7B, bool flag15, bool append);   // 0x0092CE7B
	cRZOFStream_0092CE7B(const char *path, bool binary, bool flag08_0092CE7B, bool flag15, bool append);         // 0x0092CEF6
	virtual ~cRZOFStream_0092CE7B();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Flush();
	virtual bool SetSint8_0092CE7B(int8_t value);
	virtual bool SetUint8_0092CE7B(uint8_t value);
	virtual bool SetSint16_0092CE7B(int16_t value);
	virtual bool SetUint16_0092CE7B(uint16_t value);
	virtual bool SetSint32_0092CE7B(int32_t value);
	virtual bool SetUint32_0092CE7B(uint32_t value);
	virtual bool SetSint64_0092CE7B(__int64 value);
	virtual bool SetUint64_0092CE7B(unsigned __int64 value);
	virtual bool SetFloat32_0092CE7B(float value);
	virtual bool SetFloat64_0092CE7B(double value);
	virtual bool SetRZCharStr_0092CE7B(const char *text);
	virtual bool SetGZStr_0092CE7B(const cIGZString &text);
	virtual bool vfn_0x40_0092CE7B();
	virtual bool SetVoid_0092CE7B(const void *data, uint32_t length);
	virtual int32_t GetError() const;
	virtual bool vfn_0x4C_0092CE7B();
	virtual bool vfn_0x50_0092CE7B();

private:
	_STL::ofstream *stream;   // +0x10
	bool binary;             // +0x14
	bool flag15;             // +0x15
};

#pragma code_seg(".text$0092CE7B")
cRZOFStream_0092CE7B::cRZOFStream_0092CE7B(const cIGZString *path, bool binaryMode, bool f08, bool f15, bool append)
{
	stream = new _STL::ofstream(path->ToChar(), (append ? _STL::app : _STL::trunc) | (binaryMode ? _STL::binary : 0) | _STL::out);
	flag15 = f15;
	flag08_0092CE7B = f08;
	binary = binaryMode;
}
#pragma code_seg(".text$0092CEF6")
cRZOFStream_0092CE7B::cRZOFStream_0092CE7B(const char *path, bool binaryMode, bool f08, bool f15, bool append)
{
	stream = new _STL::ofstream(path, (append ? _STL::app : _STL::trunc) | (binaryMode ? _STL::binary : 0) | _STL::out);
	flag15 = f15;
	flag08_0092CE7B = f08;
	binary = binaryMode;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
