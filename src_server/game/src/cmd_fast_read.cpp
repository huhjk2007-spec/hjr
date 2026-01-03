#include "stdafx.h"
#include "utils.h"
#include "char.h"
#include "config.h"
#include "locale_service.h"
#include "cmd.h"
#include "item_manager.h"

#ifdef ENABLE_FAST_READING_SYSTEM
struct TReadEventInfo : public event_info_data
{
	LPCHARACTER ch;
	unsigned char skill, max;
	DWORD item;
	

	TReadEventInfo()
		: ch(nullptr)
		, skill(0)
		, max(0)
		, item(0)
		
	{
	}
};

EVENTFUNC(read_event)
{
	const TReadEventInfo* const info = static_cast<const TReadEventInfo*>(event->info);
	if (!info)
	{
		sys_err("read_event> Null pointer");
		return 0;
	}

	const LPCHARACTER& ch = info->ch;
	if (!ch || !ch->GetDesc())
	{
		event_cancel(&ch->AutoReadTimer);
		return 0;
	}

	unsigned char skill = info->skill;
	const unsigned char MAX_SKILL_LEVEL = info->max;
	
	const DWORD REQUIRED_ITEM_ID = info->item;
	const DWORD FOUCAULT_ITEM_ID = 71001;
	const DWORD CONSUMABLE_ITEM_ID = 71094;
	
	unsigned char FAIL_RATE = 80;

	const DWORD dwBookCount = ch->CountSpecifyItem(REQUIRED_ITEM_ID);
	const DWORD dwFoucCount = ch->CountSpecifyItem(FOUCAULT_ITEM_ID);
	const DWORD dwConsCount = ch->CountSpecifyItem(CONSUMABLE_ITEM_ID);

	if (dwFoucCount == 0)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("820"));
		event_cancel(&ch->AutoReadTimer);
		return 0;
	}
	
#ifdef ENABLE_CHECK_WINDOWS
	if (ch->IsOpenWindow())
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("742"));
		event_cancel(&ch->AutoReadTimer);
		return 0;
	}
#endif
	if (dwBookCount == 0)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("820"));
		event_cancel(&ch->AutoReadTimer);
		return 0;
	}

	if (ch->GetSkillLevel(skill) >= MAX_SKILL_LEVEL)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("821"));
		event_cancel(&ch->AutoReadTimer);
		return 0;
	}

	ch->RemoveSpecifyItem(REQUIRED_ITEM_ID, 1);
	ch->RemoveSpecifyItem(FOUCAULT_ITEM_ID, 1);
	if (dwConsCount > 0)
	{
		FAIL_RATE = 60;
		ch->RemoveSpecifyItem(CONSUMABLE_ITEM_ID, 1);
	}
	
	if (number(1, 100) > FAIL_RATE)
	{
		ch->SetSkillLevel(skill, ch->GetSkillLevel(skill)+1);
		ch->ComputePoints();
		ch->SkillLevelPacket();
		ch->ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("383"));
		ch->ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("347"));
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("330"));
	}
	else
	{
		ch->ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("594"));
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("459"));
	}

	return PASSES_PER_SEC(0.3);
}

ACMD(do_main_read)
{
	char arg1[256], arg2[256];
	two_arguments(argument, arg1, sizeof(arg1), arg2, sizeof(arg2));

	if (!*arg1 || !*arg2)
	{
		return;
	}

	unsigned char dwType = 0, dwVnum = 0, FAIL_RATE = 80, MAX_SKILL_LEVEL = 40;
	str_to_number(dwType, arg1);
	str_to_number(dwVnum, arg2);

	DWORD FOUCAULT_ITEM_ID = 71001, CONSUMABLE_ITEM_ID = 71094, REQUIRED_ITEM_ID = 50513;
	
	int skillGrade = ch->GetSkillMasterType(dwVnum);
	
	switch(skillGrade)
	{
		case 1: // Master
		{
			MAX_SKILL_LEVEL -= 10;
			REQUIRED_ITEM_ID = 50400 + dwVnum;
			
			if (REQUIRED_ITEM_ID < 50401 || REQUIRED_ITEM_ID > 50511)
			{
				ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("822"));
				return;
			}
			
			TItemTable * p = ITEM_MANAGER::instance().GetTable(50400 + dwVnum);
			if (!p)
			{
				ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("822"));
				return;
			}
			break;
		}
		case 2: // Grand Master
		{
			break; // Pass
		}
		default: // Others
			return; // Go TF Back
	}

	DWORD dwItemCount = ch->CountSpecifyItem(REQUIRED_ITEM_ID);
	DWORD dwFoucCount = ch->CountSpecifyItem(FOUCAULT_ITEM_ID);
	DWORD dwConsCount = ch->CountSpecifyItem(CONSUMABLE_ITEM_ID);
	
#ifdef ENABLE_CHECK_WINDOWS
	if (ch->IsOpenWindow() == true)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("742"));
		return;
	}
#endif
#ifdef ENABLE_NEW_CMD_WAIT
	const DWORD dwCurrentTime = get_dword_time(), dwLimitTime = ch->m_dwLastUseCmd + 1000;
	if (dwCurrentTime < dwLimitTime) {
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT( "888 :%u"), MAX(1, (dwLimitTime - dwCurrentTime) / 1000));
		return;
	}
	ch->m_dwLastUseCmd = get_dword_time();
#endif
	if (dwType == 0)
	{
		if (ch->AutoReadTimer)
		{
			event_cancel(&ch->AutoReadTimer);
			ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("825"));
		}
		return;
	}

	if (ch->GetSkillLevel(dwVnum) >= MAX_SKILL_LEVEL)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("821"));
		return;
	}
	
	if (ch->AutoReadTimer)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("823"));
		return;
	}
	
	if (dwItemCount <= 0 || dwFoucCount <= 0)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("820"));
		return;
	}

	if (dwType == 1)
	{
		if (dwConsCount > 0)
		{
			FAIL_RATE = 60;
			ch->RemoveSpecifyItem(CONSUMABLE_ITEM_ID, 1);
		}
		
		ch->RemoveSpecifyItem(FOUCAULT_ITEM_ID, 1);
		ch->RemoveSpecifyItem(REQUIRED_ITEM_ID, 1);
		
	
		if (number(1, 100) > FAIL_RATE)
		{
			ch->SetSkillLevel(dwVnum, ch->GetSkillLevel(dwVnum)+1);
			ch->ComputePoints();
			ch->SkillLevelPacket();
			ch->ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("383"));
			ch->ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("347"));
			ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("330"));
		}
		else
		{
			ch->ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("594"));
			ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("459"));
		}
	}
	else if (dwType == 2)
	{

		TReadEventInfo* info = AllocEventInfo<TReadEventInfo>();
		info->ch = ch;
		info->skill = dwVnum;
		info->max = MAX_SKILL_LEVEL;
		info->item = REQUIRED_ITEM_ID;
		ch->AutoReadTimer = event_create(read_event, info, 1);
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("824"));
	}
}


ACMD(do_support_read)
{
	char arg1[256], arg2[256];
	two_arguments(argument, arg1, sizeof(arg1), arg2, sizeof(arg2));

	if (!*arg1 || !*arg2)
	{
		return;
	}

	unsigned char dwType = 0, dwVnum = 0, FAIL_RATE = 80, MAX_SKILL_LEVEL = 40;
	str_to_number(dwType, arg1);
	str_to_number(dwVnum, arg2);

	DWORD FOUCAULT_ITEM_ID = 71001, CONSUMABLE_ITEM_ID = 71094, REQUIRED_ITEM_ID = 0;
	
	int skillGrade = ch->GetSkillMasterType(dwVnum);
	int skillIndexes[] = {121, 143, 0, 0, 0, 0};
	int numSkillIndexes = sizeof(skillIndexes) / sizeof(skillIndexes[0]);

	switch(skillGrade)
	{
		case 0:
			{
				MAX_SKILL_LEVEL -= 20;
				for (int i = 0; i < numSkillIndexes; i++)
				{
					if (dwVnum == skillIndexes[i])
					{
						REQUIRED_ITEM_ID = 50570 + i;
						break;
					}
				}
				break;
			}
		case 1:
			{
				MAX_SKILL_LEVEL -= 10;
				for (int i = 0; i < numSkillIndexes; i++)
				{
					if (dwVnum == skillIndexes[i])
					{
						REQUIRED_ITEM_ID = 50580 + i;
						break;
					}
				}
				break;
			}
		case 2:
			{
				for (int i = 0; i < numSkillIndexes; i++)
				{
					if (dwVnum == skillIndexes[i])
					{
						REQUIRED_ITEM_ID = 50590 + i;
						break;
					}
				}
				break;
			}
		default:
			return;
	}

	DWORD dwItemCount = ch->CountSpecifyItem(REQUIRED_ITEM_ID);
	DWORD dwFoucCount = ch->CountSpecifyItem(FOUCAULT_ITEM_ID);
	DWORD dwConsCount = ch->CountSpecifyItem(CONSUMABLE_ITEM_ID);

#ifdef ENABLE_CHECK_WINDOWS
	if (ch->IsOpenWindow() == true)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("742"));
		return;
	}
#endif
#ifdef ENABLE_NEW_CMD_WAIT
	const DWORD dwCurrentTime = get_dword_time(), dwLimitTime = ch->m_dwLastUseCmd + 1000;
	if (dwCurrentTime < dwLimitTime) {
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT( "888 :%u"), MAX(1, (dwLimitTime - dwCurrentTime) / 1000));
		return;
	}
	ch->m_dwLastUseCmd = get_dword_time();
#endif
	if (dwType == 0)
	{
		if (ch->AutoReadTimer)
		{
			event_cancel(&ch->AutoReadTimer);
			ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("825"));
		}
		return;
	}

	if (ch->GetSkillLevel(dwVnum) >= MAX_SKILL_LEVEL)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("821"));
		return;
	}
	
	if (ch->AutoReadTimer)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("823"));
		return;
	}
	
	if (dwItemCount <= 0 || dwFoucCount <= 0)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("820"));
		return;
	}

	if (dwType == 1)
	{
		
		if (dwConsCount > 0)
		{
			FAIL_RATE = 60;
			ch->RemoveSpecifyItem(CONSUMABLE_ITEM_ID, 1);
		}
		
		ch->RemoveSpecifyItem(FOUCAULT_ITEM_ID, 1);
		ch->RemoveSpecifyItem(REQUIRED_ITEM_ID, 1);
		
	
		if (number(1, 100) > FAIL_RATE)
		{
			ch->SetSkillLevel(dwVnum, ch->GetSkillLevel(dwVnum)+1);
			ch->ComputePoints();
			ch->SkillLevelPacket();
			ch->ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("383"));
			ch->ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("347"));
			ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("330"));
		}
		else
		{
			ch->ChatPacket(CHAT_TYPE_TALKING, LC_TEXT("594"));
			ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("459"));
		}
	}
	else if (dwType == 2)
	{

		TReadEventInfo* info = AllocEventInfo<TReadEventInfo>();
		info->ch = ch;
		info->skill = dwVnum;
		info->max = MAX_SKILL_LEVEL;
		info->item = REQUIRED_ITEM_ID;
		ch->AutoReadTimer = event_create(read_event, info, 1);
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("824"));
	}
}
#endif
