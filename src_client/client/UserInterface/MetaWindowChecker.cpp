#include "stdafx.h"
#include <string>
#include <shellapi.h>
#include <windows.h>
#include <process.h>
#include <Tlhelp32.h>
#include <winbase.h>
#include <shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

#include "MetaLog.h"

const char* windownames[] = {
	"mobware", "multi", "bot", "farm", "hack", "lalaker", "cheat",
	"bypass", "m2", "mt2", "damage", "dmg", "fish",
	"inject", "stmod","fpx",
	"tinytask", "macro", "technitium", "global++"
};
int windownumKeywords = sizeof(windownames) / sizeof(windownames[0]);
const char* windowspecials[] = {
	"!", "#", "$", "%", "&", "'", "(", ")",
	"*", "+", ",", "-", ";", "=", "@",
	"[", "]", "^", "`", "{", "}", "~"
};
int windowspecialKeywords = sizeof(windowspecials) / sizeof(windowspecials[0]);

void TxtCheckWindow()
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
			char t[255];
			GetWindowTextA(DebugerFound, t, 225);

			for (const char* name : windownames)
			{
				char lowercaseTitle[255];
				strncpy(lowercaseTitle, t, sizeof(lowercaseTitle));
				_strlwr(lowercaseTitle);
				const char* substring = strstr(lowercaseTitle, name);
				if (substring != NULL) {
					metaLog(t, 1);
					return;
				}

				/*const char* fileName = strrchr(t, '\\');
				if (fileName != NULL) {
					fileName++;
					if (strlen(fileName) > 40) {
						metaLog(fileName, 2);
						return;
					}
				}*/
			}
			
			int specialCount = 0;
			for (const char* special : windowspecials)
			{
				char lowercaseTitle[255];
				strncpy(lowercaseTitle, t, sizeof(lowercaseTitle));
				_strlwr(lowercaseTitle);

				const char* fileName = strrchr(lowercaseTitle, '\\');
				if (fileName != NULL) {
					fileName++;
					const char* substring = fileName;
					while ((substring = strchr(substring, special[0])) != NULL) {
						specialCount++;
						substring++;
					}
				}

				if (specialCount > 3) {
					metaLog(fileName, 3);
				}
			}
		}
	}
}

void WINDOW_STRING()
{
	while (true)
	{
		TxtCheckWindow();
		Sleep(3000);
	}
}

void StartWindowChecker()
{
	CreateThread(NULL, NULL, LPTHREAD_START_ROUTINE(WINDOW_STRING), NULL, 0, 0);
}
