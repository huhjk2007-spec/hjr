#pragma once
#include "StdAfx.h"

#ifdef ENABLE_BIOLOG_SYSTEM
#include "Packet.h"

class CPythonBiologManager : public CSingleton<CPythonBiologManager>
{
public:
	CPythonBiologManager();
	~CPythonBiologManager();

	void Initialize();

	// biolog info
	void _LoadBiologInformation(const TPacketGCBiologManagerInfo* pBiologInfo);

	// getters
	BYTE Biolog_GetCurrentLevel() const noexcept { return m_BiologInfo.bRequiredLevel; };
	DWORD Biolog_GetCurrentItem() const noexcept { return m_BiologInfo.iRequiredItem; };
	WORD Biolog_GetCurrentGivenItems() const noexcept { return m_BiologInfo.wGivenItems; };
	WORD Biolog_GetCurrentRequiredCount() const noexcept { return m_BiologInfo.wRequiredItemCount; };
	time_t Biolog_GetCurrentGlobalCooldown() const noexcept { return m_BiologInfo.iGlobalCooldown; };
	time_t Biolog_GetCurrentCooldown() const noexcept { return m_BiologInfo.iCooldown; };
	bool Biolog_GetCurrentCooldownReminder() const noexcept { return m_BiologInfo.iCooldownReminder; }
	WORD Biolog_GetCurrentRewardType(int index) const noexcept { return m_BiologInfo.bApplyType[index]; }; //@fixme436
	long Biolog_GetCurrentRewardValue(int index) const noexcept { return m_BiologInfo.lApplyValue[index]; }
	DWORD Biolog_GetCurrentRewardItem() const noexcept { return m_BiologInfo.dwRewardItem; }
	WORD Biolog_GetCurrentRewardItemCount() const noexcept { return m_BiologInfo.wRewardItemCount; }
	bool Biolog_HasSubMission() const noexcept { return m_BiologInfo.bSubMission; }
	DWORD Biolog_GetNpcVnum() const noexcept { return m_BiologInfo.dwNpcVnum; }
	DWORD Biolog_GetCurrentSubItem() const noexcept { return m_BiologInfo.dwRequiredSubItem; };

private:
	TPacketGCBiologManagerInfo m_BiologInfo;
};

extern void initBiologManager() noexcept;
#endif
