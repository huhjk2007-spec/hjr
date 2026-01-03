#pragma once
#include "StdAfx.h"
#include "MetaLog.h"

typedef struct _PEB
{
    BYTE Reserved1[2];
    BYTE BeingDebugged;
    BYTE Reserved2[1];
    PVOID Reserved3[2];
    PVOID Ldr;
    struct _RTL_USER_PROCESS_PARAMETERS* ProcessParameters;
} PEB, *PPEB;

typedef struct _RTL_USER_PROCESS_PARAMETERS
{
    PVOID Reserved1[3];
    PVOID Reserved2[2];
    HANDLE hStdInput;
    HANDLE hStdOutput;
    HANDLE hStdError;
    // Add more members as needed
} RTL_USER_PROCESS_PARAMETERS, *PRTL_USER_PROCESS_PARAMETERS;

class CPythonMetaShield : public CSingleton<CPythonMetaShield>
{
	public:
		void 	StartMetaChecks();
		void 	FilesNameCheck();
		void 	WindowNameCheck();
		void 	WindowProcessCheck();
		
		void 	CheckDLLSize();
		void 	CheckDLLMd5();
		void 	CheckM2BobRunning();
		void 	CheckMemoryBreaking();
		void 	PreventDllInjection();
		
		void 	SetAccessAuthPrivileges();
		
		void 	DisableDebugPrivileges();
		
		void 	CheckDebuggerPresent();
		void 	CheckNtGlobalFlag();
		void 	CheckDebugPort();
		
		void 	DisablePyRunHooks();
		void 	IsHookAPI(BYTE* pbFunction);
		
		void 	CheckMemoryAccessHoneypot(PVOID pAddress);
		void 	InitializeHoneypotPages();
		
		void 	IsRemoteSession();
		void 	IsVMWare();
		void 	IsVirtualMachine();
		void 	IsHardwareFingerprint();
		
	private:
		void 	isBlackListedWindow(const char* Wname);
		void 	isSpecialCountWindow(const char* Wname);
		bool 	isWhiteListedWindow(const char* Wname);
		void 	CheckLetterPattern(const char* Wname);
		bool 	isSusPattern(const char* Wname);
		void 	CompareWindowTitleWithProcessName(HWND windowHandle, const char* windowTitle);
		int 	FunctionGetFileSize(const char* FileName);
		bool 	FunctionGetFileMD5(const char* cFile, char* hash);

};

