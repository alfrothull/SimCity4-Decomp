// cSC4HistoryWarehouse: linear regression over a range of a history. The Compute functions stand here
// because cl keeps ecx over the calls only when it has seen their bodies.
#include <list>
#include <map>
#include "cIGZDate.h"
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
extern const double DAT_00a80990_00476160;

class cRZDate_00476160
{
public:
	cRZDate_00476160(const cIGZDate &date);
	void *vtable;
	unsigned int day;
};

struct tHistoryPoint_00476160 { int value; int field_0x04; int day; };
typedef std::list<tHistoryPoint_00476160> tHistoryList_00476160;
struct tHistory_00476160 { tHistoryList_00476160 points; int field_0x04; };
typedef std::map<unsigned long, tHistory_00476160> tHistoryMap_00476160;

// The history points between two dates.
struct cHistoryRange_00476160
{
	cHistoryRange_00476160(tHistoryList_00476160 *history, const cIGZDate &from, const cIGZDate &to, bool expand);   // 0x00475B00

	tHistoryList_00476160::iterator first;
	tHistoryList_00476160::iterator last;
	unsigned int baseDay;
	tHistoryList_00476160 *points;
};

// The linear regression over such a range.
struct cHistoryRegression_00476160 : public cHistoryRange_00476160
{
	cHistoryRegression_00476160(tHistoryList_00476160 *history, const cIGZDate &from, const cIGZDate &to, bool expand)
		: cHistoryRange_00476160(history, from, to, expand), count(0)
	{
		if (first != points->end())
		{
			ComputeMeans();
			ComputeDeviations();
			ComputeCorrelation();
		}
	}

	void ComputeMeans();   // 0x004756C0

	void ComputeDeviations();   // 0x00475770

	void ComputeCorrelation();   // 0x00475820

	bool Evaluate(float &slope, float &value);   // 0x00475CC0

	__int64 count;
	double daySum;
	double valueSum;
	double dayMean;
	double valueMean;
	double dayDeviation;
	double valueDeviation;
	double correlation;
};

class cSC4HistoryWarehouse
{
public:
	bool GetCount(unsigned long id, const cIGZDate &from, const cIGZDate &to, float &count);
	bool GetTrend(unsigned long id, const cIGZDate &from, const cIGZDate &to, float &slope, float &value);
	bool GetPoint(unsigned long id, const cIGZDate &date, float &value);

	char pad_0x00[0x0c];
	tHistoryMap_00476160 histories;
};

#pragma code_seg(".text$004756C0")
void cHistoryRegression_00476160::ComputeMeans()
{
	tHistoryList_00476160::iterator it = first;
	daySum = 0.0;
	valueSum = 0.0;
	count = 0;
	for (; it != last; ++it)
	{
		++count;
		valueSum += (double)it->value;
		daySum += (double)((int)(it->day - baseDay));
	}
	__int64 n = count;
	dayMean = n ? daySum / (double)n : 0.0;
	valueMean = n ? valueSum / (double)n : 0.0;
}
#pragma code_seg()

#pragma code_seg(".text$00475770")
void cHistoryRegression_00476160::ComputeDeviations()
{
	double daySquares = DAT_00a80990_00476160;
	double valueSquares = DAT_00a80990_00476160;
	for (tHistoryList_00476160::iterator it = first; it != last; ++it)
	{
		double dayDelta = (double)((int)(it->day - baseDay)) - dayMean;
		daySquares += dayDelta * dayDelta;
		double valueDelta = (double)it->value - valueMean;
		valueSquares += valueDelta * valueDelta;
	}
	dayDeviation = count != 0 ? sqrt(daySquares / (double)count) : DAT_00a80990_00476160;
	valueDeviation = count != 0 ? sqrt(valueSquares / (double)count) : DAT_00a80990_00476160;
}
#pragma code_seg()

#pragma code_seg(".text$00475820")
void cHistoryRegression_00476160::ComputeCorrelation()
{
	double sum = 0.0;
	if (dayDeviation != 0.0 && valueDeviation != 0.0)
	{
		__int64 n = count;
		if (n != 0)
		{
			for (tHistoryList_00476160::iterator it = first; it != last; ++it)
				sum += (((double)((int)(it->day - baseDay)) - dayMean) * (1.0 / dayDeviation)) * (((double)it->value - valueMean) * (1.0 / valueDeviation));
			correlation = sum / (double)n;
			return;
		}
	}
	correlation = 0.0;
}
#pragma code_seg()

#pragma code_seg(".text$00475B00")
cHistoryRange_00476160::cHistoryRange_00476160(tHistoryList_00476160 *history, const cIGZDate &from, const cIGZDate &to, bool expand)
{
	points = history;
	bool foundLo = false;
	bool foundHi = false;
	baseDay = from.DayNumber();
	if (expand && !history->empty())
	{
		unsigned lastDay = history->back().day;
		if (from.DayNumber() > lastDay)
		{
			first = last = history->end();
			if (first != history->begin())
				--first;
			return;
		}
		unsigned firstDay = history->front().day;
		if (to.DayNumber() < firstDay)
		{
			first = last = history->begin();
			if (last != history->end())
				++last;
			return;
		}
	}
	for (tHistoryList_00476160::iterator it = history->begin(); it != history->end(); ++it)
	{
		if (!foundLo)
		{
			cRZDate_00476160 toDate(to);
			if (it->day > toDate.day)
			{
				if (expand)
				{
					first = last = it;
					if (first != history->begin())
						--first;
					if (last != history->end())
						++last;
					return;
				}
				break;
			}
			cRZDate_00476160 fromDate(from);
			if (it->day < fromDate.day)
				continue;
			first = it;
			foundLo = true;
		}
		if (!foundHi)
		{
			cRZDate_00476160 toDate(to);
			if (it->day > toDate.day)
			{
				last = it;
				foundHi = true;
				tHistoryList_00476160::iterator next = first;
				if (next != history->end())
					++next;
				if (expand && next == it)
				{
					if (first != history->begin())
						--first;
					if (last != history->end())
						++last;
				}
			}
		}
		if (foundLo && foundHi)
			break;
	}
	if (!foundLo)
		first = history->end();
	if (!foundHi)
		last = history->end();
}
#pragma code_seg()

#pragma code_seg(".text$00475CC0")
bool cHistoryRegression_00476160::Evaluate(float &slope, float &value)
{
	if (first == points->end())
		return false;
	if (dayDeviation == 0.0)
	{
		slope = 0.0f;
		value = (float)first->value;
		return true;
	}
	double ratio = valueDeviation / dayDeviation * correlation;
	slope = (float)ratio;
	value = (float)((valueSum - ratio * daySum) / count);
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$00476160")
bool cSC4HistoryWarehouse::GetCount(unsigned long id, const cIGZDate &from, const cIGZDate &to, float &count)
{
	tHistoryMap_00476160::iterator it = histories.find(id);
	if (it == histories.end())
		return false;
	cHistoryRegression_00476160 range(&it->second.points, from, to, true);
	count = (float)range.count;
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$004761F0")
bool cSC4HistoryWarehouse::GetTrend(unsigned long id, const cIGZDate &from, const cIGZDate &to, float &slope, float &value)
{
	tHistoryMap_00476160::iterator it = histories.find(id);
	if (it == histories.end())
		return false;
	cHistoryRegression_00476160 range(&it->second.points, from, to, true);
	return range.Evaluate(slope, value);
}
#pragma code_seg()

#pragma code_seg(".text$00476490")
bool cSC4HistoryWarehouse::GetPoint(unsigned long id, const cIGZDate &date, float &value)
{
	tHistoryMap_00476160::iterator it = histories.find(id);
	if (it == histories.end())
		return false;
	cHistoryRegression_00476160 range(&it->second.points, date, date, true);
	float slope;
	return range.Evaluate(slope, value);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
