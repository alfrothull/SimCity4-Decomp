#ifndef SC4_CISC4WEATHERSIMULATOR_H
#define SC4_CISC4WEATHERSIMULATOR_H
// cISC4WeatherSimulator: 24 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 17, 19 is not the one of gzcom-dll: the program returns something else, or nothing.
#include <vector>
#include "gzcom.h"

struct cS3DVector2;
template <class T> struct SC4Rect;

class cISC4WeatherSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool DoPostCityInit() = 0;
	virtual float CellWidthX() = 0;
	virtual float CellWidthZ() = 0;
	virtual uint32_t CellCountX() = 0;
	virtual uint32_t CellCountZ() = 0;
	virtual int32_t PositionToCell(float fX, float fZ, int32_t &cX, int32_t &cZ) = 0;   // slot 10
	virtual void CellToPosition(int32_t cX, int32_t cZ, float &fX, float &fZ) = 0;
	virtual void CellToStandardCityCell(int32_t unknown1, int32_t unknown2, int32_t &unknown3, int32_t &unknown4) = 0;
	virtual void StandardCityCellToCell(int32_t unknown1, int32_t unknown2, int32_t &unknown3, int32_t &unknown4) = 0;
	virtual int32_t GetCurrentSeason() = 0;
	virtual int32_t GetCurrentSeasonMonth() = 0;
	virtual void UpdateMoisture(const SC4Rect<int32_t> &rect) = 0;
	virtual uint32_t GetMoistureValue(float x, float z) = 0;
	virtual void GetMoistureValueMapPtr(std::vector<std::vector<uint8_t> > &vector) = 0;
	virtual uint32_t GetMoistureType(float x, float z) = 0;
	virtual void SetManualMoistureAddition(float unknown1, float unknown2, float unknown3, float unknown4, float unknown5) = 0;   // slot 20
	virtual float GetHumidity(float x, float z) = 0;
	virtual float GetAmbientWind(cS3DVector2 &ambientWind) = 0;
	virtual float GetWindAtCell(int32_t x, int32_t z, cS3DVector2 &ambientWind) = 0;
};

#endif
