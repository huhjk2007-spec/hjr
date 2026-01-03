#include "StdAfx.h"
#include <windows.h>
#include <process.h>
#include <Tlhelp32.h>
#include <winbase.h>
#include <string.h>
#include "MetaLog.h"

const char* processnames[] = {
	"mobware", "multi", "bot", "farm", "hack", "lalaker", "cheat",
	"bypass", "m2", "mt2", "damage", "dmg", "fish",
	"inject", "stmod","fpx",
	"tinytask", "macro", "technitium", "global++"
};
int ProcessnumKeywords = sizeof(processnames) / sizeof(processnames[0]);
const char* processspecials[] = {
	"!", "#", "$", "%", "&", "'", "(", ")",
	"*", "+", ",", "-", ";", "=", "@",
	"[", "]", "^", "`", "{", "}", "~"
};
int ProcessspecialKeywords = sizeof(processspecials) / sizeof(processspecials[0]);

void ACPScanMalwareProcess(string cExeFile)
{
	string sConsonant;
	string __VOCABLES = "aAbBeEiIoOuUyY";
	string __Consonants = "bBcCdDfFgGhHjJkKlLmMnNpPqQrRsStTvVwWxXyYzZ";
	int iAcountACP = 0;

	for (const char* name : processnames)
	{
		char lowercaseTitle[255];
		strncpy(lowercaseTitle, cExeFile.c_str(), sizeof(lowercaseTitle));
		_strlwr(lowercaseTitle);
		
		const char* substring = strstr(lowercaseTitle, name);
		if (substring != NULL) {
			metaLog(cExeFile.c_str(), 4);
			return;
		}
	}


	/*for (int i = 0, iCount = 0; cExeFile[i]; i++)
	{
		if (isdigit(cExeFile[i]))
		{
			iCount++;
		}
		if (iCount > 8)
		{
			metaLog(cExeFile.c_str(), 5);
		}
	}*/
	
	bool bProgramSystem = false;
	for (int z = 0; z <= cExeFile.size(); z++)
	{
		for (int j = 0; j <= __VOCABLES.size(); j++)
		{
			if (__VOCABLES[j] == cExeFile[j])
			{
				for (int k = 0; k <= __Consonants.size(); k++)
				{
					int m = j - 1;
					if (m >= 0)
					{
						switch (cExeFile[j])
						{
							case ' ':
							case '_':
							{
								sConsonant = cExeFile[j - 1];
								if (__Consonants[k] == sConsonant[0])
								{
									iAcountACP = 0;
									break;
								}
							}
						}
					}
				}
			}
			if (cExeFile[j] == '.' || cExeFile[j] == ' ' || cExeFile[j] == '_')
			{
				bProgramSystem = true;
				break;
			}
		}
		if (bProgramSystem == false)
			iAcountACP++;
		int iTmp = 0;
		string cExeFileTmp;
		if ((iAcountACP >= 4) && (cExeFile.size() >= 10 && cExeFile.size() <= 14))
		{
			while (iTmp <= cExeFile.size())
			{
				if (cExeFile[iTmp] == '.' || cExeFile[iTmp] == ' ' || cExeFile[iTmp] == '_')
					break;
				iTmp++;
				if (iTmp >= 7)
				{
					metaLog(cExeFile.c_str(), 6);
				}
			}
		}
	}

	int specialCount = 0;
	for (const char* special : processspecials)
	{
		char lowercaseTitle[255];
		strncpy(lowercaseTitle, cExeFile.c_str(), sizeof(lowercaseTitle));
		_strlwr(lowercaseTitle);
		const char* substring = lowercaseTitle;
		while ((substring = strstr(substring, special)) != NULL) {
			specialCount++;
			substring++;
		}

		if (specialCount > 3) {
			metaLog(cExeFile.c_str(), 9);
		}
	}

}

void initCheat()
{
	HANDLE hProcessSnap;
	HANDLE hProcess;
	PROCESSENTRY32 pe32;
	DWORD dwPriorityClass;
	string cExeFile;
	string __VOCABLES = "aAbBeEiIoOuUyY";
	string __Consonants = "bBcCdDfFgGhHjJkKlLmMnNpPqQrRsStTvVwWxXyYzZ";

	hProcessSnap = CreateToolhelp32Snapshot( TH32CS_SNAPPROCESS, 0 );
	if( hProcessSnap == INVALID_HANDLE_VALUE )
	{
		metaLog(cExeFile.c_str(), 8);
	}

	pe32.dwSize = sizeof( PROCESSENTRY32 );

	if( !Process32First( hProcessSnap, &pe32 ) )
	{
		CloseHandle( hProcessSnap );
	}
	
	do
	{
		cExeFile = pe32.szExeFile;
		ACPScanMalwareProcess(cExeFile.c_str());
		dwPriorityClass = 0;
		hProcess = OpenProcess( PROCESS_ALL_ACCESS, FALSE, pe32.th32ProcessID );

		if (hProcess != NULL)
		{
			dwPriorityClass = GetPriorityClass( hProcess );
			if( !dwPriorityClass )
				TraceError("GetPriorityClass");
			CloseHandle( hProcess );
		}

	} while( Process32Next( hProcessSnap, &pe32 ) );

	CloseHandle( hProcessSnap );
}

void AntiInjectScanProcess()
{
	HANDLE hProcessSnap;
	HANDLE hProcess;
	PROCESSENTRY32 pe32;
	DWORD dwPriorityClass;
	string cExeFile, sConsonant;
	string __VOCABLES = "aAeEiIoOuU";
	string __Consonants = "bBcCdDfFgGhHjJkKlLmMnNpPqQrRsStTvVwWxXyYzZ";
	int iAcountACP = 0;

	hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hProcessSnap == INVALID_HANDLE_VALUE)
	{
		metaLog(cExeFile.c_str(), 8);
	}

	pe32.dwSize = sizeof(PROCESSENTRY32);

	if (!Process32First(hProcessSnap, &pe32))
	{
		CloseHandle(hProcessSnap);
	}

	do
	{
		cExeFile = pe32.szExeFile;
		
		for (const char* name : processnames)
		{
			char lowercaseTitle[255];
			strncpy(lowercaseTitle, cExeFile.c_str(), sizeof(lowercaseTitle));
			_strlwr(lowercaseTitle);
			
			const char* substring = strstr(lowercaseTitle, name);
			if (substring != NULL) {
				metaLog(cExeFile.c_str(), 4);
				return;
			}
		}
		

		/*for (int i = 0, iCount = 0; cExeFile[i]; i++)
		{
			if (isdigit(cExeFile[i]))
			{
				iCount++;
			}
			if (iCount > 8)
			{
				metaLog(cExeFile.c_str(), 5);
			}
		}*/

		bool bProgramSystem = false;
		for (int z = 0; z <= cExeFile.size(); z++)
		{
			for (int j = 0; j <= __VOCABLES.size(); j++)
			{
				if (__VOCABLES[j] == cExeFile[j])
				{
					for (int k = 0; k <= __Consonants.size(); k++)
					{
						int m = j - 1;
						if (m >= 0)
						{
							switch (cExeFile[j])
							{
								case ' ':
								case '_':
								{
									sConsonant = cExeFile[j - 1];
									if (__Consonants[k] == sConsonant[0])
									{
										iAcountACP = 0;
										break;
									}
								}
							}
						}
					}
				}
				if (cExeFile[j] == '.' || cExeFile[j] == ' ' || cExeFile[j] == '_')
				{
					bProgramSystem = true;
					break;
				}
			}
			if (bProgramSystem == false)
				iAcountACP++;
			int iTmp = 0;
			string cExeFileTmp;
			if ((iAcountACP >= 4) && (cExeFile.size() >= 10 && cExeFile.size() <= 14))
			{
				while (iTmp <= cExeFile.size())
				{
					if (cExeFile[iTmp] == '.' || cExeFile[iTmp] == ' ' || cExeFile[iTmp] == '_')
						break;
					iTmp++;
					if (iTmp >= 7)
					{
						metaLog(cExeFile.c_str(), 6);
					}
				}
			}
		}

		int specialCount = 0;
		for (const char* special : processspecials)
		{
			char lowercaseTitle[255];
			strncpy(lowercaseTitle, cExeFile.c_str(), sizeof(lowercaseTitle));
			_strlwr(lowercaseTitle);
			const char* substring = lowercaseTitle;
			while ((substring = strstr(substring, special)) != NULL) {
				specialCount++;
				substring++;
			}

			if (specialCount > 3) {
				metaLog(cExeFile.c_str(), 9);
			}
		}

		iAcountACP = 0;
		dwPriorityClass = 0;
		hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pe32.th32ProcessID);

		if (hProcess != NULL)
		{
			dwPriorityClass = GetPriorityClass(hProcess);
			if (!dwPriorityClass)
				TraceError("GetPriorityClass");
			CloseHandle(hProcess);
		}


	} while (Process32Next(hProcessSnap, &pe32));

	CloseHandle(hProcessSnap);
}

void systemx86_64_scan(){
	while (true)
	{
		AntiInjectScanProcess();
		Sleep(20000);
	}
}

void StartProcessChecker(){
	CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(systemx86_64_scan), NULL, 0, 0);
}
