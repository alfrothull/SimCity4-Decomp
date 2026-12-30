// cSC4TrafficSimulator: builds the congestion, noise and junction statistics maps, one cell at a time until the time slice is over.
#include <algorithm>
#include <hash_map>
#include <vector>
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

__int64 ReadTimeStamp();                            // rdtsc, expanded in the binary
class cSC4LimitTimer
{
public:
	// Portable form of the integrated function (the binary reads the counter with an rdtsc instruction). The body is visible
	// because the caller keeps the step count in edi across this call although the call gets the address of the same object.
	__declspec(noinline) bool IsExpired() const { return mLimit - ReadTimeStamp() < 0; }
private:
	__int64 mLimit;
};

struct cAdaptiveStep
{
	uint32_t step;
	int bias;
	cAdaptiveStep() : step(0x400), bias(0) {}
	void Adjust(uint32_t count)
	{
		int rounds = count >> 10;
		if (rounds != 0)
		{
			if (rounds > 20)
			{
				if (++bias >= 16)
				{
					bias = 0;
					if (step > 1)
						step >>= 1;
				}
			}
			else if (rounds < 5)
			{
				if (--bias <= -4)
				{
					bias = 0;
					if (step < 0x400)
						step *= 2;
				}
			}
		}
	}
};
class cTimedWork
{
public:
	cTimedWork(const cSC4LimitTimer &limit, cAdaptiveStep &adaptiveStep)
		: mTimer(limit), mCount(0), mStep(adaptiveStep.step), mDone(false), mAdaptiveStep(&adaptiveStep) {}
	bool IsExpired()
	{
		mCount += mStep;
		return IsCheckDue() && mTimer.IsExpired();
	}
	bool IsCheckDue() const { return (mCount & 0x3ff) == 0; }
	uint32_t GetCount() const { return mCount; }
	void Finish() { mAdaptiveStep->Adjust(GetCount()); }
private:
	cSC4LimitTimer mTimer;
	uint32_t mCount;
	uint32_t mStep;
	bool mDone;
	cAdaptiveStep *mAdaptiveStep;
};

template <class T> class cSC4SimGrid
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void Clear();                           // +0x30
	virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual std::vector<std::vector<T> > &GetData();   // +0x60
};
typedef std::vector<std::vector<float> > tFloatCells;

struct cCurvePoint { float x, y, baseX, baseY, slope; };    // 0x14 bytes, the segment that ends at x (see 0x005F4250)
struct cSC4ResponseCurve                            // 0x10 bytes
{
	std::vector<cCurvePoint> points;
	int count;
	float GetOutputValue(float x);                  // 0x005F4250
};

struct SC4Percentage
{
	SC4Percentage() : value(0.0f) {}
	SC4Percentage(float newValue) : value(newValue) {}
	operator float() const { return value; }
	SC4Percentage &operator=(float v) { value = v; return *this; }
	SC4Percentage &operator+=(float v) { value += v; return *this; }
	SC4Percentage &operator/=(float v) { value /= v; return *this; }
	float value;
};
// value of the map of 0x006D90F0
struct tJunctionTraffic
{
	int field_0x00;
	float traffic;                                  // +0x04
	int field_0x08;
	float capacity;                                 // +0x0c
	uint8_t networks;                               // +0x10, one bit per network
	SC4Percentage publishedTraffic;                         // +0x14
	SC4Percentage congestion;                               // +0x18
	std::vector<int> field_0x1c;
	int field_0x28;
	float costPerTraveller;                         // +0x2c
	bool stopsCars;                                 // +0x30
	float GetLoad() const { return traffic / capacity; }
	bool HasNetwork(int network) const { return (networks & (1 << network)) != 0; }
};
typedef std::hash_map<unsigned long, tJunctionTraffic> tJunctionMap;

struct tCellConnection
{
	float speed;                                    // name as in 0x0071B9A0; here volume * speed is the load, so it acts as 1 / capacity
	uint8_t pathCount;                              // +0x04
	uint8_t network;                                // +0x05
	uint8_t travelType;                             // +0x06
	uint8_t flags;                                  // +0x07, bit 0 = one way
	char pad_0x08[0x14 - 8];
	tCellConnection *next;                          // +0x14
	bool IsOneWay() const { return (flags & 1) != 0; }
	int GetNetwork() const { return network; }
	int GetTravelType() const { return travelType; }
	int GetPathCount() const { return pathCount; }
};

struct tCellIterator
{
	bool IsFinished() const { return state == 2; }
	char state;                                     // 0 = new, 1 = running, 2 = finished
	int x, z;
	int step;
	int firstX, firstZ;
	int lastX, lastZ;
	bool Next()
	{
		if (state == 0)
			state = 1;
		else
		{
			x += step;
			if (x > lastX)
			{
				x = firstX;
				z += step;
				if (z > lastZ)
				{
					state = 2;
					return false;
				}
			}
		}
		return true;
	}
};

struct tNetworkLoad { float sum; int overloaded; int x; int z; float peak; };
struct tJunctionLoad
{
	uint16_t count;
	SC4Percentage sum;
	int x, z;                                       // cell of the minimum
	SC4Percentage minimum;
	void Record(const SC4Percentage &load, int cellX, int cellZ)
	{
		sum += load;
		count++;
		if (load < minimum)
		{
			minimum = load;
			x = cellX;
			z = cellZ;
		}
	}
};
struct tPendingCell { int field_0x00, field_0x04, field_0x08; };   // element of 0x007AD7A0

inline int RoundToInt(float value)
{
	float shifted = value + 12582912.0f;
	return *reinterpret_cast<int *>(&shifted) - 0x4b400000;
}

template <class T> class cHeldPtr
{
public:
	T *operator->() const { return p; }
	T *p;
};

// codegen-only: the cell getters and the small tests below; written out in the loop, some registers differ; known only from the bytes
struct tCell
{
	int x, z;
	tCell(int cellX, int cellZ) : x(cellX), z(cellZ) {}
};
template <class T> inline T &CellAt(std::vector<std::vector<T> > &cells, tCell cell) { return cells[cell.x][cell.z]; }
template <class T> inline T GetCell(const std::vector<std::vector<T> > &cells, tCell cell) { return cells[cell.x][cell.z]; }
inline int AtMost(int value, int limit) { return std::min(value, limit); }
inline uint8_t ToNoise(uint16_t traffic, float scale) { return AtMost(RoundToInt(traffic * scale), 255); }
// the noise map has one value for 4 x 4 cells
inline bool StartsNoiseCell(int cell) { return (cell & 3) == 0; }
inline bool CountsForCongestion(int type) { return type != 3 && type != 2; }
inline bool IsRoadTraffic(int type) { return type == 1 || type == 2; }

class cSC4TrafficSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual float GetCarTrafficAt(int x, int z);    // +0x2c
	bool WorkOnCreateMaps(const cSC4LimitTimer &limit);
	bool IsPeak(int network, float load) const { return mPeak[network] < load; }
	void CountCell(int network) { mCells[network]++; }
	tFloatCells &GetVolumeCells(int type) { return mVolumeGrids[type]->GetData(); }
private:
	uint16_t GetBackgroundTraffic(int x, int z);    // 0x00714AA0
	void AddAccidentRisk(int x, int z, float risk); // 0x00716950
	void UpdateTotals();                            // 0x0070D8A0
	void PublishTotals();                           // 0x0070DA40

	char pad_0x004[0x30 - 0x4];
	cHeldPtr<cSC4SimGrid<uint16_t> > mGrid_0x30;              // +0x030
	cHeldPtr<cSC4SimGrid<float> > mCongestionGrid;            // +0x034
	char pad_0x038[4];
	cHeldPtr<cSC4SimGrid<uint8_t> > mTrafficNoiseGrid;        // +0x03c, one value for 4 x 4 cells
	char pad_0x040[0x7c - 0x40];
	std::vector<std::vector<tCellConnection *> > mConnections;   // +0x07c
	char pad_0x088[0x130 - 0x88];
	std::vector<tPendingCell> mPending;             // +0x130
	std::vector<tPendingCell> mCurrent;             // +0x13c
	char pad_0x148[0x164 - 0x148];
	std::vector<cHeldPtr<cSC4SimGrid<float> > > mVolumeGrids; // +0x164, by travel type
	char pad_0x170[4];
	cHeldPtr<cSC4SimGrid<float> > mLoadGrid;                  // +0x174
	char pad_0x178[0x1e4 - 0x178];
	tNetworkLoad mPublishedLoad[14];                // +0x1e4
	uint16_t mPublishedCells[14];                   // +0x2fc
	char pad_0x318[4];
	tJunctionLoad mPublishedJunctionLoad[12];       // +0x31c
	char pad_0x40c[0x440 - 0x40c];
	tNetworkLoad mLoad[14];                         // +0x440, by network, 13 = one-way roads
	uint16_t mCells[14];                            // +0x558
	char pad_0x574[4];
	tJunctionLoad mJunctionLoad[12];                // +0x578
	char pad_0x668[0x67c - 0x668];
	float mPeak[14];                                // +0x67c
	uint32_t mLoadCount[14];                        // +0x6b4
	char pad_0x6ec[0x704 - 0x6ec];
	cHeldPtr<cSC4SimGrid<unsigned long> > mJunctionGrid;      // +0x704
	char pad_0x708[4];
	tJunctionMap mJunctions;                        // +0x70c
	char pad_0x720[0x740 - 0x720];
	uint32_t mCellCount[13];                        // +0x740
	char pad_0x774[0x818 - 0x774];
	tCellIterator *mCellIterator;                   // +0x818
	char pad_0x81c[0x97c - 0x81c];
	float mVolumeDecay;                             // +0x97c
	char pad_0x980[0xd0c - 0x980];
	float mNoiseScale;                              // +0xd0c
	char pad_0xd10[0xd30 - 0xd10];
	cSC4ResponseCurve mLoadToRisk;                  // +0xd30
	cSC4ResponseCurve mSpeedToRisk;                 // +0xd40
};

#pragma code_seg(".text$0071A0C0")
bool cSC4TrafficSimulator::WorkOnCreateMaps(const cSC4LimitTimer &limit)
{
	const int kOneWayRoads = 13;	// the entry after the 13 networks
	static cAdaptiveStep sAdaptiveStep;
	cTimedWork work(limit, sAdaptiveStep);

	std::vector<std::vector<uint16_t> > &cells_0x30 = mGrid_0x30->GetData();	// read in the binary too, never used
	tFloatCells &congestionCells = mCongestionGrid->GetData();
	std::vector<std::vector<uint8_t> > &noiseCells = mTrafficNoiseGrid->GetData();
	tFloatCells &loadCells = mLoadGrid->GetData();
	tFloatCells *volumeCells[6];
	for (int i = 0; i < 6; i++)
		volumeCells[i] = &GetVolumeCells(i);
	std::vector<std::vector<unsigned long> > &junctionIDs = mJunctionGrid->GetData();
	mTrafficNoiseGrid->Clear();

	while (!work.IsExpired())
	{
		tCellIterator *cell = mCellIterator;
		if (cell->IsFinished() || !cell->Next())
		{
			int network = 0;
			do
			{
				if (mLoadCount[network])
					mLoad[network].sum /= mLoadCount[network];
				mPublishedLoad[network] = mLoad[network];
			} while (++network < 13);
			if (mLoadCount[kOneWayRoads])
				mLoad[kOneWayRoads].sum /= mLoadCount[kOneWayRoads];
			mPublishedLoad[kOneWayRoads] = mLoad[kOneWayRoads];
			network = 0;
			do
			{
				if (mJunctionLoad[network].count)
					mJunctionLoad[network].sum /= mJunctionLoad[network].count;
				mPublishedJunctionLoad[network] = mJunctionLoad[network];
			} while (++network < 12);
			network = 0;
			do
			{
				mPublishedCells[network] = mCells[network];
				mCellCount[network] = mCells[network];
			} while (++network < 13);
			UpdateTotals();
			PublishTotals();
			mCurrent = mPending;
			mPending.clear();
			work.Finish();
			return true;
		}
		int z = cell->z;
		int x = cell->x;
		const tCell position(x, z);
		float &congestion = CellAt(congestionCells, position);
		float &load = CellAt(loadCells, position);
		congestion = 0.0f;
		load = 0.0f;
		if (StartsNoiseCell(x) && StartsNoiseCell(z))
		{
			int noiseX = x >> 2;
			int noiseZ = z >> 2;
			uint16_t traffic = GetBackgroundTraffic(noiseX, noiseZ);
			CellAt(noiseCells, tCell(noiseX, noiseZ)) = ToNoise(traffic, mNoiseScale);
		}
		bool connected = false;
		for (int travelType = 0; travelType < 6; travelType++)
		{
			for (tCellConnection *connection = GetCell(mConnections, position); connection; connection = connection->next)
			{
				if (connection->GetTravelType() == travelType)
				{
					float &volume = CellAt(*volumeCells[travelType], position);
					if (CountsForCongestion(travelType) && volume > congestion)
						congestion = volume;
					float networkLoad = volume * connection->speed;
					if (networkLoad > load)
						load = networkLoad;
					if (IsRoadTraffic(travelType) && connection->GetPathCount() > 3)
					{
						float risk = mLoadToRisk.GetOutputValue(networkLoad);
						if (risk > 0.0f)
						{
							risk = mSpeedToRisk.GetOutputValue(1.0f / connection->speed) * risk;
							if (risk > 0.0f)
								AddAccidentRisk(x, z, risk);
						}
					}
					int network = connection->GetNetwork();
					if (!connection->IsOneWay())
					{
						mLoad[network].sum += networkLoad;
						mLoadCount[network]++;
						if (IsPeak(network, networkLoad))
						{
							mPeak[network] = networkLoad;
							mLoad[network].z = z;
							mLoad[network].x = x;
							mLoad[network].peak = networkLoad;
						}
						if (networkLoad > 1.0f)
							mLoad[network].overloaded++;
						CountCell(network);
					}
					else
					{
						mLoad[kOneWayRoads].sum += networkLoad;
						mLoadCount[kOneWayRoads]++;
						if (IsPeak(kOneWayRoads, networkLoad))
						{
							mPeak[kOneWayRoads] = networkLoad;
							mLoad[kOneWayRoads].x = x;
							mLoad[kOneWayRoads].z = z;
							mLoad[kOneWayRoads].peak = networkLoad;
						}
						if (networkLoad > 1.0f)
							mLoad[kOneWayRoads].overloaded++;
						CountCell(kOneWayRoads);
					}
					volume = mVolumeDecay * volume;
					if (travelType == 1)
						volume = GetCarTrafficAt(x, z) + volume;
					connected = true;
					break;
				}
			}
		}
		unsigned long junctionID = junctionIDs[x][z];
		if (junctionID)
		{
			tJunctionTraffic &junction = mJunctions[junctionID];
			junction.publishedTraffic = junction.traffic;
			float junctionLoad = junction.GetLoad();
			if (junctionLoad > load)
				load = junctionLoad;
			SC4Percentage relative = std::min(junctionLoad, 1.0f);
			junction.congestion = relative;
			int network = 0;
			do
			{
				if (junction.HasNetwork(network))
				{
					tJunctionLoad &total = mJunctionLoad[network];
					total.Record(relative, x, z);
				}
			} while (++network < 12);
		}
		else if (!connected)
			continue;
		if (congestion < 1.0f)
			congestion = 1.0f;
	}
	work.Finish();
	return false;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
