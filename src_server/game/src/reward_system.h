#ifndef METIN2_SERVER_GAME_GREWARDSYSTEM_HPP
#define METIN2_SERVER_GAME_GREWARDSYSTEM_HPP

#include "../../common/tables.h"
#include <nlohmann/json.hpp>
#include <vector>
#include <map>
#include <string>

namespace RewardsData
{
	struct TRewardGlobal {
		BYTE bType;
		DWORD dwSubValue;
		std::vector<std::pair<DWORD, WORD>> mapRewardList;

		TRewardGlobal(BYTE _bType, DWORD _dwSubValue, std::vector<std::pair<DWORD, WORD>> _mapRewardList)
			: bType(_bType), dwSubValue(_dwSubValue), mapRewardList(_mapRewardList) {}

		TRewardGlobal() : bType(0), dwSubValue(0), mapRewardList() {}
	};
	
	struct TRewardSolo {
		BYTE bType;
		DWORD dwSubValue;
		DWORD dwMaxValue;
		BYTE bLevelDifference;
		std::vector<std::pair<DWORD, WORD>> mapRewardList;

		TRewardSolo(BYTE _bType, DWORD _dwSubValue, DWORD _dwMaxValue, BYTE _bLevelDifference, std::vector<std::pair<DWORD, WORD>> _mapRewardList)
			: bType(_bType), dwSubValue(_dwSubValue), dwMaxValue(_dwMaxValue), bLevelDifference(_bLevelDifference), mapRewardList(_mapRewardList) {}

		TRewardSolo() : bType(0), dwSubValue(0), dwMaxValue(0), bLevelDifference(0), mapRewardList() {}
	};
};

class CRewardsSystem : public singleton<CRewardsSystem>
{
	using json = nlohmann::json;

	public:
		CRewardsSystem();
		~CRewardsSystem();

		bool Initialize(const nlohmann::json& json);
		bool LoadServer();
		int8_t GetRewardMissionValue(const std::string& type);

		void	DoReward(LPCHARACTER ch, const BYTE bType, const DWORD dwSubValue, DWORD value, const BYTE levelDifference = 0);
		void	SetGlobalReward(const char* szPlayerName, const char* szFilename, ...);
		bool	GetGlobalReward(std::string& szPlayerName, const char* szFilename, ...);
		void	SendRewardInfo(const BYTE bType, const bool isGlobal, bool isP2P = false, LPCHARACTER ch = NULL);
		
	private:
		std::map<BYTE, RewardsData::TRewardGlobal> m_mapRewardGlobal;
		std::map<BYTE, RewardsData::TRewardSolo> m_mapRewardSolo;
};

#endif
