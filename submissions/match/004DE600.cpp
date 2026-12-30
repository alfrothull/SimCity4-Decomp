class cSC4Preferences
{
public:
	char pad_0x000[0x4ed];
	bool field_0x4ed;
};
extern cSC4Preferences *gPreferences;   // 0x00B43CD8

class cISC4App
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual bool SavePreferences();   // +0x44
};
extern cISC4App *gApp;   // 0x00B43C94

// The class with the vtable 0x00A92EC0; its name is not known.
class cClass_00A92EC0
{
public:
	void vfn_0x24(bool on);
};

#pragma code_seg(".text$004DE600")
// Slot 9 of the vtable: sets one of the game preferences and saves them.
void cClass_00A92EC0::vfn_0x24(bool on)
{
	cSC4Preferences *preferences = gPreferences;
	// codegen-only: the pointer in a local and the flag stored in both arms; known only from the bytes
	if (on)
		preferences->field_0x4ed = true;
	else
		preferences->field_0x4ed = false;
	gApp->SavePreferences();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
