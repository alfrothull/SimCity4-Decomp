#ifndef SC4_CIGZMESSAGESERVER2_H
#define SC4_CIGZMESSAGESERVER2_H
// cIGZMessageServer2: 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 13 is not the one of gzcom-dll: the program returns something else, or nothing.
// Open: the function in slot 11 may return nothing; the result here is the one of gzcom-dll.
#include "gzcom.h"

class cIGZMessage2;
class cIGZMessageTarget2;

class cIGZMessageServer2 : public cIGZUnknown
{
public:
	virtual bool MessageSend(cIGZMessage2 *pMessage) = 0;   // slot 3
	virtual bool MessagePost(cIGZMessage2 *pMessage, bool bHighPriority) = 0;
	virtual bool AddNotification(cIGZMessageTarget2 *pTarget, uint32_t dwMessageID) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget2 *pTarget, uint32_t dwMessageID) = 0;
	virtual bool GeneralMessagePostToTarget(cIGZMessage2 *pMessage, cIGZMessageTarget2 *pTarget) = 0;
	virtual bool CancelGeneralMessagePostsToTarget(cIGZMessageTarget2 *pTarget) = 0;
	virtual bool OnTick(uint32_t unknown1) = 0;
	virtual uint32_t GetMessageQueueSize() = 0;   // slot 10
	virtual cIGZMessageServer2 *SetAlwaysClearQueueOnTick(bool bToggle) = 0;
	virtual uint32_t GetRefCount() = 0;
	virtual bool CreateMessage(uint32_t clsid, uint32_t msgid, void **ppData) = 0;
};

#endif
