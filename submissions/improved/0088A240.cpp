typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

// The game's vector of 16-bit indices; resize (0x00465710) takes the fill value by reference.
struct cIndexVector
{
	uint16_t *first;
	uint16_t *last;
	uint16_t *endOfStorage;

	uint16_t *begin() const { return first; }
	uint16_t *end() const { return last; }
	// codegen-only: begin() bound to a reference; without it cl reads the start again for the capacity
	uint32_t size() const { uint16_t *const &start = begin(); return end() - start; }
	uint32_t capacity() const { return endOfStorage - begin(); }
	void resize(uint32_t count, const uint16_t &value);   // 0x00465710
	uint16_t &operator[](uint32_t index) { return first[index]; }
};

// Device state of the Direct3D 7 driver; its index buffer is filled piece by piece.
class cDevState
{
public:
	uint16_t *IndexSpace(uint32_t count);

private:
	long Update();   // 0x00889BF0, draws what is pending

	char pad_0x00[0x24];
	cIndexVector indices;   // +0x24
	uint32_t indexUsed;     // +0x30
};

#pragma code_seg(".text$0088A240")
// Returns room for count more indices; draws and starts over when the buffer would have to grow beyond its storage.
uint16_t *cDevState::IndexSpace(uint32_t count)
{
	const uint32_t need = indexUsed + count;
	if (need > indices.size())
	{
		if (need > indices.capacity())
		{
			Update();
			indexUsed = 0;
		}
		indices.resize(need, 0);
	}
	uint16_t *space = &indices[indexUsed];
	indexUsed += count;
	return space;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 0088A240
