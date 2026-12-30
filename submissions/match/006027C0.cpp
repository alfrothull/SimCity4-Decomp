// cSLBuffer::Load: loads the image from its file or from the resource manager. An image
// from the resource manager is converted when it does not have the wanted color type.
#include "gzcom.h"
#include "cRZRect.h"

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

class cRZString
{
public:
	virtual ~cRZString();
	char *begin, *end;                              // +0x04
	char *endOfStorage;
	int field_0x10;
};

struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
};

enum { kColorType16Bit = 3 };                       // any type with 16 bits per pixel (4 is 5-5-5, 6 is 1-5-5-5, see 0x0090BA37)

// IID 0x06F1568E
class cIGZImageResource : public cIGZUnknown
{
public:
	virtual cIGZBuffer *GetImage();                 // +0x0c, the caller releases it
};

class cIGZPersistResourceManager : public cIGZUnknown
{
public:
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t iid, cIGZImageResource **resource, int32_t colorType, void *context);          // +0x0c
	virtual bool GetPrivateResource(const cGZPersistResourceKey &key, uint32_t iid, cIGZImageResource **resource, int32_t colorType, void *context);   // +0x10
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual bool TestForKey(const cGZPersistResourceKey &key);   // +0x38
};

class cImageLoader
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void Load(const cRZString &fileName, cRZAutoRefCount<cIGZBuffer> &image, int32_t colorType);   // +0x10
};

class cIGZCOM : public cIGZUnknown
{
public:
	virtual bool GetClassObject(uint32_t classID, uint32_t iid, void **object);   // +0x0c
};

struct cDisplaySettings
{
	char pad_0x000[0x43c];
	bool useAlternateImages;                        // +0x43c
};
struct cGameContext
{
	char pad_0x00[0xc];
	cDisplaySettings *settings;                     // +0x0c
};

extern cImageLoader *gImageLoader;                                  // 0x00B43CD0
extern cIGZPersistResourceManager *gResourceManager;                // 0x00B43CA8
extern cGameContext *gGameContext;                                  // 0x00B43CC4
cIGZCOM *RZGetCOM();                                                // 0x0090DDF1
void SwapBuffers(cRZAutoRefCount<cIGZBuffer> &a, cRZAutoRefCount<cIGZBuffer> &b);   // 0x00602730

class cSLBuffer
{
public:
	virtual ~cSLBuffer();
	bool Load();

private:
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
		if (mFileName.begin != mFileName.end)
		{
			cRZAutoRefCount<cIGZBuffer> image;
			gImageLoader->Load(mFileName, image, mColorType);
			mImage = image;
		}
		else
		{
			cGZPersistResourceKey key;
			key.type = mKey.type;
			key.group = mKey.group;
			key.instance = mKey.instance;
			cIGZPersistResourceManager *manager = gResourceManager;
			if (!key.type)
				key.type = 0x856ddbac;
			if (gGameContext->settings->useAlternateImages)
			{
				key.group = 1;
				if (!manager->TestForKey(key))
					key.group = mKey.group;
			}
			cIGZImageResource *resource = 0;
			if (mIsPrivate)
			{
				if (manager->GetPrivateResource(key, 0x6f1568e, &resource, mColorType, 0))
				{
					cIGZBuffer *image = resource->GetImage();
					mImage = image;
					image->Release();
				}
			}
			else if (manager->GetResource(key, 0x6f1568e, &resource, mColorType, 0))
			{
				cIGZBuffer *image = resource->GetImage();
				mImage = image;
				image->Release();
			}
			if (mImage && mColorType != 1)
			{
				cGZBufferColorType colorType(kColorType16Bit, 16);
				mImage->GetColorType(colorType);
				int32_t wanted = mColorType;
				// For a wanted type 3 only the bits per pixel count. The original then compares the wanted type with itself
				// (cmp eax, eax at 0x0060293D), which always skips the conversion; a 16-bit image of another type stays as it is.
				if ((wanted == kColorType16Bit && colorType.bitsPerPixel != 16) || ((wanted != kColorType16Bit || wanted != mColorType) && wanted != colorType.type))
				{
					cRZAutoRefCount<cIGZBuffer> converted;
					if (RZGetCOM()->GetClassObject(0xc470d325, 0x20732180, converted.AsPPVoid()))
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
					SwapBuffers(converted, mImage);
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
