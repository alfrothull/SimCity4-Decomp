// flags: /O2 /G6
class cRZString;
class cISCPropertyHolder_00603270;

class cIGZUnknown
{
public:
	virtual bool QueryInterface(unsigned long iid, void **object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
};

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : object(0) {}
	~cRZAutoRefCount() { if (object) object->Release(); }
	T *operator->() const { return object; }
	void **AsPPVoid() { return reinterpret_cast<void **>(&object); }
private:
	T *object;
};

struct cGZPersistResourceKey
{
	cGZPersistResourceKey() {}
	cGZPersistResourceKey(unsigned long type, unsigned long group, unsigned long instance) : type(type), group(group), instance(instance) {}
	unsigned long type;
	unsigned long group;
	unsigned long instance;
};

class cIGZPersistResourceManager_00603270 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00603270() = 0;
	virtual bool GetPrivateResource(const cGZPersistResourceKey &key, unsigned long iid, void **object, unsigned long flags, void *context) = 0;
};
extern cIGZPersistResourceManager_00603270 *gpResourceManager_00603270;   // 0x00B43CA8

class cISCResExemplar_00603270 : public cIGZUnknown   // interface 0xA52160F5
{
public:
	virtual void vfn_0x0c_00603270() = 0;
	virtual void vfn_0x10_00603270() = 0;
	virtual void vfn_0x14_00603270() = 0;
	virtual void vfn_0x18_00603270() = 0;
	virtual cISCPropertyHolder_00603270 *AsISCPropertyHolder() = 0;
};

bool GetLocalizedString_00603270(cRZString &text, cISCPropertyHolder_00603270 *properties, unsigned long property, bool flag);   // 0x00603220

#pragma code_seg(".text$00603270")
bool GetLocalizedString_00603270(cRZString &text, unsigned long group, unsigned long instance, unsigned long property, bool flag)
{
	cIGZPersistResourceManager_00603270 *manager = gpResourceManager_00603270;
	cGZPersistResourceKey key(0x6534284a, group, instance);
	cRZAutoRefCount<cISCResExemplar_00603270> exemplar;
	if (manager->GetPrivateResource(key, 0xa52160f5, exemplar.AsPPVoid(), 0, 0))
		return GetLocalizedString_00603270(text, exemplar->AsISCPropertyHolder(), property, flag);
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
