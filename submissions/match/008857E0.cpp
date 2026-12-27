// nSGLDX7::cGDriver::DrawArrays, the Direct3D 7 driver (names of members and
// helpers are inferred). Quads, strips and fans are drawn as
// indexed triangle lists; the other primitive types go to Direct3D directly.
#include "GLDriver.h"
#include "cRZAutoRefCount.h"
#include <vector>

#define SC4_ASSERT(name, c) typedef char sc4_assert_##name[(c) ? 1 : -1]

namespace nSGLDX7
{
using nSGLGL::cIGZGDriver;
using nSGLGL::cIGZGBufferRegionExtension;
using nSGLGL::cIGZGSnapshotExtension;
using nSGLGL::cIGZGLightingExtension;

class IDirect3D7;
class IDirect3DDevice7;
class cTexMgr;

// queues draws into the driver's vertex buffers (cPrimitiveManager in the Mac build)
class cDevState
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	bool HasDirect3D() const { return d3d != 0; }
	long Prepare();   // 0x00889DE0
	long QueueVersionA(uint32_t format, uint32_t d3dPrimType, uint32_t stride, uint32_t firstVertex, uint32_t vertexCount,
		const void *vertices, uint32_t indexCount, const uint16_t *indices);   // 0x0088A230 (jumps to 0x00889E00)
	uint16_t *IndexSpace(uint32_t count);   // 0x0088A240
private:
	uint32_t pad_0x04[3];
	IDirect3D7 *d3d;   // +0x10
};

// one texture stage's cached state
struct sStage
{
	bool dirty;                // +0x00
	uint8_t pad_0x01[0x1B];
	uint32_t texEnvParam;      // +0x1C
	uint32_t appliedEnvParam;  // +0x20
	uint8_t pad_0x24[0x5C];
	bool Update(uint32_t index, IDirect3DDevice7 *device, cTexMgr *textures);   // 0x00884320
	void Apply(uint32_t index, IDirect3DDevice7 *device);                       // 0x00884500
};
SC4_ASSERT(sStage, sizeof(sStage) == 0x80);

// Member offsets are relative to the cIGZGDriver base (object +0x0C), the
// `this` of its virtuals.
class cGDriver : public cIGZGBufferRegionExtension, public cIGZGSnapshotExtension,
	public cIGZGLightingExtension, public cIGZGDriver, public cRZRefCount
{
public:
	virtual void DrawArrays(uint32_t gdPrimType, int32_t first, int32_t count);
private:
	cRZAutoRefCount<cTexMgr> texMgr;       // +0x0C
	cRZAutoRefCount<cDevState> devState;   // +0x10
	uint8_t pad_0x14[0xFC];
	uint32_t lastError;                    // +0x110
	uint32_t curStage;                     // +0x114
	uint32_t stageCount;                   // +0x118
	std::vector<sStage> stages;            // +0x11C
	bool stagesDirty;                      // +0x128
	uint8_t pad_0x129[0x87];
	uint32_t vertexFormat;                 // +0x1B0
	uint32_t vertexStride;                 // +0x1B4
	uint8_t pad_0x1B8[0xC];
	const void *vertexPointer;             // +0x1C4
	uint8_t pad_0x1C8[0x50];
	IDirect3DDevice7 *device;              // +0x218
};

// 0x887601C2 is DDERR_SURFACELOST, which is not an error for the caller
inline uint32_t MapHR(long hr) { return (hr == (long)0x887601C2 || hr == 0) ? 0 : 1; }

extern const uint32_t kPrimType[];   // 0x00AC44CC, D3DPRIMITIVETYPE by eGDPrimType

// index builders: triangle lists over consecutive vertices
void BuildQuadListIndices(int vertexCount, uint16_t *out);              // 0x0088B460
void QuadStripToTriangles(int vertexCount, uint16_t *out);              // 0x0088B4C0
void TriangleStripToTriangles_0088B510(int indexCount, uint16_t *out);  // 0x0088B510
void BuildTriangleFanIndices_0088B570(int indexCount, uint16_t *out);   // 0x0088B570

#pragma code_seg(".text$008857E0")
void cGDriver::DrawArrays(uint32_t gdPrimType, int32_t first, int32_t count)
{
	if (!devState->HasDirect3D())
		return;

	if (stagesDirty)
	{
		devState->Prepare();
		for (uint32_t i = 0; i < stageCount; i++)
		{
			if (stages[i].dirty)
			{
				IDirect3DDevice7 *d3dDevice = device;
				cTexMgr *textures = texMgr;
				sStage *stage = &stages[i];
				stage->dirty = false;
				if (stage->Update(i, d3dDevice, textures) && stage->appliedEnvParam != stage->texEnvParam)
				{
					stage->appliedEnvParam = stage->texEnvParam;
					stage->Apply(i, d3dDevice);
				}
			}
		}
		stagesDirty = false;
	}

	if (count <= 0)
		return;

	const char *vertices = static_cast<const char *>(vertexPointer) + vertexStride * first;
	uint32_t d3dPrimType;
	uint16_t indexCount;
	uint16_t *indices;
	long hr;   // not set for an unknown primitive type (as in the original)
	switch (gdPrimType)
	{
	case 0: case 3: case 4: case 5:
		d3dPrimType = kPrimType[gdPrimType];
		hr = devState->QueueVersionA(vertexFormat, d3dPrimType, vertexStride, 0, count, vertices, 0, 0);
		break;
	case 6:   // quads
		indexCount = (uint16_t)(count / 2 * 3);
		indices = devState->IndexSpace(indexCount);
		BuildQuadListIndices(count, indices);
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, 0, count, vertices, indexCount, indices);
		break;
	case 7:   // quad strip
		indexCount = (uint16_t)(count * 3 - 6);
		indices = devState->IndexSpace(indexCount);
		QuadStripToTriangles(count, indices);
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, 0, count, vertices, indexCount, indices);
		break;
	case 1:   // triangle strip
		indexCount = (uint16_t)(count * 3 - 6);
		indices = devState->IndexSpace(indexCount);
		TriangleStripToTriangles_0088B510(indexCount, indices);
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, 0, count, vertices, indexCount, indices);
		break;
	case 2:   // triangle fan
		indexCount = (uint16_t)(count * 3 - 6);
		indices = devState->IndexSpace(indexCount);
		BuildTriangleFanIndices_0088B570(indexCount, indices);
		hr = devState->QueueVersionA(vertexFormat, 4, vertexStride, 0, count, vertices, indexCount, indices);
		break;
	}
	if (hr)
		lastError = MapHR(hr);
}
}  // namespace nSGLDX7
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
