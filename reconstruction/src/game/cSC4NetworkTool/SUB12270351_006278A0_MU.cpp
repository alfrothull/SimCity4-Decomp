#include <algorithm>
#include <list>
#include <vector>
#include <math.h>
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
#define SLOT_006278A0(n) virtual void vfn_##n();

extern float DAT_00b452ac_006278A0;                                       // start value of a vector's parts
struct cS3DVector3_006278A0
{
	float x, y, z;
	cS3DVector3_006278A0() : x(DAT_00b452ac_006278A0), y(DAT_00b452ac_006278A0), z(DAT_00b452ac_006278A0) {}
	cS3DVector3_006278A0(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
	cS3DVector3_006278A0(const cS3DVector3_006278A0 &other) : x(other.x), y(other.y), z(other.z) {}
	float &operator[](int i) { return (&x)[i]; }           // as in the integrated 0x005F1730 and 0x0061BDD0
	cS3DVector3_006278A0 &operator=(const cS3DVector3_006278A0 &other) { x = other.x; y = other.y; z = other.z; return *this; }
};
struct cSC4WorldPoint_006278A0 { float x, y, z; };                         // no initial value: the corners and the position are not set before they are filled

class cSC4TileEdges_006278A0                                              // one byte per side: low 3 bits = kind of edge
{
public:
	cSC4TileEdges_006278A0() : edges(0) {}
	cSC4TileEdges_006278A0(uint32_t edges_) : edges(edges_) {}
	void GetFlipped(cSC4TileEdges_006278A0 &flipped) const;               // 0x00621210
	// one bit for every side that has an edge, as in the integrated 0x0061AE90 and 0x006360C0
	int CountSides() const { return ((((edges & 0x7070707) + 0x7070707) & 0x8080808) * 0x1010101) >> 27; }
	int SideMask() const { return ((((edges & 0x7070707) + 0x7070707) & 0x8080808) * 0x1020408) >> 27; }
	uint32_t edges;
};
struct tSolvedCell_006278A0 { uint32_t pieceID; uint8_t rotationAndFlip; };   // bits 0-1 = quarter turns, bit 7 = flipped
class cSC4NetworkCellInfo_006278A0
{
public:
	int x, z;
	uint32_t networkFlags;                                       // +0x08
	char pad_0x0c[0xc];
	cSC4TileEdges_006278A0 networkEdges[13];                              // +0x18
	cSC4TileEdges_006278A0 combinedEdges;                                 // +0x4c
	char pad_0x50[4];
	bool field_0x54;
	char pad_0x55[3];
	float cornerAltitudes[4];                                    // +0x58
};
struct cSupportModels_006278A0 { char pad_0x00[0xa0]; std::vector<uint32_t> ids; };   // TODO(layout): part of the network type at +0x50
struct sNetworkTypeInfo_006278A0                                          // 0x114 bytes each
{
	char pad_0x00[0xc];
	uint32_t resourceGroup;                                      // +0x0c
	char pad_0x10[0x50 - 0x10];
	cSupportModels_006278A0 supports;                                     // +0x50
	char pad_0xfc[0x114 - 0xfc];
};
extern sNetworkTypeInfo_006278A0 gNetworkTypes_006278A0[13];                       // 0x00B452C8
extern const uint32_t kNetworkFlags_006278A0[13];                         // 0x00AA835C

struct cGZPersistResourceKey
{
	uint32_t type, group, instance;
	cGZPersistResourceKey() : type(0), group(0), instance(0) {}   // (as in the integrated 0x006258C0)
};
class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cIGZPersistResourceManager_006278A0 : public cIGZUnknown
{
public:
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t iid, void **object, uint32_t unknown, void *context);   // +0x0c
};
extern cIGZPersistResourceManager_006278A0 *DAT_00b43ca8_006278A0;

// The two uses below differ in the binary as these helpers do: the first pointer's stack slot is used again by
// later variables and is not tested, the second is copied to a register and tested for null.
inline bool HasResource_006278A0(cIGZPersistResourceManager_006278A0 *resources, const cGZPersistResourceKey &key, uint32_t iid)
{
	cIGZUnknown *object;
	if (!resources->GetResource(key, iid, (void **)&object, 0, 0))
		return false;
	object->Release();
	return true;
}
inline cIGZUnknown *LoadResource_006278A0(cIGZPersistResourceManager_006278A0 *resources, const cGZPersistResourceKey &key, uint32_t iid)
{
	cIGZUnknown *object;
	if (!resources->GetResource(key, iid, (void **)&object, 0, 0))
		return 0;
	return object;
}

class cISC4Occupant_006278A0
{
public:
	SLOT_006278A0(occ_0x00) SLOT_006278A0(occ_0x04) SLOT_006278A0(occ_0x08) SLOT_006278A0(occ_0x0c) SLOT_006278A0(occ_0x10) SLOT_006278A0(occ_0x14) SLOT_006278A0(occ_0x18) SLOT_006278A0(occ_0x1c)
	virtual void GetPosition(cSC4WorldPoint_006278A0 *position);             // +0x20
};
class cISC4NetworkOccupant_006278A0 : public cIGZUnknown
{
public:
	SLOT_006278A0(0x0c) SLOT_006278A0(0x10) SLOT_006278A0(0x14) SLOT_006278A0(0x18) SLOT_006278A0(0x1c)
	virtual bool HasNetworkFlag(uint32_t flag);                  // +0x20
	SLOT_006278A0(0x24)
	virtual void SetNetworkFlag(uint32_t flag);                  // +0x28
	virtual void ClearNetworkFlag(uint32_t flag);                // +0x2c
	virtual uint32_t GetNetworkFlag();                           // +0x30
	SLOT_006278A0(0x34) SLOT_006278A0(0x38) SLOT_006278A0(0x3c) SLOT_006278A0(0x40) SLOT_006278A0(0x44) SLOT_006278A0(0x48) SLOT_006278A0(0x4c) SLOT_006278A0(0x50) SLOT_006278A0(0x54) SLOT_006278A0(0x58) SLOT_006278A0(0x5c)
	SLOT_006278A0(0x60) SLOT_006278A0(0x64) SLOT_006278A0(0x68) SLOT_006278A0(0x6c) SLOT_006278A0(0x70) SLOT_006278A0(0x74)
	virtual void SetQuadDraw(uint32_t pieceID, uint8_t rotationAndFlip);   // +0x78
	SLOT_006278A0(0x7c) SLOT_006278A0(0x80) SLOT_006278A0(0x84) SLOT_006278A0(0x88) SLOT_006278A0(0x8c) SLOT_006278A0(0x90) SLOT_006278A0(0x94) SLOT_006278A0(0x98) SLOT_006278A0(0x9c)
	SLOT_006278A0(0xa0) SLOT_006278A0(0xa4) SLOT_006278A0(0xa8) SLOT_006278A0(0xac) SLOT_006278A0(0xb0) SLOT_006278A0(0xb4) SLOT_006278A0(0xb8) SLOT_006278A0(0xbc)
	virtual cISC4Occupant_006278A0 *AsOccupant();                         // +0xc0
	SLOT_006278A0(0xc4) SLOT_006278A0(0xc8) SLOT_006278A0(0xcc) SLOT_006278A0(0xd0) SLOT_006278A0(0xd4) SLOT_006278A0(0xd8) SLOT_006278A0(0xdc)
	virtual float GetAltitude(float x, float z);                 // +0xe0
	virtual cS3DVector3_006278A0 GetNormal(float x, float z);             // +0xe4
};
class cSC4NetworkOccupantWithPreBuiltModel_006278A0 : public cISC4NetworkOccupant_006278A0, public cISC4Occupant_006278A0
{
public:
	void UpdatePosition();                                       // 0x0061D230
	void AddModel(cIGZUnknown *model, const cSC4WorldPoint_006278A0 &offset, uint8_t rotationAndFlip);   // 0x0061D120
	void SetSecondaryModel(uint32_t modelID, float angle, cS3DVector3_006278A0 offset);   // 0x0061D340
};
class cPreBuiltModelSink_006278A0                                         // neutral name, the class is not known
{
public:
	SLOT_006278A0(0x00) SLOT_006278A0(0x04) SLOT_006278A0(0x08) SLOT_006278A0(0x0c) SLOT_006278A0(0x10) SLOT_006278A0(0x14) SLOT_006278A0(0x18) SLOT_006278A0(0x1c)
	SLOT_006278A0(0x20) SLOT_006278A0(0x24) SLOT_006278A0(0x28) SLOT_006278A0(0x2c) SLOT_006278A0(0x30) SLOT_006278A0(0x34) SLOT_006278A0(0x38) SLOT_006278A0(0x3c)
	SLOT_006278A0(0x40) SLOT_006278A0(0x44) SLOT_006278A0(0x48) SLOT_006278A0(0x4c)
	virtual bool vfn_0x50(cISC4Occupant_006278A0 *occupant, uint32_t flags);   // +0x50
};
struct cNetworkToolConfig_006278A0 { char pad_0x00[0xc]; uint32_t resourceGroup; };   // +0x0c

class cSC4NetworkTool_006278A0
{
public:
	SLOT_006278A0(0x00) SLOT_006278A0(0x04) SLOT_006278A0(0x08) SLOT_006278A0(0x0c) SLOT_006278A0(0x10) SLOT_006278A0(0x14) SLOT_006278A0(0x18) SLOT_006278A0(0x1c)
	SLOT_006278A0(0x20) SLOT_006278A0(0x24) SLOT_006278A0(0x28) SLOT_006278A0(0x2c) SLOT_006278A0(0x30) SLOT_006278A0(0x34) SLOT_006278A0(0x38) SLOT_006278A0(0x3c)
	SLOT_006278A0(0x40) SLOT_006278A0(0x44) SLOT_006278A0(0x48) SLOT_006278A0(0x4c) SLOT_006278A0(0x50) SLOT_006278A0(0x54) SLOT_006278A0(0x58) SLOT_006278A0(0x5c)
	SLOT_006278A0(0x60) SLOT_006278A0(0x64) SLOT_006278A0(0x68) SLOT_006278A0(0x6c) SLOT_006278A0(0x70) SLOT_006278A0(0x74) SLOT_006278A0(0x78) SLOT_006278A0(0x7c)
	SLOT_006278A0(0x80) SLOT_006278A0(0x84) SLOT_006278A0(0x88) SLOT_006278A0(0x8c) SLOT_006278A0(0x90) SLOT_006278A0(0x94) SLOT_006278A0(0x98) SLOT_006278A0(0x9c)
	SLOT_006278A0(0xa0) SLOT_006278A0(0xa4) SLOT_006278A0(0xa8) SLOT_006278A0(0xac) SLOT_006278A0(0xb0) SLOT_006278A0(0xb4) SLOT_006278A0(0xb8) SLOT_006278A0(0xbc)
	SLOT_006278A0(0xc0) SLOT_006278A0(0xc4) SLOT_006278A0(0xc8) SLOT_006278A0(0xcc) SLOT_006278A0(0xd0) SLOT_006278A0(0xd4)
	virtual void CreateNetworkOccupant_006278A0(cSC4NetworkCellInfo_006278A0 &cell, cISC4NetworkOccupant_006278A0 **occupant, cSC4WorldPoint_006278A0 *corners, uint32_t classID);   // +0xd8
	SLOT_006278A0(0xdc) SLOT_006278A0(0xe0) SLOT_006278A0(0xe4) SLOT_006278A0(0xe8) SLOT_006278A0(0xec) SLOT_006278A0(0xf0) SLOT_006278A0(0xf4) SLOT_006278A0(0xf8) SLOT_006278A0(0xfc)
	SLOT_006278A0(0x100) SLOT_006278A0(0x104) SLOT_006278A0(0x108) SLOT_006278A0(0x10c) SLOT_006278A0(0x110) SLOT_006278A0(0x114) SLOT_006278A0(0x118) SLOT_006278A0(0x11c)
	virtual void InsertNetworkOccupant(cSC4NetworkCellInfo_006278A0 &cell, const tSolvedCell_006278A0 &solved, std::list<cISC4NetworkOccupant_006278A0 *> *occupants);   // +0x120
	SLOT_006278A0(0x124) SLOT_006278A0(0x128) SLOT_006278A0(0x12c) SLOT_006278A0(0x130) SLOT_006278A0(0x134) SLOT_006278A0(0x138) SLOT_006278A0(0x13c)
	virtual void SetQuadTrianglesToDraw_006278A0(cISC4NetworkOccupant_006278A0 *occupant, cSC4TileEdges_006278A0 *edges);   // +0x140

	int *GetSupportStructures_006278A0(uint32_t pieceID);                 // 0x00625860
	uint32_t GetSupportHeight_006278A0(cSC4NetworkCellInfo_006278A0 &cell);        // 0x00623BB0
	void AddSupportStructures_006278A0(cISC4NetworkOccupant_006278A0 *occupant, cSC4NetworkCellInfo_006278A0 &cell, int *structures, uint32_t height);   // 0x00643FB0
	void ClearNetworkOccupantsFromCell_006278A0(int x, int z, uint32_t networks);   // 0x006272F0
	bool HasEvenNeighborZ_006278A0(int x, int z, uint32_t networkFlags);  // 0x00624590
	bool HasEvenNeighborX_006278A0(int x, int z, uint32_t networkFlags);  // 0x00624510

	// The original expands this: the solved cell's fields and the group are copied to registers before QueryInterface,
	// as by-value arguments. codegen-only: __forceinline, a plain in-class body stays a call.
	__forceinline void AttachModel_006278A0(cISC4NetworkOccupant_006278A0 *occupant, uint32_t pieceID, uint8_t rotationAndFlip, uint32_t group, const cSC4WorldPoint_006278A0 &offset)
	{
		cSC4NetworkOccupantWithPreBuiltModel_006278A0 *target = 0;
		if (occupant->QueryInterface(0x49c1a034, (void **)&target))
		{
			cGZPersistResourceKey key;
			key.type = 0x6534284a;
			if (!group)
				group = config->resourceGroup;
			key.group = group;
			key.instance = pieceID;
			cIGZUnknown *model = LoadResource_006278A0(DAT_00b43ca8_006278A0, key, 0xa52160f5);
			if (model)
			{
				target->AddModel(model, offset, rotationAndFlip);
				model->Release();
			}
		}
		if (target)
			target->Release();
	}

	char pad_0x04[0x48 - 4];
	cPreBuiltModelSink_006278A0 *modelSink;                                 // +0x48
	char pad_0x4c[0xfc - 0x4c];
	uint32_t supportVariation;                                   // +0xfc
	char pad_0x100[0x208 - 0x100];
	uint32_t insertFlags;                                        // +0x208
	char pad_0x20c[0x358 - 0x20c];
	cNetworkToolConfig_006278A0 *config;                                  // +0x358
	int networkType;                                             // +0x35c
	char pad_0x360[4];
	uint32_t clearableNetworks;                                  // +0x364
};

inline float Steepness_006278A0(const cS3DVector3_006278A0 &normal)
{
	return (fabsf(normal.x) + fabsf(normal.z)) / fabsf(normal.y);
}


#pragma code_seg(".text$006278A0")
void cSC4NetworkTool_006278A0::InsertNetworkOccupant(cSC4NetworkCellInfo_006278A0 &cell, const tSolvedCell_006278A0 &solved, std::list<cISC4NetworkOccupant_006278A0 *> *occupants)
{
	uint32_t pieceID = solved.pieceID;
	int *structures = GetSupportStructures_006278A0(pieceID);
	cIGZPersistResourceManager_006278A0 *resources = DAT_00b43ca8_006278A0;
	cGZPersistResourceKey key;
	key.type = 0x6534284a;
	bool hasModel = false;
	key.group = config->resourceGroup;
	key.instance = pieceID;
	cISC4NetworkOccupant_006278A0 *occupant;
	cSC4WorldPoint_006278A0 corners[4];
	for (int i = 0; i < 13; ++i)
	{
		if (cell.networkFlags & kNetworkFlags_006278A0[i])
		{
			key.group = gNetworkTypes_006278A0[i].resourceGroup;
			if (HasResource_006278A0(resources, key, 0xa52160f5))
			{
				hasModel = true;
				CreateNetworkOccupant_006278A0(cell, &occupant, corners, 0x49c1a034);
				occupant->SetQuadDraw(solved.pieceID, solved.rotationAndFlip);
				occupant->ClearNetworkFlag(0x2000000);
				occupant->ClearNetworkFlag(0x4000000);
				occupant->SetNetworkFlag(0x8000000);

				cSC4WorldPoint_006278A0 modelOffset = { 0.0f };
				cSC4NetworkOccupantWithPreBuiltModel_006278A0 *modelOccupant = 0;
				occupant->QueryInterface(0x49c1a034, (void **)&modelOccupant);
				cSC4WorldPoint_006278A0 position;
				modelOccupant->GetPosition(&position);

				uint32_t network = occupant->GetNetworkFlag() & 0x1fff;
				if (!(network & (network - 1)))
				{
					int type;
					for (type = 0; type < 13; ++type)
					{
						if (kNetworkFlags_006278A0[type] & network)
							break;
					}
					uint32_t edges = cell.networkEdges[type].edges;
					const cSupportModels_006278A0 &supports = gNetworkTypes_006278A0[type].supports;
					bool isElevated = network == 4 || network == 0x40;

					int sideCount = cSC4TileEdges_006278A0(edges).CountSides();
					int sideMask = cSC4TileEdges_006278A0(edges).SideMask();
					if (sideCount == 1)
					{
						switch (edges & 0x3030303)
						{
						case 0x3:
						case 0x100:
						case 0x30000:
						case 0x1000000:
							occupant->SetNetworkFlag(0x1000000);
							break;
						}
					}
					else if (sideCount == 2)
					{
						bool isTurned = false;
						switch (edges)
						{
						case 0x103:
						case 0x10300:
						case 0x1030000:
						case 0x3000001:
							isTurned = true;
							break;
						}
						if (isTurned ? (sideMask == 3 || sideMask == 12) : (sideMask == 9 || sideMask == 6))
							occupant->SetNetworkFlag(0x1000000);
					}
					else if (sideCount == 4)
					{
						if (edges == 0x1030103)
							occupant->SetNetworkFlag(0x1000000);
					}
					modelOccupant->UpdatePosition();

					if (!supports.ids.empty())
					{
						uint32_t modelID;
						if (supports.ids.size() > supportVariation)
							modelID = supports.ids[supportVariation];
						else
							modelID = supports.ids[0];

						if (isElevated)
						{
							if (edges == 0x1030103 || edges == 0x3010301 || edges == 0x3000001 || edges == 0x103 || edges == 0x10300 || edges == 0x1030000)
							{
								modelOccupant->SetSecondaryModel(modelID, 0.7853975f, cS3DVector3_006278A0(0.0f, (cell.cornerAltitudes[3] + cell.cornerAltitudes[1]) * 0.5f - position.y, 0.0f));
							}
							else if ((edges == 0x2040200 && ((cell.z & 1) || HasEvenNeighborZ_006278A0(cell.x, cell.z, cell.networkFlags))) || edges == 0x40200 || edges == 0x2040000)
							{
								modelOccupant->SetSecondaryModel(modelID, 0.0f, cS3DVector3_006278A0(8.0f, (cell.cornerAltitudes[3] + cell.cornerAltitudes[1]) * 0.5f - position.y, 0.0f));
							}
							else if ((edges == 0x4020002 && ((cell.x & 1) || HasEvenNeighborX_006278A0(cell.x, cell.z, cell.networkFlags))) || edges == 0x4000002 || edges == 0x4020000)
							{
								modelOccupant->SetSecondaryModel(modelID, 0.0f, cS3DVector3_006278A0(0.0f, (cell.cornerAltitudes[3] + cell.cornerAltitudes[1]) * 0.5f - position.y, 8.0f));
							}
						}
						else
						{
							cSC4TileEdges_006278A0 tileEdges_006278A0(edges);
							// the original stores both flags as bytes and tests the masked values again further down
							uint32_t slopedEdges = edges & 0xf8f8f8f8;
							bool hasSlopedEdge = slopedEdges != 0;
							uint32_t straightEdges = ~(edges + edges) & edges & 0x2020202;
							bool hasStraightEdge = straightEdges != 0;
							cS3DVector3_006278A0 offset;
							float angle;
							bool addSupport = true;
							if (tileEdges_006278A0.CountSides() == 1 && (edges & 0x1010101))
							{
								float cornerX = -4.0f;
								float cornerZ = -4.0f;
								if (edges & 0xffff00)
									cornerX = 4.0f;
								if (edges & 0xffff0000)
									cornerZ = 4.0f;
								float alongX = cornerZ;
								float alongZ = -cornerX;
								if (edges & 0x2020202)
								{
									std::swap(alongX, cornerX);
									std::swap(alongZ, cornerZ);
								}
								angle = 0.7853975f;
								offset = cS3DVector3_006278A0(cornerX + alongX * 0.65f, 0.0f, cornerZ + alongZ * 0.65f);
							}
							else if (edges == 0x301)
							{
								angle = -0.7853975f;
								offset[0] = -4.0f;
								offset[2] = -4.0f;
							}
							else if (edges == 0x30100)
							{
								angle = -0.7853975f;
								offset[0] = 4.0f;
								offset[2] = -4.0f;
							}
							else if (tileEdges_006278A0.CountSides() == 2 && ((1 << sideMask) & 0x1248) && (hasSlopedEdge || hasStraightEdge))
							{
								// two neighbouring sides: the angle lies halfway between both edges, in sixteenths of a turn
								uint32_t turned = edges;
								int first = 0;
								int second = 0;
								if (solved.rotationAndFlip & 0x80)
								{
									cSC4TileEdges_006278A0 flipped;
									tileEdges_006278A0.GetFlipped(flipped);
									turned = flipped.edges;
								}
								if (solved.rotationAndFlip & 3)
								{
									int shift = (solved.rotationAndFlip & 3) * 8;
									turned = (turned >> shift) + (turned << (32 - shift));
								}
								while (!(turned & 0xff) || !(turned & 0xff00))
								{
									first -= 4;
									second -= 4;
									turned = (turned >> 8) + (turned << 24);
								}
								int firstKind = turned & 3;
								int secondKind = (turned >> 8) & 3;
								first = (first + (2 - firstKind) * 2) & 15;
								second = (second - (secondKind * 2 + 8)) & 15;
								if (turned & 0xf8)
								{
									if (firstKind == 2)
									{
										if (turned & 0x10)
											--first;
										else
											++first;
									}
									else
									{
										first += firstKind - 2;
									}
								}
								if (turned & 0xf800)
								{
									if (secondKind == 2)
									{
										if (turned & 0x1000)
											--second;
										else
											++second;
									}
									else
									{
										second += secondKind - 2;
									}
								}
								if (first > second)
									std::swap(first, second);
								if (second - first > 8)
									first += 16;
								angle = (second + first + 8) * 0.19634954f;
								switch (sideMask)
								{
								case 3:
									offset[0] = -4.0f;
									offset[2] = -4.0f;
									break;
								case 12:
									offset[0] = 4.0f;
									offset[2] = 4.0f;
									break;
								case 9:
									offset[0] = -4.0f;
									offset[2] = 4.0f;
									break;
								case 6:
									offset[0] = 4.0f;
									offset[2] = -4.0f;
									break;
								}
							}
							else if (tileEdges_006278A0.CountSides() >= 3 || (tileEdges_006278A0.CountSides() == 2 && slopedEdges) || (tileEdges_006278A0.CountSides() == 1 && straightEdges)
								|| (edges == 0x2000200 ? ((cell.z & 1) || HasEvenNeighborZ_006278A0(cell.x, cell.z, cell.networkFlags))
									: (edges == 0x20002 && ((cell.x & 1) || HasEvenNeighborX_006278A0(cell.x, cell.z, cell.networkFlags)))))
							{
								angle = 0.0f;
								offset[0] = 0.0f;
								offset[2] = 0.0f;
							}
							else
							{
								addSupport = false;
							}

							if (addSupport)
							{
								cS3DVector3_006278A0 normalA;
								cS3DVector3_006278A0 normalB;
								if (modelOccupant->HasNetworkFlag(0x1000000))
								{
									normalA = modelOccupant->GetNormal(corners[0].x, corners[0].z);
									normalB = modelOccupant->GetNormal(corners[2].x, corners[2].z);
								}
								else
								{
									normalA = modelOccupant->GetNormal(corners[1].x, corners[1].z);
									normalB = modelOccupant->GetNormal(corners[3].x, corners[3].z);
								}
								float steepnessA = Steepness_006278A0(normalA);
								float steepnessB = Steepness_006278A0(normalB);
								const float &steepness = std::max(steepnessA, steepnessB);
								offset.y = occupant->GetAltitude(offset[0] + position.x, offset[2] + position.z) - position.y;
								offset.y -= steepness * 0.65f;
								modelOccupant->SetSecondaryModel(modelID, angle, offset);
							}
						}
					}
				}

				AttachModel_006278A0(occupant, solved.pieceID, solved.rotationAndFlip, key.group, modelOffset);
				if (modelOccupant)
					modelOccupant->Release();
				break;
			}
		}
	}

	if (!hasModel)
	{
		CreateNetworkOccupant_006278A0(cell, &occupant, corners, 0);
		occupant->SetQuadDraw(solved.pieceID, solved.rotationAndFlip);
	}

	if (structures)
	{
		uint32_t height = GetSupportHeight_006278A0(cell);
		if (height)
		{
			AddSupportStructures_006278A0(occupant, cell, structures, height);
			occupant->SetNetworkFlag(0x40000000);
			occupant->SetNetworkFlag(0x8000000);
		}
	}
	if (!hasModel)
		SetQuadTrianglesToDraw_006278A0(occupant, &cell.networkEdges[networkType]);
	occupant->ClearNetworkFlag(0x400000);
	ClearNetworkOccupantsFromCell_006278A0(cell.x, cell.z, clearableNetworks);
	if (modelSink)
		cell.field_0x54 = modelSink->vfn_0x50(occupant->AsOccupant(), insertFlags);
	if (occupant->GetNetworkFlag() & 0x10000000)
		occupant->ClearNetworkFlag(0x4000);
	else
		occupant->SetNetworkFlag(0x4000);
	if (occupants)
	{
		occupant->AddRef();
		occupants->push_back(occupant);
	}
	occupant->Release();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
