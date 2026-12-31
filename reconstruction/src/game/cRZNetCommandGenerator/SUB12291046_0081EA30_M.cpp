// cRZNetCommandGenerator::Init: opens the socket that waits for commands on port 50020 and registers for the messages
// this object sends to itself (0x0081E930). Runs once; it succeeds even when the port is not available.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "sc4_asm.h"
#include "cRZTimer.h"
#include "cIGZFramework.h"
#include "cIGZMessageServer2.h"
#include "cIGZMessageTarget2.h"
#define SLOT(n) virtual void vfn_##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)

struct cRZINetSocketAddress_0081EA30
{
	uint16_t family;
	uint16_t port;                                               // in network order
	uint32_t address;
	uint32_t field_0x08, field_0x0c;
	cRZINetSocketAddress_0081EA30(uint16_t port, uint32_t address);   // 0x0081E7D0
};
class cRZNetStreamSocket_0081EA30                                // vtable 0x00AC1068
{
public:
	SLOT4(0x0) SLOT(0x10)
	virtual bool CreateSocket();                                 // +0x14
	SLOT(0x18)
	virtual bool BindSocket(const cRZINetSocketAddress_0081EA30 *address);   // +0x1c, the name is not certain
	SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT4(0x8) SLOT4(0x9)
	SLOT4(0xa) SLOT4(0xb) SLOT4(0xc) SLOT4(0xd) SLOT(0xe0) SLOT(0xe4)
	virtual bool StartListen(int backlog);                       // +0xe8
	char pad_0x04[0x60 - 4];
};
cIGZFramework *RZGetFramework_0081EA30();               // 0x008793EC
class cMessageServerPtr_0081EA30                                 // the message server, for as long as this lives
{
public:
	cMessageServerPtr_0081EA30() : service(0)
	{
		cIGZFramework *framework = RZGetFramework_0081EA30();
		if (framework)
			framework->GetSystemService(0x04fa845b, 0x652294c7, reinterpret_cast<void **>(&service));
	}
	~cMessageServerPtr_0081EA30();                               // 0x004495C0
	operator cIGZMessageServer2 *() const { return service; }
private:
	cIGZMessageServer2 *service;
};
class cIGZNetCommandGenerator_0081EA30 : public cIGZUnknown     // the name is a guess
{
public:
	virtual bool Init() = 0;                                     // +0x0c
};
class cRZNetCommandGenerator : public cIGZNetCommandGenerator_0081EA30, public cIGZMessageTarget2
{
public:
	virtual bool Init();
private:
	void PostIdleMessageToSelf();                                // 0x0081E930, the name is not certain
	bool initialized;                                            // +0x08
	int field_0x0c;
	cRZNetStreamSocket_0081EA30 socket;                          // +0x10
	cRZTimer timer;                                     // +0x70
	cRZAutoRefCount<cIGZMessageServer2> messageServer;  // +0x88
};
#pragma code_seg(".text$0081EA30")
bool cRZNetCommandGenerator::Init()
{
	if (!initialized)
	{
		initialized = true;
		timer.Start();
		if (socket.CreateSocket())
		{
			cRZINetSocketAddress_0081EA30 address(RZSwap16(50020), 0);
			if (socket.BindSocket(&address))
				socket.StartListen(5);
		}
		if (!messageServer)
		{
			cMessageServerPtr_0081EA30 server;
			messageServer = server;
			if (messageServer)
				messageServer->AddNotification(this, 0x0bbd947b);
		}
		PostIdleMessageToSelf();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
