#include <map>
#include <algorithm>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V32 V16 V16

struct cGZPersistResourceKey {
    unsigned type, group, instance;
    cGZPersistResourceKey(unsigned t, unsigned g, unsigned i) : type(t), group(g), instance(i) {}
};
struct RawStream_005D38D0 {
    V32 V16 V4 virtual unsigned GetAvailable(); V1 virtual unsigned Tell(); virtual void Seek(unsigned pos);
};
struct Stream_005D38D0 {
    V1 V1 virtual void Release(); V4 V1 V1 virtual void GetUint32(unsigned &v);
    V4 V4 virtual bool HasError(); V4 V1 virtual RawStream_005D38D0 *GetRaw();
};
struct Db_005D38D0 {
    V4 V1 virtual bool OpenStream(const cGZPersistResourceKey &k, Stream_005D38D0 **out);
    virtual bool CloseStream(Stream_005D38D0 *s);
    V4 V1 V1 virtual void SetProgress(float percent);
};
struct Record_005D38D0 { V1 V1 virtual void Release(); V1 virtual void Read(Stream_005D38D0 *s); };
struct RecordRef_005D38D0 {
    Record_005D38D0 *p;
    RecordRef_005D38D0() : p(0) {}
    RecordRef_005D38D0(const RecordRef_005D38D0 &o) : p(o.p) {}
    Record_005D38D0 **AsPPObj() {
        if (p) {
            Record_005D38D0 *t = p;
            p = 0;
            t->Release();
        }
        return &p;
    }
    ~RecordRef_005D38D0() { if (p) p->Release(); }
};
struct Entry_005D38D0 {
    unsigned count;
    unsigned check;
    std::map<unsigned, RecordRef_005D38D0> records;
};
struct StreamRef_005D38D0 {
    Stream_005D38D0 *p;
    StreamRef_005D38D0() : p(0) {}
    ~StreamRef_005D38D0() { if (p) p->Release(); }
    Stream_005D38D0 **AsPPObj() {
        if (p) {
            Stream_005D38D0 *t = p;
            p = 0;
            t->Release();
        }
        return &p;
    }
    Stream_005D38D0 *operator->() const { return p; }
};
static const unsigned kMaxRecord = 250000;

class cIGZUnknown {
public:
    virtual bool QueryInterface(unsigned id, void **out);
    virtual unsigned AddRef();
    virtual unsigned Release();
    int refCount;
};
class cIGZDBSegment_005D38D0 {
public:
    virtual void vfn_0x00_005D38D0();
    virtual void vfn_0x04_005D38D0();
    virtual void vfn_0x08_005D38D0();
    virtual void vfn_0x0c_005D38D0();
    virtual void vfn_0x10_005D38D0();
    virtual void vfn_0x14_005D38D0();
    virtual bool LoadIndex();
    virtual void vfn_0x1c_005D38D0();
    virtual void vfn_0x20_005D38D0();
    virtual void vfn_0x24_005D38D0();
};
class cGZDBSegmentPackedFile : public cIGZUnknown, public cIGZDBSegment_005D38D0 {
public:
    char pad_0x0c[0x1c - 0x0c];
    std::map<unsigned, Entry_005D38D0> entries;
    int mode;
    int totalInstances;
    bool loaded;
    Db_005D38D0 *db;
    bool CheckRecord_005D38D0(RawStream_005D38D0 *s, unsigned len, unsigned *crc);
    bool CreateRecord_005D38D0(Record_005D38D0 **out, unsigned type, unsigned id);
    bool LoadIndex();
};

#pragma code_seg(".text$005D38D0")
bool cGZDBSegmentPackedFile::LoadIndex()
{
    bool result = false;
    if (mode == 1 && !loaded) {
        StreamRef_005D38D0 stream;
        cGZPersistResourceKey key(0x499b23fe, 0x299b2d1b, 0);
        if (db->OpenStream(key, stream.AsPPObj())) {
            result = true;
            unsigned version;
            unsigned count;
            unsigned reserved;
            stream->GetUint32(version);
            stream->GetUint32(count);
            stream->GetUint32(reserved);
            if (version != 1)
                result = false;
            else {
                while (count--) {
                    unsigned id;
                    stream->GetUint32(id);
                    std::map<unsigned, Entry_005D38D0>::iterator it =
                        entries.insert(std::map<unsigned, Entry_005D38D0>::value_type(id, Entry_005D38D0())).first;
                    Entry_005D38D0 &e = (*it).second;
                    stream->GetUint32(e.count);
                    e.check = 0;
                }
            }
            if (stream->HasError())
                result = false;
            bool closed = db->CloseStream(stream.p);
            if (!closed)
                result = false;
            if (closed && result) {
                StreamRef_005D38D0 rec;
                cGZPersistResourceKey key2_005D38D0(0x499b23fe, 0x299b2d1b, 0);
                unsigned total = entries.size();
                unsigned index = 0;
                for (std::map<unsigned, Entry_005D38D0>::iterator it = entries.begin(); it != entries.end(); ++index) {
                    Entry_005D38D0 &e = (*it).second;
                    unsigned id = (*it).first;
                    key2_005D38D0.type = id;
                    key2_005D38D0.group = 0x299b2d1b;
                    key2_005D38D0.instance = 0;
                    Db_005D38D0 *segment = db;
                    if (segment->OpenStream(key2_005D38D0, rec.AsPPObj())) {
                        RawStream_005D38D0 *raw = rec->GetRaw();
                        unsigned n = e.count;
                        if (n < 10000000) {
                            while (n--) {
                                unsigned pos = raw->Tell();
                                unsigned size;
                                rec->GetUint32(size);
                                if (size <= raw->GetAvailable() + pos) {
                                    unsigned crcStored;
                                    rec->GetUint32(crcStored);
                                    unsigned len = size - 8;
                                    unsigned m = std::min(len, kMaxRecord);
                                    unsigned crc = 0;
                                    if (CheckRecord_005D38D0(raw, m, &crc) && (result = crcStored == crc)) {
                                        unsigned recType;
                                        rec->GetUint32(recType);
                                        RecordRef_005D38D0 obj;
                                        if (CreateRecord_005D38D0(obj.AsPPObj(), recType, id)) {
                                            try {
                                                obj.p->Read(rec.p);
                                            } catch (...) {
                                                raw->Seek(size + pos);
                                                result = false;
                                                break;
                                            }
                                            unsigned cur = raw->Tell();
                                            unsigned end = size + pos;
                                            if (cur != end)
                                                raw->Seek(end);
                                        } else
                                            raw->Seek(size + pos);
                                        continue;
                                    }
                                    raw->Seek(size + pos);
                                    result = false;
                                    break;
                                }
                                result = false;
                                break;
                            }
                        } else
                            result = false;
                        if (!db->CloseStream(rec.p))
                            result = false;
                        if (e.check != e.count)
                            result = false;
                    }
                    db->SetProgress((float)index * 100.0f / (float)total);
                    ++it;
                }
            }
        }
        loaded = true;
    }
    return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
