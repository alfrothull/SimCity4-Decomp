#include <new>
#include <hash_map>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
struct IA {
    virtual bool QI(unsigned id, void **o);
    virtual void AddRef();
    virtual void Release();
    virtual void S3(int a, int b, int c);
    virtual int S4(int a);
    virtual bool S5(unsigned a, int b, int c, int d);
};
struct AR_004F9D70 {
    IA *p;
    AR_004F9D70() : p(0) {}
    ~AR_004F9D70() { if (p) p->Release(); }
    AR_004F9D70& operator=(const AR_004F9D70&);
    void** AsPP() { if (p) { IA* t = p; p = 0; t->Release(); } return (void**)&p; }
    IA* operator->() const { return p; }
};
struct Mgr_004F9D70;
struct MgrRef_004F9D70 {
    Mgr_004F9D70 *p;
    inline MgrRef_004F9D70& operator=(Mgr_004F9D70* o);
};
struct Snd_004F9D70 {
    int ref; unsigned key; unsigned id; AR_004F9D70 a0c; AR_004F9D70 a10; MgrRef_004F9D70 mgr; int a18;
    char p1c[0x10]; unsigned a2c; int a30; float a34; float a38; char p3c[0x14]; int a50;
    Snd_004F9D70();
    void Release();
    bool Pause(int f);
    bool Add(Snd_004F9D70 *s);
    void SetVolume(float v);
    void Sync();
};
struct SndPtr_004F9D70 {
    Snd_004F9D70 *p;
    SndPtr_004F9D70() : p(0) {}
    SndPtr_004F9D70(Snd_004F9D70* s) : p(s) { if (p) p->ref++; }
    ~SndPtr_004F9D70() { if (p) p->Release(); }
    Snd_004F9D70** AsPP() { if (p) { Snd_004F9D70* t = p; p = 0; t->Release(); } return &p; }
    Snd_004F9D70* operator->() const { return p; }
    operator Snd_004F9D70*() const { return p; }
};
struct SLNode_004F9D70 { SLNode_004F9D70 *next; SLNode_004F9D70 *prev; Snd_004F9D70 *val; };
struct SndList_004F9D70 { SLNode_004F9D70 *head; void push_back(Snd_004F9D70* const& v); };
struct Curve_004F9D70 { float Get(float v); };
struct Pool_004F9D70 {
    int x; struct H { char p[8]; void *free; int used; } *h;
    void *TakeBlock_004F9D70();
    inline void* Alloc() {
        void* p = h->free;
        if (!p) p = TakeBlock_004F9D70();
        h->free = *(void**)p;
        h->used++;
        return p;
    }
};
extern Pool_004F9D70 g_sndPool_b098d0_004F9D70;
extern unsigned g_nextSoundId_b098c0_004F9D70;
struct IFac_004F9D70 {
    V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1
    virtual bool Get(unsigned key, int a, int b, unsigned c, void **o);
};
struct Mgr_004F9D70 {
    V1
    virtual void AddRef();
    virtual void Release();
    char p4[0x10]; int a14; int a18; char p1c[0x18];
    typedef std::hash_map<unsigned int, Snd_004F9D70 *> SoundMap_004F9D70;
    SoundMap_004F9D70 sounds;
    SndList_004F9D70 list; unsigned a4c; int a50; unsigned a54; unsigned a58; int a5c;
    IFac_004F9D70 *fac; unsigned a64; unsigned a68; int a6c; Curve_004F9D70 curve;
    bool Stop_004F9D70(unsigned id, bool f);
    // The next three bodies are integrated on their own. They have to be visible: the caller keeps the pointer they
    // return in a register across later calls. (not byte-verified here)
    bool FindNewest_004F9D70(unsigned key, Snd_004F9D70 **found, int *age)   // 0x4F8510, as integrated (not byte-verified here)
    {
        if (!found) return false;
        *found = 0;
        *age = 0x7fffffff;
        SLNode_004F9D70 *head = list.head;
        for (SLNode_004F9D70 *node = head->next; node != head; node = node->next) {
            Snd_004F9D70 *sound_004F9D70 = node->val;
            if (sound_004F9D70->key == key) {
                int elapsed = sound_004F9D70->a30 - a18;
                int *smaller = (elapsed < *age) ? &elapsed : age;
                *age = *smaller;
                *found = node->val;
            }
        }
        if (*found) ++(*found)->ref;
        return *age != 0x7fffffff;
    }
    bool FindAndCount_004F9D70(unsigned key, Snd_004F9D70 **found, int *count)   // 0x4F8590, as integrated (not byte-verified here)
    {
        if (!found) return false;
        *found = 0; *count = 0;
        SLNode_004F9D70 *head = list.head;
        for (SLNode_004F9D70 *node = head->next; node != head; node = node->next) {
            if (node->val->key == key) { ++*count; *found = node->val; }
        }
        if (*found) ++(*found)->ref;
        return *count > 0;
    }
    bool FindUnowned_004F9D70(unsigned key, Snd_004F9D70 **found)   // 0x4F85F0, as integrated (not byte-verified here)
    {
        if (!found) return false;
        *found = 0;
        SLNode_004F9D70 *head = list.head;
        for (SLNode_004F9D70 *node = head->next; node != head; node = node->next) {
            Snd_004F9D70 *sound_004F9D70 = node->val;
            if (sound_004F9D70->key == key && sound_004F9D70->a50 == 0) {
                Snd_004F9D70 *match = node->val;
                *found = match;
                match->ref++;
                return true;
            }
        }
        return false;
    }
    bool Start(unsigned key, unsigned id, unsigned flags);
};
inline MgrRef_004F9D70& MgrRef_004F9D70::operator=(Mgr_004F9D70* o)
{
    Mgr_004F9D70* old = p;
    if (o != old) {
        if (o) o->AddRef();
        p = o;
        if (old) old->Release();
    }
    return *this;
}
#pragma code_seg(".text$004F9D70")
bool Mgr_004F9D70::Start(unsigned key, unsigned id, unsigned flags)
{
    if (sounds.find(id) != sounds.end())
        Stop_004F9D70(id, true);
    SndPtr_004F9D70 existing;
    int count;
    if (FindNewest_004F9D70(key, existing.AsPP(), &count) && existing->a10->S4(0x33) == 0 && (unsigned)(a18 - existing->a30) < 0x32)
        return false;
    if (FindAndCount_004F9D70(key, existing.AsPP(), &count) && existing->a10->S4(0x33) == 0 && !(a54 < a68 && (unsigned)count < a64))
        return false;
    AR_004F9D70 stream;
    AR_004F9D70 properties;
    if (!fac->Get(key, 0, 0, 0x206077d2, stream.AsPP()))
        return false;
    if (!stream->QI(0xfd584467, properties.AsPP()))
        return false;
    if (id == 0) {
        unsigned nextId = g_nextSoundId_b098c0_004F9D70;
        if (nextId == 0)
            nextId = 1;
        id = nextId;
        g_nextSoundId_b098c0_004F9D70 = nextId + 1;
    }
    SndPtr_004F9D70 sound_004F9D70(new (g_sndPool_b098d0_004F9D70.Alloc()) Snd_004F9D70);
    sound_004F9D70->mgr = this;
    sound_004F9D70->a0c = stream;
    sound_004F9D70->a10 = properties;
    sound_004F9D70->id = id;
    sound_004F9D70->key = key;
    sound_004F9D70->a18 = 0x400;
    sound_004F9D70->a30 = a18;
    if (flags & 1)
        sound_004F9D70->a2c |= 0x20;
    float volumeFraction = properties->S4(0x38) * 0.01f;
    sound_004F9D70->a34 = volumeFraction * 100.0f;
    sound_004F9D70->a38 = sound_004F9D70->a34 * 4.0f;
    sound_004F9D70->Pause(1);
    if (FindUnowned_004F9D70(key, existing.AsPP()) && existing->a10->S4(0x33) != 0) {
        existing->Add(sound_004F9D70);
    } else {
        sound_004F9D70->a10->S3(0x10, 3, 0);
        if (!stream->S5(sound_004F9D70->id, a14, 0x200, 0))
            return false;
        if (sound_004F9D70->a10->S4(0x33) != 0) {
            if (sound_004F9D70->a50 == 0)
                a58++;
        } else {
            a54++;
        }
    }
    a4c++;
    sound_004F9D70->ref++;
    sounds[id] = sound_004F9D70;
    list.push_back(sound_004F9D70);
    if (count != 0 && sound_004F9D70->a10->S4(0x33) == 0) {
        float volume = curve.Get((float)count) * (1.0f / 1024.0f);
        SLNode_004F9D70 *head = list.head;
        for (SLNode_004F9D70 *node = head->next; node != head; node = node->next) {
            if (node->val->key == key)
                node->val->SetVolume(volume);
        }
    }
    sound_004F9D70->Sync();
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
