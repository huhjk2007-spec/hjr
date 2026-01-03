#include "StdAfx.h"
#include "PythonMetaShield.h"
#include <iostream>
#include <windows.h>
#include <thread>
#include <string>
#include <algorithm>
#include <shellapi.h>
#include <process.h>
#include <Tlhelp32.h>
#include <winbase.h>
#include <shlwapi.h>
#include <regex>
#include <psapi.h>
#include <cctype>
#include <Aclapi.h>
#include <cstdint>
#include <processthreadsapi.h>
#include <vector>
#include <stdio.h>
#include <intrin.h>
#include <random>
#include "ffd.h" // Put file ffd.h in Extern/include/
#pragma comment(lib, "shlwapi.lib")
#include "MetaLog.h"
#include "PythonApplication.h"
#include "../EterPack/EterPackManager.h"

#define CHECK_CLIENT_FILES TRUE		// TRUE: ”Ì „ ›Õ’ „Ã·œ«  «·ﬂ·«Ì‰  »‘ﬂ· „” „— | FALSE: ·‰ Ì „ «·›Õ’
#define CHECK_WINDOW_NAMES TRUE		// TRUE: ”Ì „ ‰Ê«›– «·‰Ÿ«„ »‘ﬂ· „” „— | FALSE: ·‰ Ì „ «·›Õ’
#define CHECK_PROCESS_NAMES TRUE	// TRUE: ”Ì „ ›Õ’ ⁄„·Ì«  «·‰Ÿ«„ »‘ﬂ· „” „— | FALSE: ·‰ Ì „ «·›Õ’
#define CHECK_DLL_FILES TRUE		// TRUE: ”Ì „ ›Õ’ DLL »‘ﬂ· „” „— | FALSE: ·‰ Ì „ «·›Õ’
#define SET_ACCESS_AUTHORITY TRUE	// TRUE: ”Ì „ Ê÷⁄ »⁄÷ «·’·«ÕÌ«  ··ﬂ·«Ì‰  | FALSE: ·‰ Ì „ «·›Õ’
#define SET_DEBUG_BLOCKERS TRUE		// TRUE: ”Ì „ Ê÷⁄ »⁄÷  Õﬁﬁ«  «· Debug Ê≈€·«ﬁ «·ﬂ·«Ì‰  ›Ì Õ«· ÊÃÊœ Debug | FALSE: ·‰ Ì „ «·›Õ’
#define SET_HOOK_BLOCKERS TRUE		// TRUE:  Õﬁﬁ«  ·„‰⁄ Hook ⁄·Ï Python27 - Ê⁄·Ï »⁄÷ «·œÊ«·
#define CHECK_MEMORY_INTEGRITY TRUE // TRUE:  Õﬁﬁ „‰ ﬁÌ„ «·„Ì„Ê—Ì Ê €Ì—« Â
#define CHECK_MEMORY_HONEYPOTS TRUE // TRUE:  Õﬁﬁ „‰ ﬁÌ„ «·„Ì„Ê—Ì Ê €Ì—« Â
#define CHECK_PC_IS_REAL TRUE		// TRUE: «· Õﬁﬁ „‰ √‰ ÃÂ«“ «··«⁄» ÕﬁÌﬁÌ

const char* MetaFilesList[] = { 
	"channel.inf"		, "config.cfg"		, "config.exe",
	"config.ini"		, "ijl15.dll"		, "ilu.dll",
	"devil.dll"			, "bdvid32.dll"	, "granny2.dll",
	"libconfig++.dll"	, "locale.cfg"		, "unicows.dll",
	"metin2.cfg"		, "Spark2Client.exe", "mouse.cfg",
	"MSS32.DLL"			, "msvcp140.dll"	, "PickUpFilter.dat",
	"python27.dll"		, "libconfig++_d.dll", "SpeedTreeRT.dll",
	"switchbot.pkl"		, "syserr.txt"		, "vcruntime140.dll",
	"msvcp60.dll"		, "metalog.dlg"		, "artpclnt.dll",
	"mscoree.dll"		, "PatcherSpark2.exe"		, "patchw32.dll",
	"patcher.log"		, "MSVCRTD.DLL"		, "patcherhelper.exe",
	"patcherhelper_logs.txt"		, "patcher-worker.log"		, "DSETUP.dll",
	"patcher_settings"
}; // ﬁ„ »Ê÷⁄ Ã„Ì⁄ „·›«  «·ﬂ·«Ì‰  «· Ì  Õ ÊÌ ⁄·Ï „”«— Â‰«
	
const char* MetaBlackList[] = {
	"mobware",	"farm",	"hack",	"lalaker", "cheat",
	"bypass",	"m2",	"mt2",	"damage",	"dmg",
	"fish",		"inject",	"stmod","fpx",	"technitium",
	"tinytask",	"macro",	"global++",		"pingzapper",
	"cul master", "culmaster", "cul_master", "Main"
}; // ﬁ„ »Ê÷⁄ Ã„Ì⁄ «·Â«ﬂ«  «·„⁄—Ê›… Ê»—«„Ã «·€‘ Â‰«

const char* MetaWhiteList[] = {
	"google",	"discord",	"notepad",	"adobe",	
	"Visual", "rar", "zip", "RzAppManager",
	"AM_Delta_Patch_1", "Storm2.bin", "WzPreloader", "Dell.DCF.UA.Bradbury.API.SubAgent",
	"Aac3572DramHal_x86", "ArmouryHtmlDebugServer", "easyanticheat", "m2cefbrowser"
}; // ﬁ„ »Ê÷⁄ «· ÿ»Ìﬁ«  «·„ÊÀÊﬁ… Â‰«

const char* MetaSpecialList[] = {
	"!", "#", "$", "%", "&", "'", "*",
	";", "=", "@", "[", "]", "^", "`",
	"{", "}", "~", "/", "|", "<", ">",
	"-",":","(",")"
};

enum {
	UNKNOWN_FILE_DETECTED,			// „·› €Ì— „⁄—Ê› œ«Œ· „Ã·œ «··⁄»…
	BLACKLISTED_PROGRAM_DETECTED,	// «”„ (‰«›–…/⁄„·Ì…) „ÊÃÊœ œ«Œ· «··” … «·„ÕŸÊ—… -> Ê·Ì” ›Ì «·Ê«Ì  ·Ì” 
	TOO_MANY_SPECIAL_CHARACTERS,	// »—‰«„Ã ÌÕ ÊÌ ⁄·Ï √ﬂÀ— „‰ 8 —„Ê“ -> Ê·Ì” ›Ì «·Ê«Ì  ·Ì” 
	HACK_WINDOW_PATTERN,			// »—‰«„Ã ÌÕ ÊÌ ⁄·Ï  ﬂ—«— €Ì— „” ﬁ— ›Ì «·√Õ—› „À· : EfGasdWEGverYTHcweWEG  -> Ê·Ì” ›Ì «·Ê«Ì  ·Ì” 
	DLL_CHECK_FAILED,				// ÌÊÃœ  ⁄œÌ·«  ⁄·Ï «· DLL «·Œ«’ »«··⁄»…
	DEBUGGER_IS_ACTIVE,				//  „  ‘€Ì· «·ﬂ·«Ì‰  ⁄·Ï Debugger
	FUNCTION_IS_HOOKED,				// ÌÊÃœ Hook ⁄·Ï √Õœ «·œÊ«·
	MEMORY_INTEGRITY_IS_MODIFIED,	// ÌÊÃœ  €ÌÌ—«  ›Ì «·„Ì„Ê—Ì
	MEMORY_HONEYPOTS_IS_MODIFIED,	// ÌÊÃœ  €ÌÌ—«  ›Ì «·„Ì„Ê—Ì
	PLAYER_PC_IS_FAKE,				// ÃÂ«“ «··«⁄» €Ì— ÕﬁÌﬁÌ
};


/*****************************************************/
///////////////////////////////////////////////////////
///////////////////////Files///////////////////////////
///////////////////////////////////////////////////////
/*****************************************************/

void CPythonMetaShield::FilesNameCheck() 
{
	WIN32_FIND_DATAA Miles;
	HANDLE Mil;
	char UnknownFile[255];
	Mil = FindFirstFileA("*", &Miles);
	if (Mil != INVALID_HANDLE_VALUE) {
		do {
			if (!(Miles.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
				bool matchFound = false;
				for (const char* fileName : MetaFilesList) {
					if (strcmp(Miles.cFileName, fileName) == 0) {
						matchFound = true;
						break;
					}
				}
				if (!matchFound) {
					strcpy(UnknownFile, Miles.cFileName);
					metaLog(UnknownFile, UNKNOWN_FILE_DETECTED);
				}
			}
		} while (FindNextFileA(Mil, &Miles));

		FindClose(Mil);
	}
}


/*****************************************************/
///////////////////////////////////////////////////////
/////////////////Process & Window//////////////////////
///////////////////////////////////////////////////////
/*****************************************************/

void CPythonMetaShield::isBlackListedWindow(const char* Wname)
{
	for (const char* name : MetaBlackList)
	{
		char lowercaseTitle[255];
		strncpy(lowercaseTitle, Wname, sizeof(lowercaseTitle) - 1);
		lowercaseTitle[sizeof(lowercaseTitle) - 1] = '\0';
		std::transform(lowercaseTitle, lowercaseTitle + strlen(lowercaseTitle), lowercaseTitle, ::tolower);
		const char* substring = strstr(lowercaseTitle, name);
		if (substring != nullptr) {
			if (!isWhiteListedWindow(substring)) {
				metaLog(substring, BLACKLISTED_PROGRAM_DETECTED);
			}
		}
	}
}

void CPythonMetaShield::isSpecialCountWindow(const char* Wname)
{
	int specialCount = 0;
	for (const char* special : MetaSpecialList)
	{
		char lowercaseTitle[255];
		strncpy(lowercaseTitle, Wname, sizeof(lowercaseTitle) - 1);
		lowercaseTitle[sizeof(lowercaseTitle) - 1] = '\0';
		std::transform(lowercaseTitle, lowercaseTitle + strlen(lowercaseTitle), lowercaseTitle, ::tolower);

		const char* fileName = strrchr(lowercaseTitle, '\\');
		if (fileName != nullptr) {
			fileName++;
			const char* substring = fileName;
			while ((substring = strchr(substring, special[0])) != nullptr) {
				specialCount++;
				substring++;

				if (specialCount >= 8) {
					if (!isWhiteListedWindow(fileName)) {
						metaLog(fileName, TOO_MANY_SPECIAL_CHARACTERS);
					}
				}
			}
		}
	}
}

bool CPythonMetaShield::isWhiteListedWindow(const char* Wname)
{
	for (const char* name : MetaWhiteList)
	{
		char lowercaseTitle[255];
		strncpy(lowercaseTitle, Wname, sizeof(lowercaseTitle) - 1);
		lowercaseTitle[sizeof(lowercaseTitle) - 1] = '\0';
		std::transform(lowercaseTitle, lowercaseTitle + strlen(lowercaseTitle), lowercaseTitle, ::tolower);
		const char* substring = strstr(lowercaseTitle, name);
		if (substring != nullptr) {
			return true;
		}
	}
	return false;
}

void CPythonMetaShield::CheckLetterPattern(const char* Wname)
{
	char lowercaseTitle[255];
	strncpy(lowercaseTitle, Wname, sizeof(lowercaseTitle) - 1);
	lowercaseTitle[sizeof(lowercaseTitle) - 1] = '\0';
	std::transform(lowercaseTitle, lowercaseTitle + strlen(lowercaseTitle), lowercaseTitle, ::tolower);
	if (isSusPattern(lowercaseTitle) && !isWhiteListedWindow(lowercaseTitle)) {
		metaLog(lowercaseTitle, HACK_WINDOW_PATTERN);
	}
}

bool CPythonMetaShield::isSusPattern(const char* Wname)
{
	int patternCheck = 0;
	bool uppercaseLock = false;
	bool lowercaseLock = false;

	for (const char* ptr = Wname; *ptr != '\0'; ++ptr)
	{
		char c = *ptr;
		if (!uppercaseLock && std::isupper(static_cast<unsigned char>(c)) && std::isalpha(static_cast<unsigned char>(c)))
		{
			patternCheck++;
			uppercaseLock = true;
			lowercaseLock = false;
		}
		else if (!lowercaseLock && std::islower(static_cast<unsigned char>(c)) && std::isalpha(static_cast<unsigned char>(c)))
		{
			patternCheck++;
			uppercaseLock = false;
			lowercaseLock = true;
		}
	}

	return patternCheck > 10;
}

void CPythonMetaShield::CompareWindowTitleWithProcessName(HWND windowHandle, const char* windowTitle)
{
	DWORD processId;
	GetWindowThreadProcessId(windowHandle, &processId);

	HANDLE processHandle = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, processId);
	if (processHandle != nullptr)
	{
		constexpr int bufferSize = 1024;
		char processName[bufferSize];
		if (GetModuleBaseNameA(processHandle, nullptr, processName, bufferSize) > 0)
		{
			// Extract the filename from the process path
			std::string fullProcessName(processName);
			std::size_t lastSlashIndex = fullProcessName.find_last_of("\\/");
			std::string processFileName = fullProcessName.substr(lastSlashIndex != std::string::npos ? lastSlashIndex + 1 : 0);

			// Convert the process file name and the window title to lowercase
			std::string lowercaseProcessFileName = processFileName;
			std::transform(lowercaseProcessFileName.begin(), lowercaseProcessFileName.end(), lowercaseProcessFileName.begin(), ::tolower);

			std::string lowercaseWindowTitle(windowTitle);
			std::transform(lowercaseWindowTitle.begin(), lowercaseWindowTitle.end(), lowercaseWindowTitle.begin(), ::tolower);

			// Check if the lowercase process file name is found anywhere in the lowercase window title
			if (lowercaseWindowTitle.find(lowercaseProcessFileName) == std::string::npos)
			{
				// The process name is not found in the window title
				isSpecialCountWindow(lowercaseWindowTitle.c_str());
				CheckLetterPattern(lowercaseWindowTitle.c_str());
			}
		}

		CloseHandle(processHandle);
	}
}

void CPythonMetaShield::WindowNameCheck()
{
	POINT p;
	HWND DebugerFound = 0;

	for (int qy = 0; qy < 100; qy++)
	{
		for (int qx = 0; qx < 100; qx++)
		{
			p.x = qx * 20;
			p.y = qy * 20;
			DebugerFound = WindowFromPoint(p);
			char windowTitle[255];
			GetWindowTextA(DebugerFound, windowTitle, 225);

			isBlackListedWindow(windowTitle);
			
			GetWindowTextA(DebugerFound, windowTitle, sizeof(windowTitle) - 1);
			windowTitle[sizeof(windowTitle) - 1] = '\0';
			CompareWindowTitleWithProcessName(DebugerFound, windowTitle);
		}
	}
}

void CPythonMetaShield::WindowProcessCheck()
{
	HANDLE hProcessSnap;
	PROCESSENTRY32 pe32;
	std::string cExeFile;

	hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hProcessSnap == INVALID_HANDLE_VALUE) {
		return;
	}

	pe32.dwSize = sizeof(PROCESSENTRY32);

	if (!Process32First(hProcessSnap, &pe32)) {
		CloseHandle(hProcessSnap);
		return;
	}

	do
	{
		cExeFile = pe32.szExeFile;
		std::transform(cExeFile.begin(), cExeFile.end(), cExeFile.begin(), ::tolower);

		for (const std::string& name : MetaBlackList)
		{
			if (cExeFile.find(name) != std::string::npos) {
				metaLog(cExeFile.c_str(), BLACKLISTED_PROGRAM_DETECTED);
			}
		}

	} while (Process32Next(hProcessSnap, &pe32));

	CloseHandle(hProcessSnap);
}

/*****************************************************/
///////////////////////////////////////////////////////
///////////////////////DLL/////////////////////////////
///////////////////////////////////////////////////////
/*****************************************************/
int CPythonMetaShield::FunctionGetFileSize(const char* FileName)
{
	HANDLE hFile = CreateFileA(FileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE) {
		return -1;
	}

	LARGE_INTEGER fileSize;
	if (!GetFileSizeEx(hFile, &fileSize)) {
		CloseHandle(hFile);
		return -1;
	}

	CloseHandle(hFile);

	return (int)(fileSize.QuadPart);
}

void CPythonMetaShield::CheckDLLSize()
{
	const char* keyNames[] = { "python27.dll", "MSS32.DLL" , "devil.dll"};
	const size_t keySizes[] = { 2512896, 349696 , 269312}; // expected sizes in bytes

	for (int i = 0; i < 2; i++)
	{
		const char* keyName = keyNames[i];
		size_t keySize = keySizes[i];

		HINSTANCE hGetProcIDDLL = LoadLibrary((std::string(keyName)).c_str());

		if (hGetProcIDDLL == NULL) {
			metaLog("UnvalidDLLProc", DLL_CHECK_FAILED);
		}

		size_t currentSize = FunctionGetFileSize((std::string(keyName)).c_str()); // file size in bytes
		if (currentSize != keySize) {
			metaLog("UnvalidDLLSize", DLL_CHECK_FAILED);
		}
	}
}

bool CPythonMetaShield::FunctionGetFileMD5(const char* cFile, char* hash)
{
	MD5 ffd;
	std::string actualHash = ffd.digestFile(cFile);
	
	if (strcmp(ffd.digestFile(cFile), hash)) {
		return false;
	}
	return true;
}

void CPythonMetaShield::CheckDLLMd5()
{
	const char* DLL_key_MD5_Index_0 = "python27.dll";
	const char* DLL_key_MD5_Index_1 = "mss32.dll";
	const char* DLL_key_MD5_Index_2 = "devil.dll";
	char md5_0[33] = "da8b71b282bb2c3e0ac3e0465e592e5d";
	char md5_1[33] = "6400e224b8b44ece59a992e6d8233719";
	char md5_2[33] = "8df4d4324e5755f1a0567db3c5be4c58";
	
	if (!FunctionGetFileMD5(DLL_key_MD5_Index_0, md5_0)) {
		metaLog("UnvalidDLLMd5", DLL_CHECK_FAILED);
	}
	
	if (!FunctionGetFileMD5(DLL_key_MD5_Index_1, md5_1)) {
		metaLog("UnvalidDLLMd5", DLL_CHECK_FAILED);
	}
	
	if (!FunctionGetFileMD5(DLL_key_MD5_Index_2, md5_2)) {
		metaLog("UnvalidDLLMd5", DLL_CHECK_FAILED);
	}
}

void CPythonMetaShield::CheckM2BobRunning()
{
	HMODULE hKernel32 = GetModuleHandle("Kernel32.dll");
	DWORD dwModule32Next = (DWORD)GetProcAddress(hKernel32, "Module32Next");
	
	if (*(BYTE *)(dwModule32Next) == 0xFF &&
		*(BYTE *)(dwModule32Next + 1) == 0x25 &&
		*(BYTE *)(dwModule32Next + 5) == 0xE4 &&
		*(BYTE *)(dwModule32Next + 6) == 0xF8
	)
	{
		metaLog("M2Bob", DLL_CHECK_FAILED);
	}
}

void CPythonMetaShield::CheckMemoryBreaking()
{
	const std::string block_folder = "C:\\Memorybreak";
	struct stat st;
	if (stat(block_folder.c_str(), &st) == 0) {
		metaLog("MemoryBreak", DLL_CHECK_FAILED);
	}
}

void CPythonMetaShield::PreventDllInjection()
{
	std::vector<std::string> dllNames = { "python27.dll", "mss32.dll", "devil.dll" };
	for (const auto& dllName : dllNames)
	{
		HMODULE dllModule = GetModuleHandleA(dllName.c_str());

		if (dllModule == NULL) {
			continue;
		}

		// Define and initialize a CRITICAL_SECTION object
		CRITICAL_SECTION criticalSection;
		InitializeCriticalSection(&criticalSection);

		// Set the spin count for the critical section
		SetCriticalSectionSpinCount(&criticalSection, 5000);

		// Protect memory pages as non-writable
		DWORD oldProtect;
		char moduleFileName[MAX_PATH];
		GetModuleFileNameA(dllModule, moduleFileName, MAX_PATH);
		VirtualProtectEx(GetCurrentProcess(), dllModule, MAX_PATH, PAGE_READONLY, &oldProtect);
	}
}
/*****************************************************/
///////////////////////////////////////////////////////
/////////////////////AccessDeny////////////////////////
///////////////////////////////////////////////////////
/*****************************************************/

void CPythonMetaShield::SetAccessAuthPrivileges()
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

/*****************************************************/
///////////////////////////////////////////////////////
/////////////////////DebugCheck////////////////////////
///////////////////////////////////////////////////////
/*****************************************************/
void CPythonMetaShield::DisableDebugPrivileges()
{
	HANDLE token;
	OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES, &token);

	TOKEN_PRIVILEGES tp;
	LookupPrivilegeValue(NULL, SE_DEBUG_NAME, &tp.Privileges[0].Luid);
	tp.PrivilegeCount = 1;
	tp.Privileges[0].Attributes = SE_PRIVILEGE_REMOVED;
	AdjustTokenPrivileges(token, FALSE, &tp, 0, NULL, NULL);
}

void CPythonMetaShield::CheckDebuggerPresent()
{
	// Check the BeingDebugged flag in the PEB
	PPEB pPeb = reinterpret_cast<PPEB>(__readfsdword(0x30));
	if (pPeb->BeingDebugged) {
		metaLog("HasDebuggerPresent", DEBUGGER_IS_ACTIVE);
	}
}

void CPythonMetaShield::CheckNtGlobalFlag()
{
	// Check the NtGlobalFlag for the FLG_HEAP_ENABLE_TAIL_CHECK flag
	DWORD* pNtGlobalFlag = reinterpret_cast<DWORD*>(__readfsdword(0x30) + 0x68);
	if ((*pNtGlobalFlag) & 0x70) {
		metaLog("HasNtGlobalFlag", DEBUGGER_IS_ACTIVE);
	}
}

void CPythonMetaShield::CheckDebugPort()
{
	BOOL HasDebugPort = false;
	CheckRemoteDebuggerPresent(GetCurrentProcess(), &HasDebugPort);
	if (HasDebugPort) {
		metaLog("HasDebugPort", DEBUGGER_IS_ACTIVE);
	}
}

/*****************************************************/
///////////////////////////////////////////////////////
/////////////////////Anti-Hook////////////////////////
///////////////////////////////////////////////////////
/*****************************************************/
typedef int (*PyRun_SimpleFile_t)(FILE* fp, const char* filename);
typedef int (*PyRun_SimpleString_t)(const char* command);

PyRun_SimpleFile_t originalPyRun_SimpleFile = nullptr;
PyRun_SimpleString_t originalPyRun_SimpleString = nullptr;

int hookedPyRun_SimpleFile(FILE* fp, const char* filename)
{
	return originalPyRun_SimpleFile(fp, filename);
}

int hookedPyRun_SimpleString(const char* command)
{
	return originalPyRun_SimpleString(command);
}


void CPythonMetaShield::DisablePyRunHooks()
{
	const char* pythonDllName = "python27.dll"; 
	HMODULE pythonModule = GetModuleHandleA(pythonDllName);

	originalPyRun_SimpleFile = reinterpret_cast<PyRun_SimpleFile_t>(GetProcAddress(pythonModule, "PyRun_SimpleFile"));
	originalPyRun_SimpleString = reinterpret_cast<PyRun_SimpleString_t>(GetProcAddress(pythonModule, "PyRun_SimpleString"));

	void* trampolinePyRun_SimpleFile = static_cast<void*>(hookedPyRun_SimpleFile);
	void* trampolinePyRun_SimpleString = static_cast<void*>(hookedPyRun_SimpleString);

	DWORD oldProtect;
	VirtualProtect(originalPyRun_SimpleFile, sizeof(void*), PAGE_EXECUTE_READWRITE, &oldProtect);
	VirtualProtect(originalPyRun_SimpleString, sizeof(void*), PAGE_EXECUTE_READWRITE, &oldProtect);

	unsigned char jumpInstruction[] = {0xE9, 0x00, 0x00, 0x00, 0x00}; // Relative jump instruction
	uintptr_t relativeOffsetFile = reinterpret_cast<uintptr_t>(trampolinePyRun_SimpleFile) - reinterpret_cast<uintptr_t>(originalPyRun_SimpleFile) - sizeof(jumpInstruction);
	uintptr_t relativeOffsetString = reinterpret_cast<uintptr_t>(trampolinePyRun_SimpleString) - reinterpret_cast<uintptr_t>(originalPyRun_SimpleString) - sizeof(jumpInstruction);
	memcpy(&jumpInstruction[1], &relativeOffsetFile, sizeof(relativeOffsetFile));
	memcpy(originalPyRun_SimpleFile, jumpInstruction, sizeof(jumpInstruction));
	memcpy(&jumpInstruction[1], &relativeOffsetString, sizeof(relativeOffsetString));
	memcpy(originalPyRun_SimpleString, jumpInstruction, sizeof(jumpInstruction));

	VirtualProtect(originalPyRun_SimpleFile, sizeof(void*), oldProtect, &oldProtect);
	VirtualProtect(originalPyRun_SimpleString, sizeof(void*), oldProtect, &oldProtect);
}

bool (CEterPackManager::* Get)(CMappedFile&, const char*, LPCVOID*) = &CEterPackManager::Get;
bool (CEterPackManager::* GetFromPack)(CMappedFile&, const char*, LPCVOID*) = &CEterPackManager::GetFromPack;
bool (CPythonApplication::* Process)() = &CPythonApplication::Process;
void (CPythonApplication::* UpdateGame)() = &CPythonApplication::UpdateGame;
void (CPythonApplication::* RenderGame)() = &CPythonApplication::RenderGame;

void* pCEterPackManagerGet = reinterpret_cast<void*&>(Get);
void* pCPythonApplicationProcess = reinterpret_cast<void*&>(Process);
void* pCPythonApplicationUpdateGame = reinterpret_cast<void*&>(UpdateGame);
void* pCPythonApplicationRenderGame = reinterpret_cast<void*&>(RenderGame);
void* pCEterPackManagerGetFromPack = reinterpret_cast<void*&>(GetFromPack);

std::vector<void*> ProtectedFunctions = { pCEterPackManagerGet, pCPythonApplicationProcess, pCPythonApplicationUpdateGame, pCPythonApplicationRenderGame, pCEterPackManagerGetFromPack/*, pFileSystemGet*/ };

void CPythonMetaShield::IsHookAPI(BYTE* pbFunction)
{
	// JMP
	if (pbFunction[0] == 0xE9)
	{
		if (pbFunction[1] == 0x00 && pbFunction[2] == 0x00 && pbFunction[3] == 0x00 && pbFunction[4] == 0x00)
		{
			metaLog("JMP IsHooked: 0xE9 (Detected JMP to NULL)", FUNCTION_IS_HOOKED);
		}
		else
		{
			DWORD jmpDestination = *reinterpret_cast<DWORD*>(&pbFunction[1]) + reinterpret_cast<DWORD>(pbFunction) + 5;
			metaLog("JMP IsHooked: 0xE9 (Detected JMP)", FUNCTION_IS_HOOKED);
			// Additional condition for 100% hacker or cheater
			if (jmpDestination == 0x12345678) {
				metaLog("100% Hacker or Cheater Detected!", FUNCTION_IS_HOOKED);
			}
		}
	}

	// RET
	if (pbFunction[0] == 0xC3)
	{
		metaLog("RET IsHooked: 0xC3", FUNCTION_IS_HOOKED);
	}

	// JMP DWORD PTR DS:[...]
	if (pbFunction[0] == 0xFF && pbFunction[1] == 0x25)
	{
		if (pbFunction[2] == 0x00 && pbFunction[3] == 0x00 && pbFunction[4] == 0x00 && pbFunction[5] == 0x00)
		{
			metaLog("PTR IsHooked: 0xFF - 0x25 (Detected JMP DWORD PTR DS:[NULL])", FUNCTION_IS_HOOKED);
		}
		else
		{
			DWORD ptrOffset = *reinterpret_cast<DWORD*>(&pbFunction[2]);
			DWORD jmpDestination = *reinterpret_cast<DWORD*>(ptrOffset);
			metaLog("PTR IsHooked: 0xFF - 0x25 (Detected JMP DWORD PTR DS)", FUNCTION_IS_HOOKED);
			// Additional condition for 100% hacker or cheater
			if (jmpDestination == 0x87654321) {
				metaLog("100% Hacker or Cheater Detected!", FUNCTION_IS_HOOKED);
			}
		}
	}

	// INT 3 (Debug Breakpoint)
	if (pbFunction[0] == 0xCC)
	{
		metaLog("INT3 IsHooked: 0xCC (Detected Debug Breakpoint)", FUNCTION_IS_HOOKED);
	}

	// Push/Call
	if (pbFunction[0] == 0x68 || pbFunction[0] == 0xE8)
	{
		metaLog("Push/Call IsHooked (Detected Push/Call)", FUNCTION_IS_HOOKED);
	}

	// Memory Protection Change (Write/Execute)
	MEMORY_BASIC_INFORMATION mbi;
	VirtualQuery(pbFunction, &mbi, sizeof(MEMORY_BASIC_INFORMATION));
	if ((mbi.Protect & PAGE_EXECUTE_WRITECOPY) || (mbi.Protect & PAGE_EXECUTE_READWRITE))
	{
		metaLog("Memory Protection Change IsHooked (Detected Write/Execute Protection)", FUNCTION_IS_HOOKED);
	}
}

/*****************************************************/
///////////////////////////////////////////////////////
///////////////////////MEMORY//////////////////////////
///////////////////////////////////////////////////////
/*****************************************************/
unsigned long uiCRC32_Table[256] = 
{
	0x00000000, 0x77073096, 0xEE0E612C,0x990951BA, 0x076DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3, 0x0EDB8832,
	0x79DCB8A4, 0xE0D5E91E, 0x97D2D988,0x09B64C2B, 0x7EB17CBD, 0xE7B82D07, 0x90BF1D91, 0x1DB71064, 0x6AB020F2,
	0xF3B97148, 0x84BE41DE, 0x1ADAD47D,0x6DDDE4EB, 0xF4D4B551, 0x83D385C7, 0x136C9856, 0x646BA8C0, 0xFD62F97A,
	0x8A65C9EC, 0x14015C4F, 0x63066CD9,0xFA0F3D63, 0x8D080DF5, 0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172,
	0x3C03E4D1, 0x4B04D447, 0xD20D85FD,0xA50AB56B, 0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6, 0xACBCF940, 0x32D86CE3,
	0x45DF5C75, 0xDCD60DCF, 0xABD13D59,0x26D930AC, 0x51DE003A, 0xC8D75180, 0xBFD06116, 0x21B4F4B5, 0x56B3C423,
	0xCFBA9599, 0xB8BDA50F, 0x2802B89E,0x5F058808, 0xC60CD9B2, 0xB10BE924,0x2F6F7C87, 0x58684C11, 0xC1611DAB,
	0xB6662D3D, 0x76DC4190, 0x01DB7106,0x98D220BC, 0xEFD5102A, 0x71B18589,0x06B6B51F, 0x9FBFE4A5, 0xE8B8D433,
	0x7807C9A2, 0x0F00F934, 0x9609A88E,0xE10E9818, 0x7F6A0DBB, 0x086D3D2D,0x91646C97, 0xE6635C01, 0x6B6B51F4,
	0x1C6C6162, 0x856530D8, 0xF262004E,0x6C0695ED, 0x1B01A57B, 0x8208F4C1,0xF50FC457, 0x65B0D9C6, 0x12B7E950,
	0x8BBEB8EA, 0xFCB9887C, 0x62DD1DDF,0x15DA2D49, 0x8CD37CF3, 0xFBD44C65,0x4DB26158, 0x3AB551CE, 0xA3BC0074,
	0xD4BB30E2, 0x4ADFA541, 0x3DD895D7,0xA4D1C46D, 0xD3D6F4FB, 0x4369E96A,0x346ED9FC, 0xAD678846, 0xDA60B8D0,
	0x44042D73, 0x33031DE5, 0xAA0A4C5F,0xDD0D7CC9, 0x5005713C, 0x270241AA,0xBE0B1010, 0xC90C2086, 0x5768B525,
	0x206F85B3, 0xB966D409, 0xCE61E49F,0x5EDEF90E, 0x29D9C998, 0xB0D09822,0xC7D7A8B4, 0x59B33D17, 0x2EB40D81,
	0xB7BD5C3B, 0xC0BA6CAD, 0xEDB88320,0x9ABFB3B6, 0x03B6E20C, 0x74B1D29A,0xEAD54739, 0x9DD277AF, 0x04DB2615,
	0x73DC1683, 0xE3630B12, 0x94643B84,0x0D6D6A3E, 0x7A6A5AA8, 0xE40ECF0B,0x9309FF9D, 0x0A00AE27, 0x7D079EB1,
	0xF00F9344, 0x8708A3D2, 0x1E01F268,0x6906C2FE, 0xF762575D, 0x806567CB,0x196C3671, 0x6E6B06E7, 0xFED41B76,
	0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC,0xF9B9DF6F, 0x8EBEEFF9, 0x17B7BE43,0x60B08ED5, 0xD6D6A3E8, 0xA1D1937E,
	0x38D8C2C4, 0x4FDFF252, 0xD1BB67F1,0xA6BC5767, 0x3FB506DD, 0x48B2364B,0xD80D2BDA, 0xAF0A1B4C, 0x36034AF6,
	0x41047A60, 0xDF60EFC3, 0xA867DF55,0x316E8EEF, 0x4669BE79, 0xCB61B38C,0xBC66831A, 0x256FD2A0, 0x5268E236,
	0xCC0C7795, 0xBB0B4703, 0x220216B9,0x5505262F, 0xC5BA3BBE, 0xB2BD0B28,0x2BB45A92, 0x5CB36A04, 0xC2D7FFA7,
	0xB5D0CF31, 0x2CD99E8B, 0x5BDEAE1D,0x9B64C2B0, 0xEC63F226, 0x756AA39C,0x026D930A, 0x9C0906A9, 0xEB0E363F,
	0x72076785, 0x05005713, 0x95BF4A82,0xE2B87A14, 0x7BB12BAE, 0x0CB61B38,0x92D28E9B, 0xE5D5BE0D, 0x7CDCEFB7,
	0x0BDBDF21, 0x86D3D2D4, 0xF1D4E242,0x68DDB3F8, 0x1FDA836E, 0x81BE16CD,0xF6B9265B, 0x6FB077E1, 0x18B74777,
	0x88085AE6, 0xFF0F6A70, 0x66063BCA,0x11010B5C, 0x8F659EFF, 0xF862AE69,0x616BFFD3, 0x166CCF45, 0xA00AE278,
	0xD70DD2EE, 0x4E048354, 0x3903B3C2,0xA7672661, 0xD06016F7, 0x4969474D,0x3E6E77DB, 0xAED16A4A, 0xD9D65ADC,
	0x40DF0B66, 0x37D83BF0, 0xA9BCAE53,0xDEBB9EC5, 0x47B2CF7F, 0x30B5FFE9,0xBDBDF21C, 0xCABAC28A, 0x53B39330,
	0x24B4A3A6, 0xBAD03605, 0xCDD70693,0x54DE5729, 0x23D967BF, 0xB3667A2E,0xC4614AB8, 0x5D681B02, 0x2A6F2B94,
	0xB40BBE37, 0xC30C8EA1, 0x5A05DF1B,0x2D02EF8D
};

const int PAGE_SIZE = 4096;

HMODULE game_module_handle = GetModuleHandle(NULL);

std::vector<std::string> GetMemoryPages(LPVOID start_address, DWORD size)
{
	std::vector<std::string> pages;
	LPVOID current_address = start_address;

	while (current_address < reinterpret_cast<LPVOID>(reinterpret_cast<DWORD_PTR>(start_address) + size))
	{
		char page[PAGE_SIZE];
		SIZE_T bytesRead;
		ReadProcessMemory(GetCurrentProcess(), current_address, page, PAGE_SIZE, &bytesRead);

		pages.push_back(std::string(page, bytesRead));
		current_address = reinterpret_cast<LPVOID>(reinterpret_cast<DWORD_PTR>(current_address) + PAGE_SIZE);
	}

	return pages;
}

unsigned long CalculateCRC32(const std::string& data)
{
	unsigned long crc = 0xFFFFFFFFUL;

	for (char c : data)
	{
		unsigned char index = (crc ^ c) & 0xFF;
		crc = (crc >> 8) ^ uiCRC32_Table[index];
	}

	return crc ^ 0xFFFFFFFFUL;
}

class CheatMonitor
{
public:
	void Init()
	{
		memory_pages_ = GetMemoryPages(game_module_handle, 0x100000);

		for (const std::string& page : memory_pages_)
		{
			unsigned long crc32_hash = CalculateCRC32(page);
			crc32_hashes_.push_back(crc32_hash);
		}

		//TraceError("Memory integrity check initialized.");
	}

	void CheckPages()
	{
		std::vector<std::string> current_pages = GetMemoryPages(game_module_handle, 0x100000);

		for (int i = 0; i < memory_pages_.size(); ++i)
		{
			unsigned long current_crc32_hash = CalculateCRC32(current_pages[i]);
			if (current_crc32_hash != crc32_hashes_[i])
			{
				metaLog("MemoryCheckFail", MEMORY_INTEGRITY_IS_MODIFIED);
				break;
			}
		}

		memory_pages_ = std::move(current_pages);
		crc32_hashes_.clear();
		for (const std::string& page : memory_pages_)
		{
			unsigned long crc32_hash = CalculateCRC32(page);
			crc32_hashes_.push_back(crc32_hash);
		}
	}

private:
	std::vector<std::string> memory_pages_;
	std::vector<unsigned long> crc32_hashes_;
};

constexpr DWORD MIN_HONEYPOT_PAGE_SIZE = 4096;  // 4KB
constexpr DWORD MAX_HONEYPOT_PAGE_SIZE = 8192;  // 8KB

constexpr DWORD MIN_NUM_HONEYPOT_PAGES = 5;
constexpr DWORD MAX_NUM_HONEYPOT_PAGES = 20;

std::vector<PBYTE> honeypotPages;

void CPythonMetaShield::InitializeHoneypotPages()
{
	srand(static_cast<unsigned int>(time(nullptr)));

	DWORD numHoneypotPages = random_range(MIN_NUM_HONEYPOT_PAGES, MAX_NUM_HONEYPOT_PAGES);

	for (DWORD i = 0; i < numHoneypotPages; ++i)
	{
		DWORD honeypotPageSize = random_range(MIN_HONEYPOT_PAGE_SIZE, MAX_HONEYPOT_PAGE_SIZE);
		PBYTE pPage = static_cast<PBYTE>(VirtualAlloc(nullptr, honeypotPageSize, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
		if (pPage != nullptr)
		{
			DWORD oldProtect;
			VirtualProtect(pPage, honeypotPageSize, PAGE_NOACCESS, &oldProtect);

			honeypotPages.push_back(pPage);
		}
	}
}

void CPythonMetaShield::CheckMemoryAccessHoneypot(PVOID pAddress)
{
	for (const auto& honeypotPage : honeypotPages)
	{
		MEMORY_BASIC_INFORMATION memInfo;
		if (VirtualQuery(honeypotPage, &memInfo, sizeof(memInfo)) == sizeof(memInfo))
		{
			if (pAddress >= memInfo.BaseAddress && pAddress < static_cast<PBYTE>(memInfo.BaseAddress) + memInfo.RegionSize)
			{
				metaLog("MemoryHoneypots - Unauthorized memory access detected", MEMORY_HONEYPOTS_IS_MODIFIED);
			}
		}
	}
}

/*****************************************************/
///////////////////////////////////////////////////////
///////////////////////FakePC//////////////////////////
///////////////////////////////////////////////////////
/*****************************************************/
void CPythonMetaShield::IsRemoteSession()
{
	if (GetSystemMetrics(SM_REMOTESESSION)) {
		metaLog("IsRemoteSession", PLAYER_PC_IS_FAKE);
	}
}

void CPythonMetaShield::IsVMWare()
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
	
	if (isVMWare) {
		metaLog("IsVMWare", PLAYER_PC_IS_FAKE);
	}
}

void CPythonMetaShield::IsVirtualMachine()
{
#if _WIN64
	UINT64 time1 = __rdtsc();
	UINT64 time2 = __rdtsc();
	if ((time2 - time1) > 500) {
		metaLog("IsVirtualMachine", PLAYER_PC_IS_FAKE);
	}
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
	if ((time2 - time1) > 500) {
		metaLog("IsVirtualMachine", PLAYER_PC_IS_FAKE);
	}
#endif
}

void CPythonMetaShield::IsHardwareFingerprint()
{
	SYSTEM_INFO sysInfo;
	GetSystemInfo(&sysInfo);
	if (sysInfo.dwNumberOfProcessors == 1 && sysInfo.dwProcessorType == PROCESSOR_INTEL_386) {
		metaLog("IsHardwareFingerprint", PLAYER_PC_IS_FAKE);
	}
}

/*****************************************************/
///////////////////////////////////////////////////////
//////////////////////Default//////////////////////////
///////////////////////////////////////////////////////
/*****************************************************/

void StartWindowProcessChecks()
{
	while (true)
	{
		if (CHECK_WINDOW_NAMES) {
			CPythonMetaShield::Instance().WindowNameCheck();
			Sleep(5000);
		}
		if (CHECK_PROCESS_NAMES) {
			CPythonMetaShield::Instance().WindowProcessCheck();
			Sleep(5000);
		}
	}
}

void StartFilesChecks()
{
	while (true)
	{
		if (CHECK_CLIENT_FILES) {
			CPythonMetaShield::Instance().FilesNameCheck();
			Sleep(random_range(2000,4000));
		}
	}
}

void StartDLLChecks()
{
	CPythonMetaShield::Instance().PreventDllInjection();
	CPythonMetaShield::Instance().CheckM2BobRunning();
	CPythonMetaShield::Instance().CheckMemoryBreaking();
	
	while (true)
	{
		CPythonMetaShield::Instance().CheckDLLSize();
		Sleep(random_range(10000,20000));
		CPythonMetaShield::Instance().CheckDLLMd5();
		Sleep(random_range(10000,20000));
	}
}

void StartAccessAuth()
{
	CPythonMetaShield::Instance().SetAccessAuthPrivileges();
	oWriteProcessMemory = (WriteProcessMemoryFn)detour_ptr ("WriteProcessMemory", (PVOID)hkWriteProcessMemory, GetModuleHandleA ("Kernel32.dll"));
}

void StartDebugBlock()
{
	CPythonMetaShield::Instance().DisableDebugPrivileges();
	CPythonMetaShield::Instance().CheckDebuggerPresent();
	CPythonMetaShield::Instance().CheckNtGlobalFlag();
	CPythonMetaShield::Instance().CheckDebugPort();
}

void StartHookBlock()
{
	CPythonMetaShield::Instance().DisablePyRunHooks();
	
	while (true)
	{
		for (auto& it : ProtectedFunctions) {
			CPythonMetaShield::Instance().IsHookAPI(&*(BYTE*) it);
		}
		Sleep(random_range(500,1000));
	}
}

void StartMemoryIntegrityCheck()
{
	CheatMonitor cheatMonitor;
	cheatMonitor.Init();

	while (true)
	{
		cheatMonitor.CheckPages();
		Sleep(2000);
	}
}

void StartMemoryHoneypotsCheck()
{
	CPythonMetaShield::Instance().InitializeHoneypotPages();
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<DWORD> sleepDist(1000, 5000);

	while (true)
	{
		std::uniform_int_distribution<DWORD> addressDist(0, static_cast<DWORD>(UINTPTR_MAX));
		PVOID addressToCheck = reinterpret_cast<PVOID>(addressDist(gen));
		CPythonMetaShield::Instance().CheckMemoryAccessHoneypot(addressToCheck);
		DWORD sleepDuration = sleepDist(gen);
		Sleep(sleepDuration);
	}
}

void StartFakePCCheck()
{
	CPythonMetaShield::Instance().IsRemoteSession();
	CPythonMetaShield::Instance().IsVMWare();
	CPythonMetaShield::Instance().IsVirtualMachine();
	CPythonMetaShield::Instance().IsHardwareFingerprint();
}

void StartMetaChecks()
{
	if (SET_ACCESS_AUTHORITY) {
		CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(StartAccessAuth), NULL, 0, 0);
	}
	
	if (SET_DEBUG_BLOCKERS) {
		CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(StartDebugBlock), NULL, 0, 0);
	}
	
	if (SET_HOOK_BLOCKERS) {
		CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(StartHookBlock), NULL, 0, 0);
	}
	
	if (CHECK_DLL_FILES) {
		CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(StartDLLChecks), NULL, 0, 0);
	}

	if ((CHECK_WINDOW_NAMES) || (CHECK_PROCESS_NAMES)) {
		CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(StartWindowProcessChecks), NULL, 0, 0);
	}

	if (CHECK_CLIENT_FILES) {
		CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(StartFilesChecks), NULL, 0, 0);
	}
	
	if (CHECK_MEMORY_INTEGRITY) {
		CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(StartMemoryIntegrityCheck), NULL, 0, 0);
	}
	
	if (CHECK_MEMORY_HONEYPOTS) {
		CreateThread(nullptr, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(StartMemoryHoneypotsCheck), nullptr, 0, nullptr);
	}
	
	if (CHECK_PC_IS_REAL) {
		CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(StartFakePCCheck), NULL, 0, 0);
	}
}
