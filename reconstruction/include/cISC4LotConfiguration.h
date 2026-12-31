#ifndef SC4_CISC4LOTCONFIGURATION_H
#define SC4_CISC4LOTCONFIGURATION_H
// cISC4LotConfiguration: 33 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 7, 21 is not the one of gzcom-dll: the program returns something else, or nothing.
#include <vector>
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZPersistDBSegment;
class cIGZString;
class cSC4LotConfigurationObject;

class cISC4LotConfiguration : public cIGZUnknown
{
public:
	virtual uint32_t GetID() const = 0;   // slot 3
	virtual bool GetName(cIGZString &szName) const = 0;
	virtual bool BelongsToFamily(uint32_t dwFamilyId) const = 0;
	virtual std::vector<uint32_t> *GetFamilyIDArray() = 0;
	virtual void GetSize(uint32_t &nSizeX, uint32_t &nSizeZ) const = 0;
	virtual float GetMaximumSlope() const = 0;
	virtual float GetMinimumSlope() const = 0;
	virtual float GetMaximumSlopeBeforeFoundation() const = 0;   // slot 10
	virtual uint8_t GetGrowthStage() const = 0;
	virtual uint16_t GetMinBuildingCapacity() const = 0;
	virtual uint16_t GetMaxBuildingCapacity() const = 0;
	virtual bool IsCompatibleWithWater() const = 0;
	virtual bool IsCompatibleWithZoneType(int32_t eType) const = 0;
	virtual bool IsCompatibleWithWealthType(int32_t eType) const = 0;
	virtual bool IsCompatibleWithPurposeType(int32_t eType) const = 0;
	virtual bool IsCompatibleWithStyleType(uint32_t dwType) const = 0;
	virtual bool IsCompatibleWithMonopolyPieceUse(uint32_t dwUse) const = 0;   // 0x004FC900 pops 4 bytes
	virtual bool IsDoConstruction() const = 0;   // slot 20
	virtual void GetRequiredRoads(std::vector<bool> &sRequiredVector) const = 0;
	virtual uint32_t GetLotConfigurationObjectCount() = 0;
	virtual std::vector<cSC4LotConfigurationObject> *GetLotConfigurationObjectArray() = 0;
	virtual cSC4LotConfigurationObject *GetPrimaryBuildingConfigurationObject() = 0;
	virtual cSC4LotConfigurationObject *GetPrimaryBaseConfigurationObject() = 0;
	virtual cSC4LotConfigurationObject *GetPrimaryFoundationConfigurationObject() = 0;
	virtual bool HasObjectsOfType(uint32_t dwTypeId) = 0;
	virtual std::vector<uint32_t> *GetRetainingWallIDArray() = 0;
	virtual std::vector<uint32_t> *GetFenceIDArray() = 0;
	virtual std::vector<int8_t> *GetFenceSegmentPositionArray() = 0;   // slot 30
	virtual bool Load(const cGZPersistResourceKey &sKey, uint8_t ucPropArraySize) = 0;
	virtual bool Save(const cGZPersistResourceKey &sKey, cIGZPersistDBSegment *pSegment) = 0;
};

#endif
