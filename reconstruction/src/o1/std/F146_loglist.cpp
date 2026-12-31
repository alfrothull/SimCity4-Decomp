// flags: o1
// Queued log message list: std::list<sLogMsg> (message group, level, text).
#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
#include "cRZCriticalSection.h"

struct sLogMsg
{
	cRZString group;
	unsigned level;
	cRZString text;
	sLogMsg() : level(0) {}
	sLogMsg(const char *g, unsigned l, const char *t);   // 0x00933F85
};
#pragma code_seg(".text$00933F85")
sLogMsg::sLogMsg(const char *g, unsigned l, const char *t) : group(g), level(l), text(t)
{
}
#pragma code_seg()
inline bool operator==(const sLogMsg&, const sLogMsg&) { return false; }
inline bool operator<(const sLogMsg&, const sLogMsg&) { return false; }
template class std::list<sLogMsg>;



// a log output (names inferred)
class cIGZLogBackend : public cIGZUnknown
{
public:
	virtual bool Accepts(const char *group, uint32_t level) = 0;   // +0x0C
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void Write(const char *group, uint32_t level, const char *text) = 0;   // +0x1C
};

void RZGetCurrentThreadId(uint32_t *threadId);   // 0x009206F6

namespace nGZLog
{
// the logger service (0x00AD2130)
class cService
{
public:
	void OutputLowLevel(const char *group, uint32_t level, const char *text);   // 0x00934A6E

protected:
	uint8_t pad_0x00[0x20];
	std::list<sLogMsg> nestedMessages;          // +0x20: logged while a backend is being written
	std::list<sLogMsg> otherThreadMessages;     // +0x24
	std::list<cIGZLogBackend *> backends;       // +0x28
	uint8_t pad_0x2c[0x48 - 0x2C];
	cRZCriticalSection criticalSection;         // +0x48
	bool writing;                               // +0x50
	uint32_t depth;                             // +0x54
	uint32_t mainThreadId;                      // +0x58
};
}

#pragma code_seg(".text$00934A6E")
void nGZLog::cService::OutputLowLevel(const char *group, uint32_t level, const char *text)
{
	criticalSection.Lock();
	uint32_t threadId;
	RZGetCurrentThreadId(&threadId);
	if (threadId != mainThreadId)
	{
		sLogMsg message(group, level, text);
		otherThreadMessages.push_back(message);
		criticalSection.Unlock();
		return;
	}
	if (writing)
	{
		sLogMsg message(group, level, text);
		nestedMessages.push_back(message);
		criticalSection.Unlock();
		return;
	}
	if (++depth > 3)
	{
		criticalSection.Unlock();
		--depth;
		return;
	}
	for (std::list<cIGZLogBackend *>::iterator it = backends.begin(), end = backends.end(); it != end; ++it)
	{
		cIGZLogBackend *backend = *it;
		writing = true;
		criticalSection.Unlock();
		if (backend->Accepts(group, level))
			backend->Write(group, level, text);
		criticalSection.Lock();
		writing = false;
	}
	while (!nestedMessages.empty())
	{
		sLogMsg message(nestedMessages.front());
		criticalSection.Unlock();
		OutputLowLevel(message.group.c_str(), message.level, message.text.c_str());
		criticalSection.Lock();
		if (!nestedMessages.empty())
			nestedMessages.pop_front();
	}
	--depth;
	criticalSection.Unlock();
}
#pragma code_seg()
// @place 00933DBB ??0?$_List_base@UsLogMsg@@V?$allocator@UsLogMsg@@@_STL@@@_STL@@QAE@ABV?$allocator@UsLogMsg@@@1@@Z
// @place 00934573 ??0sLogMsg@@QAE@ABU0@@Z
// @place 0093460F ?_M_create_node@?$list@UsLogMsg@@V?$allocator@UsLogMsg@@@_STL@@@_STL@@IAEPAU?$_List_node@UsLogMsg@@@2@ABUsLogMsg@@@Z
// @place 00934177 ?erase@?$list@UsLogMsg@@V?$allocator@UsLogMsg@@@_STL@@@_STL@@QAE?AU?$_List_iterator@UsLogMsg@@U?$_Nonconst_traits@UsLogMsg@@@_STL@@@2@U32@@Z
// @place 009341D6 ?clear@?$_List_base@UsLogMsg@@V?$allocator@UsLogMsg@@@_STL@@@_STL@@QAEXXZ
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/o1/std/F146_loglist.cpp
// merge-vas: 00934A6E
