#include <boost/algorithm/string.hpp>
#include "stdafx.h"

#ifdef ENABLE_PLAYER_RANK
#include "constants.h"
#include "item.h"
#include "item_manager.h"
#include "unique_item.h"
#include "packet.h"
#include "desc.h"
#include "char.h"
#include "p2p.h"
#include "config.h"
#include "RankPlayer.h"
#include "db.h"
#include "desc_client.h"
#include "desc_manager.h"
#include "char_manager.h"

RankPlayer::RankPlayer()
{
}

RankPlayer::~RankPlayer()
{
	// clear map while closing server
	m_info_player.clear();
}

void RankPlayer::Initialize() // Initalize (start server load)
{
	if (g_bAuthServer)
		return;

	m_info_player.clear();
	
	// Syntax :: rank|name_table|where_table|select_tables|order_by_tables
	LoadPlayerValue(RANK_BY_LEVEL, "player", "id >= 0", "id|level", "level");
	LoadPlayerValue(RANK_BY_YANG, "player", "id >= 0", "id|gold", "gold");
	LoadPlayerValue(RANK_BY_STONE, "quest", "szName='rankplayer' AND szState='stone'", "dwPID|lValue", "lValue");;
	LoadPlayerValue(RANK_BY_BOSS, "quest", "szName='rankplayer' AND szState='boss'", "dwPID|lValue", "lValue");
	LoadPlayerValue(RANK_BY_MONSTER, "quest", "szName='rankplayer' AND szState='monster'", "dwPID|lValue", "lValue");
	LoadPlayerValue(RANK_BY_KILL_PLAYER, "quest", "szName='rankplayer' AND szState='kill_player'", "dwPID|lValue", "lValue");

	LoadPlayerValue(RANK_BY_MINIGANE_OKEYCARD, "quest", "szName='rankplayer' AND szState='okeycard'", "dwPID|lValue", "lValue");
	LoadPlayerValue(RANK_BY_MINIGANE_CATCHKING, "quest", "szName='rankplayer' AND szState='catchking'", "dwPID|lValue", "lValue");
	LoadPlayerValue(RANK_BY_MINIGANE_BNW, "quest", "szName='rankplayer' AND szState='bnw'", "dwPID|lValue", "lValue");
	LoadPlayerValue(RANK_BY_COINS, "account.account a JOIN ( SELECT account_id, MAX(playtime) AS max_playtime FROM player.player GROUP BY account_id) max_playtime_per_account ON a.id = max_playtime_per_account.account_id JOIN player.player p ON p.account_id = max_playtime_per_account.account_id AND p.playtime = max_playtime_per_account.max_playtime", "p.playtime>=0", "p.id|a.coins", "a.coins");
}

void RankPlayer::LoadPlayerValue(int iMode, const char* szNameTable, const char* szWhereExcept, const char* szSelect, const char* szNameColumn)
{
	std::vector<std::string> stArgs;
	boost::split(stArgs, szSelect, boost::is_any_of("|"));

	std::string query;
	query.reserve(QUERY_MAX_LEN);
	query += "SELECT " + stArgs[0];

	for (int i = 1; i < stArgs.size(); ++i)
		query += ", " + stArgs[i];

	query += " FROM " + std::string(szNameTable) + " WHERE " + std::string(szWhereExcept) + " ORDER BY " + std::string(szNameColumn) + " DESC LIMIT " + std::to_string(MAX_LIMIT_GET_RANK_PLAYER);

	sys_err("Query: %s", query.c_str());

	// auto_ptr vs unique_ptr
	auto pMsg(DBManager::instance().DirectQuery(query.c_str()));

	// sys_err("%s", query.c_str());

	if (pMsg->Get()->uiNumRows == 0)
		return;

	MYSQL_ROW row = NULL;
	while ((row = mysql_fetch_row(pMsg->Get()->pSQLResult)))
	{
		DWORD dwPid, dwValue = 0;
		str_to_number(dwPid, row[0]);
		
		long long lYang = 0;

		switch(iMode)
		{
			case RANK_BY_LEVEL:
				str_to_number(dwValue, row[1]);
				m_info_player[dwPid].bLevel = dwValue;
				break;
				
			case RANK_BY_YANG:
				str_to_number(lYang, row[1]);
				m_info_player[dwPid].lYang = lYang;
				break;
				
			case RANK_BY_STONE:
				str_to_number(dwValue, row[1]);
				m_info_player[dwPid].dwStone = dwValue;
				break;
			
			case RANK_BY_BOSS:
				str_to_number(dwValue, row[1]);
				m_info_player[dwPid].dwBoss = dwValue;
				break;
				
			case RANK_BY_MONSTER:
				str_to_number(dwValue, row[1]);
				m_info_player[dwPid].dwMonster = dwValue;
				break;

			case RANK_BY_KILL_PLAYER:
				str_to_number(dwValue, row[1]);
				m_info_player[dwPid].dwKillPlayer = dwValue;
				break;
				
			case RANK_BY_MINIGANE_OKEYCARD:
				str_to_number(dwValue, row[1]);
				m_info_player[dwPid].dwOkeyCardSoccer = dwValue;
				break;
				
			case RANK_BY_MINIGANE_CATCHKING:
				str_to_number(dwValue, row[1]);
				m_info_player[dwPid].dwCatchKingSoccer = dwValue;
				break;
				
			case RANK_BY_MINIGANE_BNW:
				str_to_number(dwValue, row[1]);
				m_info_player[dwPid].dwBNWSoccer = dwValue;
				break;
			case RANK_BY_COINS:
				str_to_number(dwValue, row[1]);
				m_info_player[dwPid].dwCoins = dwValue;
				break;
		}
		
		// Try Load Info About Player
		LoadInfoPlayer(dwPid);
	}
}

void RankPlayer::LoadInfoPlayer(DWORD dwPID)
{
	auto it = m_info_player.find(dwPID);
	if (it != m_info_player.end())
	{
		if (it->second.bLoaded == true)
			return;
	}
	auto pMsg(DBManager::instance().DirectQuery("SELECT name, account_id FROM player WHERE id = %d", dwPID));
	
	if (pMsg->Get()->uiNumRows == 0)
		return;

	MYSQL_ROW row = NULL;
	while ((row = mysql_fetch_row(pMsg->Get()->pSQLResult)))
	{
		char szName[67];
		DWORD dwAcc = 0;
	
		strlcpy(szName, row[0], sizeof(szName));
		str_to_number(dwAcc, row[1]);
		
		// Get Empire
		int iEmpire = GetEmpire(dwAcc);
		
		if (iEmpire == -1) // account id not found, continue loop
			continue;

		strlcpy(m_info_player[dwPID].szName, szName, sizeof(m_info_player[dwPID].szName));
		m_info_player[dwPID].bEmpire = iEmpire;
		m_info_player[dwPID].bLoaded = true;
	}		
}

int RankPlayer::GetEmpire(DWORD dwAcc) const
{
	auto pMsgEmpire(DBManager::instance().DirectQuery("SELECT empire FROM account.account WHERE id = %u", dwAcc));
	
	if (pMsgEmpire->Get()->uiNumRows == 0)
		return -1;
	
	MYSQL_ROW row = NULL;
	int iEmpire = 0;
	while ((row = mysql_fetch_row(pMsgEmpire->Get()->pSQLResult)))
	{
		str_to_number(iEmpire, row[0]);
	}
	
	return iEmpire;
}

void RankPlayer::ReceiveP2P(int iMode, DWORD dwPid, const char* szName, BYTE bEmpire, long long lValue)
{
	switch(iMode)
	{
		case RANK_BY_LEVEL:
			m_info_player[dwPid].bLevel = lValue;
			break;
		case RANK_BY_YANG:
			m_info_player[dwPid].lYang = lValue;
			break;
		case RANK_BY_STONE:
			m_info_player[dwPid].dwStone = m_info_player[dwPid].dwStone + lValue;
			break;
		case RANK_BY_BOSS:
			m_info_player[dwPid].dwBoss = m_info_player[dwPid].dwBoss + lValue;
			break;
		case RANK_BY_MONSTER:
			m_info_player[dwPid].dwMonster = m_info_player[dwPid].dwMonster + lValue;
			break;

		case RANK_BY_KILL_PLAYER:
			m_info_player[dwPid].dwKillPlayer = m_info_player[dwPid].dwKillPlayer + lValue;
			break;
			
		case RANK_BY_MINIGANE_OKEYCARD:
			m_info_player[dwPid].dwOkeyCardSoccer = m_info_player[dwPid].dwOkeyCardSoccer + lValue;
			break;
			
		case RANK_BY_MINIGANE_CATCHKING:
			m_info_player[dwPid].dwCatchKingSoccer = m_info_player[dwPid].dwCatchKingSoccer + lValue;
			break;
			
		case RANK_BY_MINIGANE_BNW:
			m_info_player[dwPid].dwBNWSoccer = m_info_player[dwPid].dwBNWSoccer + lValue;
			break;
		case RANK_BY_COINS:
			m_info_player[dwPid].dwCoins = m_info_player[dwPid].dwCoins + lValue;
			break;
	}
	
	strlcpy(m_info_player[dwPid].szName, szName, sizeof(m_info_player[dwPid].szName));
	m_info_player[dwPid].bEmpire = bEmpire;
}

void RankPlayer::SendInfoPlayer(LPCHARACTER ch, int iMode, long long lValue)
{
	if (!ch)
		return;
	
	ReceiveP2P(iMode, ch->GetPlayerID(), ch->GetName(), ch->GetEmpire(), lValue);
	
	TPacketGGPlayerRank p2;

	p2.bHeader = HEADER_GG_PLAYER_RANK;
	strlcpy(p2.szName, ch->GetName(), sizeof(p2.szName));
	p2.bEmpire = ch->GetEmpire();
	p2.dwPid = ch->GetPlayerID();
	p2.lValue = lValue;
	p2.iMode = iMode;

	P2P_MANAGER::instance().Send(&p2, sizeof(TPacketGGPlayerRank));
}

#include <boost/unordered_map.hpp>

bool CompareRankPlayerByLevel(SInfoPlayer i, SInfoPlayer j) { return i.bLevel > j.bLevel;}
bool CompareRankPlayerByYang(SInfoPlayer i, SInfoPlayer j) { return i.lYang > j.lYang; }
bool CompareRankPlayerByStone(SInfoPlayer i, SInfoPlayer j) { return i.dwStone > j.dwStone; }
bool CompareRankPlayerByBoss(SInfoPlayer i, SInfoPlayer j) { return i.dwBoss > j.dwBoss; }
bool CompareRankPlayerByMonster(SInfoPlayer i, SInfoPlayer j) { return i.dwMonster > j.dwMonster; }
bool CompareRankPlayerByKillPlayer(SInfoPlayer i, SInfoPlayer j) { return i.dwKillPlayer > j.dwKillPlayer; }

bool CompareRankPlayerByOkeyCard(SInfoPlayer i, SInfoPlayer j) { return i.dwOkeyCardSoccer > j.dwOkeyCardSoccer; }
bool CompareRankPlayerByCatchKing(SInfoPlayer i, SInfoPlayer j) { return i.dwCatchKingSoccer > j.dwCatchKingSoccer; }
bool CompareRankPlayerByBNW(SInfoPlayer i, SInfoPlayer j) { return i.dwBNWSoccer > j.dwBNWSoccer; }
bool CompareRankPlayerByCoins(SInfoPlayer i, SInfoPlayer j) { return i.dwCoins > j.dwCoins; }
int64_t getValue(const SInfoPlayer& player, int index) {
	switch (index) {
		case 0: return player.bLevel;
		case 1: return player.lYang;
		case 2: return player.dwCoins;
		case 3: return player.dwStone;
		case 4: return player.dwBoss;
		case 5: return player.dwMonster;
		case 6: return player.dwKillPlayer;
		case 7: return player.dwOkeyCardSoccer;
		case 8: return player.dwCatchKingSoccer;
		case 9: return player.dwBNWSoccer;
		default: return 0;
	}
}

void RankPlayer::RequestInfoRank(LPCHARACTER ch, int iMode) {
	if (!ch || !ch->GetDesc())
		return;

	std::vector<std::vector<SInfoPlayer>> vec_caches = {
		{}, // RANK_BY_LEVEL
		{}, // RANK_BY_YANG
		{}, // RANK_BY_COINS
		{}, // RANK_BY_STONE
		{}, // RANK_BY_BOSS
		{}, // RANK_BY_MONSTER
		{}, // RANK_BY_KILL_PLAYER
		{}, // RANK_BY_MINIGANE_OKEYCARD
		{}, // RANK_BY_MINIGANE_CATCHKING
		{} // RANK_BY_MINIGANE_BNW
	};
	int iSize[RANK_MAX] = {};

	for (const auto& entry : m_info_player) {
		if (iMode >= 0)
			vec_caches[iMode].push_back(entry.second);
	}

	for (int i = 0; i < RANK_MAX; ++i) {
		iSize[i] = vec_caches[i].size();
		if (iSize[i] > SHOW_MAX_LIMIT + 1)
			iSize[i] = SHOW_MAX_LIMIT + 1;
	}

	TPacketGCRankInfo pack;
	pack.bHeader = HEADER_GC_RANK_INFO;
	pack.iMode = iMode;

	std::function<bool(const SInfoPlayer&, const SInfoPlayer&)> compareFuncs[RANK_MAX] = {
		CompareRankPlayerByLevel,
		CompareRankPlayerByYang,
		CompareRankPlayerByCoins,
		CompareRankPlayerByStone,
		CompareRankPlayerByBoss,
		CompareRankPlayerByMonster,
		CompareRankPlayerByKillPlayer,
		CompareRankPlayerByOkeyCard,
		CompareRankPlayerByCatchKing,
		CompareRankPlayerByBNW,
	};

	if (iMode >= RANK_BY_LEVEL && iMode <= RANK_BY_MINIGANE_BNW) {
		int index = iMode - RANK_BY_LEVEL;
		std::stable_sort(vec_caches[index].begin(), vec_caches[index].end(), compareFuncs[index]);

		int iMyPos = -1;
		for (int iPos = 0; iPos < vec_caches[index].size(); ++iPos) {
			if (!strcmp(vec_caches[index][iPos].szName, ch->GetName())) {
				iMyPos = iPos + 1;
				break;
			}
		}

		for (int iPos = 0; iPos < iSize[index]; ++iPos) {
			pack.lValue = getValue(vec_caches[index][iPos], index);
			strlcpy(pack.szName, vec_caches[index][iPos].szName, sizeof(pack.szName));
			pack.iMyPos = iMyPos;
			pack.iPos = iPos + 1;
			pack.bEmpire = vec_caches[index][iPos].bEmpire;

			ch->GetDesc()->Packet(&pack, sizeof(pack));
		}
	}
}

#endif