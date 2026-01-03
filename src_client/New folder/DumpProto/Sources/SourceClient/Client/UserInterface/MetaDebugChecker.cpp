#include "stdafx.h"
#include <Windows.h>
#include <iostream>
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

BOOL CheckDebuggerPresent()
{
    BOOL isDebuggerPresent = FALSE;

    // Check the BeingDebugged flag in the PEB
    PPEB pPeb = reinterpret_cast<PPEB>(__readfsdword(0x30));
    if (pPeb->BeingDebugged)
    {
        isDebuggerPresent = TRUE;
    }

    return isDebuggerPresent;
}

BOOL CheckNtGlobalFlag()
{
    BOOL isDebuggerPresent = FALSE;

    // Check the NtGlobalFlag for the FLG_HEAP_ENABLE_TAIL_CHECK flag
    DWORD* pNtGlobalFlag = reinterpret_cast<DWORD*>(__readfsdword(0x30) + 0x68);
    if ((*pNtGlobalFlag) & 0x70)
    {
        isDebuggerPresent = TRUE;
    }

    return isDebuggerPresent;
}

void IsDebuggerDetected()
{
    if (CheckDebuggerPresent())
    {
		metaLog("HasDebuggerPresent", 7);
    }
	
	if (CheckNtGlobalFlag())
    {
		metaLog("HasNtGlobalFlag", 7);
    }

    BOOL HasDebugPort = FALSE;
    CheckRemoteDebuggerPresent(GetCurrentProcess(), &HasDebugPort);
    if (HasDebugPort)
    {
		metaLog("HasDebugPort", 7);
    }
}

void DebugCheck()
{
    IsDebuggerDetected();
}

void StartDebuggerChecker()
{
    CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)DebugCheck, NULL, 0, 0);
}
