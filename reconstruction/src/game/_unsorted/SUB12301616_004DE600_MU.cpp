#include "cISC4App.h"
class cSC4Preferences_004DE600
{
public:
	char pad_0x000[0x4ed];
	bool field_0x4ed;
};
extern cSC4Preferences_004DE600 *gPreferences_004DE600;   // 0x00B43CD8

extern cISC4App *gApp_004DE600;   // 0x00B43C94

// The class with the vtable 0x00A92EC0; its name is not known.
class cClass_00A92EC0_004DE600
{
public:
	void vfn_0x24(bool on);
};

#pragma code_seg(".text$004DE600")
// Slot 9 of the vtable: sets one of the game preferences and saves them.
void cClass_00A92EC0_004DE600::vfn_0x24(bool on)
{
	cSC4Preferences_004DE600 *preferences = gPreferences_004DE600;
	// codegen-only: the pointer in a local and the flag stored in both arms; known only from the bytes
	if (on)
		preferences->field_0x4ed = true;
	else
		preferences->field_0x4ed = false;
	gApp_004DE600->SavePreferences();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
