#include <list>
#include "gzcom.h"
#include "cRZDate.h"

struct HistSample_00475FD0
{
	int value;
	cRZDate date;
};
typedef std::list<HistSample_00475FD0> HistSampleList_00475FD0;
// a range of samples in a history list
class cSC4HistoryRange_00475FD0
{
public:
	bool Coalesce(uint32_t id, const cRZDate &from, const cRZDate &to, int period);

	HistSampleList_00475FD0::iterator mBegin;
	HistSampleList_00475FD0::iterator mEnd;
	int field_0x08;
	HistSampleList_00475FD0 *mList;

private:
	// keeps one sample of [first, last), dated `date`
	void CoalesceSamples_00475FD0(HistSampleList_00475FD0::iterator first, HistSampleList_00475FD0::iterator last, const cRZDate &date)
	{
		first->date = date;
		if (first != mList->end())
			++first;
		if (first != last)
			mList->erase(first, last);
	}
};
#pragma code_seg(".text$00475FD0")
// leaves one sample per month (0), half year (1), year (2) or five years (3)
bool cSC4HistoryRange_00475FD0::Coalesce(uint32_t id, const cRZDate &from, const cRZDate &to, int period)
{
	HistSampleList_00475FD0::iterator first = mEnd;
	uint32_t current = (uint32_t)-1000;
	cRZDate date;
	for (HistSampleList_00475FD0::iterator it = mBegin; it != mEnd; ++it)
	{
		uint32_t key = (uint32_t)-1000;
		switch (period)
		{
		case 0:
			key = it->date.Month();
			if (first == mEnd)
			{
				first = it;
				current = key;
				date.Set(key, 1, it->date.Year());
				continue;
			}
			break;
		case 1:
		{
			const cRZDate &sampleDate = it->date;
			key = (sampleDate.Month() - 1) / 6 + sampleDate.Year() * 2;
		}
			if (first == mEnd)
			{
				first = it;
				current = key;
				date.Set((key & 1) ? 7 : 1, 1, it->date.Year());
				continue;
			}
			break;
		case 2:
			key = it->date.Year();
			if (first == mEnd)
			{
				first = it;
				current = key;
				date.Set(1, 1, it->date.Year());
				continue;
			}
			break;
		case 3:
			key = it->date.Year() / 5;
			if (first == mEnd)
			{
				first = it;
				current = key;
				date.Set(1, 1, it->date.Year());
				continue;
			}
			break;
		}
		if (key != current)
		{
			CoalesceSamples_00475FD0(first, it, date);
			first = mEnd;
			if (it != mList->begin())
				--it;
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
