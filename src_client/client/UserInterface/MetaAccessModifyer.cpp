#include "stdafx.h"
#include <Aclapi.h>
#include <WinBase.h>

void StartOpration()
{
	BYTE	abyBuffer[0x200];
	PACL	pACL;
	SID_IDENTIFIER_AUTHORITY stIdentifierAuthority = SECURITY_WORLD_SID_AUTHORITY;
	PSID pSid = NULL;
	bool bRet = FALSE;
	DWORD dwSize = 0;
	HANDLE hToken = NULL;
	HANDLE hProcess = ::GetCurrentProcess();
	PTOKEN_USER pUserInfo = NULL;

 	if( ::AllocateAndInitializeSid( &stIdentifierAuthority, 1, SECURITY_WORLD_RID, 0, 0, 0, 0, 0, 0, 0, &pSid ) == FALSE )
		goto Cleanup;
	if( ::OpenProcessToken( hProcess, TOKEN_QUERY, &hToken ) == FALSE )
		goto Cleanup;
	::GetTokenInformation( hToken, TokenUser, NULL, NULL, &dwSize );
	if( dwSize > 1024 )
		goto Cleanup;
	pUserInfo = (PTOKEN_USER) ::GlobalAlloc( GPTR, dwSize );
	if( pUserInfo == NULL )
		goto Cleanup;
	if( ::GetTokenInformation( hToken, TokenUser, pUserInfo, dwSize, &dwSize ) == FALSE )
		goto Cleanup;
	pACL = (PACL) &abyBuffer;
	if( ::InitializeAcl( pACL, 0x200, ACL_REVISION ) == FALSE )
		goto Cleanup;
	// Deny except PROCESS_TERMINATE and PROCESS_SET_SESSIONID
	if( ::AddAccessDeniedAce( pACL, ACL_REVISION, PROCESS_CREATE_PROCESS | PROCESS_DUP_HANDLE | PROCESS_VM_WRITE | PROCESS_VM_READ | PROCESS_VM_OPERATION | PROCESS_CREATE_THREAD, pSid ) == FALSE )
		goto Cleanup;
	// Allow SYNCHRONIZE, PROCESS_QUERY_INFORMATION, PROCESS_SET_INFORMATION, PROCESS_SET_QUOTA and PROCESS_TERMINATE
	if( ::AddAccessAllowedAce( pACL, ACL_REVISION, SYNCHRONIZE | PROCESS_QUERY_INFORMATION | PROCESS_SET_INFORMATION | PROCESS_SET_QUOTA | PROCESS_TERMINATE, pUserInfo->User.Sid ) == FALSE )
		goto Cleanup;
	if( ::SetSecurityInfo( hProcess, SE_KERNEL_OBJECT, PROTECTED_DACL_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, 0, 0, pACL, 0 ) != ERROR_SUCCESS )
		goto Cleanup;
	bRet = TRUE;
Cleanup:
	if ( hToken )
		::CloseHandle( hToken );
	if ( pSid )
		::FreeSid( pSid );
}


#include <windows.h>
#include <cstdint>
PVOID* find (const char* szFunc, HMODULE hModule)
{
	if (!hModule)
	{
		hModule = GetModuleHandle (0);
	}

	PIMAGE_DOS_HEADER img_dos_headers = (PIMAGE_DOS_HEADER)hModule;
	PIMAGE_NT_HEADERS img_nt_headers = (PIMAGE_NT_HEADERS) ((byte*)img_dos_headers + img_dos_headers->e_lfanew);
	PIMAGE_IMPORT_DESCRIPTOR img_import_desc = (PIMAGE_IMPORT_DESCRIPTOR) ((byte*)img_dos_headers + img_nt_headers->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);
	
	if (img_dos_headers->e_magic != IMAGE_DOS_SIGNATURE)
	{
		printf ("e_magic dos sig\n");
	}

	for (IMAGE_IMPORT_DESCRIPTOR* iid = img_import_desc; iid->Name != 0; iid++)
	{
		for (int func_idx = 0; * (func_idx + (void**) (iid->FirstThunk + (size_t)hModule)) != nullptr; func_idx++)
		{
			char* mod_func_name = (char*) (* (func_idx + (size_t*) (iid->OriginalFirstThunk + (size_t)hModule)) + (size_t)hModule + 2);
			const intptr_t nmod_func_name = (intptr_t)mod_func_name;
			if (nmod_func_name >= 0)
			{
				if (!::strcmp (szFunc, mod_func_name))
				{
					return func_idx + (void**) (iid->FirstThunk + (size_t)hModule);
				}
			}
		}
	}
	return 0;
}

std::uint32_t detour_ptr (const char* szFunc, PVOID newfunction, HMODULE module)
{
	void**&& func_ptr = find (szFunc, module);
	if (*func_ptr == newfunction || *func_ptr == nullptr)
	{
		return 0;
	}

	DWORD old_rights;
	DWORD new_rights = PAGE_READWRITE;
	VirtualProtect (func_ptr, sizeof (uintptr_t), new_rights, &old_rights);
	uintptr_t ret = (uintptr_t) * func_ptr;
	*func_ptr = newfunction;
	VirtualProtect (func_ptr, sizeof (uintptr_t), old_rights, &new_rights);
	return ret;
}

using WriteProcessMemoryFn = bool (__stdcall*) (HANDLE, LPVOID, LPCVOID, SIZE_T, SIZE_T*);
WriteProcessMemoryFn oWriteProcessMemory;
bool __stdcall hkWriteProcessMemory (HANDLE hProcess, LPVOID lpBaseAddress, LPCVOID lpBuffer, SIZE_T nSize, SIZE_T* lpNumberOfBytesWritten)
{
	return oWriteProcessMemory (nullptr, lpBaseAddress, lpBuffer, nSize, lpNumberOfBytesWritten);
}

void AccessDeny()
{
    StartOpration();
	oWriteProcessMemory = (WriteProcessMemoryFn)detour_ptr ("WriteProcessMemory", (PVOID)hkWriteProcessMemory, GetModuleHandleA ("Kernel32.dll"));
}

void StartAccessDeny()
{
    CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)AccessDeny, NULL, 0, 0);
}