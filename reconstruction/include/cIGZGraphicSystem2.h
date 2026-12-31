#ifndef SC4_CIGZGRAPHICSYSTEM2_H
#define SC4_CIGZGRAPHICSYSTEM2_H
// cIGZGraphicSystem2 (IID 0xC47B747C): 24 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

struct cGZDisplayMetrics;
class cGZGPixelFormatDesc;
class cIGZBuffer;
class cIGZGDriver;
class cIGZString;
struct cRZRect;

class cIGZGraphicSystem2 : public cIGZUnknown
{
public:
	virtual cIGZGDriver *GetGDriver() = 0;   // slot 3
	virtual uint32_t GetGDriverCount() const = 0;
	virtual cIGZGDriver *GetGDriverByIndex(uint32_t) const = 0;
	virtual cIGZGDriver *GetGDriverByID(uint32_t driverClassID) const = 0;
	virtual void SetGDriver(cIGZGDriver *) = 0;
	virtual void SetDefaultDriverClassID(uint32_t driverClassID) = 0;
	virtual void SetDriverSettingsIniFilePath(const cIGZString &) = 0;
	virtual bool IsScreenSettingAvailable(const cGZDisplayMetrics &, uint32_t) = 0;   // slot 10
	virtual bool DowngradeToAvailableScreenSetting(cGZDisplayMetrics &, uint32_t) = 0;
	virtual void SetUIRenderingMode() = 0;
	virtual bool RenderBufferToScreen(cIGZBuffer *, const cRZRect &, const cRZRect &) = 0;
	virtual void DisableScreenBuffer() = 0;
	virtual void GetScreenPixelFormat(cGZGPixelFormatDesc &) = 0;
	virtual void LazyFlush() = 0;
	virtual void SetEnableRenderToScreen(bool) = 0;
	virtual void SetForceNoTranslucency(bool, float) = 0;
	virtual bool IsTranslucencyEnabled() = 0;
	virtual float GetTranslucencyThreshold() = 0;   // slot 20
	virtual void EnableCursorEmulation(bool) = 0;
	virtual void EnablePageFlipping(bool) = 0;
	virtual bool IsPageFlippingEnabled() = 0;
};

#endif
