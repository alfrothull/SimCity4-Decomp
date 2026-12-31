#include "cIGZBuffer.h"

// pixel steps of one column and one row of a bitmap rotated by quarter turns
#pragma code_seg(".text$007A65D0")
void GetRotationSteps_007A65D0(int rotation, int pitch, int *stepX, int *stepY)
{
	switch (rotation)
	{
	case 0:                                                      // own entry in the jump table
		goto unrotated;
	case 1:
		*stepX = pitch;
		*stepY = -1;
		return;
	case 2:
		*stepX = -1;
		*stepY = -pitch;
		return;
	case 3:
		*stepX = -pitch;
		*stepY = 1;
		return;
	default:
	unrotated:
		*stepX = 1;
		*stepY = pitch;
		return;
	}
}
// copies a square bitmap to dst, rotated by quarter turns, with full alpha
#pragma code_seg(".text$007A66F0")
void RotateBlt_007A65D0(cIGZBuffer *dst, const uint32_t *src, int srcPitch, uint32_t size, int rotation)
{
	int stepX, stepY;
	GetRotationSteps_007A65D0(rotation, srcPitch, &stepX, &stepY);
	int startX = stepX < 0 ? size - 1 : 0;
	int startY = stepY < 0 ? size - 1 : 0;
	src += -(startX * stepX + startY * stepY);
	if (dst->Lock(0x8040))
	{
		uint32_t *dstRow = reinterpret_cast<uint32_t *>(dst->GetColorSurfaceBits());
		uint32_t dstPitch = dst->GetColorSurfaceStride();
		for (uint32_t y = 0; y < size; ++y)
		{
			const uint32_t *srcPixel = src;
			for (uint32_t x = 0; x < size; ++x)
			{
				dstRow[x] = *srcPixel | 0xff000000;
				srcPixel += stepX;
			}
			src += stepY;
			dstRow = (uint32_t *)((char *)dstRow + dstPitch);
		}
		dst->Unlock(0x8040);
	}
}
#pragma code_seg(".text$007A67F0")
void RotateBltDual_007A65D0(cIGZBuffer *dst, uint32_t *under, int underPitch, uint32_t size, cIGZBuffer *src, int rotation)
{
	if (src->Lock(0x8040))
	{
		uint32_t *srcRow = reinterpret_cast<uint32_t *>(src->GetColorSurfaceBits());
		int underStepX, underStepY, srcStepX, srcStepY;
		GetRotationSteps_007A65D0(rotation, underPitch, &underStepX, &underStepY);
		GetRotationSteps_007A65D0(rotation, src->GetColorSurfaceStride() >> 2, &srcStepX, &srcStepY);
		int startX = underStepX < 0 ? size - 1 : 0;
		int startY = underStepY < 0 ? size - 1 : 0;
		under += -(startX * underStepX + startY * underStepY);
		srcRow += -(startX * srcStepX + startY * srcStepY);
		if (dst->Lock(0x8040))
		{
			uint32_t *dstRow = reinterpret_cast<uint32_t *>(dst->GetColorSurfaceBits());
			uint32_t dstPitch = dst->GetColorSurfaceStride();
			for (uint32_t y = 0; y < size; ++y)
			{
				const uint32_t *underPixel = under;
				const uint32_t *srcPixel = srcRow;
				for (uint32_t x = 0; x < size; ++x)
				{
					uint32_t source = *srcPixel;
					uint32_t behind = *underPixel;
					uint32_t inverseAlpha = 0x100 - (source >> 24);
					uint32_t red = ((((behind & 0xff0000) * inverseAlpha + 0x800000) >> 8) + (source & 0xff0000)) & 0xffff0000;
					uint32_t green = ((((behind & 0xff00) * inverseAlpha + 0x8000) >> 8) + (source & 0xff00)) & 0xffff00;
					uint32_t blue = ((((behind & 0xff) * inverseAlpha + 0x80) >> 8) + (source & 0xff)) & 0xffff;
					if (red >= 0xff0000)
						red = 0xff0000;
					if (green >= 0xff00)
						green = 0xff00;
					if (blue >= 0xff)
						blue = 0xff;
					dstRow[x] = blue + green + red - 0x1000000;
					underPixel += underStepX;
					srcPixel += srcStepX;
				}
				under += underStepY;
				srcRow += srcStepY;
				dstRow = (uint32_t *)((char *)dstRow + dstPitch);
			}
			dst->Unlock(0x8040);
		}
		src->Unlock(0x8040);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/anonymous_namespace/SUB12220154_007A65D0_MU.cpp
// merge-vas: 007A66F0
