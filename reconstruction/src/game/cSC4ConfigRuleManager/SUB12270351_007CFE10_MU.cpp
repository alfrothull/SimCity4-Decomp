// cSC4ConfigRuleManager_007CFE10::ParseConfigFile (0x007CFE10): reads the graphics rules for the installed video card.
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZCOM.h"
#include "cISC4App.h"

// Smart pointer of the game code: assignment does nothing when the object stays the same.

cIGZCOM *GZCOM();   // 0x0090DDF1

// Receives the variables of a script; its first six methods are not used here.
class cIGZScriptVariables_007CFE10 : public virtual cIGZUnknown
{
public:
	virtual void vfn_0x00_007CFE10();
	virtual void vfn_0x04_007CFE10();
	virtual void vfn_0x08_007CFE10();
	virtual void vfn_0x0c_007CFE10();
	virtual void vfn_0x10_007CFE10();
	virtual void vfn_0x14_007CFE10();
	virtual void SetVariable(const char *name, const char *value);   // +0x18
};

// The script engine that runs the .sgr files (class 0x5CF9459A, interface 0x1CF94583).
class cIGZScript_007CFE10 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;                                         // +0x0C
	virtual bool Shutdown() = 0;                                     // +0x10
	virtual void SetVariables(cIGZScriptVariables_007CFE10 *variables) = 0;   // +0x14
	virtual bool AddFile(const char *path, bool required) = 0;       // +0x18
	virtual void vfn_0x1c_007CFE10() = 0;
	virtual bool Parse() = 0;                                        // +0x20
};

struct tConfigRule_007CFE10;
struct tCardRule_007CFE10;

// Collects the rules while the script runs.
class cSC4RuleParser_007CFE10 : public virtual cIGZScriptVariables_007CFE10
{
public:
	cSC4RuleParser_007CFE10();                       // 0x007E4DE0
	static void *operator new(size_t size);   // 0x005E55E0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void SetVariable(const char *name, const char *value);
	virtual void vfn_0x00_script_007CFE10();

	uint8_t pad_0x08[0x90 - 0x08];
	std::vector<tConfigRule_007CFE10> rules;         // +0x90
	uint8_t pad_0x9c[0xa8 - 0x9c];
	std::vector<tCardRule_007CFE10> cardRules;       // +0xA8
	uint8_t pad_0xb4[0xc0 - 0xb4];
	uint32_t vendorId;                      // +0xC0
	uint32_t deviceId;                      // +0xC4
	bool cardFound;                         // +0xC8
	cRZString vendorName;                   // +0xCC
	cRZString cardName;                     // +0xE0
};

// The video card as DirectX describes it.
struct cVideoCardInfo_007CFE10
{
	uint8_t pad_0x00[0xc8];
	cRZString description;                  // +0xC8
	// (the original computes the string's address, tests it and only then adds the 4 bytes of the std::string base;
	// a direct use of the member folds both offsets, tested: rel 0.06)
	const cRZString &GetDeviceId() const { return deviceId; }
	cRZString deviceId;                     // +0xDC  "PCI\VEN_xxxx&DEV_xxxx..."
	cRZString name;                         // +0xF0
};

struct SC4Preferences
{
	uint8_t pad_0x000[0xf0c];
	bool firstTime;                         // +0xF0C
};

extern cISC4App *DAT_00b43c94_007CFE10;

void GetApplicationDirectory_007CFE10(cRZString *path);   // 0x00602230
void GetUserDirectory_007CFE10(cRZString *path);          // 0x00602270
uint32_t RZHexToULong_007CFE10(const char *text);         // 0x0090FCEF

class cSC4ConfigRuleManager_007CFE10
{
public:
	virtual void vfn_0x00_007CFE10();
	bool ParseConfigFile();

	uint8_t pad_0x04[8];
	std::vector<tConfigRule_007CFE10> rules;         // +0x0C
	std::vector<tCardRule_007CFE10> cardRules;       // +0x18
	uint8_t pad_0x24[4];
	cVideoCardInfo_007CFE10 *cardInfo;               // +0x28
};

#pragma code_seg(".text$007CFE10")
bool cSC4ConfigRuleManager_007CFE10::ParseConfigFile()
{
	cRZAutoRefCount<cIGZScript_007CFE10> script;
	GZCOM()->GetClassObject(0x5CF9459A, 0x1CF94583, script.AsPPVoid());

	cRZAutoRefCount<cSC4RuleParser_007CFE10> parser_007CFE10(new cSC4RuleParser_007CFE10);
	const std::string &deviceId = cardInfo->GetDeviceId();
	if (deviceId.size() > 26)
	{
		parser_007CFE10->vendorId = RZHexToULong_007CFE10(deviceId.substr(8, 4).c_str());
		parser_007CFE10->deviceId = RZHexToULong_007CFE10(deviceId.substr(22, 4).c_str());
	}

	cRZString path;
	GetApplicationDirectory_007CFE10(&path);
	path += "Graphics Rules.sgr";
	script->Init();
	script->SetVariables(parser_007CFE10);
	script->AddFile(path.ToChar(), true);
	GetUserDirectory_007CFE10(&path);
	path += "Graphics Options.sgr";
	script->AddFile(path.ToChar(), false);
	parser_007CFE10->SetVariable("prefsFirstTime", DAT_00b43c94_007CFE10->GetPreferences()->firstTime ? "1" : "0");

	cardInfo->name = cardInfo->description;
	bool parsed = script->Parse();
	if (parsed)
	{
		rules.swap(parser_007CFE10->rules);
		cardRules.swap(parser_007CFE10->cardRules);
		if (parser_007CFE10->cardFound)
			cardInfo->name.Sprintf("%s, %s", parser_007CFE10->vendorName.c_str(), parser_007CFE10->cardName.c_str());
	}
	script->Shutdown();
	script = 0;
	parser_007CFE10 = 0;
	return parsed;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
