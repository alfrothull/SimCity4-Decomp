class cISC4Occupant;
typedef unsigned char uint8_t;
typedef uint8_t tPathType;

struct cTileInfo
{
	cISC4Occupant *occupant;
	char pad_0x04[0x50];
	cTileInfo *next;   // 0x54
};

class cSC4TrafficNetworkMap
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual cTileInfo *SafeGetTileInfoAtCell(int x, int z) const;   // +0x38
	virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	// cl numbers overloads in reverse order of declaration: the cell overload is +0x74, the occupant overload +0x70
	virtual bool ConnectionExists(int x, int z, uint8_t edge1, uint8_t edge2, tPathType type) const;
	virtual bool ConnectionExists(cISC4Occupant *occupant, uint8_t edge1, uint8_t edge2, tPathType type) const;

private:
	inline bool HasConnection(const cTileInfo *info, uint8_t edge1, uint8_t edge2, tPathType type) const
	{
		return ConnectionExists(info->occupant, edge1, edge2, type);
	}
};

#pragma code_seg(".text$004AE030")
// Tells whether any network occupant of the cell connects the two edges for this path type.
bool cSC4TrafficNetworkMap::ConnectionExists(int x, int z, uint8_t edge1, uint8_t edge2, tPathType type) const
{
	bool found = false;
	cTileInfo *info = SafeGetTileInfoAtCell(x, z);
	while (info)
	{
		const bool connected = HasConnection(info, edge1, edge2, type);
		if (connected)
		{
			found = true;
			break;
		}
		info = info->next;
	}
	return found;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
