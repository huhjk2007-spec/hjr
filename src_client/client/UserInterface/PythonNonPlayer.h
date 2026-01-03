#pragma once
// #define ENABLE_NEW_MOB_PROTO_STRUCT_20141125	// bleeding resistance 2014/11/25
// #define ENABLE_NEW_MOB_PROTO_STRUCT_20151020	// claw resistance 2015/10/20
#include "StdAfx.h"


#ifdef ENABLE_NPC_WEAR_ITEM
enum ENpcWear
{
	NPC_WEAR_RACE,
	NPC_WEAR_WEAPON,
	NPC_WEAR_ARMOR,
	NPC_WEAR_HAIR,
	NPC_WEAR_ACCE,
	NPC_WEAR_MOUNT,
	NPC_WEAR_EFFECT_BODY,
	NPC_WEAR_EFFECT_WEAPON,
	NPC_WEAR_MAX,
};
#endif

class CPythonNonPlayer : public CSingleton<CPythonNonPlayer>
{
	// struct
	public:

#ifdef ENABLE_MOB_SCALE_SYSTEM
		enum EMobScale
		{
			MOBSCALETABLE_MOB_NUM,
			MOBSCALETABLE_X,
			MOBSCALETABLE_Y,
			MOBSCALETABLE_Z,
			MOBSCALETABLE_MAX_NUM,
		};
#endif


		enum  EClickEvent
		{
			ON_CLICK_EVENT_NONE		= 0,
			ON_CLICK_EVENT_BATTLE	= 1,
			ON_CLICK_EVENT_SHOP		= 2,
			ON_CLICK_EVENT_TALK		= 3,
			ON_CLICK_EVENT_VEHICLE	= 4,

			ON_CLICK_EVENT_MAX_NUM,
		};

#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBAIFLAG)
		enum EAIFlags
		{
			AIFLAG_AGGRESSIVE	= (1 << 0),
			AIFLAG_NOMOVE	= (1 << 1),
			AIFLAG_COWARD	= (1 << 2),
			AIFLAG_NOATTACKSHINSU	= (1 << 3),
			AIFLAG_NOATTACKJINNO	= (1 << 4),
			AIFLAG_NOATTACKCHUNJO	= (1 << 5),
			AIFLAG_ATTACKMOB = (1 << 6 ),
			AIFLAG_BERSERK	= (1 << 7),
			AIFLAG_STONESKIN	= (1 << 8),
			AIFLAG_GODSPEED	= (1 << 9),
			AIFLAG_DEATHBLOW	= (1 << 10),
			AIFLAG_REVIVE		= (1 << 11),
#if defined(ENABLE_EREBUS_DUNGEON)
			AIFLAG_HEALER = (1 << 12),
#endif
		};
#endif

		enum EMobEnchants
		{
			MOB_ENCHANT_CURSE,
			MOB_ENCHANT_SLOW,
			MOB_ENCHANT_POISON,
			MOB_ENCHANT_STUN,
			MOB_ENCHANT_CRITICAL,
			MOB_ENCHANT_PENETRATE,
			MOB_ENCHANTS_MAX_NUM
		};

		enum EMobRanks
		{
			MOB_RANK_PAWN,
			MOB_RANK_S_PAWN,
			MOB_RANK_KNIGHT,
			MOB_RANK_S_KNIGHT,
			MOB_RANK_BOSS,
			MOB_RANK_KING,
			MOB_RANK_MAX_NUM
		};

		enum EMobResists
		{
			MOB_RESIST_SWORD,
			MOB_RESIST_TWOHAND,
			MOB_RESIST_DAGGER,
			MOB_RESIST_BELL,
			MOB_RESIST_FAN,
			MOB_RESIST_BOW,
			MOB_RESIST_FIRE,
			MOB_RESIST_ELECT,
			MOB_RESIST_MAGIC,
			MOB_RESIST_WIND,
			MOB_RESIST_POISON,
			MOB_RESISTS_MAX_NUM
		};

#if defined(ENABLE_ELEMENT_ADD)
		enum EMobElements
		{
			MOB_ELEMENT_FIRE,
			MOB_ELEMENT_ICE,
			MOB_ELEMENT_EARTH,
			MOB_ELEMENT_WIND,
			MOB_ELEMENT_DARK,
			MOB_ELEMENT_ELECT,
			MOB_ELEMENT_MAX_NUM
		};
#endif

		enum EMobRaceFlags
		{
			MOB_FLAG_ANIMAL = (1 << 0),
			MOB_FLAG_UNDEAD = (1 << 1),
			MOB_FLAG_DEVIL = (1 << 2),
			MOB_FLAG_HUMAN = (1 << 3),
			MOB_FLAG_ORC = (1 << 4),
			MOB_FLAG_MILGYO = (1 << 5),
			MOB_FLAG_INSECT = (1 << 6),
			MOB_FLAG_FIRE = (1 << 7),
			MOB_FLAG_ICE = (1 << 8),
			MOB_FLAG_DESERT = (1 << 9),
			MOB_FLAG_TREE = (1 << 10),
			MOB_FLAG_ATT_ELEC = (1 << 11),
			MOB_FLAG_ATT_FIRE = (1 << 12),
			MOB_FLAG_ATT_ICE = (1 << 13),
			MOB_FLAG_ATT_WIND = (1 << 14),
			MOB_FLAG_ATT_EARTH = (1 << 15),
			MOB_FLAG_ATT_DARK = (1 << 16),
#if defined(ENABLE_ELEMENT_ADD)
			MOB_FLAG_ZODIAC = (1 << 17),
#endif
			RACE_FLAG_MAX_NUM = 18,
		};

		enum EMobMaxNum
		{
			MOB_ATTRIBUTE_MAX_NUM = 12,
			MOB_SKILL_MAX_NUM = 5,
		};
#pragma pack(push)
#pragma pack(1)
		typedef struct SMobSkillLevel
		{
			DWORD       dwVnum;
			BYTE        bLevel;
		} TMobSkillLevel;

		typedef struct SMobTable
		{
			DWORD       dwVnum;
			char        szName[CHARACTER_NAME_MAX_LEN + 1];
			char        szLocaleName[CHARACTER_NAME_MAX_LEN + 1];

			BYTE        bType;                  // Monster, NPC
			BYTE        bRank;                  // PAWN, KNIGHT, KING
			BYTE        bBattleType;            // MELEE, etc..
			BYTE        bLevel;                 // Level
			BYTE        bSize;

			DWORD       dwGoldMin;
			DWORD       dwGoldMax;
			DWORD       dwExp;
			DWORD       dwMaxHP;
			BYTE        bRegenCycle;
			BYTE        bRegenPercent;
			WORD        wDef;

			DWORD       dwAIFlag;
			DWORD       dwRaceFlag;
			DWORD       dwImmuneFlag;

			BYTE        bStr, bDex, bCon, bInt;
			DWORD       dwDamageRange[2];

			short       sAttackSpeed;
			short       sMovingSpeed;
			BYTE        bAggresiveHPPct;
			WORD        wAggressiveSight;
			WORD        wAttackRange;

			char        cEnchants[MOB_ENCHANTS_MAX_NUM];
			char        cResists[MOB_RESISTS_MAX_NUM];
#if defined(ENABLE_ELEMENT_ADD)
			char		cElements[MOB_ELEMENT_MAX_NUM];
#endif

			DWORD       dwResurrectionVnum;
			DWORD       dwDropItemVnum;

			BYTE        bMountCapacity;
			BYTE        bOnClickType;

			BYTE        bEmpire;
			char        szFolder[64 + 1];
			float       fDamMultiply;
			DWORD       dwSummonVnum;
			DWORD       dwDrainSP;
			DWORD		dwMonsterColor;
		    DWORD       dwPolymorphItemVnum;

			TMobSkillLevel	Skills[MOB_SKILL_MAX_NUM];

		    BYTE		bBerserkPoint;
			BYTE		bStoneSkinPoint;
			BYTE		bGodSpeedPoint;
			BYTE		bDeathBlowPoint;
			BYTE		bRevivePoint;
		} TMobTable;

#ifdef ENABLE_MOB_SCALE_SYSTEM
		typedef struct SMobScaleTable
		{
			DWORD	dwMobNum;
			float	fx;
			float	fy;
			float	fz;
		} TMobScaleTable;
#endif
#ifdef ENABLE_MOB_SPECULAR_SYSTEM
		typedef struct SMobSpecularTable
		{
			DWORD dwMobNum;
			float fSpecular;
		} TMobSpecularTable;

#endif
#pragma pack(pop)
	// map
	public:
		typedef std::list<TMobTable*> TMobTableList;
#ifdef ENABLE_MOB_SCALE_SYSTEM
		typedef std::map<DWORD, TMobScaleTable*> TNonMobScaleDataMap;
#endif
#ifdef ENABLE_MOB_SPECULAR_SYSTEM
		typedef std::map<DWORD, TMobSpecularTable*> TNonMobSpecularDataMap;
#endif
		typedef std::map<DWORD, TMobTable*> TNonPlayerDataMap;

	// class
	public:
		CPythonNonPlayer(void);
		virtual ~CPythonNonPlayer(void);

		void Clear();
		void Destroy();

		bool				LoadNonPlayerData(const char * c_szFileName);
#ifdef ENABLE_MOB_SCALE_SYSTEM
		bool				LoadMobScale(const char* c_szFileName);
#endif
#ifdef ENABLE_MOB_SPECULAR_SYSTEM
		bool				LoadMobSpecular(const char* c_szFileName);
#endif

		const TMobTable *	GetTable(DWORD dwVnum);

		bool				GetName(DWORD dwVnum, const char ** c_pszName);
		bool				GetInstanceType(DWORD dwVnum, BYTE* pbType);
		BYTE				GetEventType(DWORD dwVnum);
		BYTE				GetEventTypeByVID(DWORD dwVID);
		DWORD				GetMonsterColor(DWORD dwVnum);
		const char*			GetMonsterName(DWORD dwVnum);
		DWORD				GetMonsterType(DWORD dwVnum);
		DWORD				GetMonsterRank(DWORD dwVnum);

#ifdef ENABLE_MOB_SCALE_SYSTEM
		const TMobScaleTable* GetScaleTable(DWORD dwVnum);
		bool				GetScale(DWORD dwVnum, float& fx, float& fy, float& fz);
#endif
#ifdef ENABLE_MOB_SPECULAR_SYSTEM
		const TMobSpecularTable* GetSpecularTable(DWORD dwVnum);
		bool				GetMobSpecular(DWORD dwVnum, float& fSpecular);
#endif

#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBLEVEL)
		DWORD				GetMonsterLevel(DWORD dwVnum);
#endif

#if defined(WJ_SHOW_MOB_INFO) && defined(ENABLE_SHOW_MOBAIFLAG)
		bool				IsAggressive(DWORD dwVnum);
#endif

#ifdef ENABLE_TARGET_INFORMATION_SYSTEM
		DWORD				GetMonsterMaxHP(DWORD dwVnum);
		DWORD				GetMonsterRaceFlag(DWORD dwVnum);
		DWORD				GetMonsterDamage1(DWORD dwVnum);
		DWORD				GetMonsterDamage2(DWORD dwVnum);
		DWORD				GetMonsterExp(DWORD dwVnum);
		float				GetMonsterDamageMultiply(DWORD dwVnum);
		DWORD				GetMonsterST(DWORD dwVnum);
		DWORD				GetMonsterDX(DWORD dwVnum);
		bool				IsMonsterStone(DWORD dwVnum);
		DWORD				GetMobResist(DWORD dwVnum, BYTE bResistNum);
		BYTE				GetMobRegenCycle(DWORD dwVnum);
		BYTE				GetMobRegenPercent(DWORD dwVnum);
		DWORD				GetMobGoldMin(DWORD dwVnum);
		DWORD				GetMobGoldMax(DWORD dwVnum);
#endif

#ifdef ENABLE_WIKI
		DWORD				GetMonsterPrice1(DWORD dwVnum);
		DWORD				GetMonsterPrice2(DWORD dwVnum);
		TNonPlayerDataMap	GetMonsterData() { return m_NonPlayerDataMap; }
		char				GetMonsterResist(DWORD dwVnum, BYTE byResist);
#endif

		// Function for outer
		void				GetMatchableMobList(int iLevel, int iInterval, TMobTableList * pMobTableList);

#ifdef ENABLE_NPC_WEAR_ITEM
	public:
		bool		LoadNPCWear(const char* szNPCWearFile);
		int			GetNPCWear(const int raceIndex, const BYTE wearIndex);
	protected:
		std::map<std::string, std::map<DWORD, std::vector<int>>> m_mapnpcWear;
#endif

	// data
	protected:
		TNonPlayerDataMap	m_NonPlayerDataMap;
#ifdef ENABLE_MOB_SCALE_SYSTEM
		TNonMobScaleDataMap	m_NonMobScaleDataMap;
#endif
#ifdef ENABLE_MOB_SPECULAR_SYSTEM
		TNonMobSpecularDataMap	m_NonMobSpecularDataMap;
#endif
};
//martysama0134's 2022
