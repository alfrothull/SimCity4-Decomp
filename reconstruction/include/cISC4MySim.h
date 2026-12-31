#ifndef SC4_CISC4MYSIM_H
#define SC4_CISC4MYSIM_H
// cISC4MySim: 69 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 13, 16, 29, 30 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

struct cGZPersistResourceKey;
class cIGZBuffer;
class cIGZString;
class cISC4Advisor;
class cISC4BuildingOccupant;
class cISCResExemplar;
class cRZString;
class SC4Percentage;

class cISC4MySim : public cIGZUnknown
{
public:
	class ZodiacSign;
	virtual cISC4Advisor *AsAdvisor() = 0;   // slot 3
	virtual void MoveIn(uint8_t slot, cIGZString &name, bool isMale, int32_t sign, cRZString &bio, uint32_t bitmapIID, cRZString &bitmapFilePath) = 0;
	virtual bool FindNewResidence() = 0;
	virtual bool ChangeResidence(cISC4BuildingOccupant *) = 0;
	virtual bool TestForResidence(cISC4BuildingOccupant *, bool, bool) = 0;
	virtual bool ChangeJob(cISC4BuildingOccupant *) = 0;
	virtual bool DeleteFromGame() = 0;
	virtual uint8_t GetSlot() const = 0;   // slot 10
	virtual cISC4BuildingOccupant *GetResidence() const = 0;
	virtual cISC4BuildingOccupant *GetJob() const = 0;
	virtual void SetResidence(cISC4BuildingOccupant *) = 0;
	virtual bool GetLocation(float *) const = 0;
	virtual void GetVehicleKey(cGZPersistResourceKey &) const = 0;
	virtual uint8_t GetSign() const = 0;
	virtual uint8_t GetAge() const = 0;
	virtual bool IsMale() const = 0;
	virtual uint32_t GetWealth() const = 0;
	virtual bool IsActive() const = 0;   // slot 20
	virtual cRZString *GetBio() const = 0;
	virtual uint32_t GetBitmapID() const = 0;
	virtual cRZString *GetBitmapFile() const = 0;
	virtual bool GetBitmapBuffer(cIGZBuffer **) const = 0;
	virtual cRZString *GetHomeName() const = 0;
	virtual cRZString *GetJobName() const = 0;
	virtual cRZString *GetJobTitle() const = 0;   // slot 28
	virtual bool GetEQAsText(cIGZString &) = 0;
	virtual bool GetHQAsText(cIGZString &) = 0;   // slot 30
	virtual void Find() = 0;
	virtual void ShowResidence() = 0;
	virtual void HideResidence() = 0;
	virtual void ShowLocation() = 0;
	virtual void HideLocation() = 0;
	virtual void SetPylonVisibility(bool) = 0;
	virtual void UpdateResidence() = 0;
	virtual void LeaveForWork() = 0;
	virtual void ReturnHome() = 0;
	virtual void AnnounceMoveIn() = 0;   // slot 40
	virtual void DoScriptCommand(int32_t) = 0;
	virtual void DoBuildingAdded(cISC4BuildingOccupant *) = 0;
	virtual void DoBuildingChanged(cISC4BuildingOccupant *) = 0;
	virtual void DoBuildingRemoved(cISC4BuildingOccupant *, uint32_t) = 0;
	virtual void DoFireAdded(float, float) = 0;
	virtual void DoPipeBurst(float, float) = 0;
	virtual void DoTornado(float, float) = 0;
	virtual void DoDisaster(uint32_t, int32_t, int32_t) = 0;
	virtual void DoNeighborConnectionRemoved(int32_t, int32_t) = 0;
	virtual int32_t DistanceToClosest(uint32_t buildingType) = 0;   // slot 50
	virtual int32_t DistanceToClosestSpecial(uint32_t buildingType) = 0;
	virtual SC4Percentage LocalSchoolGrade(uint32_t dwUnknown) = 0;   // 0x00429FE0 pops 8 bytes, 4 of them for the hidden pointer
	virtual SC4Percentage LocalHospitalGrade(uint32_t dwUnknown) = 0;   // 0x0042A200 pops 8 bytes
	virtual void PlayNightSound() = 0;
	virtual bool GetCurrentScreenLocationXY(int32_t *, int32_t *) = 0;
	virtual void GetJobTitle(cISC4BuildingOccupant *, cIGZString &) = 0;   // slot 27
	virtual bool RequestToPlaySound() = 0;
	virtual bool SetCar(const cISCResExemplar *) = 0;
	virtual bool SetPedestrian(const cISCResExemplar *) = 0;
	virtual uint32_t GetModelButtonBitmapID(bool pedestrian) = 0;
	virtual void GetNextBalloonAdvice() = 0;   // slot 60
	virtual void GetNextBalloonEventAdvice() = 0;
	virtual uint32_t GetCurrentBalloonAdvice() const = 0;
	virtual uint32_t GetCurrentBalloonEventAdvice() const = 0;
	virtual bool CanUDriveIt() = 0;
	virtual bool EnterUDriveIt() = 0;
	virtual bool ExitUDriveIt() = 0;
	virtual bool CreateDispatchTool() = 0;
	virtual bool ActivateLuaContext() = 0;
};

#endif
