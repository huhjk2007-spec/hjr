#include "stdafx.h"
#include "reward_system.h"
#include "locale_service.h"
#include "char.h"
#include "p2p.h"
#include "../../common/length.h"
#include <fstream>
#include <iostream>
#include <cstdarg>

CRewardsSystem::CRewardsSystem()
{
}

CRewardsSystem::~CRewardsSystem()
{
}

bool CRewardsSystem::LoadServer()
{
	char c_pszFileName[FILE_MAX_LEN];
	snprintf(c_pszFileName, sizeof(c_pszFileName), "%s/rewards.json", LocaleService_GetBasePath().c_str());
	std::ifstream file(c_pszFileName);
	if (!file.is_open())
		return false;

	nlohmann::json json;
	file >> json;
	file.close();

	return Initialize(json);
}

bool CRewardsSystem::Initialize(const nlohmann::json& json)
{
	try
	{
		// Clear existing data
		m_mapRewardGlobal.clear();
		m_mapRewardSolo.clear();

		// Load Global Rewards
		for (const auto& item : json["global_rewards"])
		{
			BYTE dwID = item["id"];
			BYTE bType = GetRewardMissionValue(item["type"].get<std::string>());
			DWORD dwSubValue = item["sub_value"];
			std::vector<std::pair<DWORD, WORD>> mapRewardList;

			for (const auto& reward : item["rewards"])
			{
				DWORD dwKey = reward[0];
				WORD wValue = reward[1];
				mapRewardList.emplace_back(dwKey, wValue);
			}

			m_mapRewardGlobal[dwID] = RewardsData::TRewardGlobal(bType, dwSubValue, mapRewardList);
		}

		// Load Solo Rewards
		for (const auto& item : json["solo_rewards"])
		{
			BYTE dwID = item["id"];
			BYTE bType = GetRewardMissionValue(item["type"].get<std::string>());
			DWORD dwSubValue = item["sub_value"];
			DWORD dwMaxValue = item["count"];
			BYTE bLevelDifference = item["level_difference"];
			std::vector<std::pair<DWORD, WORD>> mapRewardList;

			for (const auto& reward : item["rewards"])
			{
				DWORD dwKey = reward[0];
				WORD wValue = reward[1];
				mapRewardList.emplace_back(dwKey, wValue);
			}

			m_mapRewardSolo[dwID] = RewardsData::TRewardSolo(bType, dwSubValue, dwMaxValue, bLevelDifference, mapRewardList);
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << "Failed to initialize rewards system: " << e.what() << std::endl;
		return false;
	}

	return true;
}

int8_t CRewardsSystem::GetRewardMissionValue(const std::string& type)
{
	const std::map<std::string, uint8_t> challengeMap = {
		{	"LEVEL",					REWARD_MISSION_LEVEL_UP					},
		{	"SKILL_UPGRADE",			REWARD_MISSION_SKILL_UPGRADE			},
		{	"MONSTER",					REWARD_MISSION_KILL_MONSTER				},
		{	"STONE",					REWARD_MISSION_KILL_STONE				},
		{	"BOSS",						REWARD_MISSION_KILL_BOSS				},
		{	"AVERAGE",					REWARD_MISSION_AVERAGE_BONUS			},
		{	"FIRST_ITEM",				REWARD_MISSION_FIRST_ITEM				},
		{	"BIOLOG",					REWARD_MISSION_BIOLOG					},
		{	"PASSIVE_SKILL_COMPLETE",	REWARD_MISSION_PASSIVE_SKILL_COMPLETE	},
		{	"DUNGEON",					REWARD_MISSION_DUNGEON					},
		{	"USE_ITEM",					REWARD_MISSION_USE_ITEM					},
		{	"SELL",						REWARD_MISSION_SELL_ITEM				},
		{	"BUY",						REWARD_MISSION_BUY_ITEM					},
		{	"PLAY_TIME",				REWARD_MISSION_PLAYTIME					},
		{	"COMPLETE_SKILL",			REWARD_MISSION_COMPLETE_SKILL			},
	};

	auto it = challengeMap.find(type);
	if (it != challengeMap.end())
		return it->second;
	return -1;
}

bool CRewardsSystem::GetGlobalReward(std::string& szPlayerName, const char* szFilename, ...)
{
	szPlayerName = "";
	char newFileName[254];
	va_list args;
	va_start(args, szFilename);
	vsnprintf(newFileName, sizeof(newFileName), szFilename, args);
	va_end(args);
	FILE* fp;
	if ((fp = fopen(newFileName, "r")) != NULL)
	{
		char one_line[256];
		while (fgets(one_line, 256, fp))
			break;
		if (strlen(one_line))
			szPlayerName = one_line;
		fclose(fp);
	}
	bool result = szPlayerName.length() ? true : false;
	return result;
}

void CRewardsSystem::SetGlobalReward(const char* szPlayerName, const char* szFilename, ...)
{
	char newFileName[254];
	va_list args;
	va_start(args, szFilename);
	vsnprintf(newFileName, sizeof(newFileName), szFilename, args);
	va_end(args);
	FILE* fp;
	if ((fp = fopen(newFileName, "w+")) != NULL)
	{
		fprintf(fp, "%s", szPlayerName);
		fclose(fp);
	}
}

void CRewardsSystem::SendRewardInfo(const BYTE bType, const bool isGlobal, bool isP2P, LPCHARACTER ch)
{
	std::string szCommand("");
	bool clean = true;

	if (ch != NULL && bType == 255)
		ch->SetProtectTime("reward_opened", 1);

	if (isGlobal)
	{
		if (isP2P)
		{
			TPacketGGRewardInfo p;
			p.bHeader = HEADER_GG_REWARD_INFO;
			p.bType = bType;
			P2P_MANAGER::Instance().Send(&p, sizeof(TPacketGGRewardInfo));
		}

		if (bType == 255)
		{
			clean = true;

			for (auto it = m_mapRewardGlobal.begin(); it != m_mapRewardGlobal.end(); ++it)
			{
				std::string szPlayerName("");
				if (GetGlobalReward(szPlayerName, "reward_global/%u", it->first))
				{
					szCommand += std::to_string(it->first);
					szCommand += "?";
					szCommand += szPlayerName.c_str();
					szCommand += "#";
				}
			}
		}
		else
		{
			if (ch && ch->GetProtectTime("reward_opened") == 0)
				return;

			clean = false;
			
			auto it = m_mapRewardGlobal.find(bType);
			if (it != m_mapRewardGlobal.end())
			{
				std::string szPlayerName("");
				if (GetGlobalReward(szPlayerName, "reward_global/%u", it->first))
				{
					szCommand += std::to_string(it->first);
					szCommand += "?";
					szCommand += szPlayerName.c_str();
					szCommand += "#";
				}
			}
		}
	}
	else
	{
		if (!ch)
			return;

		if (bType == 255)
		{
			clean = true;

			for (auto it = m_mapRewardSolo.begin(); it != m_mapRewardSolo.end(); ++it)
			{
				szCommand += std::to_string(it->first);
				szCommand += "?";
				szCommand += std::to_string(ch->GetRewardData(it->first));
				szCommand += "#";
			}
		}
		else
		{
			if (ch->GetProtectTime("reward_opened") == 0)
				return;

			clean = false;

			auto it = m_mapRewardSolo.find(bType);
			if (it != m_mapRewardSolo.end())
			{
				szCommand += std::to_string(it->first);
				szCommand += "?";
				szCommand += std::to_string(ch->GetRewardData(it->first));
				szCommand += "#";
			}
		}
	}

	if (!szCommand.length())
		szCommand = "empty";

	if (ch)
	{
		ch->ChatPacket(CHAT_TYPE_COMMAND, "RewardData %d %d %s", isGlobal, clean, szCommand.c_str());
	}
	else
	{
		const auto& c_ref_set = DESC_MANAGER::instance().GetClientSet();
		if (c_ref_set.size())
		{
			for (auto it = c_ref_set.begin(); it != c_ref_set.end(); ++it)
			{
				auto desc = *it;
				if (desc)
				{
					LPCHARACTER tch = desc->GetCharacter();
					if (tch && tch->GetProtectTime("reward_opened") == 1)
						tch->ChatPacket(CHAT_TYPE_COMMAND, "RewardData %d %d %s", isGlobal, clean, szCommand.c_str());
				}
			}
		}
	}
}

bool level_check_difference(int iLevel, int yLevel, int iDifLev)
{
	return ((iLevel - iDifLev <= yLevel) && (iLevel + iDifLev >= yLevel));
}

void CRewardsSystem::DoReward(LPCHARACTER ch, const BYTE bType, const DWORD dwSubValue, DWORD value, const BYTE levelDifference)
{
	if (!ch)
		return;

	for (auto it = m_mapRewardGlobal.begin(); it != m_mapRewardGlobal.end(); ++it)
	{
		const auto& missionData = it->second;
		if (missionData.bType == bType)
		{
			if (missionData.dwSubValue != 0 && missionData.dwSubValue != dwSubValue)
				continue;
			std::string szPlayerName;
			if (!GetGlobalReward(szPlayerName, "reward_global/%u", it->first))
			{
				SetGlobalReward(ch->GetName(), "reward_global/%u", it->first);
				SendRewardInfo(it->first, true, true);

				//reward_part
				for (const auto& reward : missionData.mapRewardList)
					ch->AutoGiveItem(reward.first, reward.second);
			}
		}
	}

	for (auto it = m_mapRewardSolo.begin(); it != m_mapRewardSolo.end(); ++it)
	{
		const auto& missionData = it->second;
		if (missionData.bType == bType)
		{
			if (missionData.dwSubValue != 0 && missionData.dwSubValue != dwSubValue)
				continue;
			else if (missionData.bLevelDifference != 0 && !level_check_difference(ch->GetLevel(), levelDifference, missionData.bLevelDifference))
				continue;
			DWORD currentVal = ch->GetRewardData(it->first);
			if (currentVal >= missionData.dwMaxValue)
				continue;
			currentVal += value;
			if (currentVal > missionData.dwMaxValue)
				currentVal = missionData.dwMaxValue;
			ch->SetRewardData(it->first, currentVal);
			SendRewardInfo(it->first, false, false, ch);

			//reward_part
			if (currentVal == missionData.dwMaxValue)
			{
				for (const auto& reward : missionData.mapRewardList)
					ch->AutoGiveItem(reward.first, reward.second);
			}
		}
	}
}
