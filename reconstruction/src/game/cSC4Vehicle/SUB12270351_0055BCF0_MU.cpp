extern float DAT_00b22978_0055BCF0;    // fill value of an unset vector component

struct cS3DVector3_0055BCF0
{
	float x, y, z;
	cS3DVector3_0055BCF0() : x(DAT_00b22978_0055BCF0), y(DAT_00b22978_0055BCF0), z(DAT_00b22978_0055BCF0) {}
};

class cISC4PathNode_0055BCF0
{
public:
	virtual bool QueryInterface(unsigned long id, void **out);
	virtual unsigned long AddRef();
	virtual unsigned long Release();
};

class cIGZIStream_0055BCF0
{
public:
	virtual bool QueryInterface(unsigned long id, void **out);
	virtual unsigned long AddRef();
	virtual unsigned long Release();
	virtual bool Skip(unsigned long count);
	virtual bool GetSint8_0055BCF0(char &value);
	virtual bool GetUint8_0055BCF0(unsigned char &value);
	virtual bool GetSint16_0055BCF0(short &value);
	virtual bool GetUint16(unsigned short &value);      // +0x1c
	virtual bool GetSint32(long &value);                // +0x20
	virtual bool GetUint32(unsigned long &value);       // +0x24
	virtual bool GetSint64_0055BCF0(__int64 &value);
	virtual bool GetUint64_0055BCF0(unsigned __int64 &value);
	virtual bool GetFloat32(float &value);              // +0x30
};
cIGZIStream_0055BCF0 &operator>>(cIGZIStream_0055BCF0 &stream, cS3DVector3_0055BCF0 &vector);    // 005DA550

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : mpObject_0055BCF0(0) {}
	~cRZAutoRefCount() { if (mpObject_0055BCF0) mpObject_0055BCF0->Release(); }

private:
	T *mpObject_0055BCF0;
};

struct cPathEntry_0055BCF0
{
	cRZAutoRefCount<cISC4PathNode_0055BCF0> node;
	unsigned long id;
};
struct cPathCell_0055BCF0 { long x, z; };

class cSC4Vehicle_0055BCF0
{
public:
	bool ReadAutomaton_0055BCF0(cIGZIStream_0055BCF0 &stream);            // 00554D20
	bool Read(cIGZIStream_0055BCF0 &stream);

	char pad_0x0[0x258];
	float mStopTime;                                    // +0x258
	cS3DVector3_0055BCF0 mTargetPosition;                        // +0x25c
};

#pragma code_seg(".text$0055BCF0")
bool cSC4Vehicle_0055BCF0::Read(cIGZIStream_0055BCF0 &stream)
{
	unsigned short version;
	stream.GetUint16(version);
	if (version != 2)
		return false;
	bool ok = ReadAutomaton_0055BCF0(stream);
	if (ok)
	{
		// The saved path is read but not kept.
		unsigned long count;
		stream.GetUint32(count);
		for (unsigned long i = 0; i < count; ++i)
		{
			cPathEntry_0055BCF0 entry;
			cPathCell_0055BCF0 cell;
			stream.GetUint32(entry.id);
			stream.GetSint32(cell.x);
			stream.GetSint32(cell.z);
		}
		unsigned long unusedValue = 0;
		cS3DVector3_0055BCF0 unusedPosition;
		stream.GetUint32(unusedValue);
		stream >> mTargetPosition;
		stream >> unusedPosition;
		stream.GetFloat32(mStopTime);
	}
	return ok;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
