// flags: o1
// cRZDiskRadioStation::OnIdle: picks what the radio plays next. While the radio is silent it starts a timer;
// four seconds later the station takes the next entry of its cycle (a list of selection kinds) and starts a
// selection of that kind if the station has one; kinds 1 to 3 only by chance (50, 10 and 10 percent).
#include <vector>
#include <stdlib.h>
#include "gzcom.h"

class cIGZString;

// the radio as the station sees it (placeholder slots are named after their offset)
class cIGZRadio : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual int GetVolume() = 0;   // +0x3C
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual bool IsPlaying() = 0;   // +0x88
};

struct cSpinTimer
{
	uint32_t GetElapsed();   // 0x00890198
	void ResetTimer();       // 0x0088FF0A
	void RestartTimer();     // 0x008905C4
	uint32_t body[6];
};

class cRZDiskRadioStation : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool OnIdle();
	virtual bool SetRadio(cIGZRadio *radio);
	virtual void SetStation();
	virtual void UnsetStation();
	virtual void GetStationCallSign(unsigned char *out);
	virtual void GetStationDescription(cIGZString *out);
	virtual bool IsOnTheAir();                               // +0x2C
	virtual void SetPlaylistMode(uint32_t mode);
	virtual void SetShuffleStrategy(uint32_t strategy);
	virtual void vfn_0x38();
	virtual ~cRZDiskRadioStation();
	virtual void LoadAllPlaylists();
	virtual void vfn_0x44();
	virtual void ShufflePlayList(void *dir, void *items, int strategy);
	virtual void ShuffleCycle();                             // +0x4C
	virtual bool IsCycleTypePresent(uint32_t kind);          // +0x50
	virtual void MoveToNextPlaylistItem(uint32_t kind);
	virtual bool vfn_0x58();
	virtual bool StartPlayingNextSelectionOfGivenType(uint32_t kind);   // +0x5C

protected:
	uint32_t refCount;             // +0x04
	bool onTheAir;                 // +0x08
	uint32_t unknown0C;            // +0x0C
	std::vector<uint32_t> cycle;   // +0x10
	uint32_t cycleIndex;           // +0x1C
	uint32_t repeatCount;          // +0x20
	bool waiting;                  // +0x24
	cSpinTimer timer;              // +0x28
	cIGZRadio *radio;              // +0x40
};

// codegen-only: the casts of the random numbers to unsigned; known only from the bytes
#pragma code_seg(".text$008D2CFD")
bool cRZDiskRadioStation::OnIdle()
{
	if (!IsOnTheAir())
		return true;
	if (!radio->GetVolume())
		return true;
	if (radio->IsPlaying())
		return true;

	if (waiting)
	{
		if (timer.GetElapsed() < 4000)
			return true;

		// three times out of four an entry of kind 0 is played once more
		if (cycle[cycleIndex] == 0 && IsCycleTypePresent(0) && static_cast<uint32_t>(rand() % 100) < 75)
		{
			++repeatCount;
			waiting = false;
			StartPlayingNextSelectionOfGivenType(0);
			return true;
		}

		if (++cycleIndex == cycle.size())
		{
			ShuffleCycle();
			cycleIndex = 0;
		}
		uint32_t kind = cycle[cycleIndex];
		if (kind == 0)
		{
			if (IsCycleTypePresent(0))
			{
				waiting = false;
				StartPlayingNextSelectionOfGivenType(0);
			}
		}
		else if (kind == 1)
		{
			if (static_cast<uint32_t>(rand() % 100) < 50 && IsCycleTypePresent(1))
			{
				waiting = false;
				StartPlayingNextSelectionOfGivenType(1);
			}
		}
		else if (kind == 2)
		{
			if (static_cast<uint32_t>(rand() % 100) < 10 && IsCycleTypePresent(2))
			{
				waiting = false;
				StartPlayingNextSelectionOfGivenType(2);
			}
		}
		else if (kind == 3)
		{
			if (static_cast<uint32_t>(rand() % 100) < 10 && IsCycleTypePresent(3))
			{
				waiting = false;
				StartPlayingNextSelectionOfGivenType(3);
			}
		}
		return true;
	}

	if (!radio->IsPlaying())
	{
		waiting = true;
		timer.ResetTimer();
		timer.RestartTimer();
	}
	return true;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
