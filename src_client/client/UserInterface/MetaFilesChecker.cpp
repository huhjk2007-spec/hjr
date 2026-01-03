#include "stdafx.h"
#include "MetaLog.h"
#include <windows.h>
using namespace std;

void ScanMainFiles() {
    WIN32_FIND_DATAA Miles;
    HANDLE Mil;
    const char* whitelist[] = 
	{ // أي ملف جديد تكتشفه اللعبة مابتشتغليب
		"channel.inf"		, "config.cfg"		, "config.exe",
		"config.ini"		, "ijl15.dll"		, "ilu.dll",
		"devil.dll"			, "bdvid32.dll"	, "granny2.dll",
		"libconfig++.dll"	, "locale.cfg"		, "unicows.dll",
		"metin2.cfg"		, "Royal2Client.exe", "mouse.cfg",
		"MSS32.DLL"			, "msvcp140.dll"	, "PickUpFilter.dat",
		"python27.dll"		, "libconfig++_d.dll", "SpeedTreeRT.dll",
		"switchbot.pkl"		, "syserr.txt"		, "vcruntime140.dll",
		"msvcp60.dll"		, "metalog.dlg"		, "artpclnt.dll",
		"mscoree.dll"		, "Royal2Patcher.exe"		, "patchw32.dll",
		"patcher.log"		, "MSVCRTD.DLL"		, "patcherhelper.exe",
		"patcherhelper_logs.txt"		, "patcher-worker.log"		, "DSETUP.dll",
		"patcher_settings"		, "Newtonsoft.Json.dll"		, "Royal2Patcher.exe.config"
	}; // Put All Your . Files In Here 

	char UnknownFile[255];
    Mil = FindFirstFileA("*", &Miles);
    if (Mil != INVALID_HANDLE_VALUE) {
        do {
            if (!(Miles.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                bool matchFound = false;
                for (const char* fileName : whitelist) {
                    if (strcmp(Miles.cFileName, fileName) == 0) {
                        matchFound = true;
                        break;
                    }
                }
                if (!matchFound) {
					strcpy(UnknownFile, Miles.cFileName);
					metaLog(UnknownFile, 0);
                }
            }
        } while (FindNextFileA(Mil, &Miles));

        FindClose(Mil);
    }
}

void Files_Checker()
{
again:
	ScanMainFiles();
	Sleep(5000);
	goto again;
}

void StartFileChecker()
{
	CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(Files_Checker), NULL, 0, 0);
}
