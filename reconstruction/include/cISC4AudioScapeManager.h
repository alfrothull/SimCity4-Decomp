#ifndef SC4_CISC4AUDIOSCAPEMANAGER_H
#define SC4_CISC4AUDIOSCAPEMANAGER_H
// cISC4AudioScapeManager (IID 0x29E39DB4): 18 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"

class cIGZString;
struct cS3DVector3;
template <class T> struct SC4Rect;

class cISC4AudioScapeManager : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool CreateLayer(const cIGZString &name, uint32_t layerID, uint32_t, float) = 0;
	virtual bool DestroyLayer(uint32_t layerID) = 0;
	virtual bool ClearLayer(uint32_t layerID) = 0;
	virtual bool ClearAllLayers(uint32_t, bool) = 0;
	virtual bool GetDistributedGroupPositionsAvgIntersected(uint32_t layerID, uint32_t, SC4Rect<float> &rect, cS3DVector3 *positions, int32_t &, int32_t &, bool) = 0;
	virtual bool GetDistributedGroupPositionsAvg(uint32_t layerID, SC4Rect<float> &rect, cS3DVector3 *positions, int32_t &, int32_t &, bool) = 0;   // slot 10
	virtual bool GetGroupPositions(uint32_t layerID, cS3DVector3 *positions, int32_t &, int32_t &) = 0;
	virtual bool InsertInstance(uint32_t layerID, uint32_t instanceID, const cS3DVector3 &position, float) = 0;   // slot 13
	virtual bool InsertInstance(uint32_t layerID, uint32_t instanceID, bool, uint32_t, const cS3DVector3 &position, float) = 0;   // slot 12
	virtual bool RemoveInstance(uint32_t layerID, uint32_t instanceID) = 0;
	virtual bool UpdateInstance(uint32_t layerID, uint32_t instanceID, const cS3DVector3 &position, float) = 0;
	virtual bool RegisterLayerSound(uint32_t layerID, uint32_t soundID, bool, int32_t, int32_t, int32_t) = 0;
	virtual bool UnregisterLayerSound(uint32_t layerID, uint32_t soundID) = 0;
};

#endif
