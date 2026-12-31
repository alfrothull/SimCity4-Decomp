#include <map>
#include <algorithm>
#include "cGZPersistResourceKey.h"
#include "cIGZPersistDBSerialRecord.h"

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	// for out-parameters: releases the current object first
	T **AsPPObj()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
		return &p;
	}

	T *p;
};

class cISC4DBSegmentOStream_005D3DE0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_005D3DE0(); virtual void vfn_0x10_005D3DE0(); virtual void vfn_0x14_005D3DE0(); virtual void vfn_0x18_005D3DE0();
	virtual void vfn_0x1c_005D3DE0();
	virtual bool SetSint32(int32_t value);
	virtual bool SetUint32(uint32_t value);
	virtual void vfn_0x28_005D3DE0(); virtual void vfn_0x2c_005D3DE0(); virtual void vfn_0x30_005D3DE0(); virtual void vfn_0x34_005D3DE0();
	virtual void vfn_0x38_005D3DE0(); virtual void vfn_0x3c_005D3DE0(); virtual void vfn_0x40_005D3DE0(); virtual void vfn_0x44_005D3DE0();
	virtual bool GetError();
	virtual void vfn_0x4c_005D3DE0(); virtual void vfn_0x50_005D3DE0(); virtual void vfn_0x54_005D3DE0(); virtual void vfn_0x58_005D3DE0();
	virtual void vfn_0x5c_005D3DE0();
	virtual cIGZPersistDBSerialRecord *GetRecord();
};

class cIGZSerializable_005D3DE0 : public cIGZUnknown
{
public:
	virtual bool Write(cISC4DBSegmentOStream_005D3DE0 *stream);
};

class cISC4DBSegment_005D3DE0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_005D3DE0(); virtual void vfn_0x10_005D3DE0(); virtual void vfn_0x14_005D3DE0(); virtual void vfn_0x18_005D3DE0();
	virtual void vfn_0x1c_005D3DE0();
	virtual bool OpenOStream(const cGZPersistResourceKey &key, cISC4DBSegmentOStream_005D3DE0 **stream, bool compress);
	virtual bool CloseOStream(cISC4DBSegmentOStream_005D3DE0 *stream);
	virtual void vfn_0x28_005D3DE0(); virtual void vfn_0x2c_005D3DE0(); virtual void vfn_0x30_005D3DE0();
	virtual void SetPercentageCompletion(float percent);
};

typedef std::map<uint32_t, cRZAutoRefCount<cIGZSerializable_005D3DE0> > tObjectMap_005D3DE0;

struct sClassEntry_005D3DE0
{
	uint32_t pad_0x00;
	uint32_t count;
	tObjectMap_005D3DE0 objects;
};
typedef std::map<uint32_t, sClassEntry_005D3DE0> tClassMap_005D3DE0;

class cRZBaseUnknown_005D3DE0_005D3DE0 : public cIGZUnknown
{
public:
	uint32_t mRefCount;
};

// The base at +8: loads and saves the game objects of one database segment.
class cSaveGameObjectStore_005D3DE0
{
public:
	virtual void vfn_0x00_005D3DE0(); virtual void vfn_0x04_005D3DE0(); virtual void vfn_0x08_005D3DE0(); virtual void vfn_0x0c_005D3DE0();
	virtual void vfn_0x10_005D3DE0(); virtual void vfn_0x14_005D3DE0(); virtual void vfn_0x18_005D3DE0();
	virtual bool SaveObjects();                          // +0x1c
	virtual void vfn_0x20_005D3DE0(); virtual void vfn_0x24_005D3DE0();
};

class cGZDBSegmentPackedFile_005D3DE0_005D3DE0 : public cRZBaseUnknown_005D3DE0_005D3DE0, public cSaveGameObjectStore_005D3DE0
{
public:
	virtual bool SaveObjects();
	bool CalculateChecksum_005D3DE0(cIGZPersistDBSerialRecord *record, uint32_t length, uint32_t *checksum);

	bool mWriting;
	tClassMap_005D3DE0 mPending;
	tClassMap_005D3DE0 mClasses;
	int32_t mMode;
	int32_t mObjectCount;
	bool mModified;
	bool mFlushed;
	cRZAutoRefCount<cISC4DBSegment_005D3DE0> mSegment;
};

static const uint32_t kMaxChecksumBytes = 250000;

#pragma code_seg(".text$005D3DE0")
bool cGZDBSegmentPackedFile_005D3DE0_005D3DE0::SaveObjects()
{
	if (mMode == 2 && !mFlushed && (mModified || mClasses.size() != 0))
	{
		cRZAutoRefCount<cISC4DBSegmentOStream_005D3DE0> stream;
		mWriting = true;
		mPending = mClasses;
		int32_t done = 0;
		int32_t written = 0;
		while (done != mObjectCount)
		{
			for (tClassMap_005D3DE0::iterator it = mPending.begin(), last = mPending.end(); it != last; )
			{
				tClassMap_005D3DE0::iterator current = it++;
				sClassEntry_005D3DE0 &entry = (*current).second;
				if (entry.objects.size() == 0)
					continue;
				cGZPersistResourceKey key((*current).first, 0x299b2d1b, 0);
				if (mSegment->OpenOStream(key, stream.AsPPObj(), false))
				{
					cIGZPersistDBSerialRecord *record = stream->GetRecord();
					for (tObjectMap_005D3DE0::iterator objectIt = entry.objects.begin(), lastObject = entry.objects.end(); objectIt != lastObject; )
					{
						uint32_t start = record->GetPosition();
						tObjectMap_005D3DE0::iterator object = objectIt++;
						// size and checksum are filled in after the object is written
						stream->SetUint32(0);
						stream->SetUint32(0);
						// objectId: the binary loads the ID before the stream pointer (0x005D3F8B). object->first or (*object).first as the
						// argument, a reference to it and a reference to the pair all load it after the stream; only a copy of its own matches.
						// The matched reader of this class, LoadIndex (0x005D38D0), reads such values into locals too, but its calls require that.
						uint32_t objectId = object->first;
						stream->SetUint32(objectId);
						bool failed = false;
						bool ok;
						try
						{
							ok = (*object).second->Write(stream);
						}
						catch (...)
						{
							record->SeekAbsolute(start);
							ok = false;
							failed = true;
						}
						if (ok)
						{
							uint32_t end = record->GetPosition();
							uint32_t size = end - start;
							record->SeekAbsolute(start);
							stream->SetUint32(size);
							record->SeekAbsolute(start + 8);
							// the smaller length is chosen before checksum is cleared
							uint32_t length = std::min(size - 8, kMaxChecksumBytes);
							uint32_t checksum = 0;
							CalculateChecksum_005D3DE0(record, length, &checksum);
							record->SeekAbsolute(start + 4);
							stream->SetUint32(checksum);
							record->SeekAbsolute(end);
							++written;
						}
						else if (!failed)
							record->SeekAbsolute(start);
						++done;
						entry.objects.erase(object);
						if (stream->GetError())
						{
							mSegment->CloseOStream(stream);
							return false;
						}
					}
					if (!mSegment->CloseOStream(stream))
						return false;
				}
				else
					return false;
			}
			mSegment->SetPercentageCompletion((float)done * 100.0f / mObjectCount);
		}
		mWriting = false;
		// the index record: version, class count, object count, then one pair per class
		cGZPersistResourceKey indexKey_005D3DE0(0x499b23fe, 0x299b2d1b, 0);
		if (mSegment->OpenOStream(indexKey_005D3DE0, stream.AsPPObj(), true))
		{
			stream->SetUint32(1);
			stream->SetUint32(mClasses.size());
			stream->SetSint32(written);
			for (tClassMap_005D3DE0::iterator it = mClasses.begin(); it != mClasses.end(); ++it)
			{
				stream->SetUint32((*it).first);
				stream->SetUint32((*it).second.count);
			}
			if (!mSegment->CloseOStream(stream) || stream->GetError())
				return false;
		}
		mFlushed = true;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
