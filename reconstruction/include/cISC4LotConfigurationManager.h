#ifndef SC4_CISC4LOTCONFIGURATIONMANAGER_H
#define SC4_CISC4LOTCONFIGURATIONMANAGER_H
// cISC4LotConfigurationManager: 28 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 24, 25, 26 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <hash_set>
#include <vector>
#include "gzcom.h"

struct cGZPersistResourceKey;
class cISC4LotConfiguration;
class cISC4LotConfigurationFilter;
class cS3DRect2D;
class cSC4LotConfigurationObject;

class cISC4LotConfigurationManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool AddLotConfiguration(cISC4LotConfiguration *pConfig, bool bUnknown) = 0;   // slot 6
	virtual bool AddLotConfiguration(const cGZPersistResourceKey &sUnknown) = 0;   // slot 5
	virtual bool RemoveLotConfiguration(uint32_t dwConfigID) = 0;
	virtual cISC4LotConfiguration *GetLotConfiguration(uint32_t dwConfigID) = 0;
	virtual bool GetLotConfigurationsByFilter(std::hash_set<cISC4LotConfiguration *> &sConfigs, cISC4LotConfigurationFilter *pFilter) = 0;
	virtual bool GetLotConfigurationsByFamily(std::hash_set<cISC4LotConfiguration *> &sConfigs, uint32_t dwFamily) = 0;   // slot 10
	virtual bool GetLotConfigurationsBySize(std::hash_set<cISC4LotConfiguration *> &sConfigs, uint32_t sX, uint32_t sZ) = 0;
	virtual bool ClearLotConfigurationSet(std::hash_set<cISC4LotConfiguration *> &sConfigs) = 0;
	virtual bool GetLotConfigurationIDsByFilter(std::hash_set<uint32_t> &sConfigs, cISC4LotConfigurationFilter *pFilter) = 0;
	virtual bool GetLotConfigurationIDsByFamily(std::hash_set<uint32_t> &sConfigs, uint32_t dwFamily) = 0;
	virtual bool GetLotConfigurationIDsBySize(std::hash_set<uint32_t> &sConfigs, uint32_t sX, uint32_t sZ) = 0;
	virtual bool LotConfigurationHasBuildingFamily(cISC4LotConfiguration *pConfig, uint32_t dwFamily, cSC4LotConfigurationObject **ppObj) = 0;
	virtual bool LotConfigurationHasBuildingType(cISC4LotConfiguration *pConfig, uint32_t dwFamily, cSC4LotConfigurationObject **ppObj) = 0;
	virtual bool RegisterLotConfigurationFilter(cISC4LotConfigurationFilter *pFilter) = 0;
	virtual bool UnregisterLotConfigurationFilter(cISC4LotConfigurationFilter *pFilter) = 0;
	virtual void *GetLotConfigurationMap() = 0;   // slot 20
	virtual void *GetLotConfigurationFamilyIDSet() = 0;
	virtual bool CreateGenericLotConfiguration(cISC4LotConfiguration *&pConfig, uint32_t dwConfigID) = 0;
	virtual bool FixLotConfiguration(cISC4LotConfiguration *pConfig) = 0;
	virtual void GetMaxFootprintForBuildingFamilies(const std::vector<uint32_t> &sFamilies, cS3DRect2D &sRect) = 0;
	virtual void GetMaxFootprintForFloraFamilies(const std::vector<uint32_t> &sFamilies, cS3DRect2D &sRect) = 0;
	virtual void GetMaxFootprintForPropFamilies(const std::vector<uint32_t> &sFamilies, cS3DRect2D &sRect) = 0;
	virtual bool GetObjectIDArray(cSC4LotConfigurationObject *pConfigObj, std::vector<uint32_t> &sArray) = 0;
};

#endif
