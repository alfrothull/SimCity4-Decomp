// flags: o1
// cGZWinIMEServer: the window message filter that serves the input method (IME) messages.
// Class and member names are inferred.
#include <string>
#include "gzcom.h"
#include "cIGZMessageServer.h"
#include "cIGZWinIMEServer.h"

extern "C" __declspec(dllimport) long __stdcall DefWindowProcA(void *hwnd, uint32_t msg, uint32_t wParam, long lParam);

typedef std::basic_string<unsigned short> cWideString_009969DD;

struct cGZMessage
{
	cGZMessage(uint32_t type_) : type(type_), data1(0), data2(0), data3(0) {}
	uint32_t type;
	uint32_t data1;
	uint32_t data2;
	uint32_t data3;
};

class cIGZKeyboardLayouts_009969DD : public cIGZUnknown
{
public:
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual uint32_t GetLanguage(long layout);   // +0x30
};
class cKeyboardLayoutsPtr_009969DD
{
public:
	cKeyboardLayoutsPtr_009969DD();    // 0x00610800
	~cKeyboardLayoutsPtr_009969DD();   // 0x00610830
	cIGZKeyboardLayouts_009969DD *operator->() const { return service; }
	operator cIGZKeyboardLayouts_009969DD *() const { return service; }
private:
	cIGZKeyboardLayouts_009969DD *service;
};

struct cIMEComposition_009969DD
{
	void Reset();   // 0x009952C1
	uint8_t pad_0x00[0x0c];
	int32_t cursor;         // +0x0C
	uint32_t language;      // +0x10
	cWideString_009969DD text;       // +0x14
	uint8_t pad_0x20[0x0c];
	bool isResult;          // +0x2C
	bool isActive;          // +0x2D
};

struct cIMECandidates_009969DD
{
	void Close();   // 0x00995D3D
	uint8_t pad_0x00[0x0c];
	uint32_t language;      // +0x0C
	uint8_t pad_0x10[0x1c];
};

class cGZWinIMEServerBase_009969DD : public cIGZWinIMEServer
{
public:
	uint8_t pad_0x04[0x28];
	cIGZMessageServer *messageServer;   // +0x2C
	uint8_t pad_0x30[4];
	cIMEComposition_009969DD composition;        // +0x34
	cIMECandidates_009969DD candidates;          // +0x64

};

// sees the messages of the main window before its window procedure does
class cIGZSystemMessageFilter_009969DD : public cIGZUnknown
{
public:
	virtual long FilterMessage(void *hwnd, uint32_t msg, uint32_t wParam, long lParam, bool *handled) = 0;
};

class cGZWinIMEServer_009969DD : public cGZWinIMEServerBase_009969DD, public cIGZSystemMessageFilter_009969DD
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual long FilterMessage(void *hwnd, uint32_t msg, uint32_t wParam, long lParam, bool *handled);

	void OnComposition(void *hwnd, uint32_t msg, uint32_t wParam, long lParam);   // 0x00996453
	void OnChar(void *hwnd, uint32_t character, int, int);                        // 0x009962D9
	void ReadCandidates(void *hwnd, uint32_t msg, uint32_t wParam, long lParam);  // 0x009968A6
};

#pragma code_seg(".text$009969DD")
long cGZWinIMEServer_009969DD::FilterMessage(void *hwnd, uint32_t msg, uint32_t wParam, long lParam, bool *handled)
{
	*handled = false;
	switch (msg)
	{
	case 0x281:   // WM_IME_SETCONTEXT
		*handled = true;
		return DefWindowProcA(hwnd, 0x281, wParam, lParam & 0x7fffffff);
	case 0x10d:   // WM_IME_STARTCOMPOSITION
		if (!composition.isActive)
		{
			composition.Reset();
			composition.isActive = true;
			uint32_t one = 1;
			cGZMessage message(0x2ac44c0e);
			message.data1 = reinterpret_cast<uint32_t>(&composition);
			message.data2 = reinterpret_cast<uint32_t>(&one);
			messageServer->MessageSend(message);
		}
		*handled = true;
		return 1;
	case 0x10e:   // WM_IME_ENDCOMPOSITION
	{
		cGZMessage message(0x2ac44c11);
		message.data1 = reinterpret_cast<uint32_t>(&composition);
		message.data2 = composition.isResult != 0;
		messageServer->MessageSend(message);
		composition.Reset();
		composition.isActive = false;
		*handled = true;
		return 1;
	}
	case 0x10f:   // WM_IME_COMPOSITION
	{
		int32_t oldCursor = composition.cursor;
		cWideString_009969DD oldText(composition.text);
		OnComposition(hwnd, 0x10f, wParam, lParam);
		if (oldText != composition.text)
		{
			cGZMessage message(0x2ac44c14);
			message.data1 = reinterpret_cast<uint32_t>(&composition);
			messageServer->MessageSend(message);
		}
		if (oldCursor != composition.cursor)
		{
			cGZMessage message(0x2ac44c1a);
			message.data1 = reinterpret_cast<uint32_t>(&composition);
			messageServer->MessageSend(message);
		}
		if (composition.isResult)
		{
			for (int i = 0, count = composition.text.size(); i < count; i++)
				OnChar(hwnd, composition.text[i], 0, 0);
			cGZMessage message(0x2ac44c1b);
			message.data1 = reinterpret_cast<uint32_t>(&composition);
			messageServer->MessageSend(message);
			composition.isResult = false;
		}
		*handled = true;
		return 1;
	}
	case 0x51:    // WM_INPUTLANGCHANGE
	{
		cKeyboardLayoutsPtr_009969DD layouts;
		if (layouts)
			candidates.language = composition.language = layouts->GetLanguage(lParam);
		break;
	}
	case 0x282:   // WM_IME_NOTIFY
		*handled = true;
		switch (wParam)
		{
		case 1: return 1;
		case 2: return 1;
		case 5:   // IMN_OPENCANDIDATE
		{
			ReadCandidates(hwnd, msg, wParam, lParam);
			cGZMessage message(0x2ac44ed1);
			messageServer->MessageSend(message);
			message.type = 0x2ac44ed8;
			message.data1 = reinterpret_cast<uint32_t>(&candidates);
			messageServer->MessageSend(message);
			return 1;
		}
		case 4:   // IMN_CLOSECANDIDATE
		{
			cGZMessage message(0x2ac44ed4);
			message.data1 = reinterpret_cast<uint32_t>(&candidates);
			messageServer->MessageSend(message);
			candidates.Close();
			return 1;
		}
		case 3:   // IMN_CHANGECANDIDATE
		{
			ReadCandidates(hwnd, msg, wParam, lParam);
			cGZMessage message(0x2ac44ed8);
			message.data1 = reinterpret_cast<uint32_t>(&candidates);
			messageServer->MessageSend(message);
			return 1;
		}
		case 6: return 1;
		case 7: return 1;
		case 8: return 1;
		case 9: return 1;
		case 10: return 1;
		case 11: return 1;
		case 12: return 1;
		case 13: return 1;
		case 14: return 1;
		}
		return 1;
	case 0x284:   // WM_IME_COMPOSITIONFULL
	case 0x286:   // WM_IME_CHAR
		*handled = true;
		return 1;
	case 0x290:   // WM_IME_KEYDOWN
		return 0;
	case 0x291:   // WM_IME_KEYUP
		return 0;
	}
	return 0;
}
#pragma code_seg()
