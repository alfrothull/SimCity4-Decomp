#include <list>

struct cIGZUnknown
{
	virtual bool QueryInterface(unsigned iid, void **object);
	virtual unsigned AddRef();
	virtual unsigned Release();
};

// An object with its priority; the list holds a reference on the object.
struct PriorityEntry_007C5C80
{
	cIGZUnknown *object;
	unsigned priority;
	PriorityEntry_007C5C80(cIGZUnknown *newObject, unsigned newPriority) : object(newObject), priority(newPriority) { object->AddRef(); }
};
typedef std::list<PriorityEntry_007C5C80> PriorityList_007C5C80;

void AddByPriority_007C5C80(PriorityList_007C5C80 &entries, cIGZUnknown *object, unsigned priority);

#pragma code_seg(".text$007C5C80")
void AddByPriority_007C5C80(PriorityList_007C5C80 &entries, cIGZUnknown *object, unsigned priority)
{
	PriorityEntry_007C5C80 entry(object, priority);
	for (PriorityList_007C5C80::iterator it = entries.begin(); it != entries.end(); ++it)
	{
		if (it->priority > priority)
		{
			entries.insert(it, entry);
			return;
		}
	}
	entries.push_back(entry);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
