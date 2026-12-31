#include <string>
#include <vector>
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"
#include "cRZFile.h"
#include "cISC4App.h"

extern cISC4App *gSC4App_0043B860;            // 0x00B43C94
extern cRZString gMySimsFileName_0043B860;    // 0x00B20E6C: "MySims.dat"

struct cMySimTemplate_0043B860
{
	uint32_t mID;
	cRZString mBitmapName;
	cRZString mName;
	bool mIsMale;
	uint8_t mAstrologicalSign;
	cMySimTemplate_0043B860();                              // 0x008B5E70
	cMySimTemplate_0043B860(const cMySimTemplate_0043B860 &other);   // 0x0043B100
};

class cSC4MySimPool_0043B860
{
public:
	void LoadImportedMySims();
private:
	char pad_0x00[0x0C];
	std::vector<cMySimTemplate_0043B860> mImportedMySims;   // +0x0C
};

#pragma code_seg(".text$0043B860")
void cSC4MySimPool_0043B860::LoadImportedMySims()
{
	cRZString directory;
	cRZString path;
	cMySimTemplate_0043B860 mySim;
	gSC4App_0043B860->GetMySimDirectory(directory);
	path = directory + gMySimsFileName_0043B860;
	cRZFile *file = new cRZFile(path);
	file->AddRef();
	if (!file->Open(1, 2, 1))
	{
		file->Release();
		return;
	}
	uint32_t magic;
	if (!file->Read(&magic, sizeof(magic)) || magic != 0x4A32E4AA)
	{
		file->Close();
		file->Release();
		return;
	}
	mySim.mID = 0;
	uint8_t length;
	char text[256];
	while (file->Read(&length, 1))
	{
		if (!file->Read(text, length))
			break;
		mySim.mName.FromChar(text, length);
		uint8_t value;
		if (!file->Read(&value, 1))
			break;
		mySim.mIsMale = value != 0;
		if (!file->Read(&value, 1))
			break;
		mySim.mAstrologicalSign = value;
		if (!file->Read(&length, 1))
			break;
		if (!file->Read(text, length))
			break;
		mySim.mBitmapName.FromChar(text, length);
		mySim.mBitmapName.Append(".bmp", 4);
		mImportedMySims.push_back(mySim);
	}
	file->Close();
	file->Release();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
