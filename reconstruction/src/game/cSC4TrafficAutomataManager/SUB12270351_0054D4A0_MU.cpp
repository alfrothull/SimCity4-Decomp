// cSC4TrafficAutomataManager_0054D4A0 (vtable 0x00A9BD88, slot 88): trip counts of a tile scaled by the travel direction
class cISC4NetworkOccupant_0054D4A0;
struct tTileInfo_0054D4A0 { char pad_0x00[0x34]; unsigned short mTrips[4][4]; };  // +0x34
class cSC4TrafficAutomataManager_0054D4A0
{
public:
	virtual void vfn_0x00_0054D4A0(); virtual void vfn_0x04_0054D4A0(); virtual void vfn_0x08_0054D4A0(); virtual void vfn_0x0c_0054D4A0(); virtual void vfn_0x10_0054D4A0(); virtual void vfn_0x14_0054D4A0(); virtual void vfn_0x18_0054D4A0(); virtual void vfn_0x1c_0054D4A0(); virtual void vfn_0x20_0054D4A0(); virtual void vfn_0x24_0054D4A0(); virtual void vfn_0x28_0054D4A0(); virtual void vfn_0x2c_0054D4A0(); virtual void vfn_0x30_0054D4A0(); virtual void vfn_0x34_0054D4A0(); virtual void vfn_0x38_0054D4A0(); virtual void vfn_0x3c_0054D4A0(); virtual void vfn_0x40_0054D4A0(); virtual void vfn_0x44_0054D4A0(); virtual void vfn_0x48_0054D4A0(); virtual void vfn_0x4c_0054D4A0(); virtual void vfn_0x50_0054D4A0(); virtual void vfn_0x54_0054D4A0(); virtual void vfn_0x58_0054D4A0(); virtual void vfn_0x5c_0054D4A0(); virtual void vfn_0x60_0054D4A0(); virtual void vfn_0x64_0054D4A0(); virtual void vfn_0x68_0054D4A0(); virtual void vfn_0x6c_0054D4A0(); virtual void vfn_0x70_0054D4A0(); virtual void vfn_0x74_0054D4A0(); virtual void vfn_0x78_0054D4A0(); virtual void vfn_0x7c_0054D4A0(); virtual void vfn_0x80_0054D4A0(); virtual void vfn_0x84_0054D4A0(); virtual void vfn_0x88_0054D4A0(); virtual void vfn_0x8c_0054D4A0(); virtual void vfn_0x90_0054D4A0(); virtual void vfn_0x94_0054D4A0(); virtual void vfn_0x98_0054D4A0(); virtual void vfn_0x9c_0054D4A0(); virtual void vfn_0xa0_0054D4A0(); virtual void vfn_0xa4_0054D4A0(); virtual void vfn_0xa8_0054D4A0(); virtual void vfn_0xac_0054D4A0(); virtual void vfn_0xb0_0054D4A0(); virtual void vfn_0xb4_0054D4A0(); virtual void vfn_0xb8_0054D4A0(); virtual void vfn_0xbc_0054D4A0(); virtual void vfn_0xc0_0054D4A0(); virtual void vfn_0xc4_0054D4A0(); virtual void vfn_0xc8_0054D4A0(); virtual void vfn_0xcc_0054D4A0(); virtual void vfn_0xd0_0054D4A0(); virtual void vfn_0xd4_0054D4A0(); virtual void vfn_0xd8_0054D4A0(); virtual void vfn_0xdc_0054D4A0(); virtual void vfn_0xe0_0054D4A0(); virtual void vfn_0xe4_0054D4A0(); virtual void vfn_0xe8_0054D4A0(); virtual void vfn_0xec_0054D4A0(); virtual void vfn_0xf0_0054D4A0(); virtual void vfn_0xf4_0054D4A0(); virtual void vfn_0xf8_0054D4A0(); virtual void vfn_0xfc_0054D4A0(); virtual void vfn_0x100_0054D4A0(); virtual void vfn_0x104_0054D4A0(); virtual void vfn_0x108_0054D4A0(); virtual void vfn_0x10c_0054D4A0(); virtual void vfn_0x110_0054D4A0(); virtual void vfn_0x114_0054D4A0(); virtual void vfn_0x118_0054D4A0(); virtual void vfn_0x11c_0054D4A0(); virtual void vfn_0x120_0054D4A0(); virtual void vfn_0x124_0054D4A0(); virtual void vfn_0x128_0054D4A0(); virtual void vfn_0x12c_0054D4A0(); virtual void vfn_0x130_0054D4A0(); virtual void vfn_0x134_0054D4A0(); virtual void vfn_0x138_0054D4A0(); virtual void vfn_0x13c_0054D4A0(); virtual void vfn_0x140_0054D4A0(); virtual void vfn_0x144_0054D4A0(); virtual void vfn_0x148_0054D4A0(); virtual void vfn_0x14c_0054D4A0(); virtual void vfn_0x150_0054D4A0(); virtual void vfn_0x154_0054D4A0(); virtual void vfn_0x158_0054D4A0();
	virtual float GetCommotionMultiplier_0054D4A0(cISC4NetworkOccupant_0054D4A0 *occupant, int kind);   // +0x15c
	virtual void GetOccupantTripEdgeDensity(cISC4NetworkOccupant_0054D4A0 *occupant, tTileInfo_0054D4A0 *info, float direction, float (*density)[4]);
};
#pragma code_seg(".text$0054D4A0")
void cSC4TrafficAutomataManager_0054D4A0::GetOccupantTripEdgeDensity(cISC4NetworkOccupant_0054D4A0 *occupant, tTileInfo_0054D4A0 *info, float direction, float (*density)[4])
{
	float scale = GetCommotionMultiplier_0054D4A0(occupant, 7);
	if (direction >= 0.0f)
	{
		for (int i = 0; i != 4; ++i)
			for (int j = 0; j != 4; ++j)
				density[i][j] = info->mTrips[i][j] * scale * direction;
	}
	else
	{
		direction = -direction;
		for (int i = 0; i != 4; ++i)
			for (int j = 0; j != 4; ++j)
				density[i][j] = info->mTrips[j][i] * scale * direction;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
