#ifndef SC4_CISTETERRAINVIEW_H
#define SC4_CISTETERRAINVIEW_H
// cISTETerrainView: 22 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <vector>
#include "gzcom.h"

struct cGZPersistResourceKey;
class cISTEOverlayManager;
class cRZCmdLine;
struct cS3DVector2;
struct cS3DVector3;
class SC4DrawContext;
template <class T> struct SC4Point;
template <class T> struct SC4Rect;

class cISTETerrainView : public cIGZUnknown
{
public:
	class tOverlayManagerType;
	virtual bool Pick(const cS3DVector3 &, const cS3DVector3 &, SC4DrawContext *, float *, bool) = 0;   // slot 3
	virtual bool MarkSelected(std::vector<SC4Point<int32_t> > &, int32_t, bool clearPreviousSelections) = 0;   // slot 8
	virtual bool MarkSelected(SC4Rect<int32_t> &, int32_t, bool clearPreviousSelections) = 0;   // slot 7
	virtual bool MarkSelected(const SC4Point<int32_t> &, int32_t, bool clearPreviousSelections) = 0;   // slot 6
	virtual bool MarkSelected(const SC4Point<int32_t> &, const cGZPersistResourceKey &textureKey, uint8_t, bool, int32_t, uint8_t alpha, bool clearPreviousSelections) = 0;   // slot 5
	virtual bool MarkSelected(const SC4Point<int32_t> &, const cGZPersistResourceKey &textureKey, uint8_t, bool, uint32_t, int32_t, bool clearPreviousSelections) = 0;   // slot 4
	virtual void ClearCurrentSelections() = 0;
	virtual bool SetAutomaticCellCursorUpdateStatus(bool) = 0;   // slot 10
	virtual bool IsWaterGlareEnabled() const = 0;
	virtual void SetWaterGlareStatus(bool) = 0;
	virtual void SetLightingUpdateRect(const SC4Rect<int32_t> *) = 0;
	virtual void DrawTerrainQuad(SC4DrawContext *, uint32_t, uint32_t) = 0;
	virtual void DrawTexturedTerrainQuad(SC4DrawContext *, uint32_t, uint32_t, cS3DVector2 *, float, bool) = 0;
	virtual void LevelCell(int32_t, int32_t, float) = 0;
	virtual void RemoveCellLevelling(int32_t, int32_t) = 0;
	virtual cISTEOverlayManager *GetOverlayManager(int32_t) const = 0;
	virtual bool HandleCheatCommand(cRZCmdLine &) = 0;
	virtual bool GetDisplayGridFlag() const = 0;   // slot 20
	virtual void SetDisplayGridFlag(bool) = 0;
};

#endif
