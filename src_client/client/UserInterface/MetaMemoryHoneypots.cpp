#include "stdafx.h"
#include <Windows.h>
#include <vector>
#include <random>
#include "MetaLog.h"

constexpr DWORD MIN_HONEYPOT_PAGE_SIZE = 4096;  // 4KB
constexpr DWORD MAX_HONEYPOT_PAGE_SIZE = 8192;  // 8KB

constexpr DWORD MIN_NUM_HONEYPOT_PAGES = 5;
constexpr DWORD MAX_NUM_HONEYPOT_PAGES = 20;

std::vector<PBYTE> honeypotPages;

void InitializeHoneypotPages()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<DWORD> pageSizeDist(MIN_HONEYPOT_PAGE_SIZE, MAX_HONEYPOT_PAGE_SIZE);
    std::uniform_int_distribution<DWORD> numPagesDist(MIN_NUM_HONEYPOT_PAGES, MAX_NUM_HONEYPOT_PAGES);

    DWORD numHoneypotPages = numPagesDist(gen);

    for (DWORD i = 0; i < numHoneypotPages; ++i)
    {
        DWORD honeypotPageSize = pageSizeDist(gen);
        PBYTE pPage = static_cast<PBYTE>(VirtualAlloc(nullptr, honeypotPageSize, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
        if (pPage != nullptr)
        {
            DWORD oldProtect;
            VirtualProtect(pPage, honeypotPageSize, PAGE_NOACCESS, &oldProtect);

            honeypotPages.push_back(pPage);
        }
    }
}

bool IsMemoryAccessHoneypot(PVOID pAddress)
{
    for (const auto& honeypotPage : honeypotPages)
    {
        MEMORY_BASIC_INFORMATION memInfo;
        if (VirtualQuery(honeypotPage, &memInfo, sizeof(memInfo)) == sizeof(memInfo))
        {
            if (pAddress >= memInfo.BaseAddress && pAddress < static_cast<PBYTE>(memInfo.BaseAddress) + memInfo.RegionSize)
            {
                return true;
            }
        }
    }

    return false;
}

void MemoryHoneypots()
{
	InitializeHoneypotPages();
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<DWORD> sleepDist(1000, 5000);

	while (true)
	{
		std::uniform_int_distribution<DWORD> addressDist(0, static_cast<DWORD>(UINTPTR_MAX));
		PVOID addressToCheck = reinterpret_cast<PVOID>(addressDist(gen));

		if (IsMemoryAccessHoneypot(addressToCheck))
		{
			metaLog("MemoryHoneypots - Unauthorized memory access detected", 16);
		}

		DWORD sleepDuration = sleepDist(gen);
		Sleep(sleepDuration);
	}
}

void StartMemoryHoneypots()
{
	CreateThread(nullptr, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(MemoryHoneypots), nullptr, 0, nullptr);
}
