// codegen-only: the string constructor expanded in the message box case stores no interface vtable;
// plain form tested (rel 0.118).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZVariant.h"
// the constant fields of the key are stored after the instance has been read: its constructor with three arguments
#include "cGZPersistResourceKey.h"
#include "cIGZCommandParameterSet.h"
#include "cIGZMessage2.h"
#include "cIGZMessage2Standard.h"

// GetH() is called before GetW() and the fields are stored afterwards: a constructor with four arguments
struct cGZMessage
{
	cGZMessage(uint32_t type_, uint32_t data1_, uint32_t data2_, uint32_t data3_)
		: type(type_), data1(data1_), data2(data2_), data3(data3_) {}
	uint32_t type;
	uint32_t data1;
	uint32_t data2;
	uint32_t data3;
};

class cIGZWinListBox
{
public:
	virtual void vfn_0x00_005C7180();
	virtual void vfn_0x04_005C7180();
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_005C7180();
	virtual void vfn_0x10_005C7180();
	virtual void vfn_0x14_005C7180();
	virtual void vfn_0x18_005C7180();
	virtual void vfn_0x1c_005C7180();
	virtual void vfn_0x20_005C7180();
	virtual void vfn_0x24_005C7180();
	virtual void SetSelection(int32_t row, bool select);   // 0x28
};
class cIGZWinGrid_005C7180
{
public:
	virtual void vfn_0x00_005C7180();
	virtual void vfn_0x04_005C7180();
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_005C7180();
	virtual void vfn_0x10_005C7180();
	virtual void vfn_0x14_005C7180();
	virtual void vfn_0x18_005C7180();
	virtual void vfn_0x1c_005C7180();
	virtual void vfn_0x20_005C7180();
	virtual void vfn_0x24_005C7180();
	virtual void vfn_0x28_005C7180();
	virtual void vfn_0x2c_005C7180();
	virtual void vfn_0x30_005C7180();
	virtual void vfn_0x34_005C7180();
	virtual void vfn_0x38_005C7180();
	virtual void vfn_0x3c_005C7180();
	virtual void vfn_0x40_005C7180();
	virtual void vfn_0x44_005C7180();
	virtual void vfn_0x48_005C7180();
	virtual void vfn_0x4c_005C7180();
	virtual void vfn_0x50_005C7180();
	virtual void vfn_0x54_005C7180();
	virtual void vfn_0x58_005C7180();
	virtual void vfn_0x5c_005C7180();
	virtual void vfn_0x60_005C7180();
	virtual void vfn_0x64_005C7180();
	virtual void vfn_0x68_005C7180();
	virtual void vfn_0x6c_005C7180();
	virtual void vfn_0x70_005C7180();
	virtual void vfn_0x74_005C7180();
	virtual void vfn_0x78_005C7180();
	virtual void vfn_0x7c_005C7180();
	virtual void vfn_0x80_005C7180();
	virtual void vfn_0x84_005C7180();
	virtual void vfn_0x88_005C7180();
	virtual void vfn_0x8c_005C7180();
	virtual void vfn_0x90_005C7180();
	virtual void vfn_0x94_005C7180();
	virtual void vfn_0x98_005C7180();
	virtual void vfn_0x9c_005C7180();
	virtual void vfn_0xa0_005C7180();
	virtual void vfn_0xa4_005C7180();
	virtual void vfn_0xa8_005C7180();
	virtual void SetSelection(int32_t column, int32_t row);   // 0xac
};
class cIGZWinBtn_005C7180
{
public:
	virtual void vfn_0x00_005C7180();
	virtual void vfn_0x04_005C7180();
	virtual uint32_t Release();   // 0x08
};
class cIGZWin
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_005C7180();
	virtual void vfn_0x10_005C7180();
	virtual void vfn_0x14_005C7180();
	virtual void vfn_0x18_005C7180();
	virtual void vfn_0x1c_005C7180();
	virtual void vfn_0x20_005C7180();
	virtual void vfn_0x24_005C7180();
	virtual void vfn_0x28_005C7180();
	virtual void vfn_0x2c_005C7180();
	virtual void vfn_0x30_005C7180();
	virtual void vfn_0x34_005C7180();
	virtual void vfn_0x38_005C7180();
	virtual void vfn_0x3c_005C7180();
	virtual void vfn_0x40_005C7180();
	virtual void vfn_0x44_005C7180();
	virtual void vfn_0x48_005C7180();
	virtual void vfn_0x4c_005C7180();
	virtual void vfn_0x50_005C7180();
	virtual void vfn_0x54_005C7180();
	virtual void vfn_0x58_005C7180();
	virtual void vfn_0x5c_005C7180();
	virtual void vfn_0x60_005C7180();
	virtual void vfn_0x64_005C7180();
	virtual void vfn_0x68_005C7180();
	virtual void vfn_0x6c_005C7180();
	virtual void vfn_0x70_005C7180();
	virtual void vfn_0x74_005C7180();
	virtual void vfn_0x78_005C7180();
	virtual void vfn_0x7c_005C7180();
	virtual void vfn_0x80_005C7180();
	virtual void vfn_0x84_005C7180();
	virtual void vfn_0x88_005C7180();
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id);   // 0x8c
	virtual void vfn_0x90_005C7180();
	virtual void vfn_0x94_005C7180();
	virtual void vfn_0x98_005C7180();
	virtual void vfn_0x9c_005C7180();
	virtual void vfn_0xa0_005C7180();
	virtual int32_t GetW() const;   // 0xa4
	virtual int32_t GetH() const;   // 0xa8
	virtual void vfn_0xac_005C7180();
	virtual void vfn_0xb0_005C7180();
	virtual void vfn_0xb4_005C7180();
	virtual void vfn_0xb8_005C7180();
	virtual void vfn_0xbc_005C7180();
	virtual void vfn_0xc0_005C7180();
	virtual void vfn_0xc4_005C7180();
	virtual void vfn_0xc8_005C7180();
	virtual void vfn_0xcc_005C7180();
	virtual void vfn_0xd0_005C7180();
	virtual void vfn_0xd4_005C7180();
	virtual void vfn_0xd8_005C7180();
	virtual void vfn_0xdc_005C7180();
	virtual void GZWinMoveTo(int32_t x, int32_t y);   // 0xe0
	virtual void vfn_0xe4_005C7180();
	virtual void vfn_0xe8_005C7180();
	virtual void vfn_0xec_005C7180();
	virtual void WindowToScreenCoordinates(int32_t &x, int32_t &y) const;   // 0xf0
	virtual void vfn_0xf4_005C7180();
	virtual void vfn_0xf8_005C7180();
	virtual void vfn_0xfc_005C7180();
	virtual void vfn_0x100_005C7180();
	virtual void vfn_0x104_005C7180();
	virtual void vfn_0x108_005C7180();
	virtual void vfn_0x10c_005C7180();
	virtual void vfn_0x110_005C7180();
	virtual void ShowWindow();   // 0x114
	virtual void HideWindow();   // 0x118
	virtual void vfn_0x11c_005C7180();
	virtual void vfn_0x120_005C7180();
	virtual void vfn_0x124_005C7180();
	virtual cIGZString &SetCaption(const cIGZString &text);   // 0x128
};
class cIGZWinMgr
{
public:
	virtual void vfn_0x00_005C7180();
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_005C7180();
	virtual void vfn_0x10_005C7180();
	virtual void vfn_0x14_005C7180();
	virtual void vfn_0x18_005C7180();
	virtual void vfn_0x1c_005C7180();
	virtual void vfn_0x20_005C7180();
	virtual void vfn_0x24_005C7180();
	virtual void vfn_0x28_005C7180();
	virtual void vfn_0x2c_005C7180();
	virtual void vfn_0x30_005C7180();
	virtual void vfn_0x34_005C7180();
	virtual void vfn_0x38_005C7180();
	virtual void PostMessageToTarget(cIGZWin *win, const cGZMessage &message);   // 0x3c
	virtual void vfn_0x40_005C7180();
	virtual void vfn_0x44_005C7180();
	virtual void vfn_0x48_005C7180();
	virtual void vfn_0x4c_005C7180();
	virtual void vfn_0x50_005C7180();
	virtual void vfn_0x54_005C7180();
	virtual void vfn_0x58_005C7180();
	virtual bool DestroyWindow(cIGZWin *win);   // 0x5c
	virtual void vfn_0x60_005C7180();
	virtual void vfn_0x64_005C7180();
	virtual void vfn_0x68_005C7180();
	virtual void vfn_0x6c_005C7180();
	virtual void vfn_0x70_005C7180();
	virtual void vfn_0x74_005C7180();
	virtual void vfn_0x78_005C7180();
	virtual void vfn_0x7c_005C7180();
	virtual void vfn_0x80_005C7180();
	virtual void vfn_0x84_005C7180();
	virtual void vfn_0x88_005C7180();
	virtual void vfn_0x8c_005C7180();
	virtual void vfn_0x90_005C7180();
	virtual void vfn_0x94_005C7180();
	virtual void vfn_0x98_005C7180();
	virtual void vfn_0x9c_005C7180();
	virtual void vfn_0xa0_005C7180();
	virtual int32_t DoModalWin(cIGZWin *win);   // 0xa4
	virtual void vfn_0xa8_005C7180();
	virtual void vfn_0xac_005C7180();
	virtual void GZMsgBox(const cIGZString &text, const cIGZString &caption, uint32_t flags, bool modal, uint32_t parentID);   // 0xb0
};

void RZDelay_005C7180(int32_t amount, bool isTime);   // 0x005F9140: milliseconds, or frames when isTime is false
cIGZWin *CreateWindowFromResource_005C7180(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t id);   // 0x005F9390

class cGZWinCommandSystemSupport_005C7180
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cIGZMessage2 *message);

	cIGZWin *GetWindow_005C7180(cIGZCommandParameterSet *parameters);   // 0x005C4EC0
	void MoveCursorToPosition_005C7180(int32_t x, int32_t y, float speed, bool wait, cIGZCommandParameterSet *result);   // 0x005C4F20
	void EnableUserInput_005C7180(bool enable, bool keyboard, bool cursor);   // 0x005C4390
	int32_t ConvertKeyStringToValue_005C7180(cRZString &text);   // 0x005C66B0
	void GenerateInputEvent_005C7180(int32_t type, int32_t action, int32_t key, int32_t character, int32_t modifiers);   // 0x005C62B0

private:
	char pad_0x04[0x18 - 4];
	cRZAutoRefCount<cIGZWinMgr> winMgr;     // 0x18
	cRZAutoRefCount<cIGZWin> mainWindow;    // 0x1c
};

#pragma code_seg(".text$005C7180")
// runs one of the GZWin script commands
bool cGZWinCommandSystemSupport_005C7180::DoMessage(cIGZMessage2 *message)
{
	uint32_t type = message->GetType();
	cIGZMessage2Standard *command = static_cast<cIGZMessage2Standard *>(message);
	cIGZCommandParameterSet *parameters = static_cast<cIGZCommandParameterSet *>(command->GetVoid1());
	cIGZCommandParameterSet *result = static_cast<cIGZCommandParameterSet *>(command->GetVoid2());
	switch (type)
	{
	case 0x2ba12da6:   // GZWinSelectListboxItem
	{
		cIGZWin *window = GetWindow_005C7180(parameters);
		result->SetStatusParameterValue(2);
		if (window)
		{
			cRZAutoRefCount<cIGZWinListBox> listBox;
			if (window->QueryInterface(0x4132242b, listBox.AsPPVoid()))
			{
				int32_t row = (*parameters)[2]->GetValSint32();
				listBox->SetSelection(row, true);
				result->SetStatusParameterValue(0);
			}
			else
			{
				cRZAutoRefCount<cIGZWinGrid_005C7180> grid;
				if (window->QueryInterface(0xdaa6b9be, grid.AsPPVoid()))
				{
					int32_t row = (*parameters)[2]->GetValSint32();
					int32_t column = (*parameters)[3]->GetValSint32();
					grid->SetSelection(column, row);
					result->SetStatusParameterValue(0);
				}
			}
		}
		return true;
	}
	case 0x0ba11ef8:   // GZWinMoveCursorToPosition
	{
		int32_t x = (*parameters)[0]->GetValSint32();
		int32_t y = (*parameters)[1]->GetValSint32();
		float speed = (*parameters)[2]->GetValFloat32();
		bool wait = (*parameters)[3]->GetValBool();
		MoveCursorToPosition_005C7180(x, y, speed, wait, result);
		return true;
	}
	case 0x4ba12ce5:   // GZWinMoveCursorToWindow
	{
		cIGZWin *window = GetWindow_005C7180(parameters);
		result->SetStatusParameterValue(2);
		if (window)
		{
			int32_t x = window->GetW() / 2;
			int32_t y = window->GetH() / 2;
			window->WindowToScreenCoordinates(x, y);
			float speed = (*parameters)[2]->GetValFloat32();
			bool wait = (*parameters)[3]->GetValBool();
			MoveCursorToPosition_005C7180(x, y, speed, wait, result);
			result->SetStatusParameterValue(0);
		}
		return true;
	}
	case 0x4ba12cee:   // GZWinEnableUserInput
	{
		bool enable = (*parameters)[0]->GetValBool();
		bool keyboard = parameters->CompareParameterString(1, "keyboard", false) || parameters->CompareParameterString(2, "keyboard", false);
		bool cursor = parameters->CompareParameterString(1, "cursor", false) || parameters->CompareParameterString(2, "cursor", false)
			|| parameters->CompareParameterString(1, "mouse", false) || parameters->CompareParameterString(2, "mouse", false);
		EnableUserInput_005C7180(enable, keyboard, cursor);
		return true;
	}
	case 0x8ba12cf2:   // GZWinGenerateInputEvent
	{
		int32_t eventType = 0;
		int32_t action = 0;
		int32_t character = 0;
		int32_t modifiers = 0;
		if (parameters->CompareParameterString(0, "key", false))
			eventType = 1;
		else if (parameters->CompareParameterString(0, "cursorKey", false))
			eventType = 2;
		else if (parameters->CompareParameterString(0, "char", false))
			eventType = 3;
		else if (parameters->CompareParameterString(0, "cursorMove", false))
			eventType = 4;
		else if (parameters->CompareParameterString(0, "cursorWheel", false))
			eventType = 5;
		if (parameters->CompareParameterString(1, "stroke", false))
			action = 1;
		else if (parameters->CompareParameterString(1, "up", false))
			action = 2;
		else if (parameters->CompareParameterString(1, "down", false))
			action = 3;
		else if (parameters->CompareParameterString(1, "move", false))
			action = 4;
		int32_t key = (*parameters)[2]->GetValSint32();
		if (key == 0 && (eventType == 1 || eventType == 2 || eventType == 3))
		{
			cRZString text;
			(*parameters)[2]->GetValString(text);
			key = ConvertKeyStringToValue_005C7180(text);
		}
		if (eventType == 1 || eventType == 2 || eventType == 3)
		{
			cRZString text;
			(*parameters)[3]->GetValString(text);
			character = ConvertKeyStringToValue_005C7180(text);
		}
		cRZString text;
		cIGZVariant *modifierNames[3] =
		{
			parameters->GetParameter(4), parameters->GetParameter(5), parameters->GetParameter(6)
		};
		for (int32_t i = 0; i < 3; i++)
		{
			if (modifierNames[i])
			{
				modifierNames[i]->GetValString(text);
				if (text.Find("con", 0, false) == 0)
					modifiers |= 2;
				else if (text.Find("shi", 0, false) == 0)
					modifiers |= 1;
				else if (text.Find("alt", 0, false) == 0)
					modifiers |= 4;
			}
		}
		GenerateInputEvent_005C7180(eventType, action, key, character, modifiers);
		return true;
	}
	case 0x4bb151b8:   // GZWinMoveWindow
	{
		cIGZWin *window = GetWindow_005C7180(parameters);
		result->SetStatusParameterValue(2);
		if (window)
		{
			int32_t x = (*parameters)[2]->GetValSint32();
			int32_t y = (*parameters)[3]->GetValSint32();
			window->GZWinMoveTo(x, y);
			result->SetStatusParameterValue(0);
		}
		return true;
	}
	case 0x4ba6c540:   // GZWinWaitForWindow
		if ((*parameters)[2]->GetValBool())
		{
			while (!GetWindow_005C7180(parameters))
				RZDelay_005C7180(100, true);
		}
		else if (!GetWindow_005C7180(parameters))
		{
			result->SetStatusParameterValue(1);
		}
		return true;
	case 0x8ba12d0f:   // GZWinMessageBox
	{
		cRZString text;
		(*parameters)[0]->GetValString(text);
		cRZString caption;
		(*parameters)[1]->GetValString(caption);
		uint32_t flags = (*parameters)[2]->GetValUint32();
		bool modal = (*parameters)[3]->GetValBool();
		winMgr->GZMsgBox(text, caption, flags, modal, 0);
		return true;
	}
	case 0xabb17c0e:   // GZWinCreateWindow
	{
		uint32_t id = (*parameters)[0]->GetValUint32();
		uint32_t parentID = (*parameters)[1]->GetValUint32();
		cGZPersistResourceKey key(0, 0x96a006b0, (*parameters)[2]->GetValUint32());
		result->SetStatusParameterValue(2);
		if (mainWindow)
		{
			cIGZWin *parent = parentID ? mainWindow->GetChildWindowFromIDRecursive(parentID) : mainWindow;
			if (parent)
			{
				cIGZWin *window = CreateWindowFromResource_005C7180(key, parent, id);
				if (window)
				{
					int32_t value = 0;
					if (parameters->CompareParameterString(-2, "Modal", false))
					{
						value = winMgr->DoModalWin(window);
						if (!parameters->CompareParameterString(-2, "NoDestroy", false))
							winMgr->DestroyWindow(window);
					}
					result->SetParameter(0, cRZVariant(value));
					result->SetStatusParameterValue(0);
					window->Release();
				}
			}
		}
		return true;
	}
	case 0xabb151c8:   // GZWinShowWindow
	{
		cIGZWin *window = GetWindow_005C7180(parameters);
		result->SetStatusParameterValue(2);
		if (window)
		{
			if ((*parameters)[2]->GetValBool())
				window->ShowWindow();
			else
				window->HideWindow();
			result->SetStatusParameterValue(0);
		}
		return true;
	}
	case 0xaba12ce8:   // GZWinIsWindowPresent
		if (GetWindow_005C7180(parameters))
			result->SetStatusParameterValue(0);
		else
			result->SetStatusParameterValue(2);
		return true;
	case 0xcba12cfa:   // GZWinClickButton
	{
		cIGZWin *window = GetWindow_005C7180(parameters);
		result->SetStatusParameterValue(2);
		if (window)
		{
			cRZAutoRefCount<cIGZWinBtn_005C7180> button;
			if (window->QueryInterface(0x8810, button.AsPPVoid()))
			{
				cGZMessage press_005C7180(7, window->GetW() / 2, window->GetH() / 2, 0);
				winMgr->PostMessageToTarget(window, press_005C7180);
				cGZMessage release(10, window->GetW() / 2, window->GetH() / 2, 0);
				winMgr->PostMessageToTarget(window, release);
				result->SetStatusParameterValue(0);
			}
		}
		return true;
	}
	case 0xebb151d7:   // GZWinDestroyWindow
	{
		cIGZWin *window = GetWindow_005C7180(parameters);
		result->SetStatusParameterValue(2);
		if (window)
		{
			winMgr->DestroyWindow(window);
			result->SetStatusParameterValue(0);
		}
		return true;
	}
	case 0xeba12cfd:   // GZWinSetWindowText
	{
		cIGZWin *window = GetWindow_005C7180(parameters);
		result->SetStatusParameterValue(2);
		if (window)
		{
			cRZString text;
			(*parameters)[2]->GetValString(text);
			window->SetCaption(text);
			result->SetStatusParameterValue(0);
		}
		return true;
	}
	// Two written bodies, of which the binary holds one (0x5c7d13), because cl merges them. Evidence: 24 forms with one
	// shared body were compiled (nine places or spellings of the shared label, 15 changes of the cases before it); none is
	// exact, at least 12 rows differ, 38 in the plain forms. Whether the bodies end in break or return is not decidable.
	case 0x2bb153d0:
		result->SetStatusParameterValue(2);
		break;
	case 0xcbb153e3:
		result->SetStatusParameterValue(2);
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
