#ifndef SC4_CISC4CRIMESIMULATOR_H
#define SC4_CISC4CRIMESIMULATOR_H
// cISC4CrimeSimulator: 14 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <vector>
#include "gzcom.h"

class cISC4Automaton;
class cISC4PropOccupant;
template <class T> class cISC4SimGrid;
struct cS3DVector3;

class cISC4CrimeSimulator : public cIGZUnknown
{
public:
	class tCrimeEvent;

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4SimGrid<uint8_t> *GetCrimeGrid() = 0;
	virtual uint32_t GetAverageCrime() = 0;
	virtual uint32_t GetMonthlyCrimeCount() = 0;
	virtual bool GetCrimeHotspot(uint8_t *unknown1, int32_t *unknown2, int32_t *unknown3) = 0;
	virtual cISC4Automaton *GetNearestCrimeSim(const cS3DVector3 &unknown1, float unknown2) = 0;
	virtual cISC4PropOccupant *GetNearestCrimeProp(const cS3DVector3 &unknown1, float unknown2) = 0;   // slot 10
	virtual bool GetCrimeIncidentArray(std::vector<tCrimeEvent> &vector) = 0;
	virtual bool SetVisualsCreated(uint32_t unknown1, bool unknown2) = 0;
	virtual bool GetVisualsCreated(uint32_t unknown1) = 0;
};

#endif
