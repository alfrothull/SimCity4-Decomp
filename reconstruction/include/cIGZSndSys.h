#ifndef SC4_CIGZSNDSYS_H
#define SC4_CIGZSNDSYS_H
// cIGZSndSys: 51 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZSnd3DListener;
class cIGZSnd3DListenerEx;
class cIGZSndEventHandler;
class cIGZSndEventStd;
class cIGZSndInstanceCache;
class cIGZSndPropertyCache;
class cIGZSndRenderer;
class cIGZSndUpdateTarget;
class cIGZString;
class cIGZUnknown;
struct SndCallbackInterval;

class cIGZSndSys : public cIGZUnknown
{
public:
	typedef bool(*EnumerateTargetsCallback)(cIGZSndUpdateTarget *, uint32_t, void *);

	virtual cIGZSnd3DListener *AsIGZSnd3DListener() = 0;   // slot 3
	virtual cIGZSnd3DListenerEx *AsIGZSnd3DListenerEx() = 0;
	virtual bool DoEvent(cIGZSndEventStd *pEvent) = 0;   // slot 8
	virtual bool DoEvent(uint32_t unknown1, uint32_t unknown2, uint32_t unknown3, uint32_t unknown4, uint32_t unknown5) = 0;   // slot 7
	virtual bool DoEvent(uint32_t unknown1, cIGZUnknown *unknown2, uint32_t unknown3, uint32_t unknown4, uint32_t unknown5, uint32_t unknown6) = 0;   // slot 6
	virtual bool DoEvent(uint32_t unknown1, cIGZString *unknown2, uint32_t unknown3, uint32_t unknown4, uint32_t unknown5, uint32_t unknown6) = 0;   // slot 5
	virtual bool PostEvent(cIGZSndEventStd *pEvent) = 0;   // slot 12
	virtual bool PostEvent(uint32_t unknown1, uint32_t unknown2, uint32_t unknown3, uint32_t unknown4, uint32_t unknown5) = 0;   // slot 11
	virtual bool PostEvent(uint32_t unknown1, cIGZUnknown *unknown2, uint32_t unknown3, uint32_t unknown4, uint32_t unknown5, uint32_t unknown6) = 0;   // slot 10
	virtual bool PostEvent(uint32_t unknown1, cIGZString *unknown2, uint32_t unknown3, uint32_t unknown4, uint32_t unknown5, uint32_t unknown6) = 0;   // slot 9
	virtual bool EventCreate(uint32_t riid, void **ppvObj) = 0;   // slot 14
	virtual bool EventCreate(uint32_t eventID, uint32_t riid, void **ppvObj, uint32_t data1, uint32_t data2, uint32_t data3, uint32_t data4) = 0;   // slot 13
	virtual bool RegisterEventHandler(cIGZSndEventHandler *pEventHandler) = 0;
	virtual bool UnregisterEventHandler(cIGZSndEventHandler *pEventHandler) = 0;
	virtual bool Update(uint32_t unknown1) = 0;
	virtual bool GetInitFlag() const = 0;
	virtual void SetDataDirectory(const cIGZString &path) = 0;
	virtual cIGZString *DataDirectory() = 0;   // slot 20
	virtual bool GetEnabledFlag() const = 0;
	virtual void SetEnabledFlag(bool enabled) = 0;
	virtual bool SetExtensionDefaultDataSourceClassId(cIGZString *unknown1, uint32_t unknown2) = 0;
	virtual bool GetExtensionDefaultDataSourceClassId(cIGZString *unknown1, uint32_t &unknown2) = 0;
	virtual uint32_t GetNumExtensionDefaultDataSourceClassIdMappings() = 0;
	virtual bool GetExtensionDefaultDataSourceClassIdMappingClassId(uint32_t unknown1, uint32_t &unknown2) = 0;
	virtual bool GetExtensionDefaultDataSourceClassIdMappingExtension(uint32_t unknown1, cIGZString &unknown2) = 0;
	virtual int32_t GetMasterVolume() = 0;
	virtual bool SetMasterVolume(int32_t masterVolume) = 0;
	virtual bool RegisterTarget(cIGZSndUpdateTarget *unknown1, SndCallbackInterval *unknown2) = 0;   // slot 30
	virtual bool UnregisterTarget(cIGZSndUpdateTarget *unknown1) = 0;
	virtual bool EnumerateTargets(EnumerateTargetsCallback pCallback, uint32_t unknown2, void *pContext) = 0;
	virtual bool EnableUpdates() = 0;
	virtual bool DisableUpdates() = 0;
	virtual bool RegisterRenderer(cIGZSndRenderer *pRenderer) = 0;
	virtual bool UnregisterRenderer(cIGZSndRenderer *pRenderer) = 0;
	virtual bool IsRegisteredRenderer(cIGZSndRenderer *pRenderer) = 0;
	virtual uint32_t NumRenderers() = 0;
	virtual bool FindPlayingGZSnd(uint32_t unknown1, uint32_t riid, void **ppvObj) = 0;
	virtual bool IsSndPlaying(uint32_t unknown1) = 0;   // slot 40
	virtual void *GetCriticalSection() = 0;
	virtual bool GetSndPropertyCache(cIGZSndPropertyCache **ppCache) = 0;   // slot 43
	virtual cIGZSndPropertyCache *GetSndPropertyCache() = 0;   // slot 42
	virtual bool GetSndInstanceCache(cIGZSndInstanceCache **ppCache) = 0;   // slot 45
	virtual cIGZSndInstanceCache *GetSndInstanceCache() = 0;   // slot 44
	virtual bool AddToMainlineReleaseList(cIGZUnknown *unknown1) = 0;
	virtual void Panic() = 0;
	virtual void SetTestMode(bool enabled) = 0;
	virtual bool GetTestMode() = 0;
	virtual uint32_t GetSoundSystemThreadId() = 0;   // slot 50
};

#endif
