// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
struct IDirectSound;
struct IDirectSoundBuffer;
struct DSCAPS {
    unsigned long dwSize;
    unsigned long dwFlags;
    unsigned long pad_0x08[9];
    unsigned long dwMaxHw3DAllBuffers;      // 0x2c
    unsigned long pad_0x30[12];
};
struct DSBUFFERDESC { unsigned long dwSize, dwFlags, dwBufferBytes, dwReserved; void* lpwfxFormat; unsigned long guid[4]; };
struct IDirectSoundVtbl {
    long (__stdcall *QueryInterface)(IDirectSound*, const void*, void**);
    unsigned long (__stdcall *AddRef)(IDirectSound*);
    unsigned long (__stdcall *Release)(IDirectSound*);
    long (__stdcall *CreateSoundBuffer)(IDirectSound*, DSBUFFERDESC*, IDirectSoundBuffer**, void*);
    long (__stdcall *GetCaps)(IDirectSound*, DSCAPS*);
    long (__stdcall *DuplicateSoundBuffer)(IDirectSound*, IDirectSoundBuffer*, IDirectSoundBuffer**);
    long (__stdcall *SetCooperativeLevel)(IDirectSound*, void*, unsigned long);
};
struct IDirectSound { IDirectSoundVtbl* lpVtbl; };
extern "C" long __stdcall DirectSoundCreate(const void* guid, IDirectSound** ds, void* outer);
extern IDirectSound* gDirectSound;
extern IDirectSoundBuffer* gPrimaryBuffer;
extern char gEmulatedDriver;
extern char gEaxAvailable;
void* GetSoundWindow();
void ZeroBytes(void* p, int n);
void ProbeEax(int which);
void ReleaseEaxProbe();
// Sound-system error code for a DirectSound error
__forceinline int MapDirectSoundError(int hr)
{
    if (hr == 0x8878000A)       // DSERR_ALLOCATED
        return -18;
    return hr == 0x88780078 ? -10 : -1;     // DSERR_NODRIVER
}
#pragma code_seg(".text$00869CD0")
int ProbeDirectSound(int* max3DBuffers, int* eaxSupported)
{
    int result;
    *eaxSupported = 0;
    result = DirectSoundCreate(0, &gDirectSound, 0);
    if (result != 0) {
        gDirectSound = 0;
        return MapDirectSoundError(result);
    }
    gDirectSound->lpVtbl->SetCooperativeLevel(gDirectSound, GetSoundWindow(), 2);
    DSCAPS caps;
    caps.dwSize = sizeof(caps);
    if (gDirectSound->lpVtbl->GetCaps(gDirectSound, &caps) != 0) {
        result = -1;
    } else {
        *max3DBuffers = caps.dwMaxHw3DAllBuffers;
        gEmulatedDriver = ((unsigned char)caps.dwFlags >> 5) & 1;
        DSBUFFERDESC desc;
        ZeroBytes(&desc, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = 0x11;
        if (gDirectSound->lpVtbl->CreateSoundBuffer(gDirectSound, &desc, &gPrimaryBuffer, 0) == 0) {
            ProbeEax(1);
            *eaxSupported = gEaxAvailable;
            ReleaseEaxProbe();
        }
    }
    if (gDirectSound)
        gDirectSound->lpVtbl->Release(gDirectSound);
    gDirectSound = 0;
    return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// fixes-bug: reads DSCAPS offset 0x2c (dwMaxHw3DAllBuffers) as the original does, the old draft read 0x28
// improves: 00869CD0
