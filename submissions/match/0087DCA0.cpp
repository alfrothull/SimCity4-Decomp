// The OpenGL driver (GLDriver.h model, names inferred).
#include "GLDriver.h"

namespace nSGLGL
{
// STLport 4.5.3's resize: the value goes by reference
class cIndexVector : public std::vector<int>
{
public:
	void resize(size_type newSize, const int &value)
	{
		if (newSize < size())
			erase(begin() + newSize, end());
		else
			insert(end(), newSize - size(), value);
	}
	void resize(size_type newSize) { resize(newSize, int()); }
};
#pragma code_seg(".text$0087DCA0")
// swaps red and blue in the colour of every vertex an index list uses
void cGDriver::SwapVertexColors(int32_t count, uint32_t gdType, const void *indices)
{
	if (vertexData)
	{
		if (VertexFormatNumElements(vertexFormat, 5))
		{
			uint8_t colorOffset = (uint8_t)VertexFormatElementOffset(vertexFormat, 5, 0);
			cIndexVector vertices;
			vertices.resize(count);
			int i;
			switch (gdType)
			{
			case 0:
				for (i = 0; i < count; i++) vertices[i] = ((const signed char *)indices)[i];
				break;
			case 1:
				for (i = 0; i < count; i++) vertices[i] = ((const uint8_t *)indices)[i];
				break;
			case 2:
				for (i = 0; i < count; i++) vertices[i] = ((const short *)indices)[i];
				break;
			case 3:
				for (i = 0; i < count; i++) vertices[i] = ((const unsigned short *)indices)[i];
				break;
			case 4:
				for (i = 0; i < count; i++) vertices[i] = ((const int *)indices)[i];
				break;
			case 5:
				for (i = 0; i < count; i++) vertices[i] = ((const unsigned int *)indices)[i];
				break;
			}
			std::sort(vertices.begin(), vertices.end());
			int *last = std::unique(vertices.begin(), vertices.end());
			for (int *it = vertices.begin(); it != last; ++it)
			{
				uint32_t *color = (uint32_t *)(vertexData + vertexStride * *it + colorOffset);
				uint32_t c = *color;
				*color = ((c >> 16) & 0xFF) | ((c & 0xFF) << 16) | (c & 0xFF00FF00);
			}
		}
	}
}

}  // namespace nSGLGL
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
