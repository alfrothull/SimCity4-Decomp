typedef unsigned int uint32_t;
class cIGZString;
class cISC4RegionalCity_005DC2E0;

// the database file of a saved city; opened here only for its regional city record
class cIGZPersistDBSegment_005DC2E0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool vfn_0x0c_005DC2E0(uint32_t, uint32_t, uint32_t);
	virtual bool Init();                               // +0x10
	virtual bool Shutdown();                           // +0x14
	virtual bool Open(bool openForRead, bool openForWrite); // +0x18
	virtual bool IsOpen();                             // +0x1c
	virtual void Close();                              // +0x20
	virtual void Flush();
	virtual bool GetPath(cIGZString &path);
	virtual void SetPath(const cIGZString &path);      // +0x2c
};

class cSC4DBSegment_005DC2E0
{
public:
	cSC4DBSegment_005DC2E0();                                   // 0x005D3740
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZPersistDBSegment_005DC2E0 *AsIGZPersistDBSegment();   // +0x0c
private:
	char pad_0x04[0x1dc - 4];
};

uint32_t SC4GetSegmentVersion_005DC2E0(cIGZPersistDBSegment_005DC2E0 *segment); // 0x005DBF30
bool SC4WriteRegionalCity_005DC2E0(cIGZPersistDBSegment_005DC2E0 *segment, cISC4RegionalCity_005DC2E0 *city); // 0x005DC1A0

// Opens the file of a saved city. Returns NULL when it cannot be opened or was written by an unsupported version.
// Expanded in 0x005DC220 (read) and 0x005DC2E0 (write).
__forceinline cIGZPersistDBSegment_005DC2E0 *OpenCitySegment_005DC2E0(const cIGZString &path, bool openForRead, bool openForWrite)
{
	cIGZPersistDBSegment_005DC2E0 *segment = (new cSC4DBSegment_005DC2E0)->AsIGZPersistDBSegment();
	segment->AddRef();
	if (segment->Init())
	{
		segment->SetPath(path);
		if (segment->Open(openForRead, openForWrite))
		{
			uint32_t version = SC4GetSegmentVersion_005DC2E0(segment);
			if (version >= 0x3e && version <= 0x41)
				return segment;
		}
		segment->Shutdown();
	}
	segment->Release();
	return 0;
}

// The segment keeps its reference when it is no longer open, as in the original.
inline void CloseCitySegment_005DC2E0(cIGZPersistDBSegment_005DC2E0 *segment)
{
	if (segment->IsOpen())
	{
		segment->Close();
		segment->Shutdown();
		segment->Release();
	}
}

#pragma code_seg(".text$005DC2E0")
bool SC4SaveRegionalCity_005DC2E0(const cIGZString &path, cISC4RegionalCity_005DC2E0 *city)
{
	bool success = false;
	cIGZPersistDBSegment_005DC2E0 *segment = OpenCitySegment_005DC2E0(path, false, true);
	if (segment)
	{
		success = SC4WriteRegionalCity_005DC2E0(segment, city);
		CloseCitySegment_005DC2E0(segment);
	}
	return success;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
