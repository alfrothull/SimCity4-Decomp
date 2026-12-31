#ifndef SC4_CIGZCOMMANDSERVER_H
#define SC4_CIGZCOMMANDSERVER_H
// cIGZCommandServer: 25 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slot 14 is not the one of gzcom-dll: the program returns something else, or nothing.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <vector>
#include "gzcom.h"

class cIGZCommandDispatcher;
class cIGZCommandGenerator;
class cIGZCommandParameterSet;
class cIGZString;

class cIGZCommandServer : public cIGZUnknown
{
public:
	class cGZCommandInfo;

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool CreateCommandParameterSet(cIGZCommandParameterSet **ppParamSet) = 0;
	virtual bool RegisterCommand(uint32_t dwCommandID, const char *pszCommandName, const char *pszParameterInfo) = 0;
	virtual bool RegisterCommands(cGZCommandInfo *pCmdInfoArray, uint32_t dwCommandCount) = 0;
	virtual bool RegisterCommandParameterInfo(uint32_t dwCommandID, const char *pszParameterInfo) = 0;
	virtual bool UnregisterCommand(uint32_t dwCommandID) = 0;
	virtual bool UnregisterCommands(cGZCommandInfo *pCmdInfoArray, uint32_t dwCommandCount) = 0;   // slot 10
	virtual bool GetCommandInfo(uint32_t dwCommandID, cIGZString &szCommandNameOut, cIGZString &szParameterInfoOut) = 0;
	virtual uint32_t GetCommandID(const cIGZString &szCommandName) = 0;
	virtual uint32_t GetCommandIDFromCommandString(const char *pszCommandString, int32_t nStringLen) = 0;
	virtual void EnumerateCommands(std::vector<uint32_t> &vecCommandIDs) = 0;
	virtual bool RegisterCommandGenerator(cIGZCommandGenerator *pCommandGen) = 0;
	virtual bool UnregisterCommandGenerator(cIGZCommandGenerator *pCommandGen) = 0;
	virtual cIGZCommandDispatcher *GetCommandDispatcher() = 0;
	virtual bool SetCommandDispatcher(cIGZCommandDispatcher *pCommandDispatcher) = 0;
	virtual int32_t ExecuteCommand(uint32_t dwCommandID, cIGZCommandParameterSet *pInput, cIGZCommandParameterSet *pOutput) = 0;   // slot 20
	virtual int32_t ExecuteCommand(const char *pszCommandString, uint32_t nStringLen, cIGZCommandParameterSet *pParamSet) = 0;   // slot 19
	virtual int32_t ExecuteCommandFormatted(const char *pszCommandFormat, cIGZCommandParameterSet *pParamUnknown, ...) = 0;
	virtual bool ConvertStringToCommand(const char *pszCommandString, uint32_t nStringLen, uint32_t &dwCommandIDOut, cIGZCommandParameterSet *&pParamSetOut) = 0;
	virtual bool ConvertCommandToString(uint32_t dwCommandID, cIGZCommandParameterSet *pParamSet, cIGZString &szStringOut) = 0;
	virtual bool ConvertCommandOutputToString(cIGZCommandParameterSet *pParamSet, cIGZString &szStringOut) = 0;
};

#endif
