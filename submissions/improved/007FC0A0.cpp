// TODO(layout): class name unknown (vtable 00ABD088, slot 8); fields named from use
struct cIGZModel_007FC0A0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual bool vfn_0x20(unsigned frame, void *target); };
struct cGZPersistResourceKey_007FC0A0 { unsigned long type, group, instance; };
struct cIGZPersistResourceManager_007FC0A0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual bool GetResource(const cGZPersistResourceKey_007FC0A0 &key, unsigned long iid, void **out, int a4, int a5); };
extern cIGZPersistResourceManager_007FC0A0 *g_b43ca8;
struct ModelHolder_007FC0A0
{
	void SetModel(cIGZModel_007FC0A0 *newModel);   // 0x00801C40

	char pad_0x00[0x04];
	char frameData[0x24];       // +0x04, filled by the model for one frame
	cIGZModel_007FC0A0 *model;  // +0x28
	char pad_0x2c[0x94 - 0x2c];
	unsigned short frame;       // +0x94
	char pad_0x96[0x98 - 0x96];
};
// Model instance that picks one of several models by index (vtable 0x00ABD088).
class cModelInstance_007FC0A0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual int SelectInstance(unsigned index, char newFlag);   // +0x20, 2: the key changed (also when the model cannot be loaded), else 0

private:
	// codegen-only: the table pointer bound to a reference; known only from the bytes
	unsigned long Entry(unsigned index) const { unsigned long *const &entries = instanceTable; return entries[index]; }

	char pad_0x04[0x08 - 0x04];
	ModelHolder_007FC0A0 holder;                // +0x08
	char pad_0xa0[0xa8 - 0xa0];
	unsigned long *instanceTable;               // +0xa8
	cGZPersistResourceKey_007FC0A0 key;         // +0xac
	unsigned char currentIndex;                 // +0xb8
	char flag;                                  // +0xb9
};

#pragma code_seg(".text$007FC0A0")
int cModelInstance_007FC0A0::SelectInstance(unsigned index, char newFlag)
{
	flag = newFlag;
	if (instanceTable != 0)
	{
		if (currentIndex != index)
		{
			currentIndex = static_cast<unsigned char>(index);
			if (key.instance != Entry(index))
			{
				key.instance = Entry(index);
				cIGZModel_007FC0A0 *model;
				if (g_b43ca8->GetResource(key, 0x9ad0e7e3, reinterpret_cast<void **>(&model), 0, 0))
				{
					model->vfn_0x20(holder.frame, holder.frameData);
					holder.SetModel(model);
					model->Release();
				}
				return 2;
			}
		}
	}
	return 0;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
// improves: 007FC0A0
