#include <stddef.h>
#include <vector>
#include <map>
#include "cISCPropertyHolder.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZVariant.h"
#include "cS3DVector3.h"
#include "cRZRandom.h"
#include "cISC4FloraSimulator.h"
#include "cISC4Occupant.h"

// Command line; built by 0x914E14, destroyed by 0x419490.
class cRZCmdLine_006B2F70
{
public:
	cRZCmdLine_006B2F70(const char *text);   // 0x914E14
	~cRZCmdLine_006B2F70();                  // 0x419490
	virtual void vfn_0x00_006B2F70(); virtual void vfn_0x04_006B2F70(); virtual void vfn_0x08_006B2F70(); virtual void vfn_0x0c_006B2F70(); virtual void vfn_0x10_006B2F70(); virtual void vfn_0x14_006B2F70(); virtual void vfn_0x18_006B2F70(); virtual void vfn_0x1c_006B2F70(); virtual void vfn_0x20_006B2F70(); virtual void vfn_0x24_006B2F70(); virtual void vfn_0x28_006B2F70(); virtual void vfn_0x2c_006B2F70(); virtual void vfn_0x30_006B2F70(); virtual void vfn_0x34_006B2F70(); virtual void vfn_0x38_006B2F70(); virtual void vfn_0x3c_006B2F70();
	virtual const cRZString &GetArgument_006B2F70(int index) const;   // +0x40
	int GetArgumentCount() const;   // 0x913E8A
	// The original calls GetArgument_006B2F70 through the vtable of its local object, so through an inline wrapper.
	const cRZString &operator[](int index) const { return GetArgument_006B2F70(index); }
private:
	int field_0x04;
	std::vector<cRZString> arguments;   // +0x08
	cRZString field_0x14, field_0x28;
};
uint32_t ParseUint32_006B2F70(const char *text);   // 0x90FE93

struct cIGZVariantList_006B2F70 { virtual void vfn_0x00_006B2F70(); virtual void vfn_0x04_006B2F70(); virtual void vfn_0x08_006B2F70(); virtual void vfn_0x0c_006B2F70(); virtual void vfn_0x10_006B2F70(); virtual cIGZVariant *GetAt(int index); };                      // +0x14
struct cIGZMessage2Standard_006B2F70
{
	virtual void vfn_0x00_006B2F70(); virtual void vfn_0x04_006B2F70(); virtual void vfn_0x08_006B2F70(); virtual void vfn_0x0c_006B2F70();
	virtual uint32_t GetType();       // +0x10
	virtual void vfn_0x14_006B2F70(); virtual void vfn_0x18_006B2F70(); virtual void vfn_0x1c_006B2F70(); virtual void vfn_0x20_006B2F70();
	virtual uint32_t GetData1();      // +0x24
	virtual void *GetVoid1();         // +0x28
	virtual void vfn_0x2c_006B2F70(); virtual void vfn_0x30_006B2F70(); virtual void vfn_0x34_006B2F70();
	virtual uint32_t GetData2();      // +0x38
	virtual void *GetVoid2();         // +0x3c
	virtual void vfn_0x40_006B2F70(); virtual void vfn_0x44_006B2F70(); virtual void vfn_0x48_006B2F70();
	virtual uint32_t GetData3();      // +0x4c
};
struct cISC4Simulator_006B2F70 { virtual void vfn_0x00_006B2F70(); virtual void vfn_0x04_006B2F70(); virtual void vfn_0x08_006B2F70(); virtual void vfn_0x0c_006B2F70(); virtual void vfn_0x10_006B2F70(); virtual bool IsRunning(); };   // +0x14
struct sCellRect_006B2F70 { int left, top, right, bottom; };
struct cSC4StaticFloraData;
extern std::vector<uint32_t> gFloraTypes_006B2F70;             // 0xB49044
extern std::map<int, cSC4StaticFloraData *> gFloraInfo_006B2F70;        // 0xB49050
extern std::map<int, int> gFloraFamilies_006B2F70;             // 0xB4905C, TODO(layout): element type not known here

struct cIGZMessageTarget2_006B2F70
{
	virtual void vfn_0x00_006B2F70(); virtual void vfn_0x04_006B2F70(); virtual void vfn_0x08_006B2F70();
	virtual bool DoMessage(cIGZMessage2Standard_006B2F70 *message);   // +0x0c
};
struct cSC4FloraSimulator_006B2F70 : cISC4FloraSimulator, cIGZMessageTarget2_006B2F70
{
	char pad_0x08[0x18];           // TODO(layout): only the members used here are named
	cISC4Simulator_006B2F70 *simulator;     // +0x20
	char pad_0x24[8];
	bool floraEnabled;             // +0x2c
	bool simulationEnabled;        // +0x2d
	bool propagationEnabled;       // +0x2e
	bool preserveFlora;            // +0x2f
	float cityWidth, cityDepth;    // +0x30
	int cellCountX, cellCountZ;    // +0x38
	uint32_t currentDate;          // +0x40
	char pad_0x44[0x44];
	cRZRandom random;              // +0x88
	void EnableFlora_006B2F70(bool enable);                                // 0x6B19E0
	bool DropSeed_006B2F70(uint32_t type, float x, float z);               // 0x6B0980
	void DoDailySimulation_006B2F70();                                     // 0x6B16D0
	void DoMonthlySimulation_006B2F70();                                   // 0x6B2CB0
	void TerrainChanged_006B2F70(sCellRect_006B2F70 *cells);                        // 0x6B1AB0
	void OccupantRemoved_006B2F70(cISC4Occupant *occupant, uint32_t a);    // 0x6B1190
	void OccupantInserted_006B2F70(cISC4Occupant *occupant, uint32_t a);   // 0x6B04F0
	void LoadFloraData_006B2F70();                                         // 0x6B0760
	void LoadTuningParameters_006B2F70();                                  // 0x6B00F0
	virtual bool DoMessage(cIGZMessage2Standard_006B2F70 *message);
};
#pragma code_seg(".text$006B2F70")
bool cSC4FloraSimulator_006B2F70::DoMessage(cIGZMessage2Standard_006B2F70 *message)
{
	switch (message->GetType())
	{
	case 0x26d31ec4:
		simulationEnabled = false;
		if (!propagationEnabled)
			break;
	case 0x26d31ec5:
		simulationEnabled = true;
		break;
	case 0x230e27ac:
		if (message->GetData1() == 0x95bdc9c)
		{
			cRZCmdLine_006B2F70 command(static_cast<cIGZString *>(message->GetVoid2())->ToChar());
			if (command.GetArgumentCount() >= 2)
			{
				cRZString action(command[1]);
				action.MakeLower();
				if (action == "on")
				{
					if (floraEnabled != true)
						floraEnabled = true;
				}
				else if (action == "off")
					EnableFlora_006B2F70(false);
				else if (action == "preserve")
				{
					preserveFlora = true;
					if (command.GetArgumentCount() >= 3)
					{
						cRZString option(command[2]);
						option.MakeLower();
						if (option == "off")
							preserveFlora = false;
					}
				}
				else if (action == "propogation")
				{
					propagationEnabled = true;
					simulationEnabled = true;
					if (command.GetArgumentCount() >= 3)
					{
						cRZString option(command[2]);
						option.MakeLower();
						if (option == "off")
						{
							propagationEnabled = false;
							simulationEnabled = false;
						}
					}
				}
				else if (action == "blast")
				{
					uint32_t blastCount = ParseUint32_006B2F70(command[2].c_str());
					uint32_t seedCount = ParseUint32_006B2F70(command[3].c_str());
					uint32_t radius = ParseUint32_006B2F70(command[4].c_str());
					for (uint32_t i = 0; i < blastCount; ++i)
					{
						float centerX = random.RandomDoubleUniform() * cityWidth;
						float centerZ = random.RandomDoubleUniform() * cityDepth;
						for (uint32_t j = 0; j < seedCount; ++j)
						{
							float x = (float)(random.RandomDoubleGaussian() * radius + centerX);
							float z = (float)(random.RandomDoubleGaussian() * radius + centerZ);
							if (x >= 0.0 && z >= 0.0 && x < cityWidth && z <= cityDepth)
							{
								int score;
								DropSeed_006B2F70(GetBestFloraTypeForLocation(x, z, reinterpret_cast<float &>(score)), x, z);
							}
						}
					}
				}
				return true;
			}
		}
	case 0xc53d10aa:
	{
		message->GetData1();
		uint32_t instance = message->GetData2();
		if (GetStaticFloraData(instance))
		{
			gFloraTypes_006B2F70.clear();
			gFloraInfo_006B2F70.clear();
			gFloraFamilies_006B2F70.clear();
			LoadFloraData_006B2F70();
		}
		if (instance == 0x1a2fdb6a)
			LoadTuningParameters_006B2F70();
		break;
	}
	case 0x66956814:
		DoDailySimulation_006B2F70();
		break;
	case 0x278e6003:
		if (simulator && simulator->IsRunning())
		{
			uint32_t cornerX = message->GetData1();
			uint32_t cornerZ = message->GetData2();
			sCellRect_006B2F70 cells;
			cells.left = (int)(cornerX >> 16) - 1;
			cells.top = (int)(cornerZ >> 16) - 1;
			cells.right = (unsigned short)cornerX;
			cells.bottom = (unsigned short)cornerZ;
			if (cells.left < 0)
				cells.left = 0;
			if (cells.right >= cellCountX)
				cells.right = cellCountX - 1;
			if (cells.top < 0)
				cells.top = 0;
			if (cells.bottom >= cellCountZ)
				cells.bottom = cellCountZ - 1;
			TerrainChanged_006B2F70(&cells);
		}
		break;
	case 0x66956816:
		currentDate = message->GetData1();
		DoMonthlySimulation_006B2F70();
		break;
	case 0x99ef1143:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db))
			OccupantRemoved_006B2F70(occupant, message->GetData3());
		break;
	}
	case 0x99ef1142:
	{
		cISC4Occupant *occupant = static_cast<cISC4Occupant *>(message->GetVoid1());
		if (!occupant->AsPropertyHolder()->HasProperty(0x29244db))
			OccupantInserted_006B2F70(occupant, message->GetData3());
		break;
	}
	case 0xab99a64b:
	{
		cIGZVariantList_006B2F70 *arguments = static_cast<cIGZVariantList_006B2F70 *>(message->GetVoid1());
		uint32_t type = arguments->GetAt(0)->GetValUint32();
		cS3DVector3 position;
		position.x = arguments->GetAt(1)->GetValFloat32();
		position.y = arguments->GetAt(2)->GetValFloat32();
		position.z = -1.0f;
		AddNewFloraOccupant(type, reinterpret_cast<float *>(&position), false);
		break;
	}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
