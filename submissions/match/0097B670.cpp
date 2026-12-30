// flags: o1
// std::map<tKey, tRecData>::insert(hint, value) of cGZDBSegmentDirectoryFiles' open-record map (+0x58, key = resource
// key, value = file name + list of open records): the tree's insert_unique(hint, value), straight from the STL header.
// (The map's other members are in GZDBDirFilesMap.cpp.)

// as in the game's own build flags: the tree's iterator steps are compiled in this file
#define _STLP_NO_FORCE_INSTANTIATE 1
#include "gzcom.h"
#include <string>
#include <map>
#include <list>
#include "cRZString.h"

class tRecObj;

struct tKey
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
	tKey() {}
	tKey(const tKey &o) : type(o.type), group(o.group), instance(o.instance) {}
	bool operator<(const tKey &o) const
	{
		if (type != o.type)
			return type < o.type;
		if (group != o.group)
			return group < o.group;
		return instance < o.instance;
	}
};

struct tRecData
{
	cRZString name;
	std::list<tRecObj *> records;
};

template class std::map<tKey, tRecData>;

// @place 0097B670 ?insert_unique@?$_Rb_tree@UtKey@@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@U?$_Select1st@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@3@U?$less@UtKey@@@3@V?$allocator@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@3@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@2@@2@U32@ABU?$pair@$$CBUtKey@@UtRecData@@@2@@Z
// submitted: alfrothull; model claude-opus-5-6
