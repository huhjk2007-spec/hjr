/**
* Title: Attendance Rewards
* Description: Attend the game to collect daily rewards during the ongoing month.
* Author: Owsap
* Date: 2021.12.19 (YMD)
*
* 0x0
*
**/

#include "stdafx.h"

#if defined(__ATTENDANCE_SYSTEM__)
#include "attendance.h"
#include "char.h"
#include "item_manager.h"
#include "questmanager.h"
#include "desc.h"
#include "desc_client.h"
#include "buffer_manager.h"
#include "config.h"

// Pulse time of the event information (packet).
static BYTE s_yRefreshEventInfoPulse = 3;

EVENTINFO(AttendanceEventInfo)
{
	LPDESC m_pkDesc;
	AttendanceEventInfo(LPDESC pkDesc) : m_pkDesc(pkDesc) {}
};

EVENTFUNC(AttendanceEvent)
{
	const AttendanceEventInfo* pkInfo = dynamic_cast<AttendanceEventInfo*>(event->info);

	if (pkInfo == nullptr)
	{
		sys_err("AttendanceEventInfo> <Factor> nullptr");
		return 0;
	}

	const LPDESC pkDesc = pkInfo->m_pkDesc;
	if (pkDesc == nullptr)
		return 0;

	const LPCHARACTER pkChar = pkDesc->GetCharacter();
	if (pkChar == nullptr)
		return 0;

	TAttendanceTable AttendanceTable = {};
	AttendanceTable.dwPID = pkChar->GetPlayerID();
	db_clientdesc->DBPacket(HEADER_GD_ATTENDANCE_LOAD, pkDesc->GetHandle(), &AttendanceTable, sizeof(AttendanceTable));

	return PASSES_PER_SEC(s_yRefreshEventInfoPulse);
}

CAttendance::CAttendance(const LPCHARACTER pkAttender, const TAttendanceTable* pkTable)
	: m_pkAttender(pkAttender), m_AttendanceTable{}
{
	if (m_pkAttender == nullptr)
		return;

	const LPDESC pkAttenderDesc = m_pkAttender->GetDesc();
	if (pkAttenderDesc == nullptr)
		return;

	m_pkAttender->SetOpenAttendance(true);

	Load(pkTable);

	if (m_AttendanceInfoEvent)
		event_cancel(&m_AttendanceInfoEvent);

	m_AttendanceInfoEvent = event_create(AttendanceEvent, new AttendanceEventInfo(pkAttenderDesc), PASSES_PER_SEC(TRUE));
}

CAttendance::~CAttendance()
{
	Close();
}

/* static */ void CAttendance::Open(const LPCHARACTER pkAttender)
{
	if (pkAttender == nullptr)
		return;

	const LPDESC pkAttenderDesc = pkAttender->GetDesc();
	if (pkAttenderDesc == nullptr)
		return;

	if (pkAttender->IsOpenAttendance() || CanAttend() == false)
		return;

	TAttendanceTable AttendanceTable = {};
	AttendanceTable.dwPID = pkAttender->GetPlayerID();
	db_clientdesc->DBPacket(HEADER_GD_ATTENDANCE_LOAD, pkAttenderDesc->GetHandle(), &AttendanceTable, sizeof(AttendanceTable));
}

/* static */ void CAttendance::Create(const LPCHARACTER pkAttender, const TAttendanceTable* pkTable)
{
	if (pkAttender == nullptr)
		return;

	if (pkAttender->GetAttendance())
		return;

	if (pkTable == nullptr)
	{
		sys_err("CAttendance::Create> <Character> (%s %p) <Table> (nullptr)", pkAttender->GetName(), get_pointer(pkAttender));
		return;
	}

	pkAttender->SetAttendance(new CAttendance(pkAttender, pkTable));
}

/* static */ void CAttendance::Process()
{
	if (CanAttend() == false)
		return;

	std::time_t tCurrentTime = std::time(nullptr);

	int iBeginTime, iEndTime;
	GetDuration(&iBeginTime, &iEndTime);

	// NOTE: Reset attendance with new month.
	if (tCurrentTime > iEndTime)
	{
		quest::CQuestManager::instance().RequestSetEventFlag("attendance_begin", tCurrentTime);
		quest::CQuestManager::instance().RequestSetEventFlag("attendance_end", tCurrentTime + ATTENDANCE_DURATION);

		{
			// TODO: Continue to next month.
		}

		db_clientdesc->DBPacket(HEADER_GD_ATTENDANCE_DUMP, 0, nullptr, 0);
	}
}

void CAttendance::Load(const TAttendanceTable* pkTable)
{
	if (CanAttend() == false)
	{
		Close();
		return;
	}

	if (m_pkAttender == nullptr)
	{
		sys_err("CAttendance::Load> <Character> (nullptr)");
		return;
	}

	const LPDESC pkAttenderDesc = m_pkAttender->GetDesc();
	if (pkAttenderDesc == nullptr)
		return;

	if (m_pkAttender->IsOpenAttendance() == false)
		return;

	if (pkTable == nullptr)
	{
		sys_err("CAttendance::Load> <Character> (%s %p) <Table> (nullptr)", m_pkAttender->GetName(), get_pointer(m_pkAttender));
		return;
	}

	if (pkTable->dwPID != m_pkAttender->GetPlayerID())
		return;

	const CAttendanceItemRewardGroup* pkGroup = ITEM_MANAGER::instance().GetAttendanceItemRewardGroup(GetMonth());
	if (!pkGroup)
		return;

	std::memcpy(&m_AttendanceTable, pkTable, sizeof(m_AttendanceTable));

	int iDay = GetDay();
	TEMP_BUFFER TempBuffer;
	for (int iAttendDay = 0; iAttendDay < pkGroup->GetGroupSize(); ++iAttendDay)
	{
		if (iAttendDay >= ATTENDANCE_DAYS)
			break;

		TPacketGCAttendanceRewards AttendanceRewards;
		AttendanceRewards.dwVNum = pkGroup->GetVNum(iAttendDay);
		AttendanceRewards.wCount = pkGroup->GetCount(iAttendDay);
		if (iAttendDay < iDay && m_AttendanceTable.yState[iAttendDay] != REWARD_STATE_COLLECT)
			AttendanceRewards.yState = REWARD_STATE_SKIP;
		else
			AttendanceRewards.yState = m_AttendanceTable.yState[iAttendDay];
		TempBuffer.write(&AttendanceRewards, sizeof(AttendanceRewards));
	}

	TPacketGCAttendance Packet;
	Packet.yHeader = HEADER_GC_ATTENDANCE;
	Packet.wSize = sizeof(Packet) + TempBuffer.size();
	if (TempBuffer.size())
	{
		pkAttenderDesc->BufferedPacket(&Packet, sizeof(Packet));
		pkAttenderDesc->Packet(TempBuffer.read_peek(), TempBuffer.size());
	}
	else
		pkAttenderDesc->Packet(&Packet, sizeof(Packet));
}

void CAttendance::Close()
{
	if (m_pkAttender)
		m_pkAttender->SetOpenAttendance(false);

	std::memset(&m_AttendanceTable, 0, sizeof(m_AttendanceTable));

	if (m_AttendanceInfoEvent)
		event_cancel(&m_AttendanceInfoEvent);
}

void CAttendance::CollectReward()
{
	if (m_pkAttender == nullptr)
	{
		sys_err("CAttendance::Load> <Character> (nullptr)");
		return;
	}

	const LPDESC pkAttenderDesc = m_pkAttender->GetDesc();
	if (pkAttenderDesc == nullptr)
		return;

	if (m_pkAttender->IsOpenAttendance() == false)
		return;

	if (m_AttendanceTable.dwPID != m_pkAttender->GetPlayerID())
		return;

	int iDay = GetDay();
	if (iDay >= ATTENDANCE_DAYS)
		return;

	const CAttendanceItemRewardGroup* pkGroup = ITEM_MANAGER::instance().GetAttendanceItemRewardGroup(GetMonth());
	if (!pkGroup)
		return;

	if (m_AttendanceTable.yState[iDay] > REWARD_STATE_NONE)
	{
		m_pkAttender->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Reward already collected!"));
		return;
	}

	int iEmptyPos = m_pkAttender->GetEmptyInventory(1);
	if (iEmptyPos != -1)
		m_pkAttender->AutoGiveItem(pkGroup->GetVNum(iDay), pkGroup->GetCount(iDay), -1, false);
	else
	{
		// TODO: Send to mall.
		m_pkAttender->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You don't have enough space in your inventory."));
		return;
	}

	m_AttendanceTable.yState[iDay] = REWARD_STATE_COLLECT;

	TAttendanceTable AttendanceTable;
	AttendanceTable.dwPID = m_pkAttender->GetPlayerID();
	std::memcpy(AttendanceTable.yState, m_AttendanceTable.yState, sizeof(AttendanceTable.yState));
	db_clientdesc->DBPacket(HEADER_GD_ATTENDANCE_SAVE, pkAttenderDesc->GetHandle(), &AttendanceTable, sizeof(AttendanceTable));

	Load(&AttendanceTable);
}

/* static */ bool CAttendance::CanAttend()
{
	return quest::CQuestManager::instance().GetEventFlag("attendance") > 0 ? true : false;
}

/* static */ void CAttendance::GetDuration(int* iBeginTime, int* iEndTime)
{
	*iBeginTime = quest::CQuestManager::instance().GetEventFlag("attendance_begin");
	*iEndTime = quest::CQuestManager::instance().GetEventFlag("attendance_end");
}

/* static */ BYTE CAttendance::GetMonth()
{
	return static_cast<BYTE>(quest::CQuestManager::instance().GetEventFlag("attendance_month"));
}

/* static */ BYTE CAttendance::GetDay()
{
	std::time_t tCurrentTime = std::time(nullptr);
	int iBeginTime, iEndTime;
	GetDuration(&iBeginTime, &iEndTime);
	return static_cast<BYTE>(std::difftime(tCurrentTime, iBeginTime) / ATTENDANCE_TIME);
}
#endif
