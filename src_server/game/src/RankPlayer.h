#ifdef ENABLE_PLAYER_RANK
#include "../../common/length.h"
#include <boost/unordered_map.hpp>

class CHARACTER;

enum ERankByValue
{
	RANK_BY_LEVEL,
	RANK_BY_YANG,
	RANK_BY_COINS,
	RANK_BY_STONE,
	RANK_BY_BOSS,
	RANK_BY_MONSTER,
	RANK_BY_KILL_PLAYER,

	RANK_BY_MINIGANE_OKEYCARD,
	RANK_BY_MINIGANE_CATCHKING,
	RANK_BY_MINIGANE_BNW,

	RANK_MAX,
};

enum EConfigRankPlayer
{
	MAX_LIMIT_GET_RANK_PLAYER = 50, // limit maximum load players from mysql
	SHOW_MAX_LIMIT = 10, // show maximum 10 players in top.
};

typedef struct SInfoPlayer
{
	bool bLoaded;
	char szName[67];
	BYTE bEmpire, bLevel;
	long long lYang;
	DWORD dwStone, dwBoss, dwMonster, dwKillPlayer;

	DWORD dwOkeyCardSoccer, dwCatchKingSoccer, dwBNWSoccer;
	uint32_t dwCoins;
	
	SInfoPlayer()
	{
		bLoaded = false;
		memset(szName, 0, sizeof(szName));
		bEmpire = 0;
		bLevel = 0;
		lYang = 0;
		dwStone = 0;
		dwBoss = 0;
		dwMonster = 0;
		dwKillPlayer = 0;

		dwOkeyCardSoccer = 0;
		dwCatchKingSoccer = 0;
		dwBNWSoccer = 0;
		dwCoins = 0;
	}
}TInfoPlayer;

class RankPlayer : public singleton<RankPlayer>
{
	public:
		RankPlayer();
		~RankPlayer();

		void	Initialize();
		void	LoadPlayerValue(int iMode, const char* szNameTable, const char* szWhereExcept, const char* szSelect, const char* szNameColumn);
		void	LoadInfoPlayer(DWORD dwPID);
		int		GetEmpire(DWORD dwAcc) const;
		void	ReceiveP2P(int iMode, DWORD dwPid, const char* szName, BYTE bEmpire, long long lValue);
		void	SendInfoPlayer(LPCHARACTER ch, int iMode, long long lValue);
		void	RequestInfoRank(LPCHARACTER ch, int iMode);
	
	protected:	
		std::map<DWORD, SInfoPlayer> m_info_player;
};
#endif