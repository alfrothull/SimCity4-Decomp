#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <list>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZFile.h"
#include "cIGZCOM.h"
#include "cISC4App.h"
typedef void *HANDLE;

#include "cRZAutoRefCount.h"

struct cGZBufferColorType_0043BC40
{
	int colorType;
	int bitsPerPixel;
};

struct cFaceRect_0043BC40
{
	int left;
	int top;
	int right;
	int bottom;
	cFaceRect_0043BC40(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};

class cIGZBuffer
{
public:
	virtual bool QueryInterface(unsigned int id, void **out) = 0;
	virtual unsigned int AddRef() = 0;
	virtual unsigned int Release() = 0;
	virtual bool Init(int width, int height, cGZBufferColorType_0043BC40 format) = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual unsigned int Width() = 0;
	virtual unsigned int Height() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual cGZBufferColorType_0043BC40 GetColorType() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual unsigned int GetPixel(unsigned int x, unsigned int y) = 0;
	virtual void SetPixel(unsigned int x, unsigned int y, unsigned int color) = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void Blt(cIGZBuffer *source, const cFaceRect_0043BC40 *sourceRect, const cFaceRect_0043BC40 *targetRect, int flags) = 0;
	virtual unsigned int ConvertRGBValueToNative(unsigned char red, unsigned char green, unsigned char blue) = 0;
	virtual void ConvertNativeValueToRGB(unsigned int color, unsigned char *red, unsigned char *green, unsigned char *blue) = 0;
};

class cIGZGraphicsImageService_0043BC40
{
public:
	virtual bool QueryInterface(unsigned int id, void **out) = 0;
	virtual unsigned int AddRef() = 0;
	virtual unsigned int Release() = 0;
	virtual void vfn_0x0c() = 0;
	virtual bool ReadImage(const cIGZString &path, cIGZBuffer **image, int imageType) = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual bool WriteImage(const cIGZString &path, cIGZBuffer *image, const cFaceRect_0043BC40 *area, int quality) = 0;
};

class cIGZGraphicSystem
{
public:
	virtual bool QueryInterface(unsigned int id, void **out) = 0;
	virtual unsigned int AddRef() = 0;
	virtual unsigned int Release() = 0;
	virtual bool CreateBuffer(cIGZBuffer **out) = 0;
};

extern cIGZGraphicSystem *DAT_00b43c9c_0043BC40;

extern "C" int abs(int);
#pragma intrinsic(abs)

// Cuts a 36 x 41 face out of a picture and marks the pixels around its corners with the transparent colour.
// Fails for a blank picture: no pixel differs from the first one by more than 10 in a channel.
// static noinline: the binary passes the service in edi and the source path in edx (only caller: 0x0043BC40)
#pragma code_seg(".text$0043ABE0")
static __declspec(noinline) bool ConvertFacePicture_0043BC40(cIGZGraphicsImageService_0043BC40 *service, const cIGZString &sourcePath, const cIGZString &targetPath)
{
	cFaceRect_0043BC40 sourceRect(5, 2, 41, 43);
	cFaceRect_0043BC40 targetRect(0, 0, 36, 41);

	cRZAutoRefCount<cIGZBuffer> picture;
	service->ReadImage(sourcePath, &picture.p, 9);
	cRZAutoRefCount<cIGZBuffer> image;
	DAT_00b43c9c_0043BC40->CreateBuffer(&image.p);

	if (picture && image)
	{
		int height = targetRect.bottom - targetRect.top;
		int width = targetRect.right - targetRect.left;
		if (image->Init(width, height, picture->GetColorType()))
		{
			bool isBlank = true;
			unsigned char firstRed, firstGreen, firstBlue;
			unsigned int firstColor = picture->GetPixel(0, 0);
			picture->ConvertNativeValueToRGB(firstColor, &firstRed, &firstGreen, &firstBlue);
			for (unsigned int x = 0; x < picture->Width(); ++x)
			{
				unsigned int y;
				for (y = 0; y < picture->Height(); ++y)
				{
					unsigned char red, green, blue;
					unsigned int color = picture->GetPixel(x, y);
					picture->ConvertNativeValueToRGB(color, &red, &green, &blue);
					if (abs(red - firstRed) > 10 || abs(green - firstGreen) > 10 || abs(blue - firstBlue) > 10)
					{
						isBlank = false;
						break;
					}
				}
				if (y < picture->Height())
					break;
			}
			if (isBlank)
				return false;

			image->Blt(picture, &sourceRect, &targetRect, 0);
			unsigned int transparent = image->ConvertRGBValueToNative(255, 0, 255);
			image->SetPixel(0, 0, transparent);
			image->SetPixel(1, 0, transparent);
			image->SetPixel(0, 1, transparent);
			image->SetPixel(34, 0, transparent);
			image->SetPixel(35, 0, transparent);
			image->SetPixel(35, 1, transparent);
			image->SetPixel(0, 39, transparent);
			image->SetPixel(0, 40, transparent);
			image->SetPixel(1, 40, transparent);
			image->SetPixel(35, 39, transparent);
			image->SetPixel(35, 40, transparent);
			image->SetPixel(34, 40, transparent);
			return service->WriteImage(targetPath, image, &targetRect, 100);
		}
	}
	return false;
}
#pragma code_seg()

// Copies a file without its last four bytes; every stored byte is xor-ed with the stored byte before it.
// static noinline: the binary passes the source path in eax (only caller: 0x0043BC40)
#pragma code_seg(".text$0043AA30")
static __declspec(noinline) bool DecodeFile_0043BC40(const cIGZString &sourcePath, const cIGZString &targetPath)
{
	cRZFile source(sourcePath);
	cRZFile target(targetPath);
	if (!source.Open(1, 2, 1))
		return false;

	uint32_t size = source.Length() - 4;
	uint8_t *data = new uint8_t[size];
	bool result = source.Read(data, size);
	source.Close();
	if (!result)
	{
		delete[] data;
		return false;
	}

	uint8_t key = 0xbf;
	for (uint32_t i = 0; i < size; ++i)
	{
		uint8_t stored = data[i];
		data[i] = stored ^ key;
		key = stored;
	}

	if (target.Open(2, 1, 1))
	{
		result = target.Write(data, size);
		target.Close();
	}
	else
		result = false;
	delete[] data;
	return result;
}
#pragma code_seg()


extern cISC4App *gSC4App_0043BC40;            // 0x00B43C94
extern cRZString gMySimsFileName_0043BC40;    // 0x00B20E6C: "MySims.dat"
extern const uint32_t DAT_00a85aa0_0043BC40;  // 0x4A32E4AA, the first four bytes of the file

cIGZCOM *GZCOM();   // 0x0090DDF1

void RZConvertFromSystemEncoding_0043BC40(cRZString *src, int32_t length, cRZString *dest);   // 0x00911466

class cSLString_0043BC40 : public cRZString
{
public:
	cSLString_0043BC40(uint32_t group, uint32_t instance, bool load);   // 0x00603580
private:
	uint32_t mType, mGroup, mInstance;
};

class cRZDirectory_0043BC40
{
public:
	cRZDirectory_0043BC40(const cRZString &path, bool readDirEntriesImmediately, bool includeCurrentDotDir, bool includeParentDotDir);   // 0x0091BD31
	~cRZDirectory_0043BC40();   // 0x0091B2F7

	bool ChangeDirectory(const cRZString &path, bool readDirEntriesImmediately);               // 0x0091BCAD
	void SetNewDirectoryEntryFilter(const cRZString &filter, bool readDirEntriesImmediately);  // 0x0091BCD7
	bool ReadDirectoryFileEntriesIntoStringList(std::list<cRZString> &list);                   // 0x0091B9C7
	cRZString GetDirectoryPath() const { return path; }   // (expanded: copies the string at +0x08)

	static bool DoesDirectoryExist(const cRZString &path);   // 0x0091B6CA
	static bool MakeDirectoryTree(const cRZString &path);    // 0x0091B738

protected:
	void *dirEntries;            // +0x00 (std::list<cRZDirectoryEntry>)
	uint32_t entryCount;         // +0x04
	cRZString path;              // +0x08
	cRZString entryFilter;       // +0x1C
	bool includeCurrentDotDir;   // +0x30
	bool includeParentDotDir;    // +0x31
};

class cRZPathParts_0043BC40
{
public:
	cRZPathParts_0043BC40(const cRZString &path);   // 0x0091C2C5

	bool SetName(const cRZString &name, bool split);             // 0x0091C3DC
	bool SetExtension(const cRZString &extension, bool split);   // 0x0091C41B
	cRZString GetFullPath();                                     // 0x0091C507

protected:
	cRZString drive;       // +0x00
	cRZString directory;   // +0x14
	cRZString name;        // +0x28
	cRZString extension;   // +0x3C
	cRZString full;        // +0x50
};

class cRZIniFile_0043BC40
{
public:
	cRZIniFile_0043BC40(const cRZString &path);   // 0x0091CEE3
	virtual ~cRZIniFile_0043BC40();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();   // (called before the object is deleted)
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value);
	virtual bool ReadNumber(const cRZString &section, const cRZString &key, uint32_t &value);
private:
	char pad_0x04[0x3C - 4];
};

struct cMySimTemplate_0043BC40
{
	uint32_t mID;
	cRZString mBitmapName;
	cRZString mName;
	bool mIsMale;
	uint8_t mAstrologicalSign;
	cMySimTemplate_0043BC40(const cMySimTemplate_0043BC40 &other);   // 0x0043B100
};

uint8_t FUN_0043aff0_0043BC40(const cRZString &zodiac);   // (the number of a zodiac sign)

class cSC4MySimPool_0043BC40
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual ~cSC4MySimPool_0043BC40();
	virtual uint32_t RemoveRef();
	virtual uint32_t RefCount();
	virtual void GetMySimTemplates();
	virtual bool Import(uint32_t &count);
	virtual bool FindTheSimsInstallation();

private:
	// (ToChar is called through the vtable, so the original has a reference to the interface here)
	const cIGZString &GetTheSimsPath() const { return mTheSimsPath; }

	uint32_t mRefCount;                             // +0x04
	bool mImportedMySimsLoaded;                     // +0x08
	std::vector<cMySimTemplate_0043BC40> mImportedMySims;    // +0x0C
	cRZString mTheSimsPath;                         // +0x18
};

// (reads the families exported by The Sims as web pages: converts the face pictures and lists the sims in MySims.dat)
#pragma code_seg(".text$0043BC40")
bool cSC4MySimPool_0043BC40::Import(uint32_t &count)
{
	cRZString filePath;
	cIGZGraphicsImageService_0043BC40 *imageService = NULL;
	cSLString_0043BC40 maleText(0xEA231E96, 0x6A7630C6, true);
	count = 0;
	if (!FindTheSimsInstallation())
		return false;

	cRZString userDirectory;
	gSC4App_0043BC40->GetMySimDirectory(userDirectory);
	if (!cRZDirectory_0043BC40::DoesDirectoryExist(userDirectory))
		cRZDirectory_0043BC40::MakeDirectoryTree(userDirectory);
	cRZPathParts_0043BC40 bitmapPath(userDirectory);
	bitmapPath.SetExtension(".bmp", false);

	GZCOM()->GetClassObject(0xA2FFB5D3, 0x02FFBB60, (void **)&imageService);
	if (!imageService)
		return false;

	filePath = userDirectory + gMySimsFileName_0043BC40;
	cRZFile *file = new cRZFile(filePath);
	file->AddRef();
	if (!file->Open(2, 1, 1) || !file->Write(&DAT_00a85aa0_0043BC40, sizeof(DAT_00a85aa0_0043BC40)))
		return false;

	for (int userData = 1; userData <= 99; ++userData)
	{
		cRZString userDataPath;
		cRZString exportPath;
		std::list<cRZString> publishedFiles;
		cRZDirectory_0043BC40 exportDirectory(cRZString(), false, false, false);

		if (userData == 1)
			userDataPath.Sprintf("%s%sUserData", GetTheSimsPath().ToChar(), "\\");
		else
			userDataPath.Sprintf("%s%sUserData%d", GetTheSimsPath().ToChar(), "\\", userData);
		if (!cRZDirectory_0043BC40::DoesDirectoryExist(userDataPath))
			continue;

		exportPath = userDataPath + "\\" + "Export" + "\\";
		exportDirectory.ChangeDirectory(exportPath, true);
		exportDirectory.SetNewDirectoryEntryFilter("*.pub", true);
		exportDirectory.ReadDirectoryFileEntriesIntoStringList(publishedFiles);
		for (std::list<cRZString>::iterator it = publishedFiles.begin(); it != publishedFiles.end(); it++)
		{
			cRZString publishedPath;
			cRZString iniPath;
			cRZString description;
			uint32_t memberCount = 0;
			cRZString familyName;

			publishedPath = exportDirectory.GetDirectoryPath() + *it;
			iniPath = publishedPath.Left(publishedPath.length() - 4) + ".ini";
			if (!DecodeFile_0043BC40(publishedPath, iniPath))
				continue;

			cRZIniFile_0043BC40 *ini = new cRZIniFile_0043BC40(iniPath);
			if (!ini)
			{
				cRZFile::Remove(iniPath);
				continue;
			}
			if (!ini->ReadEntry("FamilyDescription", "WebPages", description))
			{
				ini->vfn_0x14();
				delete ini;
				continue;
			}
			RZConvertFromSystemEncoding_0043BC40(&description, -1, &description);
			if (description.EndsWith("/", 1))
				description.Resize(description.length() - 1);

			cRZString faceDirectory(userDataPath + "\\" + "Web Pages" + "\\" + description + "\\" + "FamilyGFX" + "\\");
			cRZPathParts_0043BC40 facePath(faceDirectory);
			facePath.SetExtension(".jpg", false);
			ini->ReadNumber("FamilyInfo", "sims_family_nummembers", memberCount);
			ini->ReadEntry("FamilyInfo", "sims_family_name", familyName);
			RZConvertFromSystemEncoding_0043BC40(&familyName, -1, &familyName);

			for (uint32_t member = 1; member <= memberCount; ++member)
			{
				cRZString key;
				cRZString name;
				cRZString gender;
				cRZString zodiac;
				cRZString faceName;
				cRZString bitmapName;
				uint32_t guid;

				key.Sprintf("sims_familymember%d_name", member);
				if (!ini->ReadEntry("FamilyInfo", key, name))
					continue;
				RZConvertFromSystemEncoding_0043BC40(&name, -1, &name);
				key.Sprintf("sims_familymember%d_gender", member);
				if (!ini->ReadEntry("FamilyInfo", key, gender))
					continue;
				RZConvertFromSystemEncoding_0043BC40(&gender, -1, &gender);
				key.Sprintf("sims_familymember%d_zodiac", member);
				if (!ini->ReadEntry("FamilyInfo", key, zodiac))
					continue;
				RZConvertFromSystemEncoding_0043BC40(&zodiac, -1, &zodiac);
				zodiac.MakeLower();
				key.Sprintf("sims_familymember%d_guid", member);
				if (!ini->ReadNumber("FamilyInfo", key, guid))
					continue;

				faceName.Sprintf("family%d_face", member);
				facePath.SetName(faceName, false);
				bitmapName.Sprintf("%s_%x", name.ToChar(), guid);
				bitmapPath.SetName(bitmapName, false);
				if (!ConvertFacePicture_0043BC40(imageService, facePath.GetFullPath(), bitmapPath.GetFullPath()))
					continue;

				name += " ";
				name += familyName;
				uint8_t length = name.length();
				file->Write(&length, 1);
				file->Write(name.ToChar(), length);
				uint8_t value = gender.IsEqual(&maleText, false);
				file->Write(&value, 1);
				value = FUN_0043aff0_0043BC40(zodiac);
				file->Write(&value, 1);
				length = bitmapName.length();
				file->Write(&length, 1);
				file->Write(bitmapName.ToChar(), length);
				++count;
			}
			ini->vfn_0x14();
			delete ini;
			cRZFile::Remove(iniPath);
		}
	}
	file->Close();
	file->Release();
	imageService->Release();
	if (count > 0)
	{
		if (mImportedMySimsLoaded)
		{
			mImportedMySims.clear();
			mImportedMySimsLoaded = false;
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
