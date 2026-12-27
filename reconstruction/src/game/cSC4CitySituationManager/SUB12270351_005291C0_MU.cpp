#include <hash_set>
#include <list>
struct cISC4Automaton_005291C0
{
	virtual bool QueryInterface(unsigned int id, void **out); virtual unsigned int AddRef(); virtual unsigned int Release();
};
struct cISC4CitySituationAdvice_005291C0
{
	virtual void vfn_0x00_005291C0(); virtual void vfn_0x04_005291C0(); virtual void vfn_0x08_005291C0(); virtual void vfn_0x0c_005291C0(); virtual void vfn_0x10_005291C0(); virtual void vfn_0x14_005291C0(); virtual void vfn_0x18_005291C0(); virtual void vfn_0x1c_005291C0(); virtual void vfn_0x20_005291C0(); virtual void vfn_0x24_005291C0(); virtual void vfn_0x28_005291C0(); virtual void vfn_0x2c_005291C0(); virtual void vfn_0x30_005291C0(); virtual void vfn_0x34_005291C0(); virtual void vfn_0x38_005291C0(); virtual void vfn_0x3c_005291C0(); virtual void vfn_0x40_005291C0(); virtual void vfn_0x44_005291C0(); virtual void vfn_0x48_005291C0(); virtual void vfn_0x4c_005291C0(); virtual void vfn_0x50_005291C0(); virtual void vfn_0x54_005291C0(); virtual void vfn_0x58_005291C0(); virtual void vfn_0x5c_005291C0(); virtual void vfn_0x60_005291C0(); virtual void vfn_0x64_005291C0(); virtual void vfn_0x68_005291C0(); virtual void vfn_0x6c_005291C0(); virtual void vfn_0x70_005291C0(); virtual void vfn_0x74_005291C0(); virtual void vfn_0x78_005291C0(); virtual void vfn_0x7c_005291C0(); virtual void vfn_0x80_005291C0(); virtual void vfn_0x84_005291C0(); virtual void vfn_0x88_005291C0(); virtual void vfn_0x8c_005291C0(); virtual void vfn_0x90_005291C0(); virtual void vfn_0x94_005291C0(); virtual void vfn_0x98_005291C0(); virtual void vfn_0x9c_005291C0(); virtual void vfn_0xa0_005291C0(); virtual void vfn_0xa4_005291C0(); virtual void vfn_0xa8_005291C0(); virtual void vfn_0xac_005291C0(); virtual void vfn_0xb0_005291C0(); virtual void vfn_0xb4_005291C0(); virtual void vfn_0xb8_005291C0(); virtual void vfn_0xbc_005291C0(); virtual void vfn_0xc0_005291C0(); virtual void vfn_0xc4_005291C0(); virtual void vfn_0xc8_005291C0(); virtual void vfn_0xcc_005291C0(); virtual void vfn_0xd0_005291C0();
	virtual bool IsAutomatonRelevant(cISC4Automaton_005291C0 *automaton);          // +0xd4
};
struct AutomatonRef_005291C0
{
	AutomatonRef_005291C0(const AutomatonRef_005291C0 &other);
	~AutomatonRef_005291C0();
	AutomatonRef_005291C0 &operator=(cISC4Automaton_005291C0 *other);             // 0x5447B0
	void Reset()
	{
		if (p)
		{
			cISC4Automaton_005291C0 *old = p;
			p = 0;
			old->Release();
		}
	}
	operator cISC4Automaton_005291C0 *() const { return p; }
	cISC4Automaton_005291C0 *p;
};
struct tTrackedAutomaton_005291C0
{
	cISC4CitySituationAdvice_005291C0 *advice;
	AutomatonRef_005291C0 automaton;
	int indicator;
	bool operator<(const tTrackedAutomaton_005291C0 &other) const;       // 0x524A50
};
struct AutomatonHash_005291C0 { size_t operator()(const cISC4Automaton_005291C0 *automaton) const { return (size_t)automaton; } };
class cSC4CitySituationManager_005291C0
{
public:
	virtual void vfn_0x00_005291C0(); virtual void vfn_0x04_005291C0(); virtual void vfn_0x08_005291C0(); virtual void vfn_0x0c_005291C0(); virtual void vfn_0x10_005291C0(); virtual void vfn_0x14_005291C0(); virtual void vfn_0x18_005291C0(); virtual void vfn_0x1c_005291C0(); virtual void vfn_0x20_005291C0(); virtual void vfn_0x24_005291C0(); virtual void vfn_0x28_005291C0(); virtual void vfn_0x2c_005291C0(); virtual void vfn_0x30_005291C0(); virtual void vfn_0x34_005291C0(); virtual void vfn_0x38_005291C0(); virtual void vfn_0x3c_005291C0(); virtual void vfn_0x40_005291C0(); virtual void vfn_0x44_005291C0(); virtual void vfn_0x48_005291C0(); virtual void vfn_0x4c_005291C0(); virtual void vfn_0x50_005291C0(); virtual void vfn_0x54_005291C0(); virtual void vfn_0x58_005291C0(); virtual void vfn_0x5c_005291C0(); virtual void vfn_0x60_005291C0(); virtual void vfn_0x64_005291C0(); virtual void vfn_0x68_005291C0();
	virtual unsigned char GetMaxCSI_005291C0();                          // +0x6c
	char pad_0x004[0xa04 - 4];
	std::list<tTrackedAutomaton_005291C0> slots;                         // +0xa04
	std::hash_set<cISC4Automaton_005291C0 *, AutomatonHash_005291C0> trackedAutomata;   // +0xa08
	bool CanPlayerDrive_005291C0(cISC4Automaton_005291C0 *automaton);             // 0x5245F0
	void TrackAutomaton_005291C0(cISC4Automaton_005291C0 *automaton, int *indicator, bool track);   // 0x528ED0
	void HandleInsertAutomaton(cISC4Automaton_005291C0 *automaton);
};
#pragma code_seg(".text$005291C0")
void cSC4CitySituationManager_005291C0::HandleInsertAutomaton(cISC4Automaton_005291C0 *automaton)
{
	if (!CanPlayerDrive_005291C0(automaton))
		return;
	unsigned int isTracked = trackedAutomata.count(automaton);
	unsigned char maxCount = GetMaxCSI_005291C0();
	unsigned int used = 0;
	std::list<tTrackedAutomaton_005291C0>::iterator end = slots.end();
	for (std::list<tTrackedAutomaton_005291C0>::iterator it = slots.begin(); it != end; ++it)
	{
		tTrackedAutomaton_005291C0 &slot = *it;
		if (slot.automaton == automaton)
			return;
		if (slot.automaton)
		{
			used++;
			if (used >= maxCount)
				return;
		}
		if (!slot.automaton && slot.advice->IsAutomatonRelevant(automaton))
		{
			if (!isTracked)
			{
				TrackAutomaton_005291C0(automaton, &slot.indicator, true);
				slot.automaton = automaton;
				return;
			}
			std::list<tTrackedAutomaton_005291C0>::iterator next = it;
			for (++next; next != end; ++next)
			{
				tTrackedAutomaton_005291C0 &other = *next;
				if (other.automaton == automaton && other < slot)
				{
					slot.automaton = automaton;
					slot.indicator = other.indicator;
					other.automaton.Reset();
					other.indicator = 0;
					return;
				}
			}
			return;
		}
	}
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
