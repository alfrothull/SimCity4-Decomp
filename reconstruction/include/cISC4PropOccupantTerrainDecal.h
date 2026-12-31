#ifndef SC4_CISC4PROPOCCUPANTTERRAINDECAL_H
#define SC4_CISC4PROPOCCUPANTTERRAINDECAL_H
// cISC4PropOccupantTerrainDecal (IID 0x2977AA48): 7 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include "gzcom.h"

struct cGZPersistResourceKey;

class cISC4PropOccupantTerrainDecal : public cIGZUnknown
{
public:
	virtual void SetDecalTexture(const cGZPersistResourceKey &textureKey, float scale) = 0;   // slot 3
	virtual void SetOpacity(float opacity) = 0;
	virtual void SetOpacityFade(float time, int32_t action, float minOpacity, float maxOpacity) = 0;
	virtual void SetDecalSize(float scale) = 0;
};

#endif
