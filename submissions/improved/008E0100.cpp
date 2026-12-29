// Software rasteriser (names inferred): drains the ring of queued triangles (0x400 records of
// 0x58 bytes), notes whether the vertex colours differ, picks a texture mip level from the texel/pixel area
// ratio, sets the span-renderer globals, fetches (or builds) the span routine and clears
// the touched 256-unit cells before rasterising.
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <mmintrin.h>

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned __int64 uint64_t;

struct cRasterVertex
{
	int32_t x, y, z;      // +0x00 (24.8 fixed point screen position)
	uint32_t color;       // +0x0C
	int32_t u, v;         // +0x10
};

// Render state of a triangle; the two words together are the key of its span routine.
union cRasterState
{
	struct
	{
		uint32_t mode;    // +0x00
		uint32_t format;  // +0x04
	};
	uint64_t key;
};

struct cQueuedTriangle
{
	cRasterVertex vertices[3];   // +0x00
	int32_t texture;      // +0x48
	uint8_t stateChanged; // +0x4C
	uint8_t shade;        // +0x4D
	uint8_t cullFront;    // +0x4E: triangles with a positive area are not drawn
	uint8_t flags;        // +0x4F
	cRasterState state;   // +0x50
};

struct cTextureTable
{
	void GetSize(int32_t texture, uint32_t *width, uint32_t *height);   // 0x008DE900
	const void *Select(int32_t texture, int32_t level);                 // 0x008DF820: the texels of a level, 0 if it is missing
};

struct cSpanCache
{
	void *Find(uint64_t key, uint32_t *stackSize);       // 0x008EBC60
	void *Insert(uint64_t key, uint32_t stackSize);      // 0x008EBE30
};

void *__cdecl RZAlloc(uint32_t size);                    // 0x005E55E0
void __cdecl RZFree(void *p);                            // 0x005E5620
uint32_t __cdecl BuildSpanRoutine(void *code, uint64_t key, uint32_t *size);   // 0x008EFFF0
void __cdecl RasterTriangle(cRasterVertex *a, cRasterVertex *b, cRasterVertex *c, uint32_t stackSize);   // 0x008DD8B0

extern const void *gTexels;              // 0x00B5C5AC
extern uint64_t gTexelMask;              // 0x00B5C580
extern uint64_t gTexelWrap;              // 0x00B5C588
extern void *gSpanRoutine;               // 0x00B5C5B8
extern uint32_t gShade;                  // 0x00B5C5BC
extern const char gDefaultTexels;        // 0x00ACC740

inline int32_t Min3(int32_t a, int32_t b, int32_t c) { return std::min(a, std::min(b, c)); }
inline int32_t Max3(int32_t a, int32_t b, int32_t c) { return std::max(a, std::max(b, c)); }

// twice the signed screen area of a triangle
inline int32_t SignedArea(const cRasterVertex &a, const cRasterVertex &b, const cRasterVertex &c)
{
	return (c.y - a.y) * (b.x - a.x) - (b.y - a.y) * (c.x - a.x);
}

class cTriangleQueue
{
public:
	void Flush();

	uint8_t pad_0x00[0x14];
	cQueuedTriangle *triangles;     // +0x14
	uint32_t pad_0x18[2];
	uint32_t queuedCount;           // +0x20
	uint32_t readIndex;             // +0x24
	uint32_t writeIndex;            // +0x28
	uint8_t pad_0x2C[0x38 - 0x2C];
	cSpanCache spans;               // +0x38
	uint8_t pad_0x39[0x1D8 - 0x39];
	bool perspective;               // +0x1D8
	uint8_t pad_0x1D9[0x35C - 0x1D9];
	cTextureTable textures;         // +0x35C
	uint8_t pad_0x35D[0x3EC - 0x35D];
	uint32_t *cells;                // +0x3EC
	uint8_t pad_0x3F0[0x410 - 0x3F0];
	int32_t cellStride;             // +0x410
};

#pragma code_seg(".text$008E0100")
void cTriangleQueue::Flush()
{
	if (queuedCount != 0)
	{
		while (queuedCount > 0)
		{
			cQueuedTriangle *triangle = &triangles[readIndex & 0x3FF];
			readIndex++;
			cRasterState state = triangle->state;
			cRasterVertex *v0 = &triangle->vertices[0];
			cRasterVertex *v1 = &triangle->vertices[1];
			int32_t texture = triangle->texture;
			cRasterVertex *v2 = &triangle->vertices[2];
			state.format &= ~0x1000;
			state.mode &= ~0x100000;
			uint8_t flags = triangle->flags;
			if ((triangle->vertices[2].color & triangle->vertices[0].color & v1->color) == 0xFFFFFFFF && (state.mode & 0xE0000) != 0x80000)
				state.mode &= ~0x8000;
			else
			{
				state.mode &= ~0x10000;
				if ((triangle->vertices[0].color ^ v1->color) | (triangle->vertices[1].color ^ triangle->vertices[2].color))
					state.mode |= 0x10000;
			}
			bool backFacing = true;
			if (texture >= 0)
			{
				uint32_t width, height;
				textures.GetSize(texture, &width, &height);
				uint32_t maxU = width - 1;
				uint32_t maxV = height - 1;
				int32_t area = SignedArea(*v0, triangle->vertices[1], triangle->vertices[2]);
				backFacing = area < 0;
				int32_t texelArea = abs((v2->v - v0->v) * (v1->u - v0->u) - (v2->u - v0->u) * (v1->v - v0->v));
				area = abs(area);
				if (flags & 0x10)
					state.mode |= 0x100000;
				if (perspective)
				{
					if (texelArea < area)
					{
						if (flags & 4)
							state.format |= 0x1000;
					}
					else if (flags & 2)
						state.format |= 0x1000;
				}
				const void *texels;
				if (flags & 8)
				{
					area <<= 1;
					int32_t level = 0;
					while (texelArea > area && level < 8)
					{
						area <<= 2;
						level++;
					}
					texels = textures.Select(texture, level);
					while (!texels && level > 0)
					{
						level--;
						texels = textures.Select(texture, level);
					}
					v0->u >>= level;
					v0->v >>= level;
					v1->u >>= level;
					v1->v >>= level;
					v2->u >>= level;
					v2->v >>= level;
					maxU >>= level;
					maxV >>= level;
				}
				else
				{
					texels = textures.Select(texture, 0);
				}
				if (state.format & 0x1000)
				{
					v0->u -= 8;
					v0->v -= 8;
					v1->u -= 8;
					v1->v -= 8;
					v2->u -= 8;
					v2->v -= 8;
				}
				if (!texels)
				{
					maxV = 0;
					maxU = 0;
					texels = &gDefaultTexels;
					state.format &= ~0x1000;
				}
				gShade = triangle->shade;
				gTexels = texels;
				gTexelMask = (maxV << 8) | maxU;
				gTexelWrap = (uint64_t)maxV * 0xFFF0000000000000ui64 - (uint64_t)(maxU << 20) + 0x7FFF7FFF7FFF7FFFui64;
			}
			uint32_t stackSize;
			void *routine = spans.Find(state.key, &stackSize);
			if (!routine)
			{
				void *code = RZAlloc(0x1000);
				if (code)
				{
					uint32_t size;
					stackSize = BuildSpanRoutine(code, state.key, &size);
					routine = spans.Insert(state.key, stackSize);
					memcpy(routine, code, size);
					RZFree(code);
				}
			}
			gSpanRoutine = routine;
			int32_t left = Min3(v0->x, v1->x, v2->x) >> 8;
			int32_t right = (Max3(v0->x, v1->x, v2->x) - 1) >> 8;
			int32_t top = Min3(v0->y, v1->y, v2->y) >> 8;
			int32_t bottom = (Max3(v0->y, v1->y, v2->y) - 1) >> 8;
			for (int32_t y = top; y <= bottom; y++)
				for (int32_t x = left; x <= right; x++)
					cells[cellStride * y + x] = 0;
			if (backFacing)
			{
				RasterTriangle(v2, v1, v0, stackSize);
				if (texture < 0 && !triangle->cullFront)
					RasterTriangle(v0, v1, v2, stackSize);
			}
			else if (!triangle->cullFront)
				RasterTriangle(v0, v1, v2, stackSize);
			queuedCount--;
		}
		_mm_empty();
	}
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 008E0100
