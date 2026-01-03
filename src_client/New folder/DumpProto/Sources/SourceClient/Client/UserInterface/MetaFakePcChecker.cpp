#include "StdAfx.h"
#include "MetaLog.h"
#include <windows.h>
#include <intrin.h>

bool IsRemoteSession()
{
	return GetSystemMetrics(SM_REMOTESESSION);
}

bool IsVMWare()
{
	bool isVMWare = true;
	__try
	{
		__asm
		{
			push   edx
			push   ecx
			push   ebx

			mov	eax, 'VMXh'
			mov	ebx, 0 
			mov	ecx, 10 // get VMWare version
			mov	edx, 'VX' // port number

			in	 eax, dx // read port
			cmp	ebx, 'VMXh' // compare with target
			setz   [isVMWare] // set return value

			pop	ebx
			pop	ecx
			pop	edx
		}
	}
	__except(EXCEPTION_EXECUTE_HANDLER)
	{
		isVMWare = false;
	}
	return isVMWare;
}

BOOL IsVirtualMachine()
{
#if _WIN64
	UINT64 time1 = __rdtsc();
	UINT64 time2 = __rdtsc();
	return ((time2 - time1) > 500);
#else
	unsigned int time1 = 0;
	unsigned int time2 = 0;
	__asm
	{
		RDTSC
		MOV time1, EAX
		RDTSC
		MOV time2, EAX
	}
	return ((time2 - time1) > 500);
#endif
}

bool IsHardwareFingerprint()
{
	SYSTEM_INFO sysInfo;
	GetSystemInfo(&sysInfo);
	return (sysInfo.dwNumberOfProcessors == 1 && sysInfo.dwProcessorType == PROCESSOR_INTEL_386);
}

bool IsValidPc()
{
	if (IsRemoteSession())
	{
		metaLog("IsRemoteSession", 11);
		return false;
	}
	if (IsVMWare())
	{
		metaLog("IsVMWare", 11);
		return false;
	}
	if (IsVirtualMachine())
	{
		metaLog("IsVirtualMachine", 11);
		return false;
	}
	if (IsHardwareFingerprint())
	{
		metaLog("IsHardwareFingerprint", 11);
		return false;
	}
	return true;
}

void StartPCChecker()
{
	if (!IsValidPc())
		metaLog("UnvalidData", 11);
}