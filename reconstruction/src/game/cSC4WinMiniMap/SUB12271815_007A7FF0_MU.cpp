// cSC4WinMiniMap::UpdateTerrainAndZoneMap: paints the changed blocks of the map image: ground colour by height with the
// light of the turned camera, water by depth, then the zones, and copies each block to the image in the size of the map.
#include <vector>
#include <math.h>
#pragma intrinsic(sqrt, fabs)
#include "cS3DVector3.h"
#include "cISC43DRender.h"
#include "cISTETerrain.h"

extern const float kOne_007A7FF0;   // 0x00B0DB8C, 1.0f
inline void Normalize(cS3DVector3 &v)
{
	float inverse = kOne_007A7FF0 / v.Length();
	v.x *= inverse;
	v.y *= inverse;
	v.z *= inverse;
}
struct tRect_007A7FF0 { int left, top, right, bottom; };
struct cSC4CameraControl
{
	char pad_0x000[0x10c];
	uint32_t rotation;   // +0x10c, bit 0: quarter turn, bit 1: half turn
	uint32_t GetRotation() const { return rotation; }
};
typedef std::vector<std::vector<signed char> > cZoneGrid_007A7FF0;
struct cISC4SimGrid_007A7FF0
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
	virtual cZoneGrid_007A7FF0 *GetColumns();                 // +0x64
};
struct cISC4ZoneManager_007A7FF0
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual cISC4SimGrid_007A7FF0 *GetZoneGrid();          // +0x14
};
extern cISTETerrain *gTerrain_007A7FF0;                        // 0xB43CF4
extern cISC43DRender *g3DRender_007A7FF0;                // 0xB43DD0
extern cISC4ZoneManager_007A7FF0 *gZoneManager_007A7FF0;                    // 0xB43D14

typedef void (*tBlockCopy)(uint32_t *target, int targetPitch, uint32_t *source, int sourcePitch, int width, int height);
void Downsample16_007A7FF0(uint32_t *target, int targetPitch, uint32_t *source, int sourcePitch, int width, int height);    // 0x7A6BD0
void Downsample4_007A7FF0(uint32_t *target, int targetPitch, uint32_t *source, int sourcePitch, int width, int height);    // 0x7A6AD0
void CopyBlock_007A7FF0(uint32_t *target, int targetPitch, uint32_t *source, int sourcePitch, int width, int height);       // 0x7A6A70
void EnlargeBlock2_007A7FF0(uint32_t *target, int targetPitch, uint32_t *source, int sourcePitch, int width, int height);   // 0x7A6E60
void EnlargeBlock4_007A7FF0(uint32_t *target, int targetPitch, uint32_t *source, int sourcePitch, int width, int height);   // 0x7A6EE0

inline int RoundToInt_007A7FF0(float value)
{
	value += 12582912.0f;
	return *(int *)&value - 0x4b400000;
}
inline int FloorToInt_007A7FF0(float value)
{
	int result = RoundToInt_007A7FF0(value - 0.5f);
	if ((float)(result + 1) == value)
		result = result + 1;
	return result;
}
inline int ClampToByte_007A7FF0(int value)
{
	if ((uint32_t)value >= 256)
		value = (~value >> 31) & 0xff;
	return value;
}

// as in the matched GZPaint
template <class T> inline void Swap(T &a, T &b)
{
	T old = a;
	a = b;
	b = old;
}
class cSC4WinMiniMap_007A7FF0
{
public:
	void UpdateTerrainAndZoneMap();
	bool IsBlockDirty(int blockX, int blockZ) const { return (dirtyBlocks[(blockX >> 5) + blockZ] & (1 << (blockX & 31))) != 0; }

	char pad_0x000[0xe0];
	unsigned char mapFlags;     // +0xe0
	char pad_0xe1[3];
	int imageWidth;             // +0xe4
	char pad_0xe8[0xfd - 0xe8];
	bool blocksDirty;           // +0xfd
	char pad_0xfe[0x104 - 0xfe];
	int zoomShift;              // +0x104
	std::vector<uint32_t> zoneColors;   // +0x108
	uint32_t *image;            // +0x114
	int imagePitch;             // +0x118
	char pad_0x11c[4];
	uint32_t dirtyBlocks[16];   // +0x120
	uint32_t heightColors[256]; // +0x160
	uint32_t waterColors[256];  // +0x560
};

void RZFillDwords_007A7FF0(void *target, unsigned int value, unsigned int count);   // 0x910003
#pragma code_seg(".text$007A7FF0")
void cSC4WinMiniMap_007A7FF0::UpdateTerrainAndZoneMap()
{
	cISTETerrain *terrain = gTerrain_007A7FF0;
	if (terrain)
	{
		int blockCountX = terrain->CellCountX() >> 4;
		int blockCountZ = terrain->CellCountZ() >> 4;
		float seaLevel = terrain->GetSeaLevel();
		cS3DVector3 light(-0.57735026f, 0.57735026f, -0.57735026f);
		uint32_t rotation = g3DRender_007A7FF0->GetCameraControl()->GetRotation();
		// turned with the camera; components by index as in the matched 0x007F6CC0 (with .x and .z the code differs)
		if (rotation & 1)
		{
			Swap(light[0], light[2]);
			light[0] = -light[0];
		}
		if (rotation & 2)
		{
			light[0] = -light[0];
			light[2] = -light[2];
		}
		// named constants: the binary fills these statics behind guard bits, with a literal start value there are none (tested)
		const float kAmbient = 0.5f;
		const float kDiffuse = 63.75f;
		static float ambient = kAmbient;
		static float ambientBias = ambient * 255.0f + 0.25f;
		static float diffuse = kDiffuse;
		light *= diffuse;
		cZoneGrid_007A7FF0 *zoneGrid = gZoneManager_007A7FF0->GetZoneGrid()->GetColumns();
		for (int blockZ = 0; blockZ < blockCountZ; blockZ++)
		{
			for (int blockX = 0; blockX < blockCountX; blockX++)
			{
				if (IsBlockDirty(blockX, blockZ))
				{
					int cellX = blockX * 16;
					int cellZ = blockZ * 16;
					tRect_007A7FF0 cells;
					float altitudes[16][16];
					float waterDepths[16][16];
					uint32_t pixels[16][16];
					cells.left = cellX;
					cells.top = cellZ;
					cells.right = cellX + 15;
					cells.bottom = cellZ + 15;
					terrain->GetAltitudes(reinterpret_cast<const SC4Rect<int32_t> &>(cells), &altitudes[0][0], 16, 1);
					terrain->GetWaterDepths(reinterpret_cast<const SC4Rect<int32_t> &>(cells), &waterDepths[0][0], 16, 1);
					int z;
					for (z = 0; z < 16; z++)
					{
						for (int x = 0, row = cellZ + z; x < 16; x++)
						{
							float altitude = altitudes[z][x] - seaLevel;
							uint32_t ground = heightColors[ClampToByte_007A7FF0(FloorToInt_007A7FF0(0.2f * altitude) + 64)];
							cS3DVector3 normal(0.0f, 1.0f, 0.0f);
							if (altitude >= 0.0f)
							{
								terrain->GetVertexNormal(cellX + x, row, normal);
								normal.y *= 0.4f;
								Normalize(normal);
							}
							float shade = normal.Dot(light);
							shade += fabsf(shade);
							int brightness = RoundToInt_007A7FF0(shade + ambientBias);
							uint32_t color = ((((ground & 0xff00ff) * brightness + 0x800080) & 0xff00ff00) + (((ground & 0xff00) * brightness + 0x8000) & 0xff0000)) >> 8;
							uint32_t water = waterColors[ClampToByte_007A7FF0(FloorToInt_007A7FF0(waterDepths[z][x]))];
							uint32_t alpha = water >> 24;
							if (alpha)
							{
								color = (((((color & 0xff00ff) << 8) + ((water & 0xff00ff) - (color & 0xff00ff)) * alpha + 0x800080) & 0xff00ff00) + ((((color & 0xff00) << 8) + ((water & 0xff00) - (color & 0xff00)) * alpha + 0x8000) & 0xff0000)) >> 8;
							}
							pixels[z][x] = color;
						}
					}
					if (mapFlags & 1)
					{
						for (int x = 0; x < 16; x++)
						{
							const signed char *zones = &(*zoneGrid)[cellX + x][cellZ];
							for (z = 0; z < 16; z++)
							{
								if (pixels[z][x] < 0x1000000)
								{
									uint32_t zoneColor = zoneColors[zones[z]];
									if (zoneColor)
										pixels[z][x] = zoneColor;
								}
							}
						}
					}
					uint32_t *target = image + ((cellZ << 4) >> (zoomShift + 4)) * imagePitch + ((cellX << 4) >> (zoomShift + 4));
					int size = 0x100 >> (zoomShift + 4);
					tBlockCopy copy = 0;
					switch (zoomShift)
					{
					case 2: copy = Downsample16_007A7FF0; break;
					case 1: copy = Downsample4_007A7FF0; break;
					case 0: copy = CopyBlock_007A7FF0; break;
					case -1: copy = EnlargeBlock2_007A7FF0; break;
					case -2: copy = EnlargeBlock4_007A7FF0; break;
					}
					if (copy)
						copy(target, imageWidth << 2, &pixels[0][0], 0x40, size, size);
				}
			}
		}
		blocksDirty = false;
		RZFillDwords_007A7FF0(dirtyBlocks, 0, 16);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
