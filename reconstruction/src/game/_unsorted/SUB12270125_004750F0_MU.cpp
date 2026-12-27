#include <deque>
#include <list>
#include "gzcom.h"

// Declarations as in the matched RemoveEntry (00474780); the depth-first sibling is 00474DE0.
class cSC4GameDataRegistry_004750F0
{
public:
	struct cEntry_004750F0
	{
		std::list<cEntry_004750F0 *> *children;   // 0x00
		uint32_t id;                     // 0x04
		char name[0x14];                 // 0x08, a cRZString
		uint32_t pad_0x1c;
		cEntry_004750F0 *parent;                  // 0x20
		uint32_t data;                   // 0x24
		uint32_t flags;                  // 0x28
		bool isObject;                   // 0x2c
	};
	typedef bool (*EntryCallback)(cEntry_004750F0 *entry, void *context);

	bool VisitBreadthFirst(cEntry_004750F0 *root, EntryCallback callback, void *context);
};

#pragma code_seg(".text$004750F0")
bool cSC4GameDataRegistry_004750F0::VisitBreadthFirst(cEntry_004750F0 *root, EntryCallback callback, void *context)
{
	std::deque<cEntry_004750F0 *> pending;
	if (root)
	{
		cEntry_004750F0 *first = root;   // (stored back to its own slot before the push, as in 00474DE0)
		pending.push_back(first);
		while (!pending.empty())
		{
			cEntry_004750F0 *entry = pending.front();
			pending.pop_front();
			if (!callback(entry, context))
				return false;
			if (entry->isObject == true && entry->children)
			{
				std::list<cEntry_004750F0 *>::iterator it = entry->children->begin();
				std::list<cEntry_004750F0 *>::iterator end = entry->children->end();
				while (it != end)
				{
					cEntry_004750F0 *child = *it++;
					pending.push_back(child);
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
