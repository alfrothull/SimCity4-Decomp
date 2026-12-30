// nSGLDX7::cDevState: draw user-memory primitives, used by 0x00889E00 for vertices too large
// to queue (names inferred; probably cPrimitiveManager::DrawPrimsImmediate in the Mac build). The vertices are normally
// interleaved in the layout of the vertex format; when the caller's stride differs from the format's
// own, the same block is described to Direct3D as strided data.
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

namespace nSGLDX7
{
// DirectX 7 SDK: D3DDP_PTRSTRIDE, D3DDRAWPRIMITIVESTRIDEDDATA
struct D3DDP_PTRSTRIDE
{
	const void *data;
	uint32_t stride;
};
struct D3DDRAWPRIMITIVESTRIDEDDATA
{
	D3DDP_PTRSTRIDE position;
	D3DDP_PTRSTRIDE normal;
	D3DDP_PTRSTRIDE diffuse;
	D3DDP_PTRSTRIDE specular;
	D3DDP_PTRSTRIDE textureCoords[8];
};

// Eight pairs of texture coordinates, one behind the other in every vertex.
__forceinline void SetTextureCoords(D3DDRAWPRIMITIVESTRIDEDDATA &data, const float *element, uint32_t stride)
{
	for (int i = 0; i < 8; i++)
	{
		data.textureCoords[i].data = element + i * 2;
		data.textureCoords[i].stride = stride;
	}
}

enum { D3DFVF_DIFFUSE = 0x40 };

template <int N> struct Idx {};
template <int N> struct Fill : Fill<N - 1> { virtual void f(Idx<N>) = 0; };
template <> struct Fill<0> {};

// IDirect3DDevice7, slots 25 to 30
class ID3DDev7 : public Fill<25>
{
public:
	virtual long __stdcall DrawPrimitive(uint32_t type, uint32_t fvf, const void *vertices, uint32_t count, uint32_t flags) = 0;
	virtual long __stdcall DrawIndexedPrimitive(uint32_t type, uint32_t fvf, const void *vertices, uint32_t count, uint16_t *indices, uint32_t indexCount, uint32_t flags) = 0;
	virtual long __stdcall SetClipStatus(void *) = 0;
	virtual long __stdcall GetClipStatus(void *) = 0;
	virtual long __stdcall DrawPrimitiveStrided(uint32_t type, uint32_t fvf, D3DDRAWPRIMITIVESTRIDEDDATA *data, uint32_t count, uint32_t flags) = 0;
	virtual long __stdcall DrawIndexedPrimitiveStrided(uint32_t type, uint32_t fvf, D3DDRAWPRIMITIVESTRIDEDDATA *data, uint32_t count, uint16_t *indices, uint32_t indexCount, uint32_t flags) = 0;
};

class cDevState
{
public:
	long DrawUserPrimitive(uint32_t fvf, uint32_t formatStride, uint32_t type, int stride, uint32_t count, const void *vertices, uint32_t indexCount, uint16_t *indices);
private:
	char pad_0x00[0x14];
	ID3DDev7 *dev;            // +0x14
};

#pragma code_seg(".text$00889450")
long cDevState::DrawUserPrimitive(uint32_t fvf, uint32_t formatStride, uint32_t type, int stride, uint32_t count, const void *vertices, uint32_t indexCount, uint16_t *indices)
{
	if (stride != formatStride)
	{
		D3DDRAWPRIMITIVESTRIDEDDATA data;
		data.position.data = vertices;
		data.position.stride = stride;
		const float *element = static_cast<const float *>(vertices) + 3;
		// codegen-only: the texture coordinates are set in both arms; known only from the bytes
		if (fvf & D3DFVF_DIFFUSE)
		{
			data.diffuse.data = element++;
			data.diffuse.stride = stride;
			SetTextureCoords(data, element, stride);
		}
		else
			SetTextureCoords(data, element, stride);
		return indices ? dev->DrawIndexedPrimitiveStrided(type, fvf, &data, count, indices, indexCount, 0)
			: dev->DrawPrimitiveStrided(type, fvf, &data, count, 0);
	}
	return indices ? dev->DrawIndexedPrimitive(type, fvf, vertices, count, indices, indexCount, 0)
		: dev->DrawPrimitive(type, fvf, vertices, count, 0);
}
#pragma code_seg()
}  // namespace nSGLDX7
// submitted: alfrothull; model claude-opus-5-6
