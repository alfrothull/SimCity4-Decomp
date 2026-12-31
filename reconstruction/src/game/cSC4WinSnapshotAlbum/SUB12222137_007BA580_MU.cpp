// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZFile.h"

bool RZFileRemove_007BA580(const cRZString &path);         // 0x91A1A6
void RZSplitPath_007BA580(const char *path, char *drive, char *directory, char *name, char *extension);   // 0x917BCB
extern const char *gDescriptionExtension_00B0DBEC_007BA580;

class cISnapshotSource_007BA580
{
public:
	virtual void vfn_0x00_007BA580(); virtual void vfn_0x04_007BA580(); virtual void vfn_0x08_007BA580(); virtual void vfn_0x0C_007BA580();
	virtual void vfn_0x10_007BA580(); virtual void vfn_0x14_007BA580(); virtual void vfn_0x18_007BA580(); virtual void vfn_0x1C_007BA580();
	virtual void vfn_0x20_007BA580(); virtual void vfn_0x24_007BA580(); virtual void vfn_0x28_007BA580(); virtual void vfn_0x2C_007BA580();
	virtual void vfn_0x30_007BA580(); virtual void vfn_0x34_007BA580(); virtual void vfn_0x38_007BA580(); virtual void vfn_0x3C_007BA580();
	virtual void vfn_0x40_007BA580(); virtual void vfn_0x44_007BA580(); virtual void vfn_0x48_007BA580(); virtual void vfn_0x4C_007BA580();
	virtual void vfn_0x50_007BA580(); virtual void vfn_0x54_007BA580(); virtual void vfn_0x58_007BA580(); virtual void vfn_0x5C_007BA580();
	virtual void vfn_0x60_007BA580(); virtual void vfn_0x64_007BA580(); virtual void vfn_0x68_007BA580(); virtual void vfn_0x6C_007BA580();
	virtual void vfn_0x70_007BA580(); virtual void vfn_0x74_007BA580(); virtual void vfn_0x78_007BA580(); virtual void vfn_0x7C_007BA580();
	virtual void vfn_0x80_007BA580(); virtual void vfn_0x84_007BA580(); virtual void vfn_0x88_007BA580(); virtual void vfn_0x8C_007BA580();
	virtual void vfn_0x90_007BA580(); virtual void vfn_0x94_007BA580(); virtual void vfn_0x98_007BA580(); virtual void vfn_0x9C_007BA580();
	virtual void vfn_0xA0_007BA580(); virtual void vfn_0xA4_007BA580(); virtual void vfn_0xA8_007BA580(); virtual void vfn_0xAC_007BA580();
	virtual void vfn_0xB0_007BA580();
	virtual void GetSnapshotDescription(cRZString &description);   // +0xB4
};
bool operator!=(const cRZString &a, const cRZString &b);   // 0x454BB0

// cSC4WinSnapshotAlbum_007BA580::SaveDescriptionOfFile
class cSC4WinSnapshotAlbum_007BA580
{
public:
	bool SaveDescriptionOfFile();
	// codegen-only: the next two bodies are visible here because the original does not treat the path string as
	// escaped after the SaveDescription_007BA580() call (its destructor has no vptr store; plain declarations tested, 0.195).
	// Written after the asm at 0x7B9280 and 0x7BA300; not byte-verified in this file.
	void GetDescriptionPath_007BA580(const cRZString &path, cRZString &descriptionPath)
	{
		char drive[260], name[260], directory[260], extension[260];
		RZSplitPath_007BA580(path.c_str(), drive, directory, name, extension);
		static_cast<std::string &>(descriptionPath) = std::string(drive);
		descriptionPath.append(directory);
		descriptionPath.append(name);
		descriptionPath.append(gDescriptionExtension_00B0DBEC_007BA580);
	}
	bool SaveDescription_007BA580(const cRZString &path, const cRZString &description)
	{
		cRZString descriptionPath;
		GetDescriptionPath_007BA580(path, descriptionPath);
		if (description.size())
		{
			cRZFile file(descriptionPath);
			if (file.Open(2, 3, 1))
			{
				file.SetLength(0);
				file.SeekToPosition(0);
				file.Write(description.begin(), description.size());
				file.Close();
			}
			else
				return false;
		}
		else
			RZFileRemove_007BA580(descriptionPath);
		return true;
	}
private:
	char pad_0x00[0x30];
	cISnapshotSource_007BA580 *mSource;      // +0x30
	char pad_0x34[0x40 - 0x34];
	cRZString mDirectory;           // +0x40
	char pad_0x54[0x60 - 0x54];
	cRZString mSubDirectory;        // +0x60
	char pad_0x74[4];
	cRZString mFileName;            // +0x78
	char pad_0x8C[0xA0 - 0x8C];
	cRZString mDescription;         // +0xA0
};
#pragma code_seg(".text$007BA580")
bool cSC4WinSnapshotAlbum_007BA580::SaveDescriptionOfFile()
{
	if (mSource != 0 && !mFileName.empty())
	{
		cRZString description;
		cRZString path(mDirectory);
		path.append(mSubDirectory);
		path.append(mFileName);
		mSource->GetSnapshotDescription(description);
		if (description != mDescription)
		{
			mDescription = description;
			SaveDescription_007BA580(path, description);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
