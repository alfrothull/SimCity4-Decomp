// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "sc4_asm.h"
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include <list>
#include <vector>
#include <stdarg.h>
#include <stdlib.h>
#include "cRZCriticalSection.h"
#include "cRZFile.h"

class cRZThread
{
public:
	cRZThread();                                                    // 0x009207A4
	virtual ~cRZThread();                                           // 0x00920811
	virtual uint32_t Begin(uint32_t (__cdecl *function)(void *), void *argument);   // 0x009208CB
private:
	uint32_t mThreadID;
};

class cRZINetSocketAddress
{
public:
	cRZINetSocketAddress(uint16_t port, uint32_t address);   // 0x0081E7D0
	uint8_t GetAddressByte(int index) const;                 // 0x0081E740
	uint8_t GetPortByte(int index) const;                    // 0x0081E770
	uint16_t GetPort() const;                                // 0x0081E760
	void SetPort(uint16_t port);                             // 0x0081E790
	uint32_t GetAddress() const;                             // 0x0060CE80
	void SetAddress(uint32_t address);                       // 0x0081E7A0
	void SetAddress(const char *text);                       // 0x0081E7B0
	static bool IsAddressNumeric(const char *text);          // 0x0081E720
private:
	char mAddress[0x10];
};

class cRZINetSocket
{
public:
#define SLOT(n) virtual void vfn_##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
	SLOT(0x00)
	virtual bool IsOpen();                                          // +0x04
	SLOT(0x08)
	virtual void Close();                                           // +0x0c
	SLOT4(0x1) SLOT(0x20) SLOT(0x24) SLOT(0x28)
	virtual void GetLocalAddress(cRZINetSocketAddress &address);    // +0x2c
	SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT(0x60) SLOT(0x64)
	virtual bool WaitForData(int timeout);                          // +0x68
	SLOT(0x6c) SLOT4(0x7) SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT4(0xb)
	SLOT4(0xc) SLOT4(0xd) SLOT4(0xe) SLOT4(0xf)
	virtual bool Accept(cRZINetSocket &connection, bool &accepted);   // +0x100
	virtual bool Receive(char *buffer, uint32_t &count);              // +0x104
	SLOT(0x108)
	virtual bool Send(const char *data, uint32_t &count, int flags);  // +0x10c
#undef SLOT4
#undef SLOT
private:
	char pad_0x04[0x5c];
};

class cRZMessage2Standard : public cIGZUnknown
{
public:
	cRZMessage2Standard();                         // 0x009134D6
	static void *operator new(unsigned int size);  // 0x009133DA
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);           // +0x14
	virtual bool OpEq(const cRZMessage2Standard &other) const;
	virtual bool OpLess(const cRZMessage2Standard &other) const;
	virtual bool GetHasData1() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(uint32_t data);          // +0x2c
	virtual void SetVoid1(void *data);             // +0x30
	virtual bool GetHasData2() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(uint32_t data);          // +0x40
	virtual void SetVoid2(void *data);             // +0x44
	virtual bool GetHasData3() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(uint32_t data);          // +0x54
	virtual void SetVoid3(void *data);             // +0x58
	char pad_0x04[0x2c - 4];
};

class cIGZMessageTarget : public cIGZUnknown
{
public:
	virtual bool DoMessage(cRZMessage2Standard *message) = 0;   // +0x0c
};

void RZCharStringToRZString(const std::string &source, cRZString &target);   // 0x0090FBE5
void RZSplitPath(const char *path, char *drive, char *directory, char *name, char *extension);   // 0x00917BCB
extern "C" long __cdecl time(long *result);
extern "C" int __cdecl _vsnprintf(char *buffer, size_t count, const char *format, va_list arguments);

void RZCopyToStd(const cRZString *source, std::string *target);              // 0x0090F31B
struct Token
{
	cRZString name;
	int value;
};
typedef std::list<Token> TokenList;

class cFTPConnection
{
public:
	cFTPConnection();                                               // 0x00812390
	~cFTPConnection();                                              // 0x00816DB0
	void SetOpen() { if (!mOpen) mOpen = true; }
	void SetListener(cIGZMessageTarget *listener)
	{
		if (mListener != listener)
		{
			listener->AddRef();
			if (mListener)
				mListener->Release();
			mListener = listener;
		}
	}
	void SetTimeout(int milliseconds) { mTimeout = milliseconds; }
	void SetThreaded(bool threaded) { mThreaded = threaded; }
	void SetMode(int mode) { mWantedMode = mode; }
	void SetServer(uint32_t address, uint16_t port)
	{
		mServerName.erase();
		if (port == 0)
			port = mDefaultPort;
		mServerAddress.SetPort(port);
		mServerAddress.SetAddress(address);
	}
	bool Connect();                                                 // 0x00815D30
	bool Disconnect(bool fromThread);                               // 0x00816AF0
	bool Close();                                                   // 0x00816CC0
	bool GetFile(const cRZString *remotePath, const cRZString *localPath);
	bool GetDirectoryListing(const cRZString *path, TokenList *list);
	bool PutFile(const cRZString &localPath, const cRZString *remoteName);
private:
	enum { kStateIdle = 0, kStateReady = 2, kStateDisconnecting = 3, kStateBusy = 4 };
	enum { kModeDefault = 200, kModeASCII = 201, kModeEBCDIC = 202, kModeBinary = 203 };

	bool OpenControlConnection();                                   // 0x00811E70
	bool ListenForData();                                           // 0x00811F30
	bool SendCommand(const cRZString &command);                     // 0x00812290
	bool WaitForReply(int *replyClass, int *replyCode);                 // 0x00813D30
	bool ReadReply(int *replyClass, int *replyCode, bool *complete);    // 0x00812BA0
	bool GetModeForFile(const cRZString &path, int *mode);          // 0x00811CD0
	bool ParseDirectory(const cRZString &text, TokenList &list);    // 0x00816230
	void CloseListenSocket();                                       // 0x00811F00
	void CloseDataSocket();                                         // 0x00811F90
	bool SendData(cRZINetSocket &socket, const char *data, uint32_t count);   // 0x00811DA0
	void Notify(uint32_t type, int data1, void *sender, int data2, void *object2, int data3, void *object3);   // 0x008120E0
	void StartDisconnectThread();                                   // 0x00816AC0
	static uint32_t __cdecl GetFileThread(void *connection);        // 0x00816990
	static uint32_t __cdecl PutFileThread(void *connection);        // 0x00816990

	char pad_0x00[0x10];
	int mWantedMode;                // +0x10
	int mCurrentMode;               // +0x14
	int field_0x18;
	long mStartTime;                // +0x1c
	int mTimeout;                   // +0x20
	int mBytesTransferred;          // +0x24
	cIGZMessageTarget *mListener;   // +0x28
	char pad_0x2c[0x68 - 0x2c];
	uint16_t mDefaultPort;          // +0x68
	cRZString mServerName;          // +0x6c
	cRZINetSocketAddress mServerAddress;   // +0x80
	cRZINetSocket mControlSocket;   // +0x90
	cRZINetSocket mListenSocket;    // +0xf0
	cRZINetSocket mDataSocket;      // +0x150
	bool mOpen;                     // +0x1b0
	char pad_0x1b4[4];
	int mState;                     // +0x1b8
	int mOperation;                 // +0x1bc
	int field_0x1c0;
	int mStep;                      // +0x1c4
	std::string mCommand;           // +0x1c8
	std::string mLocalPath;         // +0x1d4
	std::string mRemoteName;        // +0x1e0
	std::string mBuffer;            // +0x1ec
	char pad_0x1f8[0xa14 - 0x1f8];
	bool mThreaded;                 // +0xa14
	bool mThreadRunning;            // +0xa15
	cRZString mThreadPath;          // +0xa18
	char pad_0xa2c[0xa40 - 0xa2c];
	const cRZString *mThreadSecondPath;   // +0xa40
	TokenList *mThreadList;         // +0xa44
};

class cRZNameLookup
{
public:
	int Resolve(const cRZString &name, int arg2, int arg3, uint32_t *address);   // 0x0081E400
};

class cRZURL
{
public:
	enum { kSchemeFTP = 5 };
	cRZURL(const cRZString &url);      // 0x00821C60
	~cRZURL();                         // 0x008128A0
	int GetScheme();                   // 0x008236A0
	const cRZString &GetServer();      // 0x00823860
	const cRZString &GetPath();        // 0x008238D0
	int GetPort();                     // 0x008216D0
private:
	char pad_0x00[0xc0];
};

void RZMicroSleep(uint32_t microseconds);      // 0x009205A0

class cFTPDownloadQueue : public cIGZMessageTarget
{
public:
	struct Job
	{
		enum { kStatusDone = 0, kStatusServerNotFound = 3, kStatusCancelled = 7 };
		Job();                              // 0x00812840
		Job &operator=(const Job &other);   // 0x00813CB0
		int mID;
		int mStatus;              // +0x04
		cRZString mURL;           // +0x08
		cRZString mLocalPath;     // +0x1c
		long mStartTime;          // +0x30
		int mPercentDone;         // +0x34
		int field_0x38;
	};
	struct ThreadContext
	{
		int mIndex;
		bool mActive;             // +0x04
		bool mQuit;               // +0x05
		bool mCancel;             // +0x06
		int mPauseCount;          // +0x08
		Job *mCurrentJob;         // +0x0c
	};
	uint32_t RunThread(ThreadContext *context);
private:
	void PostJobResult(Job *job);   // 0x00812190

	char pad_0x04[0x14];
	int mTimeoutSeconds;          // +0x18
	cRZString mDefaultLocalPath;  // +0x1c
	std::list<Job> mJobs;         // +0x30
	cRZNameLookup *mNameLookup;   // +0x34
	char pad_0x38[8];
	cRZCriticalSection mLock;     // +0x40
	int mThreadRunning;           // +0x48
};

#pragma code_seg(".text$00812AA0")
static int FormatString(std::string &text, const char *format, ...)
{
	char buffer[0x400];
	va_list arguments;
	va_start(arguments, format);
	int length = _vsnprintf(buffer, sizeof(buffer), format, arguments);
	if (length >= 0 && (unsigned)length < sizeof(buffer))
		text.assign(buffer, length);
	else
		text.clear();
	return length;
}
#pragma code_seg(".text$00812B10")
// The file name part of a path.
static __declspec(noinline) void GetFileName(std::string &name, const std::string &path)
{
	char drive[_MAX_DRIVE + 4];
	char directory[_MAX_DIR + 4];
	char baseName[_MAX_FNAME + 4];
	char extension[_MAX_EXT + 4];
	RZSplitPath(path.c_str(), drive, directory, baseName, extension);
	name = baseName;
	name += extension;
}
// Visible body, expanded at the end of the operations; after the integrated 0x008120E0. This one and SendCommand()
// are inline because their own copies are integrated in other files and only one file can be merged into.
inline void cFTPConnection::Notify(uint32_t type, int data1, void *sender, int data2, void *object2, int data3, void *object3)
{
	if (mListener)
	{
		cRZAutoRefCount<cRZMessage2Standard> message(new cRZMessage2Standard());
		message->SetType(type);
		message->SetData1(data1);
		message->SetData2(data2);
		message->SetData3(data3);
		if (sender)
			message->SetVoid1(sender);
		if (object2)
			message->SetVoid2(object2);
		if (object3)
			message->SetVoid3(object3);
		mListener->DoMessage(message);
	}
}
// Visible body: the command strings are destroyed without a vtable store, which cl only does when it has seen that
// the callee does not keep their address. After the integrated 0x00812290.
inline bool cFTPConnection::SendCommand(const cRZString &command)
{
	if (mState == 0)
		return false;
	for (uint32_t sent = 0; sent < command.size();)
	{
		uint32_t count = command.size();
		if (!mControlSocket.Send(command.begin(), count, 0))
			return false;
		sent += count;
	}
	return true;
}
// The next three members are written inline because their bodies were visible to the compiler: PutFile() keeps the
// transfer mode in a register after its address was passed on, its command strings are destroyed without a vtable
// store, and Notify() is expanded. The program's own copies are 0x00811CD0, 0x008120E0 and 0x00812290.
inline bool cFTPConnection::GetModeForFile(const cRZString &path, int *mode)
{
	bool succeeded = false;
	uint8_t text[512];
	cRZFile file(path);
	*mode = kModeBinary;
	if (file.Open(1, 2, 1))
	{
		uint32_t length = file.Length();
		uint32_t count = length > sizeof(text) ? sizeof(text) : length;
		if (file.Read(text, count))
		{
			*mode = kModeASCII;
			for (uint32_t i = 0; i < count; i++)
			{
				if (text[i] == '\r' || text[i] == '\n')
					text[i] = ' ';
				if (text[i] < ' ' || text[i] >= 0x7f)
				{
					*mode = kModeBinary;
					break;
				}
			}
			succeeded = true;
		}
		file.Close();
	}
	return succeeded;
}
#pragma code_seg(".text$00813E90")
bool cFTPConnection::PutFile(const cRZString &localPath, const cRZString *remoteName)
{
	cRZFile file;
	cRZINetSocketAddress address(0, 0);
	cRZString path;

	if (mState != kStateReady)
	{
		mThreadRunning = false;
		return false;
	}
	if (mThreaded && !mThreadRunning && mListener)
	{
		mThreadRunning = true;
		mState = kStateBusy;
		mOperation = 103;
		mThreadPath = localPath;
		mThreadSecondPath = remoteName;
		cRZThread thread;
		thread.Begin(PutFileThread, this);
		return true;
	}

	mState = kStateBusy;
	mOperation = 103;
	mStep = 501;
	mBytesTransferred = 0;
	mStartTime = time(0);
	RZCopyToStd(&localPath, &mLocalPath);
	if (remoteName)
		mRemoteName = *remoteName;
	else
		GetFileName(mRemoteName, mLocalPath);

	bool complete;
	uint32_t count;
	bool ok;
	{   // the locals below must be out of scope at the label
		ok = OpenControlConnection();
		if (!ok)
			goto done;
		ok = ListenForData();
		if (!ok)
			goto done;

		if (mCurrentMode != mWantedMode)
		{
			int mode = mWantedMode;
			if (mode == kModeDefault)
			{
				{
					cRZString name(mLocalPath);
					ok = GetModeForFile(name, &mode);
				}
				if (!ok)
					goto done;
			}
			mStep = 502;
			mCommand.assign("TYPE I\r\n", 8);
			if (mode == kModeASCII)
				mCommand[5] = 'A';
			else if (mode == kModeEBCDIC)
				mCommand[5] = 'E';
			{
				cRZString command(mCommand);
				ok = SendCommand(command);
			}
			if (!ok)
				goto done;
			mStep = 507;
			{
				int replyClass;
				int replyCode;
				if (!WaitForReply(&replyClass, &replyCode) || replyClass != 2)
				{
					ok = false;
					goto done;
				}
			}
			mCurrentMode = mode;
		}

		mStep = 503;
		mListenSocket.GetLocalAddress(address);
		FormatString(mCommand, "PORT %d,%d,%d,%d,%d,%d\r\n", address.GetAddressByte(0), address.GetAddressByte(1),
			address.GetAddressByte(2), address.GetAddressByte(3), address.GetPortByte(0), address.GetPortByte(1));
		{
			cRZString command(mCommand);
			ok = SendCommand(command);
		}
		if (!ok)
			goto done;
		mStep = 507;
		{
			int replyClass;
			int replyCode;
			if (!WaitForReply(&replyClass, &replyCode) || replyClass != 2)
			{
				ok = false;
				goto done;
			}
		}

		mStep = 504;
		FormatString(mCommand, "STOR %s\r\n", mRemoteName.c_str());
		{
			cRZString command(mCommand);
			ok = SendCommand(command);
		}
		if (!ok)
			goto done;
		mStep = 507;
		{
			int replyClass;
			int replyCode;
			do
			{
				ok = ReadReply(&replyClass, &replyCode, &complete);
			} while (ok && !complete);
			if (!ok || replyClass != 1)
			{
				ok = false;
				goto done;
			}
		}

		mStep = 506;
		if (!mListenSocket.Accept(mDataSocket, complete) || !complete)
		{
			ok = false;
			goto done;
		}
		CloseListenSocket();
		RZCharStringToRZString(mLocalPath, path);
		file.SetPath(path);
		if (!file.Open(1, 2, 1))
		{
			CloseDataSocket();
			ok = false;
			goto done;
		}
		file.SeekToPosition(0);
		int sent = 0;
		int reported = 0;
		int length = file.Length();
		count = mBuffer.size();
		while (file.ReadWithCount(mBuffer.begin(), count) && count > 0)
		{
			SendData(mDataSocket, mBuffer.begin(), count);
			mBytesTransferred += count;
			sent += count;
			count = mBuffer.size();
			if (mListener && sent >= reported + 0x4000)
			{
				reported = sent / 0x4000 * 0x4000;
				Notify(0x5738692d, 0, this, reported, 0, length, 0);
			}
		}
		CloseDataSocket();
		mStep = 507;
		{
			int replyClass;
			int replyCode;
			ok = WaitForReply(&replyClass, &replyCode);
			if (!ok || replyClass != 2)
				ok = false;
		}
	}
done:

	mThreadRunning = false;
	mState = kStateReady;
	mOperation = 100;
	mStep = 500;
	if (mListenSocket.IsOpen())
		mListenSocket.Close();
	if (mDataSocket.IsOpen())
		mDataSocket.Close();
	Notify(0x5738692c, 0, this, 0, 0, ok ? 1 : 0, 0);
	return ok;
}
#pragma code_seg(".text$00814560")
bool cFTPConnection::GetFile(const cRZString *remotePath, const cRZString *localPath)
{
	cRZFile file;
	cRZINetSocketAddress address(0, 0);
	cRZString path;

	if (mState != kStateReady)
	{
		mThreadRunning = false;
		return false;
	}
	if (mThreaded && !mThreadRunning && mListener)
	{
		mThreadRunning = true;
		mState = kStateBusy;
		mOperation = 104;
		mThreadPath = *remotePath;
		mThreadSecondPath = localPath;
		cRZThread thread;
		thread.Begin(GetFileThread, this);
		return true;
	}

	mState = kStateBusy;
	mOperation = 104;
	mStep = 501;
	mBytesTransferred = 0;
	mStartTime = time(0);
	mRemoteName = *remotePath;
	if (localPath)
	{
		cRZString name;
		mLocalPath = *localPath;
		GetFileName(name, *localPath);
		if (name.size() == 0)
		{
			GetFileName(name, mRemoteName);
			mLocalPath += name;
		}
	}
	else
		GetFileName(mLocalPath, *remotePath);

	bool complete;
	uint32_t count;
	bool ok = OpenControlConnection();
	if (ok)
		ok = ListenForData();
	if (ok)
	{
		int replyClass;
		int replyCode;
		if (mCurrentMode != mWantedMode)
		{
			int mode = mWantedMode;
			if (mode == kModeDefault)
				mode = kModeBinary;
			mStep = 502;
			mCommand = "TYPE I\r\n";
			if (mode == kModeASCII)
				mCommand[5] = 'A';
			else if (mode == kModeEBCDIC)
				mCommand[5] = 'E';
			{
				cRZString command(mCommand);
				ok = SendCommand(command);
			}
			if (ok)
			{
				mStep = 507;
				if (WaitForReply(&replyClass, &replyCode) && replyClass == 2)
					mCurrentMode = mode;
				else
					ok = false;
			}
		}
		if (ok)
		{
			mStep = 503;
			mListenSocket.GetLocalAddress(address);
			FormatString(mCommand, "PORT %d,%d,%d,%d,%d,%d\r\n", address.GetAddressByte(0), address.GetAddressByte(1),
				address.GetAddressByte(2), address.GetAddressByte(3), address.GetPortByte(0), address.GetPortByte(1));
			{
				cRZString command(mCommand);
				ok = SendCommand(command);
			}
			if (ok)
			{
				mStep = 507;
				if (WaitForReply(&replyClass, &replyCode) && replyClass == 2)
				{
					mStep = 504;
					FormatString(mCommand, "RETR %s\r\n", mRemoteName.c_str());
					{
						cRZString command(mCommand);
						ok = SendCommand(command);
					}
					if (ok)
					{
						mStep = 507;
						do
						{
							ok = ReadReply(&replyClass, &replyCode, &complete);
						} while (ok && !complete);
						if (ok && replyClass == 1)
						{
							mStep = 507;
							ok = mListenSocket.Accept(mDataSocket, complete);
							if (ok && complete)
							{
								CloseListenSocket();
								RZCharStringToRZString(mLocalPath, path);
								file.SetPath(path);
								if (!file.Open(2, 3, 1))
								{
									CloseDataSocket();
									ok = false;
								}
								else
								{
									file.SeekToPosition(0);
									file.SetLength(0);
									int received = 0;
									int reported = 0;
									count = mBuffer.size();
									while (mDataSocket.WaitForData(mTimeout))
									{
										if (!mDataSocket.Receive(mBuffer.begin(), count) || count == 0)
											break;
										ok = file.Write(mBuffer.begin(), count);
										if (!ok)
											break;
										mBytesTransferred += count;
										received += count;
										count = mBuffer.size();
										if (mListener && received >= reported + 0x4000)
										{
											reported = received / 0x4000 * 0x4000;
											Notify(0x5738692f, 0, this, reported, 0, 0, 0);
										}
									}
									file.Close();
									if (ok)
									{
										CloseDataSocket();
										mStep = 507;
										ok = WaitForReply(&replyClass, &replyCode);
										if (!ok || replyClass != 2)
											ok = false;
									}
								}
							}
							else
								ok = false;
						}
						else
							ok = false;
					}
				}
				else
					ok = false;
			}
		}
	}

	mThreadRunning = false;
	mState = kStateReady;
	mOperation = 100;
	mStep = 500;
	if (mListenSocket.IsOpen())
		mListenSocket.Close();
	if (mDataSocket.IsOpen())
		mDataSocket.Close();
	Notify(0x5738692e, 0, this, 0, 0, ok ? 1 : 0, 0);
	return ok;
}
#pragma code_seg()

#pragma code_seg(".text$008163D0")
bool cFTPConnection::GetDirectoryListing(const cRZString *path, TokenList *list)
{
	cRZFile file;
	cRZINetSocketAddress address(0, 0);
	TokenList localList;

	if (mState != 2)
	{
		mThreadRunning = false;
		return false;
	}
	if (mThreaded && !mThreadRunning && mListener)
	{
		mThreadRunning = true;
		mState = 4;
		mOperation = 0x6f;
		mThreadPath = *path;
		mThreadList = list;
		cRZThread thread;
		thread.Begin(GetFileThread, this);
		return true;
	}

	mState = 4;
	mOperation = 0x6f;
	mStep = 501;
	mBytesTransferred = 0;
	TokenList *entries = list ? list : &localList;
	mStartTime = time(0);
	mRemoteName = *path;
	char lastChar = mRemoteName[mRemoteName.size() - 1];
	if (lastChar == '\\' || lastChar == '/')
		mRemoteName.erase(mRemoteName.size() - 1, 1);

	int replyClass;
	int replyCode;
	bool ok = OpenControlConnection();
	if (ok)
		ok = ListenForData();
	if (ok)
	{
		if (mCurrentMode != kModeASCII)
		{
			mStep = 502;
			mCommand = "TYPE A\r\n";
			{
				cRZString command(mCommand);
				ok = SendCommand(command);
			}
			if (ok)
			{
				mStep = 507;
				if (WaitForReply(&replyClass, &replyCode) && replyClass == 2)
					mCurrentMode = kModeASCII;
				else
					ok = false;
			}
		}
		if (ok)
		{
			mStep = 503;
			mListenSocket.GetLocalAddress(address);
			FormatString(mCommand, "PORT %d,%d,%d,%d,%d,%d\r\n", address.GetAddressByte(0), address.GetAddressByte(1),
				address.GetAddressByte(2), address.GetAddressByte(3), address.GetPortByte(0), address.GetPortByte(1));
			{
				cRZString command(mCommand);
				ok = SendCommand(command);
			}
			if (ok)
			{
				mStep = 507;
				if (WaitForReply(&replyClass, &replyCode) && replyClass == 2)
				{
					mStep = 504;
					FormatString(mCommand, "LIST %s\r\n", mRemoteName.c_str());
					{
						cRZString command(mCommand);
						ok = SendCommand(command);
					}
					if (ok)
					{
						bool done;
						mStep = 507;
						do
						{
							ok = ReadReply(&replyClass, &replyCode, &done);
						} while (ok && !done);
						if (ok && replyClass == 1)
						{
							mStep = 507;
							if (mListenSocket.Accept(mDataSocket, done) && done)
							{
								CloseListenSocket();
								uint32_t length = mBuffer.size();
								while (mDataSocket.WaitForData(mTimeout))
								{
									if (!mDataSocket.Receive(mBuffer.begin() + mBytesTransferred, length) || length == 0)
										break;
									mBytesTransferred += length;
									if (mBytesTransferred == mBuffer.size())
									{
										length = 0x100;
										mBuffer.resize(mBytesTransferred + length);
									}
								}
								mBuffer.resize(mBytesTransferred);
								CloseDataSocket();
								mStep = 507;
								if (WaitForReply(&replyClass, &replyCode) && replyClass == 2)
								{
									cRZString text(mBuffer);
									ok = ParseDirectory(text, *entries);
								}
								else
									ok = false;
							}
							else
								ok = false;
						}
						else
							ok = false;
					}
				}
				else
					ok = false;
			}
		}
	}

	mThreadRunning = false;
	mState = 2;
	mOperation = 100;
	mStep = 500;
	if (mListenSocket.IsOpen())
		mListenSocket.Close();
	if (mDataSocket.IsOpen())
		mDataSocket.Close();
	Notify(0x57386930, 0, this, 0, entries, ok ? 1 : 0, 0);
	return ok;
}
// The body of the integrated 0x00816AF0: RunThread() has it expanded with `false`.
// codegen-only: forceinline, the plain member stays a call (0.562).
#pragma code_seg()
__forceinline bool cFTPConnection::Disconnect(bool fromThread)
{
	if (mState != kStateIdle)
	{
		if (mThreaded && !mThreadRunning && !fromThread && mListener)
		{
			mThreadRunning = true;
			mState = kStateBusy;
			mOperation = 101;
			StartDisconnectThread();
			return true;
		}
		mState = kStateDisconnecting;
		mCommand = "QUIT\r\n";
		if (SendCommand(cRZString(mCommand)))
		{
			int replyClass;
			int replyCode;
			WaitForReply(&replyClass, &replyCode);
		}
		if (mDataSocket.IsOpen())
			mDataSocket.Close();
		if (mListenSocket.IsOpen())
			mListenSocket.Close();
		if (mControlSocket.IsOpen())
			mControlSocket.Close();
		mState = kStateIdle;
		if (mListener)
		{
			cRZAutoRefCount<cRZMessage2Standard> message(new cRZMessage2Standard());
			message->SetType(0x57386939);
			message->SetData1(0);
			message->SetData2(0);
			message->SetData3(1);
			message->SetVoid1(this);
			mListener->DoMessage(message);
		}
		if (!fromThread)
			mThreadRunning = false;
	}
	return true;
}
#pragma code_seg(".text$00816EE0")
uint32_t cFTPDownloadQueue::RunThread(ThreadContext *context)
{
	cRZINetSocketAddress address(0, 0);
	Job job;
	while (!context->mQuit)
	{
		if (context->mPauseCount > 0)
		{
			RZMicroSleep(1000000);
			continue;
		}
		mLock.Lock();
		if (mJobs.empty())
		{
			context->mActive = false;
			mLock.Unlock();
			break;
		}
		job = mJobs.front();
		mJobs.pop_front();
		context->mCurrentJob = &job;
		job.mStartTime = time(0);
		mLock.Unlock();

		cRZURL url(job.mURL);
		if (url.GetScheme() == cRZURL::kSchemeFTP)
		{
			cFTPConnection connection;
			cRZString server(url.GetServer());
			bool ok = true;
			const char *name = server.c_str();
			if (cRZINetSocketAddress::IsAddressNumeric(name))
				address.SetAddress(name);
			else
			{
				uint32_t serverAddress;
				if (mNameLookup->Resolve(server, 0, 0, &serverAddress) == 1)
					address.SetAddress(serverAddress);
				else
					ok = false;
			}
			if (ok)
			{
				address.SetPort(RZSwap16(url.GetPort()));
				connection.SetOpen();
				connection.SetListener(this);
				connection.SetTimeout(mTimeoutSeconds * 1000);
				connection.SetThreaded(false);
				connection.SetMode(203);
				connection.SetServer(address.GetAddress(), address.GetPort());
				if (!context->mCancel && !context->mQuit)
				{
					// one status flag carried through the steps: the binary compares it after Connect() with the zero in bl
					// (00817191), as cl does for a variable that is set on two paths, not for the result of the call
					if (ok)
						ok = connection.Connect();
					if (ok && !context->mCancel && !context->mQuit)
					{
						const cRZString &path = url.GetPath();
						cRZString fileName;
						GetFileName(fileName, path);
						if (job.mLocalPath.size() == 0)
							job.mLocalPath = mDefaultLocalPath;
						job.mLocalPath += fileName;
						ok = connection.GetFile(&path, &job.mLocalPath);
						connection.Disconnect(false);
						if (ok)
							job.mStatus = Job::kStatusDone;
					}
				}
				connection.Close();
				goto fetched;
			}
			job.mStatus = Job::kStatusServerNotFound;
		}
	fetched:
		if (context->mCancel || context->mQuit)
		{
			context->mCancel = false;
			job.mStatus = Job::kStatusCancelled;
		}
		if (!context->mQuit)
		{
			job.mPercentDone = 100;
			PostJobResult(&job);
		}
		context->mCurrentJob = 0;
	}
	mLock.Lock();
	mThreadRunning = 0;
	delete context;
	mLock.Unlock();
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/_unsorted/GM1719_00814F60_MU.cpp
// merge-vas: 00812B10 00813E90 00814560 008163D0

struct IUnk_00812AA0 { virtual int QI_00812AA0(unsigned, void**); virtual unsigned AddRef(); virtual unsigned Release(); };
struct Msg_00812AA0 : IUnk_00812AA0 {
    virtual void v3(); virtual void v4();
    virtual void SetType(unsigned);
    virtual void v6_00812AA0(); virtual void v7_00812AA0(); virtual void v8_00812AA0(); virtual void v9_00812AA0(); virtual void v10_00812AA0();
    virtual void SetA(int);
    virtual void SetSrc(void*);
    virtual void v13_00812AA0(); virtual void v14_00812AA0(); virtual void v15_00812AA0();
    virtual void SetB(int);
    virtual void v17_00812AA0(); virtual void v18_00812AA0(); virtual void v19_00812AA0(); virtual void v20_00812AA0();
    virtual void SetC(int);
    Msg_00812AA0* Init(); // 0x9134d6
};
struct IHandler_00812AA0 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void Handle(Msg_00812AA0*); };
struct Str_00812AA0 {
    char* b; char* e; char* cap;
    unsigned size() const { return e - b; }
    char& operator[](unsigned i) { return b[i]; }
    void AssignR(char*, char*, char*);   // 0x408a70
    void Erase(unsigned, unsigned);      // 0x4425c0
    void Construct(char*, char*, char*); // 0x408420
    void Assign(const char*, const char*); // 0x44d3a0
};
struct RZStr_00812AA0 { void* vt; Str_00812AA0 s; };
struct LStr_00812AA0 { const void* vt; Str_00812AA0 s; int x;
    void CopyCtor(const Str_00812AA0& src); // 0x408b90
    void Copy(const Str_00812AA0& src, char* al) { s.b = 0; s.e = 0; s.cap = 0; s.Construct(src.b, src.e, al); }
};
struct Thread { char b[8]; void Init(); void Start(void*, void*); void Fini(); };
struct DirObj_00812AA0 { void Add(RZStr_00812AA0*); };
extern "C" long __cdecl time(long*);
extern "C" int __cdecl _vsnprintf(char*, unsigned, const char*, va_list);
void __cdecl operator_delete_00812AA0(void*); // 0x90cf63
void* __cdecl operator_new_00812AA0(unsigned); // 0x9133da
void ThreadProc_00812AA0(); // 0x816990
extern void* PTR_FUN_00a80810_00812AA0[];
struct Ftp_00812AA0 {
    char pad_u1[0x1c];
    long m1c;
    char pad_0x20[8];
    IHandler_00812AA0* m28;
    char pad_0x2c[0x1b8 - 0x2c];
    int m1b8;
    int m1bc;
    char pad_0x1c0[4];
    int m1c4;
    Str_00812AA0 m1c8;
    Str_00812AA0 m1d4;
    Str_00812AA0 m1e0;
    char pad_0x1ec[0xa14 - 0x1ec];
    char ma14;
    char ma15;
    char pad_0xa16[2];
    DirObj_00812AA0 ma18;
    char Send_00812AA0(LStr_00812AA0*);       // 0x812290
    char Reply_00812AA0(int*, char*); // 0x813d30
    char ChangeDir(RZStr_00812AA0* arg);
    char MakeDir(RZStr_00812AA0* arg);
    char RemoveDir(RZStr_00812AA0* arg);
    char DeleteFile(RZStr_00812AA0* arg);
    char Rename(RZStr_00812AA0* from, RZStr_00812AA0* to);
};
#pragma code_seg()
#pragma code_seg(".text$00814F60")
char Ftp_00812AA0::ChangeDir(RZStr_00812AA0* arg)
{
    if (m1b8 != 2) {
        ma15 = 0;
        return 0;
    }
    if (ma14 && !ma15 && m28) {
        ma15 = 1;
        m1b8 = 4;
        m1bc = 0x6d;
        ma18.Add(arg);
        Thread t;
        t.Init();
        t.Start((void*)ThreadProc_00812AA0, this);
        t.Fini();
        return 1;
    }
    m1b8 = 4;
    m1bc = 0x6d;
    m1c4 = 0x1f8;
    m1c = time(0);
    Str_00812AA0* s = arg ? &arg->s : 0;
    if (s != &m1e0)
        m1e0.AssignR(s->b, s->e, (char*)&arg);
    char c = m1e0[m1e0.size() - 1];
    if (c == '\\' || c == '/')
        m1e0.Erase(m1e0.size() - 1, 1);
    FormatString(reinterpret_cast<std::string &>(m1c8), "CWD %s\r\n", m1e0.b);
    char ok;
    {
        LStr_00812AA0 l;
        l.Copy(m1c8, (char*)&arg);
        l.vt = PTR_FUN_00a80810_00812AA0;
        l.x = 0;
        ok = Send_00812AA0(&l);
        if (l.s.b)
            operator_delete_00812AA0(l.s.b);
    }
    if (ok) {
        m1c4 = 0x1fb;

        char buf[8];
        ok = Reply_00812AA0((int*)&arg, buf);
        if (!ok || *(int*)&arg != 2)
            ok = 0;
    }
    ma15 = 0;
    m1b8 = 2;
    m1bc = 100;
    m1c4 = 500;
    if (m28) {
        void* m = operator_new_00812AA0(0x2c);
        Msg_00812AA0* msg = m ? ((Msg_00812AA0*)m)->Init() : 0;
        if (msg)
            msg->AddRef();
        msg->SetType(0x57386932);
        msg->SetA(0);
        msg->SetB(0);
        msg->SetC(ok != 0);
        msg->SetSrc(this);
        m28->Handle(msg);
        msg->Release();
    }
    return ok;
}
#pragma code_seg()
#pragma code_seg(".text$008153A0")
char Ftp_00812AA0::MakeDir(RZStr_00812AA0* arg)
{
    if (m1b8 != 2) {
        ma15 = 0;
        return 0;
    }
    if (ma14 && !ma15 && m28) {
        ma15 = 1;
        m1b8 = 4;
        m1bc = 0x70;
        ma18.Add(arg);
        Thread t;
        t.Init();
        t.Start((void*)ThreadProc_00812AA0, this);
        t.Fini();
        return 1;
    }
    m1b8 = 4;
    m1bc = 0x70;
    m1c4 = 0x1f8;
    m1c = time(0);
    Str_00812AA0* s = arg ? &arg->s : 0;
    if (s != &m1e0)
        m1e0.AssignR(s->b, s->e, (char*)&arg);
    char c = m1e0[m1e0.size() - 1];
    if (c == '\\' || c == '/')
        m1e0.Erase(m1e0.size() - 1, 1);
    FormatString(reinterpret_cast<std::string &>(m1c8), "MKD %s\r\n", m1e0.b);
    char ok;
    {
        LStr_00812AA0 l;
        l.Copy(m1c8, (char*)&arg);
        l.vt = PTR_FUN_00a80810_00812AA0;
        l.x = 0;
        ok = Send_00812AA0(&l);
        if (l.s.b)
            operator_delete_00812AA0(l.s.b);
    }
    if (ok) {
        m1c4 = 0x1fb;

        char buf[8];
        ok = Reply_00812AA0((int*)&arg, buf);
        if (!ok || *(int*)&arg != 2)
            ok = 0;
    }
    ma15 = 0;
    m1b8 = 2;
    m1bc = 100;
    m1c4 = 500;
    if (m28) {
        void* m = operator_new_00812AA0(0x2c);
        Msg_00812AA0* msg = m ? ((Msg_00812AA0*)m)->Init() : 0;
        if (msg)
            msg->AddRef();
        msg->SetType(0x57386934);
        msg->SetA(0);
        msg->SetB(0);
        msg->SetC(ok != 0);
        msg->SetSrc(this);
        m28->Handle(msg);
        msg->Release();
    }
    return ok;
}
#pragma code_seg()
#pragma code_seg(".text$008155F0")
char Ftp_00812AA0::RemoveDir(RZStr_00812AA0* arg)
{
    if (m1b8 != 2) {
        ma15 = 0;
        return 0;
    }
    if (ma14 && !ma15 && m28) {
        ma15 = 1;
        m1b8 = 4;
        m1bc = 0x71;
        ma18.Add(arg);
        Thread t;
        t.Init();
        t.Start((void*)ThreadProc_00812AA0, this);
        t.Fini();
        return 1;
    }
    m1b8 = 4;
    m1bc = 0x71;
    m1c4 = 0x1f8;
    m1c = time(0);
    Str_00812AA0* s = arg ? &arg->s : 0;
    if (s != &m1e0)
        m1e0.AssignR(s->b, s->e, (char*)&arg);
    char c = m1e0[m1e0.size() - 1];
    if (c == '\\' || c == '/')
        m1e0.Erase(m1e0.size() - 1, 1);
    FormatString(reinterpret_cast<std::string &>(m1c8), "RMD %s\r\n", m1e0.b);
    char ok;
    {
        LStr_00812AA0 l;
        l.Copy(m1c8, (char*)&arg);
        l.vt = PTR_FUN_00a80810_00812AA0;
        l.x = 0;
        ok = Send_00812AA0(&l);
        if (l.s.b)
            operator_delete_00812AA0(l.s.b);
    }
    if (ok) {
        m1c4 = 0x1fb;

        char buf[8];
        ok = Reply_00812AA0((int*)&arg, buf);
        if (!ok || *(int*)&arg != 2)
            ok = 0;
    }
    ma15 = 0;
    m1b8 = 2;
    m1bc = 100;
    m1c4 = 500;
    if (m28) {
        void* m = operator_new_00812AA0(0x2c);
        Msg_00812AA0* msg = m ? ((Msg_00812AA0*)m)->Init() : 0;
        if (msg)
            msg->AddRef();
        msg->SetType(0x57386935);
        msg->SetA(0);
        msg->SetB(0);
        msg->SetC(ok != 0);
        msg->SetSrc(this);
        m28->Handle(msg);
        msg->Release();
    }
    return ok;
}
#pragma code_seg()
#pragma code_seg(".text$00815840")
char Ftp_00812AA0::DeleteFile(RZStr_00812AA0* arg)
{
    if (m1b8 != 2) {
        ma15 = 0;
        return 0;
    }
    if (ma14 && !ma15 && m28) {
        ma15 = 1;
        m1b8 = 4;
        m1bc = 0x69;
        ma18.Add(arg);
        Thread t;
        t.Init();
        t.Start((void*)ThreadProc_00812AA0, this);
        t.Fini();
        return 1;
    }
    m1b8 = 4;
    m1bc = 0x69;
    m1c4 = 0x1f8;
    m1c = time(0);
    Str_00812AA0* s = arg ? &arg->s : 0;
    if (s != &m1e0)
        m1e0.AssignR(s->b, s->e, (char*)&arg);
    FormatString(reinterpret_cast<std::string &>(m1c8), "DELE %s\r\n", m1e0.b);
    char ok;
    {
        LStr_00812AA0 l;
        l.Copy(m1c8, (char*)&arg);
        l.vt = PTR_FUN_00a80810_00812AA0;
        l.x = 0;
        ok = Send_00812AA0(&l);
        if (l.s.b)
            operator_delete_00812AA0(l.s.b);
    }
    if (ok) {
        m1c4 = 0x1fb;

        char buf[8];
        ok = Reply_00812AA0((int*)&arg, buf);
        if (!ok || *(int*)&arg != 2)
            ok = 0;
    }
    ma15 = 0;
    m1b8 = 2;
    m1bc = 100;
    m1c4 = 500;
    if (m28) {
        void* m = operator_new_00812AA0(0x2c);
        Msg_00812AA0* msg = m ? ((Msg_00812AA0*)m)->Init() : 0;
        if (msg)
            msg->AddRef();
        msg->SetType(0x57386936);
        msg->SetA(0);
        msg->SetB(0);
        msg->SetC(ok != 0);
        msg->SetSrc(this);
        m28->Handle(msg);
        msg->Release();
    }
    return ok;
}
#pragma code_seg()
#pragma code_seg(".text$00815A60")
char Ftp_00812AA0::Rename(RZStr_00812AA0* from, RZStr_00812AA0* to)
{
    if (m1b8 != 2) {
        ma15 = 0;
        return 0;
    }
    if (ma14 && !ma15 && m28) {
        ma15 = 1;
        m1b8 = 4;
        m1bc = 0x6a;
        ma18.Add(from);
        ma18.Add(to);
        Thread t;
        t.Init();
        t.Start((void*)ThreadProc_00812AA0, this);
        t.Fini();
        return 1;
    }
    m1b8 = 4;
    m1bc = 0x6a;
    m1c4 = 0x1f8;
    m1c = time(0);
    Str_00812AA0* s = from ? &from->s : 0;
    if (s != &m1e0)
        m1e0.AssignR(s->b, s->e, (char*)&from);
    s = to ? &to->s : 0;
    if (s != &m1d4)
        m1d4.AssignR(s->b, s->e, (char*)&from);
    FormatString(reinterpret_cast<std::string &>(m1c8), "RNFR %s\r\n", m1e0.b);
    char ok;
    {
        LStr_00812AA0 l;
        l.Copy(m1c8, (char*)&from);
        l.vt = PTR_FUN_00a80810_00812AA0;
        l.x = 0;
        ok = Send_00812AA0(&l);
        if (l.s.b)
            operator_delete_00812AA0(l.s.b);
    }
    if (ok) {
        m1c4 = 0x1fb;
        if (Reply_00812AA0((int*)&from, (char*)&to) && *(int*)&from == 3) {
            m1c4 = 0x1f9;
            FormatString(reinterpret_cast<std::string &>(m1c8), "RNTO %s\r\n", m1d4.b);
            {
                LStr_00812AA0 l;
                l.CopyCtor(m1c8);
                ok = Send_00812AA0(&l);
                if (l.s.b)
                    operator_delete_00812AA0(l.s.b);
            }
            if (ok) {
                m1c4 = 0x1fb;
                ok = Reply_00812AA0((int*)&from, (char*)&to);
                if (!ok || *(int*)&from != 2)
                    ok = 0;
            }
        } else
            ok = 0;
    }
    ma15 = 0;
    m1b8 = 2;
    m1bc = 100;
    m1c4 = 500;
    if (m28) {
        void* m = operator_new_00812AA0(0x2c);
        Msg_00812AA0* msg = m ? ((Msg_00812AA0*)m)->Init() : 0;
        if (msg)
            msg->AddRef();
        msg->SetType(0x57386937);
        msg->SetA(0);
        msg->SetB(0);
        msg->SetC(ok != 0);
        msg->SetSrc(this);
        m28->Handle(msg);
        msg->Release();
    }
    return ok;
}
#pragma code_seg()
