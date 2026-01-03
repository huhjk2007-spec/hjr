#if defined(ENABLE_DUNGEON_INFO_SYSTEM)

#if !defined(_DUNGEON_INFO_MANAGER_H_)
#define _DUNGEON_INFO_MANAGER_H_

#define DUNGEON_TOKEN(string) if (!str_cmp(szTokenString, string))

#include "locale_service.h"
#include "char.h"
#include "desc.h"
#include "packet.h"
#include "quest.h"
#include "questmanager.h"
#include "utils.h"
#include "config.h"
#include "desc_manager.h"
#include "db.h"
#include "buffer_manager.h"

namespace DungeonInfo
{
	enum EMisc
	{
		MAX_REQUIRED_ITEMS = 3,
		MAX_BOSS_ITEM_SLOTS = 16,
		MAX_DUNGEONS = 100,
		MAX_REFRESH_DELAY = 3,
	};

	enum EAction
	{
		CLOSE,
		OPEN,
		WARP,
#ifdef ENABLE_DUNGEON_RANKING
		RANK
#endif
	};

#ifdef ENABLE_DUNGEON_RANKING
	enum ERank
	{
		MAX_RANKING_LINES = 5,
		MAX_RANKING_COUNT = 10,
	};
	
	enum ERankTypes
	{
		RANKING_TYPE_COMPLETED = 1,
		RANKING_TYPE_TIME = 2,
		RANKING_TYPE_DAMAGE = 3,

		MAX_RANKING_TYPE,
	};
#endif

	using LevelLimit = struct { int iLevelMin, iLevelMax, iMemberMin, iMemberMax; };
	using Item = struct { DWORD dwVnum; WORD wCount; };
	using Bonus = struct { BYTE byAttBonus[POINT_MAX_NUM]; BYTE byDefBonus[POINT_MAX_NUM]; };
#ifdef ENABLE_DUNGEON_RANKING
	using Results = struct { DWORD dwFinish, dwFinishTime, dwFinishDamage; };
#endif
	namespace Packet
	{
		enum ESubHeader
		{
			SUBHEADER_DUNGEON_INFO_SEND,
			SUBHEADER_DUNGEON_INFO_OPEN,
		};

		enum EDungeonInfo
		{
			MAX_REQUIRED_ITEMS = 3,
			MAX_BOSS_ITEM_SLOTS = 16,
			MAX_DUNGEONS = 100,
			MAX_REFRESH_DELAY = 3,
		};

		typedef struct SDungeonInfoCG
		{
			BYTE byHeader, bySubHeader, byIndex;
#ifdef ENABLE_DUNGEON_RANKING
			BYTE byRankType;
#endif
		}CGInfo;

		typedef struct SDungeonInfoGC 
		{
				SDungeonInfoGC() : byHeader(HEADER_GC_DUNGEON_INFO), bySubHeader(0), byIndex(0), byType(0), byDungeonID(0),
				bReset(false),
				lMapIndex(0), lEntryMapIndex(0),
				dwBossVnum(0),
				dwDuration(0), dwCooldown(0), byElement(0)
			{
				memset(&sLevelLimit, 0, sizeof(sLevelLimit));
				memset(&sRequiredItem, 0, sizeof(sRequiredItem));
				memset(&sBonus.byAttBonus, 0, sizeof(sBonus.byAttBonus));
				memset(&sBonus.byDefBonus, 0, sizeof(sBonus.byDefBonus));
				memset(&sBossDropItem, 0, sizeof(sBossDropItem));
#ifdef ENABLE_DUNGEON_RANKING
				memset(&sResults, 0, sizeof(sResults));
#endif
			}

			BYTE byHeader, bySubHeader, byIndex, byType, byDungeonID;

			bool bReset;

			long lMapIndex, lEntryMapIndex;

			DWORD dwBossVnum;

			struct sLevelLimit {
				int iLevelMin, iLevelMax, iMemberMin, iMemberMax;
			}sLevelLimit;

			struct sRequiredItem {
				DWORD dwVnum;
				WORD wCount;
			}sRequiredItem[MAX_REQUIRED_ITEMS];

			DWORD dwDuration;
			DWORD dwCooldown;

			BYTE byElement;

			struct sBonus {
				BYTE byAttBonus[POINT_MAX_NUM];
				BYTE byDefBonus[POINT_MAX_NUM];
			}sBonus;

			struct SBossDropItem
			{
				DWORD dwVnum;
				WORD wCount;
			}sBossDropItem[MAX_BOSS_ITEM_SLOTS];

#ifdef ENABLE_DUNGEON_RANKING
			struct sResults
			{
				DWORD dwFinish, dwFinishTime, dwFinishDamage;
			}sResults;
#endif
		}GCInfo;
#ifdef ENABLE_DUNGEON_RANKING
		typedef struct SRank
		{
			SRank() { strlcpy(szName, "", sizeof(szName)); }
			SRank(const char* c_szName, const int c_iLevel, const DWORD c_dwPoints)
				: iLevel(c_iLevel), dwPoints(c_dwPoints)
			{
				strlcpy(szName, c_szName, sizeof(szName));
			}
			BYTE byHeader = HEADER_GC_DUNGEON_RANKING;
			char szName[CHARACTER_NAME_MAX_LEN + 1];
			int iLevel = 0;
			DWORD dwPoints = 0;
		}GCRank;
#endif
	}
}

enum EQuestType
{
	QUEST_FLAG_PC,
	QUEST_FLAG_GLOBAL
};

struct SDungeonLimits
{
	UINT iMin, iMax;
	bool operator == (const SDungeonLimits& c_sRef)
	{
		return (this->iMin == c_sRef.iMin)
			&& (this->iMax == c_sRef.iMax);
	}
};

struct SDungeonEntryPosition
{
	long lBaseX, lBaseY;
	bool operator == (const SDungeonEntryPosition& c_sRef)
	{
		return (this->lBaseX == c_sRef.lBaseX)
			&& (this->lBaseY == c_sRef.lBaseY);
	}
};

struct SDungeonBonus
{
	BYTE byAttBonus, byDefBonus;
	bool operator == (const SDungeonBonus& c_sRef)
	{
		return (this->byAttBonus == c_sRef.byAttBonus)
			&& (this->byDefBonus == c_sRef.byDefBonus);
	}
};

struct SDungeonItem
{
	DWORD dwVnum;
	WORD wCount;

	bool operator == (const SDungeonItem& c_sRef)
	{
		return (this->wCount == c_sRef.wCount)
			&& (this->dwVnum == c_sRef.dwVnum);
	}
};

struct SDungeonQuest
{
	std::string strQuest;
	std::string strQuestFlag;
	BYTE byType;

	bool operator == (const SDungeonQuest& c_sRef)
	{
		return (this->byType == c_sRef.byType) &&
			(this->strQuestFlag == c_sRef.strQuestFlag)
			&& (this->strQuest == c_sRef.strQuest);
	}
};

struct SDungeonData
{
	BYTE byDungeonID = 0;
	BYTE byType = 0;

	long lMapIndex = 0;
	long lEntryMapIndex = 0;

	std::vector<SDungeonEntryPosition> vecEntryPosition;

	DWORD dwBossVnum = 0;

	std::vector<SDungeonLimits> vecLevelLimit;
	std::vector<SDungeonLimits> vecMemberLimit;
	std::vector<SDungeonItem> vecRequiredItem;

	DWORD dwDuration = 0;
	BYTE byElement = 0;

	std::vector<SDungeonBonus> vecBonus;
	std::vector<SDungeonItem> vecBossDropItem;

	std::vector<SDungeonQuest> vecQuest;

	SDungeonData();
};

class CDungeonInfoManager : public singleton<CDungeonInfoManager>
{
public:
	CDungeonInfoManager();
	virtual ~CDungeonInfoManager();

	void Destroy();

	void Initialize();
	bool LoadFile(const char* c_szFileName);

	void Reload();

	void SendInfo(LPCHARACTER pkCh, BOOL bReset = FALSE);
	void Warp(LPCHARACTER pkCh, BYTE byIndex);
	UINT GetResult(LPCHARACTER pkCh, std::string strQuest, std::string strFlag);
#ifdef ENABLE_DUNGEON_RANKING
	void Ranking(LPCHARACTER pkCh, BYTE byIndex, BYTE byRankType = 0);
#endif
};

#endif /* _DUNGEON_INFO_MANAGER_H_ */

#endif // ENABLE_DUNGEON_INFO_SYSTEM
