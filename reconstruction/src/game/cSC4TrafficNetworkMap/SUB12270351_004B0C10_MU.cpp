#include <list>
#include <vector>
#include <hash_map>
typedef unsigned int uint32_t;
struct cS3DVector3_004B0C10
{
	float x, y, z;
	cS3DVector3_004B0C10(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};
struct cISC4Occupant_004B0C10
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_004B0C10(); virtual void vfn_0x10_004B0C10(); virtual void vfn_0x14_004B0C10(); virtual void vfn_0x18_004B0C10();
	virtual uint32_t GetType();                             // +0x1c
	virtual void GetPosition(cS3DVector3_004B0C10 *position);        // +0x20
	virtual void vfn_0x24_004B0C10(); virtual void vfn_0x28_004B0C10(); virtual void vfn_0x2c_004B0C10(); virtual void vfn_0x30_004B0C10(); virtual void vfn_0x34_004B0C10(); virtual void vfn_0x38_004B0C10(); virtual void vfn_0x3c_004B0C10(); virtual void vfn_0x40_004B0C10(); virtual void vfn_0x44_004B0C10(); virtual void vfn_0x48_004B0C10(); virtual void vfn_0x4c_004B0C10(); virtual void vfn_0x50_004B0C10(); virtual void vfn_0x54_004B0C10();
	virtual bool IsOccupantGroup(uint32_t group);           // +0x58
};
struct cISC4NetworkOccupant_004B0C10
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_004B0C10(); virtual void vfn_0x10_004B0C10(); virtual void vfn_0x14_004B0C10(); virtual void vfn_0x18_004B0C10(); virtual void vfn_0x1c_004B0C10(); virtual void vfn_0x20_004B0C10(); virtual void vfn_0x24_004B0C10(); virtual void vfn_0x28_004B0C10(); virtual void vfn_0x2c_004B0C10(); virtual void vfn_0x30_004B0C10(); virtual void vfn_0x34_004B0C10(); virtual void vfn_0x38_004B0C10(); virtual void vfn_0x3c_004B0C10(); virtual void vfn_0x40_004B0C10(); virtual void vfn_0x44_004B0C10(); virtual void vfn_0x48_004B0C10(); virtual void vfn_0x4c_004B0C10(); virtual void vfn_0x50_004B0C10(); virtual void vfn_0x54_004B0C10();
	virtual bool IsOfType(uint32_t flag);             // +0x58
	virtual void vfn_0x5c_004B0C10(); virtual void vfn_0x60_004B0C10(); virtual void vfn_0x64_004B0C10(); virtual void vfn_0x68_004B0C10(); virtual void vfn_0x6c_004B0C10(); virtual void vfn_0x70_004B0C10(); virtual void vfn_0x74_004B0C10(); virtual void vfn_0x78_004B0C10(); virtual void vfn_0x7c_004B0C10(); virtual void vfn_0x80_004B0C10(); virtual void vfn_0x84_004B0C10(); virtual void vfn_0x88_004B0C10(); virtual void vfn_0x8c_004B0C10(); virtual void vfn_0x90_004B0C10(); virtual void vfn_0x94_004B0C10(); virtual void vfn_0x98_004B0C10(); virtual void vfn_0x9c_004B0C10(); virtual void vfn_0xa0_004B0C10(); virtual void vfn_0xa4_004B0C10(); virtual void vfn_0xa8_004B0C10(); virtual void vfn_0xac_004B0C10(); virtual void vfn_0xb0_004B0C10(); virtual void vfn_0xb4_004B0C10(); virtual void vfn_0xb8_004B0C10(); virtual void vfn_0xbc_004B0C10();
	virtual cISC4Occupant_004B0C10 *AsOccupant();                    // +0xc0
};
struct cISC4Automaton_004B0C10
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_004B0C10(); virtual void vfn_0x10_004B0C10();
	virtual cISC4Occupant_004B0C10 *AsOccupant();                   // +0x14
};
struct cISC4OccupantFilter_004B0C10
{
	virtual void vfn_0x00_004B0C10(); virtual void vfn_0x04_004B0C10(); virtual void vfn_0x08_004B0C10();
	virtual bool IsOccupantIncluded(cISC4Occupant_004B0C10 *occupant);   // +0x0c
};
struct cIGZMessage2Standard_004B0C10
{
	virtual void vfn_0x00_004B0C10(); virtual void vfn_0x04_004B0C10(); virtual void vfn_0x08_004B0C10(); virtual void vfn_0x0c_004B0C10();
	virtual uint32_t GetType();                             // +0x10
	virtual void vfn_0x14_004B0C10(); virtual void vfn_0x18_004B0C10(); virtual void vfn_0x1c_004B0C10(); virtual void vfn_0x20_004B0C10();
	virtual uint32_t GetData1();                            // +0x24
	virtual void *GetVoid1();                               // +0x28
	virtual void vfn_0x2c_004B0C10(); virtual void vfn_0x30_004B0C10(); virtual void vfn_0x34_004B0C10();
	virtual uint32_t GetData2();                            // +0x38
	virtual void vfn_0x3c_004B0C10(); virtual void vfn_0x40_004B0C10(); virtual void vfn_0x44_004B0C10(); virtual void vfn_0x48_004B0C10();
	virtual uint32_t GetData3();                            // +0x4c
	virtual void vfn_0x50_004B0C10(); virtual void vfn_0x54_004B0C10(); virtual void vfn_0x58_004B0C10(); virtual void vfn_0x5c_004B0C10(); virtual void vfn_0x60_004B0C10(); virtual void vfn_0x64_004B0C10(); virtual void vfn_0x68_004B0C10(); virtual void vfn_0x6c_004B0C10(); virtual void vfn_0x70_004B0C10(); virtual void vfn_0x74_004B0C10(); virtual void vfn_0x78_004B0C10(); virtual void vfn_0x7c_004B0C10();
	virtual cISC4NetworkOccupant_004B0C10 *GetIGZUnknown();               // +0x80
};
struct cISC4City_004B0C10
{
	virtual void vfn_0x00_004B0C10(); virtual void vfn_0x04_004B0C10(); virtual void vfn_0x08_004B0C10(); virtual void vfn_0x0c_004B0C10(); virtual void vfn_0x10_004B0C10(); virtual void vfn_0x14_004B0C10(); virtual void vfn_0x18_004B0C10(); virtual void vfn_0x1c_004B0C10(); virtual void vfn_0x20_004B0C10(); virtual void vfn_0x24_004B0C10(); virtual void vfn_0x28_004B0C10(); virtual void vfn_0x2c_004B0C10(); virtual void vfn_0x30_004B0C10(); virtual void vfn_0x34_004B0C10(); virtual void vfn_0x38_004B0C10(); virtual void vfn_0x3c_004B0C10(); virtual void vfn_0x40_004B0C10(); virtual void vfn_0x44_004B0C10(); virtual void vfn_0x48_004B0C10(); virtual void vfn_0x4c_004B0C10(); virtual void vfn_0x50_004B0C10(); virtual void vfn_0x54_004B0C10(); virtual void vfn_0x58_004B0C10(); virtual void vfn_0x5c_004B0C10(); virtual void vfn_0x60_004B0C10(); virtual void vfn_0x64_004B0C10(); virtual void vfn_0x68_004B0C10(); virtual void vfn_0x6c_004B0C10(); virtual void vfn_0x70_004B0C10(); virtual void vfn_0x74_004B0C10(); virtual void vfn_0x78_004B0C10(); virtual void vfn_0x7c_004B0C10(); virtual void vfn_0x80_004B0C10(); virtual void vfn_0x84_004B0C10(); virtual void vfn_0x88_004B0C10(); virtual void vfn_0x8c_004B0C10(); virtual void vfn_0x90_004B0C10(); virtual void vfn_0x94_004B0C10(); virtual void vfn_0x98_004B0C10(); virtual void vfn_0x9c_004B0C10(); virtual void vfn_0xa0_004B0C10(); virtual void vfn_0xa4_004B0C10(); virtual void vfn_0xa8_004B0C10(); virtual void vfn_0xac_004B0C10(); virtual void vfn_0xb0_004B0C10(); virtual void vfn_0xb4_004B0C10(); virtual void vfn_0xb8_004B0C10(); virtual void vfn_0xbc_004B0C10(); virtual void vfn_0xc0_004B0C10(); virtual void vfn_0xc4_004B0C10(); virtual void vfn_0xc8_004B0C10(); virtual void vfn_0xcc_004B0C10(); virtual void vfn_0xd0_004B0C10(); virtual void vfn_0xd4_004B0C10(); virtual void vfn_0xd8_004B0C10(); virtual void vfn_0xdc_004B0C10(); virtual void vfn_0xe0_004B0C10(); virtual void vfn_0xe4_004B0C10(); virtual void vfn_0xe8_004B0C10(); virtual void vfn_0xec_004B0C10(); virtual void vfn_0xf0_004B0C10(); virtual void vfn_0xf4_004B0C10(); virtual void vfn_0xf8_004B0C10(); virtual void vfn_0xfc_004B0C10(); virtual void vfn_0x100_004B0C10(); virtual void vfn_0x104_004B0C10(); virtual void vfn_0x108_004B0C10(); virtual void vfn_0x10c_004B0C10(); virtual void vfn_0x110_004B0C10(); virtual void vfn_0x114_004B0C10(); virtual void vfn_0x118_004B0C10(); virtual void vfn_0x11c_004B0C10(); virtual void vfn_0x120_004B0C10(); virtual void vfn_0x124_004B0C10(); virtual void vfn_0x128_004B0C10(); virtual void vfn_0x12c_004B0C10(); virtual void vfn_0x130_004B0C10(); virtual void vfn_0x134_004B0C10(); virtual void vfn_0x138_004B0C10(); virtual void vfn_0x13c_004B0C10(); virtual void vfn_0x140_004B0C10(); virtual void vfn_0x144_004B0C10(); virtual void vfn_0x148_004B0C10(); virtual void vfn_0x14c_004B0C10(); virtual void vfn_0x150_004B0C10(); virtual void vfn_0x154_004B0C10(); virtual void vfn_0x158_004B0C10(); virtual void vfn_0x15c_004B0C10(); virtual void vfn_0x160_004B0C10(); virtual void vfn_0x164_004B0C10(); virtual void vfn_0x168_004B0C10(); virtual void vfn_0x16c_004B0C10(); virtual void vfn_0x170_004B0C10(); virtual void vfn_0x174_004B0C10(); virtual void vfn_0x178_004B0C10();
	virtual void PositionToCell(float x, float z, int *cellX, int *cellZ);   // +0x17c
};
extern cISC4City_004B0C10 *DAT_00b43cec_004B0C10;
struct cSC4ViewCamera_004B0C10 { char pad_0x00[0xc]; int zoom; char pad_0x10[0x3c - 0x10]; cS3DVector3_004B0C10 position; };   // zoom +0x0c, position +0x3c
extern cSC4ViewCamera_004B0C10 *DAT_00b43dd8_004B0C10;
extern float DAT_00a8fe8c_004B0C10[];        // squared distance that triggers a refresh, per zoom level
extern float DAT_00b217f0_004B0C10;
float LengthOfLineSquared_004B0C10(const cS3DVector3_004B0C10 *a, const cS3DVector3_004B0C10 *b);   // 0x5D6F90

struct tEdgeState_004B0C10 { uint32_t id; bool enabled; bool dirty; float x, y, z; };
struct tOccupantTraffic_004B0C10
{
	tEdgeState_004B0C10 edges[4];
	bool active;                                // +0x50
	std::vector<uint32_t> counts;               // +0x54
	std::list<cISC4Automaton_004B0C10 *> vehicles;       // +0x60
	bool pending;                               // +0x64
};
typedef std::hash_map<uint32_t, tOccupantTraffic_004B0C10> tTrafficMap_004B0C10;

struct cISC4TrafficNetworkMap_004B0C10
{
	virtual void vfn_0x00_004B0C10(); virtual void vfn_0x04_004B0C10(); virtual void vfn_0x08_004B0C10(); virtual void vfn_0x0c_004B0C10(); virtual void vfn_0x10_004B0C10(); virtual void vfn_0x14_004B0C10(); virtual void vfn_0x18_004B0C10(); virtual void vfn_0x1c_004B0C10(); virtual void vfn_0x20_004B0C10(); virtual void vfn_0x24_004B0C10(); virtual void vfn_0x28_004B0C10();
	virtual uint32_t GetNetworkKey_004B0C10(int cellX, int cellZ);         // +0x2c
	virtual void vfn_0x30_004B0C10(); virtual void vfn_0x34_004B0C10(); virtual void vfn_0x38_004B0C10(); virtual void vfn_0x3c_004B0C10(); virtual void vfn_0x40_004B0C10(); virtual void vfn_0x44_004B0C10(); virtual void vfn_0x48_004B0C10(); virtual void vfn_0x4c_004B0C10(); virtual void vfn_0x50_004B0C10(); virtual void vfn_0x54_004B0C10(); virtual void vfn_0x58_004B0C10(); virtual void vfn_0x5c_004B0C10(); virtual void vfn_0x60_004B0C10(); virtual void vfn_0x64_004B0C10(); virtual void vfn_0x68_004B0C10(); virtual void vfn_0x6c_004B0C10(); virtual void vfn_0x70_004B0C10(); virtual void vfn_0x74_004B0C10(); virtual void vfn_0x78_004B0C10(); virtual void vfn_0x7c_004B0C10(); virtual void vfn_0x80_004B0C10(); virtual void vfn_0x84_004B0C10(); virtual void vfn_0x88_004B0C10(); virtual void vfn_0x8c_004B0C10(); virtual void vfn_0x90_004B0C10(); virtual void vfn_0x94_004B0C10(); virtual void vfn_0x98_004B0C10(); virtual void vfn_0x9c_004B0C10(); virtual void vfn_0xa0_004B0C10(); virtual void vfn_0xa4_004B0C10(); virtual void vfn_0xa8_004B0C10(); virtual void vfn_0xac_004B0C10(); virtual void vfn_0xb0_004B0C10(); virtual void vfn_0xb4_004B0C10();
	virtual void HandleViewChanged_004B0C10();                                       // +0xb8
	virtual void HandleInsertNetworkOccupant_004B0C10(cISC4NetworkOccupant_004B0C10 *occupant);              // +0xbc
	virtual void InsertIntersection_004B0C10(cISC4NetworkOccupant_004B0C10 *occupant, int flag);      // +0xc0
	virtual void RemoveOccupant_004B0C10(cISC4NetworkOccupant_004B0C10 *occupant);              // +0xc4
	virtual void Rebuild_004B0C10();                                       // +0xc8
	virtual void UpdateRegion_004B0C10(uint32_t first, uint32_t second);   // +0xcc
	int field_0x04;
};
struct cIGZMessageTarget2_004B0C10
{
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cIGZMessage2Standard_004B0C10 *message);
};
class cSC4TrafficNetworkMap_004B0C10 : public cISC4TrafficNetworkMap_004B0C10, public cIGZMessageTarget2_004B0C10
{
public:
	virtual bool DoMessage(cIGZMessage2Standard_004B0C10 *message);
	void UpdateEntry_004B0C10(uint32_t key, tOccupantTraffic_004B0C10 &traffic, bool enabled);   // 0x4AE850

	char pad_0x0c[0x28 - 0x0c];
	tTrafficMap_004B0C10 traffic;                        // +0x28
	char pad_0x3c[0x5c - 0x3c];
	bool field_0x5c;
	char pad_0x5d[0x70 - 0x5d];
	cS3DVector3_004B0C10 lastViewPosition;               // +0x70
	char pad_0x7c[0xa4c - 0x7c];
	cISC4OccupantFilter_004B0C10 *networkFilter;         // +0xa4c
	cISC4OccupantFilter_004B0C10 *occupantFilter;        // +0xa50
	bool refreshSuspended;                      // +0xa54
};
#pragma code_seg(".text$004B0C10")
bool cSC4TrafficNetworkMap_004B0C10::DoMessage(cIGZMessage2Standard_004B0C10 *message)
{
	uint32_t type = message->GetType();
	switch (type)
	{
	case 0x69247dc7:
		field_0x5c = true;
		break;
	case 0x26d31ec1:
		Rebuild_004B0C10();
		break;
	case 0x86ad10ee:
	{
		uint32_t first = message->GetData2();
		uint32_t second = message->GetData3();
		UpdateRegion_004B0C10(first, second);
		break;
	}
	case 0x89d3e9f3:
	{
		cISC4NetworkOccupant_004B0C10 *occupant = message->GetIGZUnknown();
		bool inserted = message->GetData1() != 0;
		if (occupant && inserted)
		{
			if (networkFilter->IsOccupantIncluded(occupant->AsOccupant()))
				InsertIntersection_004B0C10(occupant, 1);
		}
		break;
	}
	case 0x99ef1142:
	case 0x99ef1143:
	{
		cISC4Occupant_004B0C10 *occupant = (cISC4Occupant_004B0C10 *)message->GetVoid1();
		if (networkFilter->IsOccupantIncluded(occupant))
		{
			cISC4NetworkOccupant_004B0C10 *network = 0;
			if (occupant->QueryInterface(0xa821ef94, (void **)&network))
			{
				if (type == 0x99ef1142)
				{
					cISC4Occupant_004B0C10 *intersection = 0;
					if (network->IsOfType(7))
						InsertIntersection_004B0C10(network, 1);
					else if (network->QueryInterface(0x8a4bd52b, (void **)&intersection))
					{
						intersection->Release();
						InsertIntersection_004B0C10(network, 1);
					}
					else
						HandleInsertNetworkOccupant_004B0C10(network);
				}
				else if (type == 0x99ef1143)
					RemoveOccupant_004B0C10(network);
				network->Release();
			}
		}
		else if (type == 0x99ef1142)
		{
			if (occupantFilter->IsOccupantIncluded(occupant))
			{
				cS3DVector3_004B0C10 position(DAT_00b217f0_004B0C10, DAT_00b217f0_004B0C10, DAT_00b217f0_004B0C10);
				occupant->GetPosition(&position);
				int cellX, cellZ;
				DAT_00b43cec_004B0C10->PositionToCell(position.x, position.z, &cellX, &cellZ);
				uint32_t key = GetNetworkKey_004B0C10(cellX, cellZ);
				if (key)
				{
					tTrafficMap_004B0C10::iterator entry = traffic.find(key);
					if (entry != traffic.end())
						UpdateEntry_004B0C10(key, (*entry).second, true);
				}
			}
		}
		else if (type == 0x99ef1143)
		{
			if (occupant->GetType() == 0xc7cc75f1 && occupant->IsOccupantGroup(0x4005))
			{
				tTrafficMap_004B0C10::iterator entry;
				for (entry = traffic.begin(); entry != traffic.end(); ++entry)
				{
					tOccupantTraffic_004B0C10 &info = (*entry).second;
					std::list<cISC4Automaton_004B0C10 *>::iterator it = info.vehicles.begin();
					std::list<cISC4Automaton_004B0C10 *>::iterator last = info.vehicles.end();
					while (it != last)
					{
						cISC4Automaton_004B0C10 *automaton = *it;
						if (automaton->AsOccupant() == occupant)
						{
							automaton->Release();
							it = info.vehicles.erase(it);
							if (info.vehicles.empty())
								info.pending = true;
						}
						else
							++it;
					}
				}
			}
		}
		break;
	}
	case 0xa6b79612:
		if (!refreshSuspended)
		{
			cSC4ViewCamera_004B0C10 *camera = DAT_00b43dd8_004B0C10;
			if (LengthOfLineSquared_004B0C10(&lastViewPosition, &camera->position) > DAT_00a8fe8c_004B0C10[camera->zoom])
			{
				lastViewPosition = camera->position;
				HandleViewChanged_004B0C10();
			}
		}
		break;
	case 0xa6b79602:
		HandleViewChanged_004B0C10();
		break;
	case 0xcad61e00:
		refreshSuspended = true;
		break;
	case 0xead61e16:
		refreshSuspended = false;
		HandleViewChanged_004B0C10();
		break;
	}
	return true;
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
