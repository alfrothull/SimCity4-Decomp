#include <hash_map>
#include <vector>

struct tCurvePoint_00512940 {
    float x, y;
    tCurvePoint_00512940(float px, float py) : x(px), y(py) {}
    // Memberwise copy: the original stores 1.0f as an immediate both in the temporary and in
    // the vector element; the implicit (block) copy reads the temporary back.
    tCurvePoint_00512940(const tCurvePoint_00512940 &other) : x(other.x), y(other.y) {}
};

class cISCProperty_00512940;

class cSC4ResponseCurve_00512940
{
public:
    cSC4ResponseCurve_00512940();
    cSC4ResponseCurve_00512940(const cSC4ResponseCurve_00512940 &other);
    unsigned int SetResponseCurveData(const std::vector<tCurvePoint_00512940> &points);
    bool SetResponseCurveData(cISCProperty_00512940 *property);
private:
    std::vector<tCurvePoint_00512940> mPoints;
    int mType;
};

// One record per automaton group: four rates and the response curve that scales them.
struct tSpawnRecord_00512940 {
    float rates[4];
    cSC4ResponseCurve_00512940 curve;
    tSpawnRecord_00512940() {
        rates[0] = 0.2f;
        rates[1] = 0.5f;
        rates[2] = 0.2f;
        rates[3] = 0.5f;
    }
};

#define V1_00512940(n) virtual void vfn_##n();
#define V8_00512940(n) V1_00512940(n##0) V1_00512940(n##1) V1_00512940(n##2) V1_00512940(n##3) V1_00512940(n##4) V1_00512940(n##5) V1_00512940(n##6) V1_00512940(n##7)

class cIGZVariant
{
public:
    V8_00512940(a) V8_00512940(b) V8_00512940(c) V8_00512940(d) V8_00512940(e) V8_00512940(f) V8_00512940(g) V8_00512940(h) V8_00512940(i) V8_00512940(j) V8_00512940(k) V8_00512940(l) V8_00512940(m)   // 104 slots
    V1_00512940(n0) V1_00512940(n1) V1_00512940(n2) V1_00512940(n3) V1_00512940(n4) V1_00512940(n5) V1_00512940(n6)
    virtual const float *RefFloat32();                                    // +0x1bc
};

class cISCProperty_00512940
{
public:
    virtual void vfn_0x00_00512940(); virtual void vfn_0x04_00512940(); virtual void vfn_0x08_00512940();
    virtual void vfn_0x0c_00512940(); virtual void vfn_0x10_00512940();
    virtual cIGZVariant *GetPropertyValue();                              // +0x14
};

class cISCPropertyHolder_00512940
{
public:
    virtual void vfn_0x00_00512940(); virtual void vfn_0x04_00512940(); virtual void vfn_0x08_00512940();
    virtual void vfn_0x0c_00512940(); virtual void vfn_0x10_00512940(); virtual void vfn_0x14_00512940();
    virtual void vfn_0x18_00512940(); virtual void vfn_0x1c_00512940(); virtual void vfn_0x20_00512940();
    virtual cISCProperty_00512940 *GetProperty(unsigned long id);                  // +0x24
};

typedef std::hash_map<unsigned long, tSpawnRecord_00512940> tSpawnMap_00512940;
extern tSpawnMap_00512940 gSpawnRecords_00512940;   // 0x00B21D60

#pragma code_seg(".text$00512940")
void __cdecl LoadSpawnRecord_00512940(cISCPropertyHolder_00512940 *holder, unsigned long propertyID, unsigned long key)
{
    tSpawnMap_00512940::iterator it;
    it = gSpawnRecords_00512940.find(key);
    if (it == gSpawnRecords_00512940.end())
    {
        tSpawnRecord_00512940 record;
        std::vector<tCurvePoint_00512940> points;
        points.push_back(tCurvePoint_00512940(0.0f, 0.0f));
        points.push_back(tCurvePoint_00512940(1.0f, 1.0f));
        record.curve.SetResponseCurveData(points);

        // Assigned, not constructed in place: the returned pair is read into registers before
        // the value_type temporary is destroyed (0x00512AAD).
        std::pair<tSpawnMap_00512940::iterator, bool> result;
        result = gSpawnRecords_00512940.insert(tSpawnMap_00512940::value_type(key, record));
        if (result.second)
            it = result.first;
    }
    if (it != gSpawnRecords_00512940.end())
    {
        cISCProperty_00512940 *property = holder->GetProperty(propertyID);
        if (property)
        {
            const float *values = property->GetPropertyValue()->RefFloat32();
            it->second.rates[0] = values[0];
            it->second.rates[1] = values[1];
            it->second.rates[2] = values[2];
            it->second.rates[3] = values[3];
        }
        property = holder->GetProperty(propertyID + 0x100);
        if (property)
            it->second.curve.SetResponseCurveData(property);
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
