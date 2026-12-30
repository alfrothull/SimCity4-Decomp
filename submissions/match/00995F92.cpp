// flags: o1
// cImeWin::SetCandidateListOpen: opens or closes the candidate list of the input method editor;
// false when the window has no input context or the editor refuses, true if there was nothing to change.
typedef unsigned int uint32_t;
typedef int BOOL;
typedef void *HWND;
typedef void *HIMC;

extern "C" {
HIMC __stdcall ImmGetContext(HWND window);
BOOL __stdcall ImmNotifyIME(HIMC context, uint32_t action, uint32_t index, uint32_t value);
BOOL __stdcall ImmReleaseContext(HWND window, HIMC context);
}

enum
{
	NI_OPENCANDIDATE = 0x10,
	NI_CLOSECANDIDATE = 0x11
};

class cImeWin
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual bool IsCandidateListOpen();             // +0x38
	bool SetCandidateListOpen(bool open);

private:
	char pad_0x04[0x98 - 0x04];
	HWND mWindow;                                   // +0x98
};

#pragma code_seg(".text$00995F92")
bool cImeWin::SetCandidateListOpen(bool open)
{
	if (open != IsCandidateListOpen())
	{
		BOOL result;
		HIMC context;
		if (open)
		{
			context = ImmGetContext(mWindow);
			if (context)
				result = ImmNotifyIME(context, NI_OPENCANDIDATE, 0, 0);
			else
				return false;
		}
		else
		{
			context = ImmGetContext(mWindow);
			if (context)
				result = ImmNotifyIME(context, NI_CLOSECANDIDATE, 0, 0);
			else
				return false;
		}
		ImmReleaseContext(mWindow, context);
		return result != 0;
	}
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
