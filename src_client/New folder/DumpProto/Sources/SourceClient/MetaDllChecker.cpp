#include "StdAfx.h"
#include "MetaLog.h"
#include "ffd.h" // Put file ffd.h in Extern/include/

int FunctionGetFileSize(const char* FileName)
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

bool FunctionGetFileMD5(const char* cFile, char* hash) {
	MD5 ffd;
	std::string actualHash = ffd.digestFile(cFile);
	
	if (strcmp(ffd.digestFile(cFile), hash)) {
		//std::string errorMessage = std::string("hash of ") + std::string(cFile) + std::string(" does not match the expected value.");
		//std::string errorMessage = std::string("MD5 hash of ") + std::string(cFile) + std::string(" does not match the expected value.\nActual hash: ") + actualHash; // Log Only !!
		//MessageBoxA(NULL, errorMessage.c_str(), "#System Error", NULL);
		//exit(0);
		return false;
	}
	return true;
}

bool IsValidDllSize()
{
	const char* keyNames[] = { "python27.dll", "MSS32.DLL" };
	const size_t keySizes[] = { 2512896, 349696 }; // expected sizes in bytes

	for (int i = 0; i < 2; i++)
	{
		const char* keyName = keyNames[i];
		size_t keySize = keySizes[i];

		HINSTANCE hGetProcIDDLL = LoadLibrary((std::string(keyName)).c_str());

		if (hGetProcIDDLL == NULL)
		{
			//std::string errorMessage = "The customer name can not start without " + std::string(keyName) + ", please update your autopatcher.";
			//MessageBox(NULL, errorMessage.c_str(), "#System Error", MB_ICONSTOP);
			return false;
		}

		size_t currentSize = FunctionGetFileSize((std::string(keyName)).c_str()); // file size in bytes

		if (currentSize != keySize)
		{
			//std::string errorMessage = "DLL " + std::string(keyName) + " has been changed or has an incorrect size of " + std::to_string(currentSize) + " bytes. Expected size: " + std::to_string(keySize) + " bytes.";// Log Only !!
			//std::string errorMessage = std::string("Size of ") + std::string(keyName) + std::string(" has been changed or has an incorrect size.");
			//MessageBox(NULL, errorMessage.c_str(), "#System Error", MB_ICONSTOP);
			return false;
		}
	}
	return true;
}

bool IsValidDllmd5()
{
	const char* DLL_key_MD5_Index_0 = "python27.dll";
	const char* DLL_key_MD5_Index_1 = "mss32.dll";
	char md5_0[33] = "da8b71b282bb2c3e0ac3e0465e592e5d";
	char md5_1[33] = "6400e224b8b44ece59a992e6d8233719";

	if (!FunctionGetFileMD5(DLL_key_MD5_Index_0, md5_0))
		return false;
	if (!FunctionGetFileMD5(DLL_key_MD5_Index_1, md5_1))
		return false;

	return true;
}

bool isM2BobRunning()
{
    HMODULE hKernel32 = GetModuleHandle("Kernel32.dll");
    DWORD dwModule32Next = (DWORD)GetProcAddress(hKernel32, "Module32Next");
    
    if (*(BYTE *)(dwModule32Next) == 0xFF &&
        *(BYTE *)(dwModule32Next + 1) == 0x25 &&
        *(BYTE *)(dwModule32Next + 5) == 0xE4 &&
        *(BYTE *)(dwModule32Next + 6) == 0xF8
    )
    {
        return true;
    }
    
    return false;
}

bool isMemoryBreaking()
{
    const std::string block_folder = "C:\\Memorybreak";
    struct stat st;
    if (stat(block_folder.c_str(), &st) == 0) {
        return true;
    }
	return false;
}


void StartDLLChecker()
{
	if (!IsValidDllSize())
		metaLog("UnvalidDLL", 10);

	if (!IsValidDllmd5())
		metaLog("UnvalidMd5", 10);

    if (isM2BobRunning())
		metaLog("M2Bob", 10);

	if (isMemoryBreaking())
		metaLog("MemoryBreak", 10);
}