// cSLBuffer::Load: loads the image from its file or from the resource manager. An image
// from the resource manager is converted when it does not have the wanted color type.
#include "gzcom.h"
#include "cRZRect.h"
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cIGZCOM.h"
#include "cIGZPersistResourceManager.h"

struct cGZBufferColorType
{
	cGZBufferColorType(int32_t type);               // 0x0044A490
	cGZBufferColorType(int32_t aType, uint32_t aBitsPerPixel) : type(aType), bitsPerPixel(aBitsPerPixel) {}
	cGZBufferColorType(const cGZBufferColorType &other) : type(other.type), bitsPerPixel(other.bitsPerPixel) {}

	int32_t type;
	uint32_t bitsPerPixel;
};

// Same slots as in cIGZBuffer.h, which has no color type constructor from two values.
class cIGZBuffer : public cIGZUnknown
{
public:
	virtual bool Init(int32_t width, int32_t height, cGZBufferColorType colorType);   // +0x0c
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual bool Lock(uint32_t flags);              // +0x18
	virtual bool Unlock(uint32_t flags);            // +0x1c
	virtual void vfn_0x20();
	virtual int32_t Width() const;                  // +0x24
	virtual int32_t Height() const;                 // +0x28
	virtual void vfn_0x2c();
	virtual cRZRect *GetBufferArea() const;         // +0x30
	virtual void vfn_0x34();
	virtual void GetColorType(cGZBufferColorType &colorType) const;   // +0x38
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
	virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
	virtual void SetTransparency(uint32_t color);   // +0x5c
	virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual bool GetTransparentColor(uint32_t &color) const;          // +0x68
	virtual void RemoveTransparency();              // +0x6c
	virtual void vfn_0x70();
	virtual bool Blt(cIGZBuffer *source, const cRZRect &sourceArea, const cRZRect &targetArea, const cRZRect *clip);   // +0x74
};

// Smart pointer for a GZCOM interface.
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCount &operator=(T *object);          // 0x005447B0
	cRZAutoRefCount &operator=(const cRZAutoRefCount &other)
	{
		if (&other != this)
		{
			T *object = other.p;
			T *old = p;
			if (object != old)
			{
				if (object)
					object->AddRef();
				p = object;
				if (old)
					old->Release();
			}
		}
		return *this;
	}
	// codegen-only: __forceinline, plain inline leaves calls; the original expands it
	__forceinline void Clear()
	{
		if (p)
		{
			T *old = p;
			p = 0;
			old->Release();
		}
	}
	void **AsPPVoid();                              // 0x004F20A0
	T *operator->() const { return p; }
	operator T *() const { return p; }

private:
	T *p;
};

enum { kColorType16Bit = 3 };                       // any type with 16 bits per pixel (4 is 5-5-5, 6 is 1-5-5-5, see 0x0090BA37)

static const uint32_t GZIID_cIGZBuffer = 0x20732180;
static const uint32_t GZIID_cIGZPersistBufferResource = 0x06F1568E;
static const uint32_t GZCLSID_cGZBuffer = 0xC470D325;

// interface and method name from the class tables; cGZSCImageConv answers the same ID with an interface that has GetBuffer in this slot
class cIGZPersistBufferResource_006027C0 : public cIGZUnknown
{
public:
	virtual cIGZBuffer *GetBuffer() const;          // +0x0c, the caller releases it
};

class cImageLoader_006027C0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void Load(const cRZString &fileName, cRZAutoRefCount<cIGZBuffer> &image, int32_t colorType);   // +0x10
};

struct cDisplaySettings_006027C0
{
	char pad_0x000[0x43c];
	bool useAlternateImages;                        // +0x43c
};
struct cGameContext_006027C0
{
	char pad_0x00[0xc];
	cDisplaySettings_006027C0 *settings;                     // +0x0c
};

extern cImageLoader_006027C0 *gImageLoader_006027C0;                                  // 0x00B43CD0
extern cIGZPersistResourceManager *gResourceManager_006027C0;                // 0x00B43CA8
extern cGameContext_006027C0 *gGameContext_006027C0;                                  // 0x00B43CC4
cIGZCOM *RZGetCOM_006027C0();                                                // 0x0090DDF1
void SwapBuffers_006027C0(cRZAutoRefCount<cIGZBuffer> &a, cRZAutoRefCount<cIGZBuffer> &b);   // 0x00602730

class cSLBuffer
{
public:
	virtual ~cSLBuffer();
	bool Load();

private:
	// (our helper and name: the same code stands in both branches of Load)
	void ReadImage(cIGZPersistBufferResource_006027C0 *resource)
	{
		cIGZBuffer *image = resource->GetBuffer();
		mImage = image;
		image->Release();
	}

	cRZAutoRefCount<cIGZBuffer> mImage;             // +0x04
	cGZPersistResourceKey mKey;                     // +0x08
	cRZString mFileName;                            // +0x14
	int32_t mColorType;                             // +0x28
	bool mIsPrivate;                                // +0x2c
};

#pragma code_seg(".text$006027C0")
bool cSLBuffer::Load()
{
	if (!mImage || mIsPrivate)
	{
		if (!mFileName.empty())
		{
			cRZAutoRefCount<cIGZBuffer> image;
			gImageLoader_006027C0->Load(mFileName, image, mColorType);
			mImage = image;
		}
		else
		{
			cGZPersistResourceKey key;
			key.type = mKey.type;
			key.group = mKey.group;
			key.instance = mKey.instance;
			cIGZPersistResourceManager *manager = gResourceManager_006027C0;
			if (!key.type)
				key.type = 0x856ddbac;
			if (gGameContext_006027C0->settings->useAlternateImages)
			{
				key.group = 1;
				if (!manager->TestForKey(key))
					key.group = mKey.group;
			}
			cIGZPersistBufferResource_006027C0 *resource = 0;
			if (mIsPrivate)
			{
				if (manager->GetPrivateResource(key, GZIID_cIGZPersistBufferResource, reinterpret_cast<void **>(&resource), mColorType, 0))
				{
					ReadImage(resource);
				}
			}
			else if (manager->GetResource(key, GZIID_cIGZPersistBufferResource, reinterpret_cast<void **>(&resource), mColorType, 0))
			{
				ReadImage(resource);
			}
			if (mImage && mColorType != 1)
			{
				cGZBufferColorType colorType(kColorType16Bit, 16);
				mImage->GetColorType(colorType);
				// For a wanted type 3 only the bits per pixel count: a 16-bit image of another type stays as it is.
				// (cl keeps a compare of the wanted type with itself, cmp eax, eax at 0x0060293D)
				if ((mColorType == kColorType16Bit && colorType.bitsPerPixel != 16) || (mColorType != kColorType16Bit && mColorType != colorType.type))
				{
					cRZAutoRefCount<cIGZBuffer> converted;
					if (RZGetCOM_006027C0()->GetClassObject(GZCLSID_cGZBuffer, GZIID_cIGZBuffer, converted.AsPPVoid()))
					{
						if (converted->Init(mImage->Width(), mImage->Height(), cGZBufferColorType(mColorType)))
						{
							uint32_t transparentColor;
							bool hasTransparency = mImage->GetTransparentColor(transparentColor);
							if (hasTransparency)
								mImage->RemoveTransparency();
							if (converted->Lock(0x8010))
							{
								converted->Blt(mImage, *mImage->GetBufferArea(), *converted->GetBufferArea(), 0);
								converted->Unlock(0x8010);
							}
							else
								converted.Clear();
							if (hasTransparency)
								mImage->SetTransparency(transparentColor);
						}
						else
							converted.Clear();
					}
					SwapBuffers_006027C0(converted, mImage);
				}
			}
			if (resource)
				resource->Release();
		}
	}
	return mImage != 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
