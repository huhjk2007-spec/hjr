/**
* Title: Attendance Rewards
* Description: Attend the game to collect daily rewards during the ongoing month.
* Author: Owsap
* Date: 2021.12.19 (YMD)
*
* 0x0
*
**/

#pragma once

#if !defined(__INC_ATTENDANCE_SYSTEM_H__) && defined(__ATTENDANCE_SYSTEM__)
#define __INC_ATTENDANCE_SYSTEM_H__

#include "../../common/length.h"
#include "../../common/tables.h"

class CAttendance
{
public:
	enum ERewardState
	{
		REWARD_STATE_NONE,
		REWARD_STATE_COLLECT,
		REWARD_STATE_SKIP
	};

	CAttendance(const LPCHARACTER pkAttender, const TAttendanceTable* pkTable);
	~CAttendance();

	static void Open(const LPCHARACTER pkAttender);
	static void Create(const LPCHARACTER pkAttender, const TAttendanceTable* pkTable);
	static void Process();

	void Load(const TAttendanceTable* pkTable);
	void Close();
	void CollectReward();

	static bool CanAttend();
	static void GetDuration(int* iBeginTime, int* iEndTime);
	static BYTE GetMonth();
	static BYTE GetDay();

private:
	LPCHARACTER m_pkAttender;
	TAttendanceTable m_AttendanceTable;
	LPEVENT m_AttendanceInfoEvent;
};
#endif
