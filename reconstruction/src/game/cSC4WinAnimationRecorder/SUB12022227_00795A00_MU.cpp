#include <string>
#include "cRZString.h"
#include "cIGZWinBtn.h"
class cRZIniFile_00795A00
{
public:
	cRZIniFile_00795A00(const cRZString &path);
	virtual ~cRZIniFile_00795A00();
	bool SetString(const cRZString &section, const cRZString &key, const cRZString &value);
	bool SetInt(const cRZString &section, const cRZString &key, int value);
private:
	char data[0x38];
};
#define V1 virtual void VP(vslot,__COUNTER__)();
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct cIGZWinText { V4 V4 V4 V1 virtual int GetValue(); };          // +0x34
struct cIGZWinX_00795A00 { V64 V4 V4 V1 virtual const cIGZString *GetCaption(); };  // +0x124
struct cIGZWinField_00795A00 { V4 V1 virtual cIGZWinX_00795A00 *GetWin(); };           // +0x14
struct cSC4WinAnimationRecorder_00795A00 {
	char pad_u1[0xe0]; cIGZWinField_00795A00 *name; char pad_0xe4[0xf8 - 0xe4]; cIGZWinField_00795A00 *rate; char pad_0xfc[0x110 - 0xfc];
	cIGZWinField_00795A00 *time; char pad_0x114[0x134 - 0x114]; cIGZWinBtn *deleteBitmaps; char pad_0x138[4]; cIGZWinText *outputType;
	char pad_0x140[0x150 - 0x140]; cRZString iniPath; char pad_0x164[0x178 - 0x164]; cRZString outputDir; char pad_0x18c[0x1a8 - 0x18c];
	cRZString gxDir; char pad_0x1bc[0x1c0 - 0x1bc]; int run;
	bool SaveSettings();
};
#pragma code_seg(".text$00795A00")
bool cSC4WinAnimationRecorder_00795A00::SaveSettings()
{
	cRZIniFile_00795A00 ini_00795A00(iniPath);
	cRZString section("Animation Recorder");
	cRZString key;
	cRZString value;
	if (name) {
		key = "Name";
		static_cast<cIGZString &>(value) = *name->GetWin()->GetCaption();
		ini_00795A00.SetString(section, key, value);
	}
	if (rate) {
		key = "Rate";
		static_cast<cIGZString &>(value) = *rate->GetWin()->GetCaption();
		ini_00795A00.SetString(section, key, value);
	}
	if (time) {
		key = "Time";
		static_cast<cIGZString &>(value) = *time->GetWin()->GetCaption();
		ini_00795A00.SetString(section, key, value);
	}
	if (deleteBitmaps) {
		key = "Delete bitmaps when finished";
		ini_00795A00.SetInt(section, key, deleteBitmaps->IsChecked() ? 1 : 0);
	}
	key = "Run";
	ini_00795A00.SetInt(section, key, run);
	key = "Output Directory";
	ini_00795A00.SetString(section, key, outputDir);
	key = "GX Directory";
	ini_00795A00.SetString(section, key, gxDir);
	if (outputType) {
		key = "Output Type";
		ini_00795A00.SetInt(section, key, outputType->GetValue());
	}
	return true;
}
#pragma code_seg()
// submitted: exp-h; model claude-opus-5-5
