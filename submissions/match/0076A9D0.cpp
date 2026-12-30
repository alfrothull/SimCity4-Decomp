#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

class cIGZWin;
class cIGZWinTextEdit
{
public:
	V1 V1
	virtual void Release();                                                 // +0x08
	V1 V1
	virtual cIGZWin *AsIGZWin();                                            // +0x14
};
class cIGZWin
{
public:
	V16 V16 V4 V1
	virtual bool GetChildAsRecursive(unsigned int id, unsigned int iid, void **child);            // +0x94
};
class cIGZWinMgr
{
public:
	V16 V16 V4 V1
	virtual void GZSetFocus(cIGZWin *window);                               // +0x94
};
class cIGZWinDialog
{
public:
	V1 V1 V1
	virtual cIGZWin *AsIGZWin();                                            // +0x0c
};
struct cGZWinMessage
{
	unsigned int type;
	char key;
};
cIGZWinMgr *RZGetWindowManager_00913C46();

class cSC4EstablishCityWinProc
{
public:
	bool DoWinProcMessage(cIGZWin *window, cGZWinMessage *message);

private:
	bool ValidateCityAndMayorNames_0076A530();
	bool DoCommand_0076A700(cGZWinMessage *message);
	bool DoKeyDown_0076A880(int key);

	char pad_0x00[0x1c];
	cIGZWinDialog *mDialog;                                                 // +0x1c
};

// Message handler of the dialog that asks for the city's and the mayor's name.
#pragma code_seg(".text$0076A9D0")
bool cSC4EstablishCityWinProc::DoWinProcMessage(cIGZWin *window, cGZWinMessage *message)
{
	if (window == mDialog->AsIGZWin())
	{
		switch (message->type)
		{
		// codegen-only: two separate cases at the start of the switch; known only from the bytes
		case 0xa2bf8ad5:
			return true;
		case 0xa2bf8ad6:
			return true;
		case 0x11:
		{
			// The window got the focus: pass it on to the edit field of the city's name.
			cIGZWinTextEdit *cityName;
			if (mDialog->AsIGZWin()->GetChildAsRecursive(0xaa4149bf, 0x231a1c57, reinterpret_cast<void **>(&cityName)))
			{
				RZGetWindowManager_00913C46()->GZSetFocus(cityName->AsIGZWin());
				cityName->Release();
			}
			return true;
		}
		case 3:
			return DoCommand_0076A700(message);
		case 4:
			return DoKeyDown_0076A880(message->key);
		case 0x9b1552d8:
			ValidateCityAndMayorNames_0076A530();
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
