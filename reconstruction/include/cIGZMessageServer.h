#ifndef SC4_CIGZMESSAGESERVER_H
#define SC4_CIGZMESSAGESERVER_H
// cIGZMessageServer: 12 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// Open: the function in slot 11 may return nothing; the result here is the one of gzcom-dll.
#include "gzcom.h"

struct cGZMessage;
class cIGZMessageTarget;

class cIGZMessageServer : public cIGZUnknown
{
public:
	virtual bool MessageSend(const cGZMessage &sMessage) = 0;   // slot 3
	virtual bool MessagePost(const cGZMessage &sMessage, bool bHighPriority) = 0;
	virtual bool AddNotification(cIGZMessageTarget *pTarget, uint32_t dwMessageID) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget *pTarget, uint32_t dwMessageID) = 0;
	virtual bool GeneralMessagePostToTarget(const cGZMessage &sMessage, cIGZMessageTarget *pTarget) = 0;
	virtual bool CancelGeneralMessagePostsToTarget(cIGZMessageTarget *pTarget) = 0;
	virtual bool OnTick(uint32_t unknown1) = 0;
	virtual uint32_t GetMessageQueueSize() = 0;   // slot 10
	virtual cIGZMessageServer *SetAlwaysClearQueueOnTick(bool bToggle) = 0;
};

#endif
