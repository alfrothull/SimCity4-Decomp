// flags: /O2 /G6
class cIGZUnknown
{
public:
	virtual bool QueryInterface(unsigned long iid, void **object) = 0;
	virtual unsigned long AddRef() = 0;
	virtual unsigned long Release() = 0;
};

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : object(0) {}
	~cRZAutoRefCount() { if (object) object->Release(); }
	cRZAutoRefCount &operator=(T *other)
	{
		if (object != other)
		{
			T *old = object;
			object = other;
			if (object)
				object->AddRef();
			if (old)
				old->Release();
		}
		return *this;
	}
	void Reset()
	{
		if (object)
		{
			T *old = object;
			object = 0;
			old->Release();
		}
	}
	T *operator->() const { return object; }
	operator T *() const { return object; }
private:
	T *object;
};

class cISC4TutorialSystem_0043F330 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
};

class cIGZMessageTarget_0043F330 : public cIGZUnknown
{
public:
	virtual bool DoMessage(void *message) = 0;
};

class cIGZMessageTarget2_0043F330 : public cIGZUnknown
{
public:
	virtual bool DoMessage(void *message) = 0;
};

class cIGZCheatCodeManager_0043F330 : public cIGZUnknown
{
public:
	virtual bool RegisterCheatCode_0043F330(unsigned long id, const void *name) = 0;
	virtual bool UnregisterCheatCode(unsigned long id) = 0;
	virtual bool AddNotification_0043F330(cIGZMessageTarget2_0043F330 *target, unsigned long id) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget2_0043F330 *target, unsigned long id) = 0;
};

class cIGZMessageServer_0043F330 : public cIGZUnknown
{
public:
	virtual bool MessageSend_0043F330(void *message) = 0;
	virtual bool MessagePost_0043F330(void *message, bool flag) = 0;
	virtual bool AddNotification_0043F330(cIGZMessageTarget_0043F330 *target, unsigned long type) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget_0043F330 *target, unsigned long type) = 0;
};

class cSC4TutorialUIWinProc_0043F330 : public cIGZUnknown
{
public:
	void Shutdown();   // 0x00442C80
};

extern cIGZCheatCodeManager_0043F330 *gpCheatCodeManager_0043F330;   // 0x00B43CAC
extern cIGZMessageServer_0043F330 *gpMessageServer_0043F330;         // 0x00B43CCC

class cSC4TutorialSystem_0043F330 : public cISC4TutorialSystem_0043F330, public cIGZMessageTarget_0043F330, public cIGZMessageTarget2_0043F330
{
public:
	virtual bool Shutdown();
	void CloseWindow_0043F330()
	{
		if (window)
		{
			window->Shutdown();
			window->Release();
			window.Reset();
		}
	}

	char pad_0x0c[0x34];
	cRZAutoRefCount<cSC4TutorialUIWinProc_0043F330> window;   // +0x40
};

#pragma code_seg(".text$0043F330")
bool cSC4TutorialSystem_0043F330::Shutdown()
{
	cIGZCheatCodeManager_0043F330 *cheats = gpCheatCodeManager_0043F330;
	if (cheats)
	{
		cheats->RemoveNotification(this, 0);
		cheats->UnregisterCheatCode(0x6a382baf);
	}
	if (window)
	{
		window->Shutdown();
		window->Release();
		window = 0;
	}
	cIGZMessageServer_0043F330 *server = gpMessageServer_0043F330;
	if (server)
	{
		server->RemoveNotification(this, 0xaa3840e6);
		server->RemoveNotification(this, 0xea8ae29a);
		server->RemoveNotification(this, 0x26c63343);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
