#ifndef __INC_TABLES_H__
#define __INC_TABLES_H__

#include "length.h"
#include "item_length.h"
#include "CommonDefines.h"
#include <vector>
#include <string>

typedef	DWORD IDENT;


enum HeaderGD
{
	HEADER_GD_LOGIN									= 1,
	HEADER_GD_LOGOUT								= 2,
	HEADER_GD_PLAYER_LOAD							= 3,
	HEADER_GD_PLAYER_SAVE							= 4,
	HEADER_GD_PLAYER_CREATE							= 5,
	HEADER_GD_PLAYER_DELETE							= 6,
	HEADER_GD_LOGIN_KEY								= 7,
	HEADER_GD_BOOT									= 8,
	HEADER_GD_PLAYER_COUNT							= 9,
	HEADER_GD_QUEST_SAVE							= 10,
	HEADER_GD_SAFEBOX_LOAD							= 11,
	HEADER_GD_SAFEBOX_SAVE							= 12,
	HEADER_GD_SAFEBOX_CHANGE_SIZE					= 13,
	HEADER_GD_EMPIRE_SELECT							= 14,
	HEADER_GD_SAFEBOX_CHANGE_PASSWORD				= 15,
	HEADER_GD_SAFEBOX_CHANGE_PASSWORD_SECOND		= 16, // Not really a packet, used internal
	HEADER_GD_DIRECT_ENTER							= 17,
	HEADER_GD_GUILD_SKILL_UPDATE					= 18,
	HEADER_GD_GUILD_EXP_UPDATE						= 19,
	HEADER_GD_GUILD_ADD_MEMBER						= 20,
	HEADER_GD_GUILD_REMOVE_MEMBER					= 21,
	HEADER_GD_GUILD_CHANGE_GRADE					= 22,
	HEADER_GD_GUILD_CHANGE_MEMBER_DATA				= 23,
	HEADER_GD_GUILD_DISBAND							= 24,
	HEADER_GD_GUILD_WAR								= 25,
	HEADER_GD_GUILD_WAR_SCORE						= 26,
	HEADER_GD_GUILD_CREATE							= 27,
	HEADER_GD_ITEM_SAVE								= 28,
	HEADER_GD_ITEM_DESTROY							= 29,
	HEADER_GD_ADD_AFFECT							= 30,
	HEADER_GD_REMOVE_AFFECT							= 31,
	HEADER_GD_HIGHSCORE_REGISTER					= 32,
	HEADER_GD_ITEM_FLUSH							= 33,
	HEADER_GD_PARTY_CREATE							= 34,
	HEADER_GD_PARTY_DELETE							= 35,
	HEADER_GD_PARTY_ADD								= 36,
	HEADER_GD_PARTY_REMOVE							= 37,
	HEADER_GD_PARTY_STATE_CHANGE					= 38,
	HEADER_GD_PARTY_HEAL_USE						= 39,
	HEADER_GD_FLUSH_CACHE							= 40,
	HEADER_GD_RELOAD_PROTO							= 41,
	HEADER_GD_CHANGE_NAME							= 42,
	HEADER_GD_GUILD_CHANGE_LADDER_POINT				= 43,
	HEADER_GD_GUILD_USE_SKILL						= 44,
	HEADER_GD_REQUEST_EMPIRE_PRIV					= 45,
	HEADER_GD_REQUEST_GUILD_PRIV					= 46,
	HEADER_GD_MONEY_LOG								= 47,
	HEADER_GD_GUILD_DEPOSIT_MONEY					= 48,
	HEADER_GD_GUILD_WITHDRAW_MONEY					= 49,
	HEADER_GD_GUILD_WITHDRAW_MONEY_GIVE_REPLY		= 50,
	HEADER_GD_REQUEST_CHARACTER_PRIV				= 51,
	HEADER_GD_SET_EVENT_FLAG						= 52,
	HEADER_GD_PARTY_SET_MEMBER_LEVEL				= 53,
	HEADER_GD_GUILD_WAR_BET							= 54,
	HEADER_GD_CREATE_OBJECT							= 55,
	HEADER_GD_DELETE_OBJECT							= 56,
	HEADER_GD_UPDATE_LAND							= 57,
	HEADER_GD_MARRIAGE_ADD							= 58,
	HEADER_GD_MARRIAGE_UPDATE						= 59,
	HEADER_GD_MARRIAGE_REMOVE						= 60,
	HEADER_GD_WEDDING_REQUEST						= 61,
	HEADER_GD_WEDDING_READY							= 62,
	HEADER_GD_WEDDING_END							= 63,
	HEADER_GD_AUTH_LOGIN							= 64,
	HEADER_GD_LOGIN_BY_KEY							= 65,
	HEADER_GD_MALL_LOAD								= 66,
	HEADER_GD_MYSHOP_PRICELIST_UPDATE				= 67,
	HEADER_GD_MYSHOP_PRICELIST_REQ					= 68,
	HEADER_GD_BLOCK_CHAT							= 69,
	HEADER_GD_PCBANG_REQUEST_IP_LIST				= 70,
	HEADER_GD_PCBANG_CLEAR_IP_LIST					= 71,
	HEADER_GD_PCBANG_INSERT_IP						= 72,
	HEADER_GD_HAMMER_OF_TOR							= 73,
	HEADER_GD_RELOAD_ADMIN							= 74,
	HEADER_GD_BREAK_MARRIAGE						= 75,
	HEADER_GD_ELECT_MONARCH							= 76,
	HEADER_GD_CANDIDACY								= 77,
	HEADER_GD_ADD_MONARCH_MONEY						= 78,
	HEADER_GD_TAKE_MONARCH_MONEY					= 79,
	HEADER_GD_COME_TO_VOTE							= 80,
	HEADER_GD_RMCANDIDACY							= 81,
	HEADER_GD_SETMONARCH							= 82,
	HEADER_GD_RMMONARCH								= 83,
	HEADER_GD_DEC_MONARCH_MONEY						= 84,
	HEADER_GD_CHANGE_MONARCH_LORD					= 85,
	HEADER_GD_BLOCK_COUNTRY_IP						= 86,
	HEADER_GD_BLOCK_EXCEPTION						= 87,
	HEADER_GD_REQ_CHANGE_GUILD_MASTER				= 88,
	HEADER_GD_REQ_SPARE_ITEM_ID_RANGE				= 89,
	HEADER_GD_UPDATE_HORSE_NAME						= 90,
	HEADER_GD_REQ_HORSE_NAME						= 91,
	HEADER_GD_DC									= 92,
	HEADER_GD_VALID_LOGOUT							= 93,
	HEADER_GD_REQUEST_CHARGE_CASH					= 94,
	HEADER_GD_DELETE_AWARDID						= 95,	// delete gift notify icon
	HEADER_GD_UPDATE_CHANNELSTATUS					= 96,
	HEADER_GD_REQUEST_CHANNELSTATUS					= 97,

#if defined(__GUILD_DRAGONLAIR_PARTY_SYSTEM__)
	HEADER_GD_GUILD_DUNGEON							= 98,
	HEADER_GD_GUILD_DUNGEON_CD						= 99,
	HEADER_GD_GUILD_DUNGEON_ST						= 100,
#endif

#if defined(__MOVE_CHANNEL__)
	HEADER_GD_FIND_CHANNEL							= 101,
#endif
#ifdef __ENABLE_NEW_OFFLINESHOP__
	HEADER_GD_NEW_OFFLINESHOP						= 105,
#endif
#ifdef ENABLE_DUNGEON_RANKING
	HEADER_GD_SAVE_DUNGEON_RANKING					= 108,
#endif
#ifdef __MULTI_LANGUAGE_SYSTEM__
	HEADER_GD_REQUEST_CHANGE_LANGUAGE				= 109,
#endif
#ifdef ENABLE_ITEMSHOP
	HEADER_GD_ITEMSHOP								= 110,
#endif
#if defined(BL_OFFLINE_MESSAGE)
	HEADER_GD_REQUEST_OFFLINE_MESSAGES				= 112,
	HEADER_GD_SEND_OFFLINE_MESSAGE					= 113,
#endif
#ifdef ENABLE_EVENT_MANAGER
	HEADER_GD_EVENT_MANAGER							= 114,
#endif
#ifdef __FAKE_PLAYER__
	HEADER_GD_FAKE_PLAYER							= 115,
#endif
#ifdef __SKILL_COLOR_SYSTEM__
	HEADER_GD_SKILL_COLOR_SAVE = 116,
#endif

	HEADER_GD_SETUP			= 0xff,

};

enum HeaderDG
{
	HEADER_DG_NOTICE								= 1,
	HEADER_DG_LOGIN_SUCCESS							= 2,
	HEADER_DG_LOGIN_NOT_EXIST						= 3,
	HEADER_DG_LOGIN_WRONG_PASSWD					= 4,
	HEADER_DG_LOGIN_ALREADY							= 5,
	HEADER_DG_PLAYER_LOAD_SUCCESS					= 6,
	HEADER_DG_PLAYER_LOAD_FAILED					= 7,
	HEADER_DG_PLAYER_CREATE_SUCCESS					= 8,
	HEADER_DG_PLAYER_CREATE_ALREADY					= 9,
	HEADER_DG_PLAYER_CREATE_FAILED					= 10,
	HEADER_DG_PLAYER_DELETE_SUCCESS					= 11,
	HEADER_DG_PLAYER_DELETE_FAILED					= 12,
	HEADER_DG_ITEM_LOAD								= 13,
	HEADER_DG_BOOT									= 14,
	HEADER_DG_QUEST_LOAD							= 15,
	HEADER_DG_SAFEBOX_LOAD							= 16,
	HEADER_DG_SAFEBOX_CHANGE_SIZE					= 17,
	HEADER_DG_SAFEBOX_WRONG_PASSWORD				= 18,
	HEADER_DG_SAFEBOX_CHANGE_PASSWORD_ANSWER		= 19,
	HEADER_DG_EMPIRE_SELECT							= 20,
	HEADER_DG_AFFECT_LOAD							= 21,
	HEADER_DG_MALL_LOAD								= 22,
	HEADER_DG_DIRECT_ENTER							= 23,
	HEADER_DG_GUILD_SKILL_UPDATE					= 24,
	HEADER_DG_GUILD_SKILL_RECHARGE					= 25,
	HEADER_DG_GUILD_EXP_UPDATE						= 26,
	HEADER_DG_PARTY_CREATE							= 27,
	HEADER_DG_PARTY_DELETE							= 28,
	HEADER_DG_PARTY_ADD								= 29,
	HEADER_DG_PARTY_REMOVE							= 30,
	HEADER_DG_PARTY_STATE_CHANGE					= 31,
	HEADER_DG_PARTY_HEAL_USE						= 32,
	HEADER_DG_PARTY_SET_MEMBER_LEVEL				= 33,
	HEADER_DG_TIME									= 34,
	HEADER_DG_ITEM_ID_RANGE							= 35,
	HEADER_DG_GUILD_ADD_MEMBER						= 36,
	HEADER_DG_GUILD_REMOVE_MEMBER					= 37,
	HEADER_DG_GUILD_CHANGE_GRADE					= 38,
	HEADER_DG_GUILD_CHANGE_MEMBER_DATA				= 39,
	HEADER_DG_GUILD_DISBAND							= 40,
	HEADER_DG_GUILD_WAR								= 41,
	HEADER_DG_GUILD_WAR_SCORE						= 42,
	HEADER_DG_GUILD_TIME_UPDATE						= 43,
	HEADER_DG_GUILD_LOAD							= 44,
	HEADER_DG_GUILD_LADDER							= 45,
	HEADER_DG_GUILD_SKILL_USABLE_CHANGE				= 46,
	HEADER_DG_GUILD_MONEY_CHANGE					= 47,
	HEADER_DG_GUILD_WITHDRAW_MONEY_GIVE				= 48,
	HEADER_DG_SET_EVENT_FLAG						= 49,
	HEADER_DG_GUILD_WAR_RESERVE_ADD					= 50,
	HEADER_DG_GUILD_WAR_RESERVE_DEL					= 51,
	HEADER_DG_GUILD_WAR_BET							= 52,
	HEADER_DG_RELOAD_PROTO							= 53,
	HEADER_DG_CHANGE_NAME							= 54,
	HEADER_DG_AUTH_LOGIN							= 55,
	HEADER_DG_CHANGE_EMPIRE_PRIV					= 56,
	HEADER_DG_CHANGE_GUILD_PRIV						= 57,
	HEADER_DG_MONEY_LOG								= 58,
	HEADER_DG_CHANGE_CHARACTER_PRIV					= 59,
	HEADER_DG_CREATE_OBJECT							= 60,
	HEADER_DG_DELETE_OBJECT							= 61,
	HEADER_DG_UPDATE_LAND							= 62,
	HEADER_DG_MARRIAGE_ADD							= 63,
	HEADER_DG_MARRIAGE_UPDATE						= 64,
	HEADER_DG_MARRIAGE_REMOVE						= 65,
	HEADER_DG_WEDDING_REQUEST						= 66,
	HEADER_DG_WEDDING_READY							= 67,
	HEADER_DG_WEDDING_START							= 68,
	HEADER_DG_WEDDING_END							= 69,
	HEADER_DG_MYSHOP_PRICELIST_RES					= 70,
	HEADER_DG_RELOAD_ADMIN							= 71,
	HEADER_DG_BREAK_MARRIAGE						= 72,
	HEADER_DG_ELECT_MONARCH							= 73,
	HEADER_DG_CANDIDACY								= 74,
	HEADER_DG_ADD_MONARCH_MONEY						= 75,
	HEADER_DG_TAKE_MONARCH_MONEY					= 76,
	HEADER_DG_COME_TO_VOTE							= 77,
	HEADER_DG_RMCANDIDACY							= 78,
	HEADER_DG_SETMONARCH							= 79,
	HEADER_DG_RMMONARCH								= 80,
	HEADER_DG_DEC_MONARCH_MONEY						= 81,
	HEADER_DG_CHANGE_MONARCH_LORD_ACK				= 82,
	HEADER_DG_UPDATE_MONARCH_INFO					= 83,
	HEADER_DG_BLOCK_COUNTRY_IP						= 84,
	HEADER_DG_BLOCK_EXCEPTION						= 85,
	HEADER_DG_ACK_CHANGE_GUILD_MASTER				= 86,
	HEADER_DG_ACK_SPARE_ITEM_ID_RANGE				= 87,
	HEADER_DG_UPDATE_HORSE_NAME						= 88,
	HEADER_DG_ACK_HORSE_NAME						= 89,
	HEADER_DG_NEED_LOGIN_LOG						= 90,
	HEADER_DG_RESULT_CHARGE_CASH					= 91,
	HEADER_DG_ITEMAWARD_INFORMER					= 92,	//gift notify
	HEADER_DG_RESPOND_CHANNELSTATUS					= 93,

#if defined(__GUILD_DRAGONLAIR_PARTY_SYSTEM__)
	HEADER_DG_GUILD_DUNGEON							= 94,
	HEADER_DG_GUILD_DUNGEON_CD						= 95,
	HEADER_DG_GUILD_DUNGEON_ST						= 96,
#endif

#if defined(__MOVE_CHANNEL__)
	HEADER_DG_CHANNEL_RESULT						= 97,
#endif
#ifdef __ENABLE_NEW_OFFLINESHOP__
	HEADER_DG_NEW_OFFLINESHOP						= 101,
#endif
#ifdef ENABLE_DUNGEON_RANKING
	HEADER_DG_DUNGEON_RANKING_LOAD					= 102,
#endif
#ifdef ENABLE_CASH_MONEY
	HEADER_DG_UPDATE_CASH							= 104,
#endif
#ifdef ENABLE_ITEMSHOP
	HEADER_DG_ITEMSHOP								= 105,
#endif

#if defined(BL_OFFLINE_MESSAGE)
	HEADER_DG_RESPOND_OFFLINE_MESSAGES				= 107,
#endif

#ifdef ENABLE_EVENT_MANAGER
	HEADER_DG_EVENT_MANAGER							= 108,
#endif
#ifdef __FAKE_PLAYER__
	HEADER_DG_FAKE_PLAYER 							= 109,
#endif
#ifdef __SKILL_COLOR_SYSTEM__
	HEADER_DG_SKILL_COLOR_LOAD = 110,
#endif
	HEADER_DG_MAP_LOCATIONS		= 0xfe,
	HEADER_DG_P2P			= 0xff,
};
/* ----------------------------------------------
 * table
 * ----------------------------------------------
 */

/* game Server -> DB Server */
#pragma pack(1)
enum ERequestChargeType
{
	ERequestCharge_Cash = 0,
	ERequestCharge_Mileage,
};


#if defined(BL_OFFLINE_MESSAGE)
typedef struct
{
	char 	szName[CHARACTER_NAME_MAX_LEN + 1];
} TPacketGDReadOfflineMessage;

typedef struct
{
	char	szFrom[CHARACTER_NAME_MAX_LEN + 1];
	char	szMessage[CHAT_MAX_LEN + 1];
} TPacketDGReadOfflineMessage;

typedef struct
{
	char	szFrom[CHARACTER_NAME_MAX_LEN + 1];
	char	szTo[CHARACTER_NAME_MAX_LEN + 1];
	char	szMessage[CHAT_MAX_LEN + 1];
} TPacketGDSendOfflineMessage;
#endif

typedef struct SRequestChargeCash
{
	DWORD		dwAID;		// id(primary key) - Account Table
	DWORD		dwAmount;
	ERequestChargeType	eChargeType;
	bool bAdd = false;

} TRequestChargeCash;

typedef struct SSimplePlayer
{
	DWORD		dwID;
	char		szName[CHARACTER_NAME_MAX_LEN + 1];
	BYTE		byJob;
	BYTE		byLevel;
	DWORD		dwPlayMinutes;
	BYTE		byST, byHT, byDX, byIQ;
	DWORD		wMainPart;
	BYTE		bChangeName;
	DWORD		wHairPart;
#ifdef ENABLE_ACCE_COSTUME_SYSTEM
	DWORD		wAccePart;
#endif
	BYTE		bDummy[4];
	long		x, y;
	long		lAddr;
	WORD		wPort;
	BYTE		skill_group;
} TSimplePlayer;

typedef struct SAccountTable
{
	DWORD		id;
	char		login[LOGIN_MAX_LEN + 1];
	char		passwd[PASSWD_MAX_LEN + 1];
	char		social_id[SOCIAL_ID_MAX_LEN + 1];
	char		status[ACCOUNT_STATUS_MAX_LEN + 1];
	BYTE		bEmpire;
#ifdef __MULTI_LANGUAGE_SYSTEM__
	BYTE bLanguage;
#endif
	TSimplePlayer	players[PLAYER_PER_ACCOUNT];
} TAccountTable;

typedef struct SPacketDGCreateSuccess
{
	BYTE		bAccountCharacterIndex;
	TSimplePlayer	player;
} TPacketDGCreateSuccess;

typedef struct TPlayerItemAttribute
{
	BYTE	bType;
	short	sValue;
} TPlayerItemAttribute;

typedef struct SPlayerItem
{
	DWORD	id;
	BYTE	window;
	WORD	pos;
	CountType	count;

	DWORD	vnum;
	long	alSockets[ITEM_SOCKET_MAX_NUM];

	TPlayerItemAttribute	aAttr[ITEM_ATTRIBUTE_MAX_NUM];

	DWORD	owner;
} TPlayerItem;

typedef struct SQuickslot
{
	BYTE	type;
	CellType	pos;
} TQuickslot;

typedef struct SPlayerSkill
{
	BYTE	bMasterType;
	BYTE	bLevel;
	time_t	tNextRead;
} TPlayerSkill;

struct	THorseInfo
{
	BYTE	bLevel;
	BYTE	bRiding;
	short	sStamina;
	short	sHealth;
	DWORD	dwHorseHealthDropTime;
};

#ifdef ENABLE_FISH_EVENT
typedef struct SPlayerFishEventSlot
{
	bool bIsMain;
	BYTE bShape;
} TPlayerFishEventSlot;
#endif

#if defined(ENABLE_GEM_SYSTEM) && defined(ENABLE_GEM_SHOP)
typedef struct SPlayerGemItems
{
	uint8_t bItemId;
	uint8_t bSlotStatus;
	uint8_t bSlotUnlocked;
} TPlayerGemItems;

typedef struct SGemShopTable
{
	uint32_t dwVnum;
	uint8_t bCount;
	uint32_t dwPrice;
	uint32_t dwRow;
} TGemShopTable;

typedef struct packet_gemshop_item
{
	uint32_t vnum;
	uint32_t price;
	CountType count;
	uint8_t display_pos;

	uint8_t status;
	uint8_t unlocked;
} TGemShopItem;
#endif

typedef struct SPlayerTable
{
	DWORD	id;

	char	name[CHARACTER_NAME_MAX_LEN + 1];
	char	ip[IP_ADDRESS_LENGTH + 1];

	WORD	job;
	BYTE	voice;

	BYTE	level;
	BYTE	level_step;
	short	st, ht, dx, iq;

	DWORD	exp;
#ifdef ENABLE_REMOVE_LIMIT_GOLD
	uint64_t		gold;
#else
	INT		gold;
#endif

	BYTE	dir;
	INT		x, y, z;
	INT		lMapIndex;

	long	lExitX, lExitY;
	long	lExitMapIndex;

	// @fixme301
	int		hp;
	int		sp;

	short	sRandomHP;
	short	sRandomSP;

	int         playtime;

	short	stat_point;
	short	skill_point;
	short	sub_skill_point;
	short	horse_skill_point;

	TPlayerSkill skills[SKILL_MAX_NUM];

	TQuickslot  quickslot[QUICKSLOT_MAX_NUM];

	BYTE	part_base;
	DWORD	parts[PART_MAX_NUM];

	short	stamina;

	BYTE	skill_group;
	long	lAlignment;

	short	stat_reset_count;

	THorseInfo	horse;

	DWORD	logoff_interval;

	int		aiPremiumTimes[PREMIUM_MAX_NUM];
#ifdef ENABLE_FISH_EVENT
	DWORD fishEventUseCount;
	TPlayerFishEventSlot fishSlots[FISH_EVENT_SLOTS_NUM];
#endif
#ifdef ENABLE_BIOLOG_SYSTEM
	BYTE m_BiologActualMission;
	WORD m_BiologCollectedItems;
	BYTE m_BiologCooldownReminder;
	long m_BiologCooldown;
#endif
#ifdef ENABLE_GEM_SYSTEM
	int gem_point;
	#ifdef ENABLE_GEM_SHOP
	int gem_next_refresh;
	TPlayerGemItems gemItems[GEM_SHOP_HOST_ITEM_MAX_NUM];
	#endif
#endif
#ifdef __SKILL_COSTUME__
	BYTE	bSkillMotion[ESkillMotionLength::MAX_SKILL_COUNT + ESkillMotionLength::MAX_BUFF_COUNT];
#endif
} TPlayerTable;

typedef struct SMobSkillLevel
{
	DWORD	dwVnum;
	BYTE	bLevel;
} TMobSkillLevel;

typedef struct SEntityTable
{
	DWORD dwVnum;
} TEntityTable;

typedef struct SMobTable : public SEntityTable
{
	char	szName[CHARACTER_NAME_MAX_LEN + 1];
	char	szLocaleName[CHARACTER_NAME_MAX_LEN + 1];

	BYTE	bType;			// Monster, NPC
	BYTE	bRank;			// PAWN, KNIGHT, KING
	BYTE	bBattleType;		// MELEE, etc..
	BYTE	bLevel;			// Level
	BYTE	bSize;

	DWORD	dwGoldMin;
	DWORD	dwGoldMax;
	DWORD	dwExp;
	DWORD	dwMaxHP;
	BYTE	bRegenCycle;
	BYTE	bRegenPercent;
	WORD	wDef;

	DWORD	dwAIFlag;
	DWORD	dwRaceFlag;
	DWORD	dwImmuneFlag;

	BYTE	bStr, bDex, bCon, bInt;
	DWORD	dwDamageRange[2];

	short	sAttackSpeed;
	short	sMovingSpeed;
	BYTE	bAggresiveHPPct;
	WORD	wAggressiveSight;
	WORD	wAttackRange;

	char	cEnchants[MOB_ENCHANTS_MAX_NUM];
	char	cResists[MOB_RESISTS_MAX_NUM];
#if defined(__ELEMENT_SYSTEM__)
	char	cElements[MOB_ELEMENT_MAX_NUM];
#endif

	DWORD	dwResurrectionVnum;
	DWORD	dwDropItemVnum;

	BYTE	bMountCapacity;
	BYTE	bOnClickType;

	BYTE	bEmpire;
	char	szFolder[64 + 1];

	float	fDamMultiply;

	DWORD	dwSummonVnum;
	DWORD	dwDrainSP;
	DWORD	dwMobColor;
	DWORD	dwPolymorphItemVnum;

	TMobSkillLevel Skills[MOB_SKILL_MAX_NUM];

	BYTE	bBerserkPoint;
	BYTE	bStoneSkinPoint;
	BYTE	bGodSpeedPoint;
	BYTE	bDeathBlowPoint;
	BYTE	bRevivePoint;
} TMobTable;

typedef struct SSkillTable
{
	DWORD	dwVnum;
	char	szName[32 + 1];
	BYTE	bType;
	BYTE	bMaxLevel;
	DWORD	dwSplashRange;

	char	szPointOn[64];
	char	szPointPoly[100 + 1];
	char	szSPCostPoly[100 + 1];
	char	szDurationPoly[100 + 1];
	char	szDurationSPCostPoly[100 + 1];
	char	szCooldownPoly[100 + 1];
	char	szMasterBonusPoly[100 + 1];
	//char	szAttackGradePoly[100 + 1];
	char	szGrandMasterAddSPCostPoly[100 + 1];
	DWORD	dwFlag;
	DWORD	dwAffectFlag;

	// Data for secondary skill
	char 	szPointOn2[64];
	char 	szPointPoly2[100 + 1];
	char 	szDurationPoly2[100 + 1];
	DWORD 	dwAffectFlag2;

	// Data for grand master point
	char 	szPointOn3[64];
	char 	szPointPoly3[100 + 1];
	char 	szDurationPoly3[100 + 1];

	BYTE	bLevelStep;
	BYTE	bLevelLimit;
	DWORD	preSkillVnum;
	BYTE	preSkillLevel;

	long	lMaxHit;
	char	szSplashAroundDamageAdjustPoly[100 + 1];

	BYTE	bSkillAttrType;

	DWORD	dwTargetRange;
} TSkillTable;

#if defined(ENABLE_RENEWAL_SHOPEX)
typedef struct SShopPriceVnum
{
	DWORD	dwPriceVnum;
	DWORD	bPriceCount;
} TShopPriceVnum;
#endif

typedef struct SShopItemTable
{
	DWORD		vnum;
	CountType		count;

	TItemPos	pos;
#ifdef ENABLE_REMOVE_LIMIT_GOLD
	uint64_t		price;
#else
	DWORD		price;
#endif
	BYTE		display_pos;
#if defined(ENABLE_RENEWAL_SHOPEX)
	long	alSockets[ITEM_SOCKET_MAX_NUM];
	TPlayerItemAttribute	aAttr[ITEM_ATTRIBUTE_MAX_NUM];
	BYTE 	price_type;
	TShopPriceVnum	priceVnum[SHOP_PRICE_VNUM_MAX];

	SShopItemTable() : price_type(SHOPEX_GOLD)
	{
		memset(&priceVnum, 0, sizeof(priceVnum));
		memset(&alSockets, 0, sizeof(alSockets));
		memset(&aAttr, 0, sizeof(aAttr));
	}
#endif
} TShopItemTable;

typedef struct SShopTable
{
	DWORD		dwVnum;
	DWORD		dwNPCVnum;

	BYTE		byItemCount;
	TShopItemTable	items[SHOP_HOST_ITEM_MAX_NUM];
#if defined(ENABLE_RENEWAL_SHOPEX)
	char szShopName[SHOP_TAB_NAME_MAX + 1];
#endif
} TShopTable;

#define QUEST_NAME_MAX_LEN	32
#define QUEST_STATE_MAX_LEN	64

typedef struct SQuestTable
{
	DWORD		dwPID;
	char		szName[QUEST_NAME_MAX_LEN + 1];
	char		szState[QUEST_STATE_MAX_LEN + 1];
	long		lValue;
} TQuestTable;

typedef struct SItemLimit
{
	BYTE	bType;
	long	lValue;
} TItemLimit;

typedef struct SItemApply
{
	BYTE	bType;
	long	lValue;
} TItemApply;

typedef struct SItemTable : public SEntityTable
{
	DWORD		dwVnumRange;
	char        szName[ITEM_NAME_MAX_LEN + 1];
	char	szLocaleName[ITEM_NAME_MAX_LEN + 1];
	BYTE	bType;
	BYTE	bSubType;

	BYTE        bWeight;
	BYTE	bSize;

	DWORD	dwAntiFlags;
	DWORD	dwFlags;
	DWORD	dwWearFlags;
	DWORD	dwImmuneFlag;

#ifdef ENABLE_REMOVE_LIMIT_GOLD
	uint64_t       dwGold;
	uint64_t       dwShopBuyPrice;
#else
	DWORD       dwGold;
	DWORD       dwShopBuyPrice;
#endif

	TItemLimit	aLimits[ITEM_LIMIT_MAX_NUM];
	TItemApply	aApplies[ITEM_APPLY_MAX_NUM];
	long        alValues[ITEM_VALUES_MAX_NUM];
	long	alSockets[ITEM_SOCKET_MAX_NUM];
	DWORD	dwRefinedVnum;
	WORD	wRefineSet;
	BYTE	bAlterToMagicItemPct;
	BYTE	bSpecular;
	BYTE	bGainSocketPct;

	short int	sAddonType;
	
	DWORD	dwVirtualWindow;



	char		cLimitRealTimeFirstUseIndex;
	char		cLimitTimerBasedOnWearIndex;

} TItemTable;

struct TItemAttrTable
{
	TItemAttrTable() :
		dwApplyIndex(0),
		dwProb(0)
	{
		szApply[0] = 0;
		memset(&lValues, 0, sizeof(lValues));
		memset(&bMaxLevelBySet, 0, sizeof(bMaxLevelBySet));
	}

	char    szApply[APPLY_NAME_MAX_LEN + 1];
	DWORD   dwApplyIndex;
	DWORD   dwProb;
	long    lValues[ITEM_ATTRIBUTE_MAX_LEVEL];
	BYTE    bMaxLevelBySet[ATTRIBUTE_SET_MAX_NUM];
};

typedef struct SConnectTable
{
	char	login[LOGIN_MAX_LEN + 1];
	IDENT	ident;
} TConnectTable;

typedef struct SLoginPacket
{
	char	login[LOGIN_MAX_LEN + 1];
	char	passwd[PASSWD_MAX_LEN + 1];
} TLoginPacket;

typedef struct SPlayerLoadPacket
{
	DWORD	account_id;
	DWORD	player_id;
	BYTE	account_index;
} TPlayerLoadPacket;

typedef struct SPlayerCreatePacket
{
	char		login[LOGIN_MAX_LEN + 1];
	char		passwd[PASSWD_MAX_LEN + 1];
	DWORD		account_id;
	BYTE		account_index;
	TPlayerTable	player_table;
} TPlayerCreatePacket;

typedef struct SPlayerDeletePacket
{
	char	login[LOGIN_MAX_LEN + 1];
	DWORD	player_id;
	BYTE	account_index;
	//char	name[CHARACTER_NAME_MAX_LEN + 1];
	char	private_code[8];
} TPlayerDeletePacket;

typedef struct SLogoutPacket
{
	char	login[LOGIN_MAX_LEN + 1];
	char	passwd[PASSWD_MAX_LEN + 1];
} TLogoutPacket;

typedef struct SPlayerCountPacket
{
	DWORD	dwCount;
} TPlayerCountPacket;

#define SAFEBOX_MAX_NUM			135
#define SAFEBOX_PASSWORD_MAX_LEN	6

typedef struct SSafeboxTable
{
	DWORD	dwID;
	BYTE	bSize;
	DWORD	dwGold;
	WORD	wItemCount;
} TSafeboxTable;

typedef struct SSafeboxChangeSizePacket
{
	DWORD	dwID;
	BYTE	bSize;
} TSafeboxChangeSizePacket;

typedef struct SSafeboxLoadPacket
{
	DWORD	dwID;
	char	szLogin[LOGIN_MAX_LEN + 1];
	char	szPassword[SAFEBOX_PASSWORD_MAX_LEN + 1];
} TSafeboxLoadPacket;

typedef struct SSafeboxChangePasswordPacket
{
	DWORD	dwID;
	char	szOldPassword[SAFEBOX_PASSWORD_MAX_LEN + 1];
	char	szNewPassword[SAFEBOX_PASSWORD_MAX_LEN + 1];
} TSafeboxChangePasswordPacket;

typedef struct SSafeboxChangePasswordPacketAnswer
{
	BYTE	flag;
} TSafeboxChangePasswordPacketAnswer;

typedef struct SEmpireSelectPacket
{
	DWORD	dwAccountID;
	BYTE	bEmpire;
} TEmpireSelectPacket;

typedef struct SPacketGDSetup
{
	char	szPublicIP[16];	// Public IP which listen to users
	BYTE	bChannel;
	WORD	wListenPort;
	WORD	wP2PPort;
	long	alMaps[MAP_ALLOW_LIMIT];
	DWORD	dwLoginCount;
	BYTE	bAuthServer;
} TPacketGDSetup;

typedef struct SPacketDGMapLocations
{
	BYTE	bCount;
} TPacketDGMapLocations;

typedef struct SMapLocation
{
	long	alMaps[MAP_ALLOW_LIMIT];
	char	szHost[MAX_HOST_LENGTH + 1];
	WORD	wPort;
} TMapLocation;

typedef struct SPacketDGP2P
{
	char	szHost[MAX_HOST_LENGTH + 1];
	WORD	wPort;
	BYTE	bChannel;
} TPacketDGP2P;

typedef struct SPacketGDDirectEnter
{
	char	login[LOGIN_MAX_LEN + 1];
	char	passwd[PASSWD_MAX_LEN + 1];
	BYTE	index;
} TPacketGDDirectEnter;

typedef struct SPacketDGDirectEnter
{
	TAccountTable accountTable;
	TPlayerTable playerTable;
} TPacketDGDirectEnter;

typedef struct SPacketGuildSkillUpdate
{
	DWORD guild_id;
	int amount;
	BYTE skill_levels[12];
	BYTE skill_point;
	BYTE save;
} TPacketGuildSkillUpdate;

typedef struct SPacketGuildExpUpdate
{
	DWORD guild_id;
	int amount;
} TPacketGuildExpUpdate;

typedef struct SPacketGuildChangeMemberData
{
	DWORD guild_id;
	DWORD pid;
	DWORD offer;
	BYTE level;
	BYTE grade;
} TPacketGuildChangeMemberData;


typedef struct SPacketDGLoginAlready
{
	char	szLogin[LOGIN_MAX_LEN + 1];
} TPacketDGLoginAlready;

typedef struct TPacketAffectElement
{
	DWORD	dwType;
	BYTE	bApplyOn;
	long	lApplyValue;
	DWORD	dwFlag;
	long	lDuration;
	long	lSPCost;
} TPacketAffectElement;

typedef struct SPacketGDAddAffect
{
	DWORD			dwPID;
	TPacketAffectElement	elem;
} TPacketGDAddAffect;

typedef struct SPacketGDRemoveAffect
{
	DWORD	dwPID;
	DWORD	dwType;
	BYTE	bApplyOn;
} TPacketGDRemoveAffect;

typedef struct SPacketGDHighscore
{
	DWORD	dwPID;
	long	lValue;
	char	cDir;
	char	szBoard[21];
} TPacketGDHighscore;

typedef struct SPacketPartyCreate
{
	DWORD	dwLeaderPID;
} TPacketPartyCreate;

typedef struct SPacketPartyDelete
{
	DWORD	dwLeaderPID;
} TPacketPartyDelete;

typedef struct SPacketPartyAdd
{
	DWORD	dwLeaderPID;
	DWORD	dwPID;
	BYTE	bState;
} TPacketPartyAdd;

typedef struct SPacketPartyRemove
{
	DWORD	dwLeaderPID;
	DWORD	dwPID;
} TPacketPartyRemove;

typedef struct SPacketPartyStateChange
{
	DWORD	dwLeaderPID;
	DWORD	dwPID;
	BYTE	bRole;
	BYTE	bFlag;
} TPacketPartyStateChange;

typedef struct SPacketPartySetMemberLevel
{
	DWORD	dwLeaderPID;
	DWORD	dwPID;
	BYTE	bLevel;
} TPacketPartySetMemberLevel;

typedef struct SPacketGDBoot
{
    DWORD	dwItemIDRange[2];
	char	szIP[16];
} TPacketGDBoot;

typedef struct SPacketGuild
{
	DWORD	dwGuild;
	DWORD	dwInfo;
} TPacketGuild;

typedef struct SPacketGDGuildAddMember
{
	DWORD	dwPID;
	DWORD	dwGuild;
	BYTE	bGrade;
} TPacketGDGuildAddMember;

typedef struct SPacketDGGuildMember
{
	DWORD	dwPID;
	DWORD	dwGuild;
	BYTE	bGrade;
	BYTE	isGeneral;
	BYTE	bJob;
	BYTE	bLevel;
	DWORD	dwOffer;
	char	szName[CHARACTER_NAME_MAX_LEN + 1];
} TPacketDGGuildMember;

typedef struct SPacketGuildWar
{
	BYTE	bType;
	BYTE	bWar;
	DWORD	dwGuildFrom;
	DWORD	dwGuildTo;
	long	lWarPrice;
	long	lInitialScore;
} TPacketGuildWar;



typedef struct SPacketGuildWarScore
{
	DWORD dwGuildGainPoint;
	DWORD dwGuildOpponent;
	long lScore;
	long lBetScore;
} TPacketGuildWarScore;

typedef struct SRefineMaterial
{
	DWORD vnum;
	int count;
} TRefineMaterial;

typedef struct SRefineTable
{
	//DWORD src_vnum;
	//DWORD result_vnum;
	DWORD id;
	BYTE material_count;
	int cost;
	int prob;
	TRefineMaterial materials[REFINE_MATERIAL_MAX_NUM];
} TRefineTable;

typedef struct SBanwordTable
{
	char szWord[BANWORD_MAX_LEN + 1];
} TBanwordTable;

typedef struct SPacketGDChangeName
{
	DWORD pid;
	char name[CHARACTER_NAME_MAX_LEN + 1];
} TPacketGDChangeName;

typedef struct SPacketDGChangeName
{
	DWORD pid;
	char name[CHARACTER_NAME_MAX_LEN + 1];
} TPacketDGChangeName;

typedef struct SPacketGuildLadder
{
	DWORD dwGuild;
	long lLadderPoint;
	long lWin;
	long lDraw;
	long lLoss;
} TPacketGuildLadder;

typedef struct SPacketGuildLadderPoint
{
	DWORD dwGuild;
	long lChange;
} TPacketGuildLadderPoint;

typedef struct SPacketGuildUseSkill
{
	DWORD dwGuild;
	DWORD dwSkillVnum;
	DWORD dwCooltime;
} TPacketGuildUseSkill;

typedef struct SPacketGuildSkillUsableChange
{
	DWORD dwGuild;
	DWORD dwSkillVnum;
	BYTE bUsable;
} TPacketGuildSkillUsableChange;

typedef struct SPacketGDLoginKey
{
	DWORD dwAccountID;
	DWORD dwLoginKey;
} TPacketGDLoginKey;

typedef struct SPacketGDAuthLogin
{
	DWORD	dwID;
	DWORD	dwLoginKey;
	char	szLogin[LOGIN_MAX_LEN + 1];
	char	szSocialID[SOCIAL_ID_MAX_LEN + 1];
	DWORD	adwClientKey[4];
	int		iPremiumTimes[PREMIUM_MAX_NUM];
#ifdef __MULTI_LANGUAGE_SYSTEM__
	BYTE bLanguage;
#endif
} TPacketGDAuthLogin;

typedef struct SPacketGDLoginByKey
{
	char	szLogin[LOGIN_MAX_LEN + 1];
	DWORD	dwLoginKey;
	DWORD	adwClientKey[4];
	char	szIP[MAX_HOST_LENGTH + 1];
} TPacketGDLoginByKey;


typedef struct SPacketGiveGuildPriv
{
	BYTE type;
	int value;
	DWORD guild_id;
	time_t duration_sec;
} TPacketGiveGuildPriv;
typedef struct SPacketGiveEmpirePriv
{
	BYTE type;
	int value;
	BYTE empire;
	time_t duration_sec;
} TPacketGiveEmpirePriv;
typedef struct SPacketGiveCharacterPriv
{
	BYTE type;
	int value;
	DWORD pid;
} TPacketGiveCharacterPriv;
typedef struct SPacketRemoveGuildPriv
{
	BYTE type;
	DWORD guild_id;
} TPacketRemoveGuildPriv;
typedef struct SPacketRemoveEmpirePriv
{
	BYTE type;
	BYTE empire;
} TPacketRemoveEmpirePriv;

typedef struct SPacketDGChangeCharacterPriv
{
	BYTE type;
	int value;
	DWORD pid;
	BYTE bLog;
} TPacketDGChangeCharacterPriv;


typedef struct SPacketDGChangeGuildPriv
{
	BYTE type;
	int value;
	DWORD guild_id;
	BYTE bLog;
	time_t end_time_sec;
} TPacketDGChangeGuildPriv;

typedef struct SPacketDGChangeEmpirePriv
{
	BYTE type;
	int value;
	BYTE empire;
	BYTE bLog;
	time_t end_time_sec;
} TPacketDGChangeEmpirePriv;

typedef struct SPacketMoneyLog
{
	BYTE type;
	DWORD vnum;
#ifdef ENABLE_REMOVE_LIMIT_GOLD
	uint64_t gold;
#else
	INT gold;
#endif
} TPacketMoneyLog;

typedef struct SPacketGDGuildMoney
{
	DWORD dwGuild;
	INT iGold;
} TPacketGDGuildMoney;

typedef struct SPacketDGGuildMoneyChange
{
	DWORD dwGuild;
	INT iTotalGold;
} TPacketDGGuildMoneyChange;

typedef struct SPacketDGGuildMoneyWithdraw
{
	DWORD dwGuild;
	INT iChangeGold;
} TPacketDGGuildMoneyWithdraw;

typedef struct SPacketGDGuildMoneyWithdrawGiveReply
{
	DWORD dwGuild;
	INT iChangeGold;
	BYTE bGiveSuccess;
} TPacketGDGuildMoneyWithdrawGiveReply;

typedef struct SPacketSetEventFlag
{
	char	szFlagName[EVENT_FLAG_NAME_MAX_LEN + 1];
	long	lValue;
} TPacketSetEventFlag;

typedef struct SPacketLoginOnSetup
{
	DWORD   dwID;
	char    szLogin[LOGIN_MAX_LEN + 1];
	char    szSocialID[SOCIAL_ID_MAX_LEN + 1];
	char    szHost[MAX_HOST_LENGTH + 1];
	DWORD   dwLoginKey;
	DWORD   adwClientKey[4];
#ifdef __MULTI_LANGUAGE_SYSTEM__
	BYTE bLanguage;
#endif
} TPacketLoginOnSetup;

typedef struct SPacketGDCreateObject
{
	DWORD	dwVnum;
	DWORD	dwLandID;
	INT		lMapIndex;
	INT	 	x, y;
	float	xRot;
	float	yRot;
	float	zRot;
} TPacketGDCreateObject;

typedef struct SPacketGDHammerOfTor
{
	DWORD 	key;
	DWORD	delay;
} TPacketGDHammerOfTor;

typedef struct SGuildReserve
{
	DWORD       dwID;
	DWORD       dwGuildFrom;
	DWORD       dwGuildTo;
	DWORD       dwTime;
	BYTE        bType;
	long        lWarPrice;
	long        lInitialScore;
	bool        bStarted;
	DWORD	dwBetFrom;
	DWORD	dwBetTo;
	long	lPowerFrom;
	long	lPowerTo;
	long	lHandicap;
} TGuildWarReserve;

typedef struct
{
	DWORD	dwWarID;
	char	szLogin[LOGIN_MAX_LEN + 1];
	DWORD	dwGold;
	DWORD	dwGuild;
} TPacketGDGuildWarBet;

// Marriage

typedef struct
{
	DWORD dwPID1;
	DWORD dwPID2;
	time_t tMarryTime;
	char szName1[CHARACTER_NAME_MAX_LEN + 1];
	char szName2[CHARACTER_NAME_MAX_LEN + 1];
} TPacketMarriageAdd;

typedef struct
{
	DWORD dwPID1;
	DWORD dwPID2;
	INT  iLovePoint;
	BYTE  byMarried;
} TPacketMarriageUpdate;

typedef struct
{
	DWORD dwPID1;
	DWORD dwPID2;
} TPacketMarriageRemove;

typedef struct
{
	DWORD dwPID1;
	DWORD dwPID2;
} TPacketWeddingRequest;

typedef struct
{
	DWORD dwPID1;
	DWORD dwPID2;
	DWORD dwMapIndex;
} TPacketWeddingReady;

typedef struct
{
	DWORD dwPID1;
	DWORD dwPID2;
} TPacketWeddingStart;

typedef struct
{
	DWORD dwPID1;
	DWORD dwPID2;
} TPacketWeddingEnd;


typedef struct SPacketMyshopPricelistHeader
{
	DWORD	dwOwnerID;
	BYTE	byCount;
} TPacketMyshopPricelistHeader;


typedef struct SItemPriceInfo
{
	DWORD	dwVnum;
#ifdef ENABLE_REMOVE_LIMIT_GOLD
	uint64_t	dwPrice;
#else
	DWORD	dwPrice;
#endif
} TItemPriceInfo;


typedef struct SItemPriceListTable
{
	DWORD	dwOwnerID;
	BYTE	byCount;

	TItemPriceInfo	aPriceInfo[SHOP_PRICELIST_MAX_NUM];
} TItemPriceListTable;

typedef struct
{
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	long lDuration;
} TPacketBlockChat;

// PCBANG_IP_LIST
typedef struct SPacketPCBangIP
{
	DWORD id;
	DWORD ip;
} TPacketPCBangIP;
// END_OF_PCBANG_IP_LIST


//ADMIN_MANAGER
typedef struct TAdminInfo
{
	int m_ID;
	char m_szAccount[32];
	char m_szName[32];
	char m_szContactIP[16];
	char m_szServerIP[16];
	int m_Authority;
} tAdminInfo;
//END_ADMIN_MANAGER

//BOOT_LOCALIZATION
struct tLocale
{
	char szValue[32];
	char szKey[32];
};
//BOOT_LOCALIZATION

//RELOAD_ADMIN
typedef struct SPacketReloadAdmin
{
	char szIP[16];
} TPacketReloadAdmin;
//END_RELOAD_ADMIN

typedef struct TMonarchInfo
{
	DWORD pid[4];
	int64_t money[4];
	char name[4][32];
	char date[4][32];
} MonarchInfo;

typedef struct TMonarchElectionInfo
{
	DWORD pid;
	DWORD selectedpid;
	char date[32];
} MonarchElectionInfo;


typedef struct tMonarchCandidacy
{
	DWORD pid;
	char name[32];
	char date[32];
} MonarchCandidacy;

typedef struct tChangeMonarchLord
{
	BYTE bEmpire;
	DWORD dwPID;
} TPacketChangeMonarchLord;

typedef struct tChangeMonarchLordACK
{
	BYTE bEmpire;
	DWORD dwPID;
	char szName[32];
	char szDate[32];
} TPacketChangeMonarchLordACK;

// Block Country Ip
typedef struct tBlockCountryIp
{
	DWORD	ip_from;
	DWORD	ip_to;
} TPacketBlockCountryIp;

enum EBlockExceptionCommand
{
	BLOCK_EXCEPTION_CMD_ADD = 1,
	BLOCK_EXCEPTION_CMD_DEL = 2,
};

// Block Exception Account
typedef struct tBlockException
{
	BYTE	cmd;	// 1 == add, 2 == delete
	char	login[LOGIN_MAX_LEN + 1];
}TPacketBlockException;

typedef struct tChangeGuildMaster
{
	DWORD dwGuildID;
	DWORD idFrom;
	DWORD idTo;
} TPacketChangeGuildMaster;

typedef struct tItemIDRange
{
	DWORD dwMin;
	DWORD dwMax;
	DWORD dwUsableItemIDMin;
} TItemIDRangeTable;

typedef struct tUpdateHorseName
{
	DWORD dwPlayerID;
	char szHorseName[CHARACTER_NAME_MAX_LEN + 1];
} TPacketUpdateHorseName;

typedef struct tDC
{
	char	login[LOGIN_MAX_LEN + 1];
} TPacketDC;

typedef struct tNeedLoginLogInfo
{
	DWORD dwPlayerID;
#ifdef __MULTI_LANGUAGE_SYSTEM__
	BYTE bLanguage;
#endif
} TPacketNeedLoginLogInfo;


typedef struct tItemAwardInformer
{
	char	login[LOGIN_MAX_LEN + 1];
	char	command[20];
	unsigned int vnum;
} TPacketItemAwardInfromer;

typedef struct tDeleteAwardID
{
	DWORD dwID;
} TPacketDeleteAwardID;

typedef struct SChannelStatus
{
	short nPort;
	BYTE bStatus;
} TChannelStatus;

#if defined(__GUILD_DRAGONLAIR_PARTY_SYSTEM__)
typedef struct SPacketGDGuildDungeon
{
	DWORD dwGuildID;
	BYTE bChannel;
	long lMapIndex;
} TPacketGDGuildDungeon;

typedef struct SPacketDGGuildDungeon
{
	DWORD dwGuildID;
	BYTE bChannel;
	long lMapIndex;
} TPacketDGGuildDungeon;

typedef struct SPacketGDGuildDungeonCD
{
	DWORD dwGuildID;
	DWORD dwTime;
} TPacketGDGuildDungeonCD;

typedef struct SPacketDGGuildDungeonCD
{
	DWORD dwGuildID;
	DWORD dwTime;
} TPacketDGGuildDungeonCD;

typedef struct SPacketGDGuildDungeonST
{
	DWORD dwGuildID;
	DWORD dwDungeon_start;
} TPacketGDGuildDungeonST;

typedef struct SPacketDGGuildDungeonST
{
	DWORD dwGuildID;
	DWORD dwDungeon_start;
} TPacketDGGuildDungeonST;
#endif

#if defined(__MOVE_CHANNEL__)
typedef struct
{
	long lMapIndex;
	int iChannel;
} TPacketChangeChannel;

typedef struct
{
	long lAddr;
	WORD wPort;
} TPacketReturnChannel;
#endif
#ifdef __MINI_GAME_RUMI__
typedef struct SMiniGameRumiCard
{
	BYTE bColor;
	BYTE bNumber;
} TMiniGameRumiCard;

typedef struct SMiniGameRumiMoveCard
{
	BYTE bPos;
	BYTE bIndex;
	BYTE bColor;
	BYTE bNumber;
} TMiniGameRumiMoveCard;

typedef struct SMiniGameRumiMove
{
	TMiniGameRumiMoveCard src;
	TMiniGameRumiMoveCard dst;
} TMiniGameRumiMove;

typedef struct SMiniGameRumiScore
{
	BYTE bScore;
	short sTotalScore;
} TMiniGameRumiScore;
#endif

#ifdef ENABLE_MINI_GAME_CATCH_KING
typedef struct SCatchKingCard
{
	SCatchKingCard() { bIndex = 0; bIsExposed = false; }
	SCatchKingCard(BYTE index, bool isExposed)
	{
		bIndex = index;
		bIsExposed = isExposed;
	}

	BYTE bIndex;
	bool bIsExposed;
} TCatchKingCard;
#endif

#ifdef ENABLE_MINI_GAME_BNW
typedef struct SBNWCard
{
	SBNWCard() { bIndex = 0; bIsUsed = false; }
	SBNWCard(BYTE index, bool isUsed)
	{
		bIndex = index;
		bIsUsed = isUsed;
	}

	BYTE bIndex;
	bool bIsUsed;
} TBNWCard;
#endif

#ifdef ENABLE_SWITCHBOT
struct TSwitchbotAttributeAlternativeTable
{
	TPlayerItemAttribute attributes[MAX_NORM_ATTR_NUM];

	bool IsConfigured() const
	{
		for (const auto& it : attributes)
		{
			if (it.bType && it.sValue) { return true; }
		}
		return false;
	}
};

struct TSwitchbotTable
{
	DWORD player_id;
	bool active[SWITCHBOT_SLOT_COUNT];
	bool finished[SWITCHBOT_SLOT_COUNT];
	DWORD items[SWITCHBOT_SLOT_COUNT];
	TSwitchbotAttributeAlternativeTable alternatives[SWITCHBOT_SLOT_COUNT][SWITCHBOT_ALTERNATIVE_COUNT];

	TSwitchbotTable() : player_id(0)
	{
		memset(&items, 0, sizeof(items));
		memset(&alternatives, 0, sizeof(alternatives));
		memset(&active, false, sizeof(active));
		memset(&finished, false, sizeof(finished));
	}
};

struct TSwitchbottAttributeTable
{
	BYTE attribute_set;
	int apply_num;
	long max_value;
};
#endif

#ifdef __ENABLE_NEW_OFFLINESHOP__
typedef struct SPacketGDNewOfflineShop
{
	BYTE bSubHeader;
} TPacketGDNewOfflineShop;

typedef struct SPacketDGNewOfflineShop
{
	BYTE bSubHeader;
} TPacketDGNewOfflineShop;

namespace offlineshop
{
	enum class ExpirationType
	{
		EXPIRE_NONE,
		EXPIRE_REAL_TIME,
		EXPIRE_REAL_TIME_FIRST_USE,
	};	

	typedef struct SPriceInfo
	{
		long long illYang;
		SPriceInfo() : illYang(0)

		{}

		bool operator < (const SPriceInfo& rItem) const
		{
			return GetTotalYangAmount() < rItem.GetTotalYangAmount();
		}

		long long GetTotalYangAmount() const
		{
			long long total = illYang;
			return total;
		}
	} TPriceInfo;

	typedef struct SItemInfoEx
	{
		DWORD dwVnum;
		DWORD dwCount;
		long alSockets[ITEM_SOCKET_MAX_NUM];
		TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
		ExpirationType expiration;
	} TItemInfoEx;

	typedef struct SItemInfo
	{
		DWORD dwOwnerID, dwItemID;
		TPriceInfo price;
		TItemInfoEx item;
		char szOwnerName[CHARACTER_NAME_MAX_LEN + 1];
	} TItemInfo;

	typedef struct SOfferInfo
	{
		DWORD dwOfferID, dwOwnerID, dwItemID, dwOffererID;
		TPriceInfo price;
		bool bNoticed, bAccepted;
		char szBuyerName[CHARACTER_NAME_MAX_LEN+1];
	} TOfferInfo;

	typedef struct SAuctionInfo
	{
		DWORD dwOwnerID;
		char szOwnerName[CHARACTER_NAME_MAX_LEN + 1];
		DWORD dwDuration;
		TPriceInfo init_price;
		TItemInfoEx item;
	} TAuctionInfo;

	typedef struct SAuctionOfferInfo
	{
		TPriceInfo price;
		DWORD dwOwnerID;
		DWORD dwBuyerID;
		char szBuyerName[CHARACTER_NAME_MAX_LEN + 1];
	} TAuctionOfferInfo;

	typedef struct SValutesInfoa
	{
		long long illYang;

		void operator +=(const SValutesInfoa& r)
		{
			illYang += r.illYang;
		}

		void operator -=(const SValutesInfoa& r)
		{
			illYang -= r.illYang;
		}

		SValutesInfoa() : illYang(0)
		{}
	} TValutesInfo;

	typedef struct SShopInfo
	{
		DWORD dwOwnerID;
		DWORD dwDuration;
		char szName[OFFLINE_SHOP_NAME_MAX_LEN];
		DWORD dwCount;
	} TShopInfo;

#ifdef ENABLE_IRA_REWORK 
	typedef struct SShopPosition
	{
		long lMapIndex;
		long x, y;
		BYTE bChannel;
	} TShopPosition;
#endif

	enum eNewOfflineshopSubHeaderGD
	{
		SUBHEADER_GD_BUY_ITEM = 0,
		SUBHEADER_GD_BUY_LOCK_ITEM,
		SUBHEADER_GD_CANNOT_BUY_LOCK_ITEM,
		SUBHEADER_GD_EDIT_ITEM,
		SUBHEADER_GD_REMOVE_ITEM,
		SUBHEADER_GD_ADD_ITEM,
		SUBHEADER_GD_SHOP_FORCE_CLOSE,
		SUBHEADER_GD_SHOP_CREATE_NEW,
		SUBHEADER_GD_SHOP_CHANGE_NAME,
#ifdef ENABLE_NEW_OFFLINESHOP_RENEWAL
		SUBHEADER_GD_SHOP_EXTEND_TIME,
#endif
		SUBHEADER_GD_OFFER_CREATE,
		SUBHEADER_GD_OFFER_NOTIFIED,
		SUBHEADER_GD_OFFER_ACCEPT,
		SUBHEADER_GD_OFFER_CANCEL,
		SUBHEADER_GD_SAFEBOX_GET_ITEM,
		SUBHEADER_GD_SAFEBOX_GET_VALUTES,
		SUBHEADER_GD_SAFEBOX_ADD_ITEM,
		SUBHEADER_GD_AUCTION_CREATE,
		SUBHEADER_GD_AUCTION_ADD_OFFER,
	};

	typedef struct SSubPacketGDBuyItem
	{
		DWORD dwOwnerID, dwItemID, dwGuestID;
	} TSubPacketGDBuyItem;

	typedef struct SSubPacketGDLockBuyItem
	{
		DWORD dwOwnerID, dwItemID, dwGuestID;
	} TSubPacketGDLockBuyItem;

	typedef struct SSubPacketGDCannotBuyLockItem
	{
		DWORD dwOwnerID, dwItemID;
	} TSubPacketGDCannotBuyLockItem;

	typedef struct SSubPacketGDEditItem
	{
		DWORD dwOwnerID, dwItemID;
		TPriceInfo priceInfo;
	} TSubPacketGDEditItem;

	typedef struct SSubPacketGDRemoveItem
	{
		DWORD dwOwnerID;
		DWORD dwItemID;
	} TSubPacketGDRemoveItem;

	typedef struct SSubPacketGDAddItem
	{
		DWORD dwOwnerID;
		TItemInfo itemInfo;
	} TSubPacketGDAddItem;

	typedef struct SSubPacketGDShopForceClose
	{
		DWORD dwOwnerID;
	} TSubPacketGDShopForceClose;

	typedef struct SSubPacketGDShopCreateNew
	{
		TShopInfo shop;
#ifdef ENABLE_IRA_REWORK
		TShopPosition pos;
#endif
	} TSubPacketGDShopCreateNew;

	typedef struct SSubPacketGDShopChangeName
	{
		DWORD dwOwnerID;
		char szName[OFFLINE_SHOP_NAME_MAX_LEN];
	} TSubPacketGDShopChangeName;

#ifdef ENABLE_NEW_OFFLINESHOP_RENEWAL
	typedef struct SSubPacketGDShopExtendTime
	{
		DWORD	dwOwnerID;
		DWORD	dwTime;
	} TSubPacketGDShopExtendTime;

	typedef struct SSubPacketDGShopExtendTime
	{
		DWORD dwOwnerID;
		DWORD dwTime;
	} TSubPacketDGShopExtendTime;
#endif

	typedef struct SSubPacketGDOfferCreate
	{
		DWORD dwOwnerID, dwItemID;
		TOfferInfo offer;
	} TSubPacketGDOfferCreate;

	typedef struct SSubPacketGDOfferCancel
	{
		DWORD dwOfferID;
		DWORD dwOwnerID;
	}TSubPacketGDOfferCancel;

	typedef struct SSubPacketGDOfferNotified
	{
		DWORD dwOwnerID, dwOfferID;
	} TSubPacketGDOfferNotified;

	typedef struct SSubPacketGDOfferAccept
	{
		DWORD dwOwnerID, dwOfferID;
	} TSubPacketGDOfferAccept;

	typedef struct SSubPacketGDSafeboxGetItem
	{
		DWORD dwOwnerID;
		DWORD dwItemID;
	} TSubPacketGDSafeboxGetItem;

	typedef struct SSubPacketGDSafeboxAddItem
	{
		DWORD			dwOwnerID;
		TItemInfoEx		item;
	} TSubPacketGDSafeboxAddItem;

	typedef struct SSubPacketGDSafeboxGetValutes
	{
		DWORD dwOwnerID;
		TValutesInfo valute;
	} TSubPacketGDSafeboxGetValutes;

	typedef struct SSubPacketGDAuctionCreate
	{
		TAuctionInfo auction;
	} TSubPacketGDAuctionCreate;

	typedef struct SSubPacketGDAuctionAddOffer
	{
		TAuctionOfferInfo offer;
	} TSubPacketGDAuctionAddOffer;

	enum eSubHeaderDGNewOfflineshop
	{
		SUBHEADER_DG_BUY_ITEM,
		SUBHEADER_DG_LOCKED_BUY_ITEM,
		SUBHEADER_DG_EDIT_ITEM,
		SUBHEADER_DG_REMOVE_ITEM,
		SUBHEADER_DG_ADD_ITEM,
		SUBHEADER_DG_SHOP_FORCE_CLOSE,
		SUBHEADER_DG_SHOP_CREATE_NEW,
		SUBHEADER_DG_SHOP_CHANGE_NAME,
#ifdef ENABLE_NEW_OFFLINESHOP_RENEWAL
		SUBHEADER_DG_SHOP_EXTEND_TIME,
#endif
		SUBHEADER_DG_SHOP_EXPIRED,
		SUBHEADER_DG_OFFER_CREATE,
		SUBHEADER_DG_OFFER_NOTIFIED,
		SUBHEADER_DG_OFFER_ACCEPT,
		SUBHEADER_DG_OFFER_CANCEL,
		SUBHEADER_DG_LOAD_TABLES,
		SUBHEADER_DG_SAFEBOX_ADD_ITEM,
		SUBHEADER_DG_SAFEBOX_ADD_VALUTES,
		SUBHEADER_DG_SAFEBOX_LOAD,
		SUBHEADER_DG_SAFEBOX_EXPIRED_ITEM,
		SUBHEADER_DG_AUCTION_CREATE,
		SUBHEADER_DG_AUCTION_ADD_OFFER,
		SUBHEADER_DG_AUCTION_EXPIRED,
	};

	typedef struct SSubPacketDGBuyItem
	{
		DWORD dwOwnerID, dwItemID, dwBuyerID;
	} TSubPacketDGBuyItem;

	typedef struct SSubPacketDGLockedBuyItem
	{
		DWORD dwOwnerID, dwItemID, dwBuyerID;
	} TSubPacketDGLockedBuyItem;

	typedef struct SSubPacketDGEditItem
	{
		DWORD dwOwnerID, dwItemID;
		TPriceInfo price;
	} TSubPacketDGEditItem;

	typedef struct SSubPacketDGRemoveItem
	{
		DWORD dwOwnerID, dwItemID;
	} TSubPacketDGRemoveItem;

	typedef struct SSubPacketDGAddItem
	{
		DWORD dwOwnerID, dwItemID;
		TItemInfo item;
	} TSubPacketDGAddItem;

	typedef struct SSubPacketDGShopForceClose
	{
		DWORD dwOwnerID;
	} TSubPacketDGShopForceClose;

	typedef struct SSubPacketDGShopCreateNew
	{
		TShopInfo shop;
#ifdef ENABLE_IRA_REWORK
		TShopPosition pos;
#endif
	} TSubPacketDGShopCreateNew;

	typedef struct SSubPacketDGShopChangeName
	{
		DWORD dwOwnerID;
		char szName[OFFLINE_SHOP_NAME_MAX_LEN];
	} TSubPacketDGShopChangeName;

	typedef struct SSubPacketDGOfferCreate
	{
		DWORD dwOwnerID, dwItemID;
		TOfferInfo offer;
	} TSubPacketDGOfferCreate;

	typedef struct SSubPacketDGOfferCancel
	{
		DWORD dwOfferID;
		DWORD dwOwnerID;
		bool IsRemovingItem;
	} TSubPacketDGOfferCancel;

	typedef struct SSubPacketDGOfferNotified
	{
		DWORD dwOwnerID, dwOfferID;
	} TSubPacketDGOfferNotified;

	typedef struct SSubPacketDGOfferAccept
	{
		DWORD dwOwnerID, dwOfferID;
	} TSubPacketDGOfferAccept;

	typedef struct SSubPacketDGLoadTables
	{
		DWORD dwShopCount;
		DWORD dwOfferCount;
		DWORD dwAuctionCount;
		DWORD dwAuctionOfferCount;
	} TSubPacketDGLoadTables;

	typedef struct SSubPacketDGShopExpired
	{
		DWORD dwOwnerID;
	} TSubPacketDGShopExpired;

	typedef struct SSubPacketDGSafeboxAddItem
	{
		DWORD dwOwnerID, dwItemID;
		TItemInfoEx item;
	} TSubPacketDGSafeboxAddItem;

	typedef struct SSubPacketDGSafeboxAddValutes
	{
		DWORD dwOwnerID;
		TValutesInfo valute;
	} TSubPacketDGSafeboxAddValutes;

	typedef struct SSubPacketDGSafeboxLoad
	{
		DWORD dwOwnerID;
		TValutesInfo valute;
		DWORD dwItemCount;
	} TSubPacketDGSafeboxLoad;

	typedef struct SSubPacketDGSafeboxExpiredItem
	{
		DWORD dwOwnerID;
		DWORD dwItemID;
	} TSubPacketDGSafeboxExpiredItem;

	typedef struct SSubPacketDGAuctionCreate
	{
		TAuctionInfo auction;
	} TSubPacketDGAuctionCreate;

	typedef struct SSubPacketDGAuctionAddOffer
	{
		TAuctionOfferInfo offer;
	} TSubPacketDGAuctionAddOffer;

	typedef struct SSubPacketDGAuctionExpired
	{
		DWORD dwOwnerID;
	} TSubPacketDGAuctionExpired;
}
#endif

#ifdef ENABLE_BIOLOG_SYSTEM
typedef struct SBiologMissions
{
	BYTE bMission;
	bool bSubMission;
	DWORD dwNpcVnum;
	BYTE bRequiredLevel;
	DWORD iRequiredItem;
	WORD wRequiredItemCount;
	DWORD dwRequiredSubItem;
	time_t iCooldown;
	BYTE bChance;
} TBiologMissionsProto;

typedef struct SBiologRewards
{
	BYTE bMission;
	DWORD dwRewardItem;
	WORD wRewardItemCount;
	BYTE bApplyType[MAX_BONUSES_LENGTH];	//@fixme532
	long lApplyValue[MAX_BONUSES_LENGTH];
} TBiologRewardsProto;
#endif

#ifdef ENABLE_DUNGEON_RANKING
typedef struct SDungeonRanking
{
	DWORD	dwPlayerID;
	BYTE 	bDungeonID;
	
	DWORD	dwCompleteCount;
	DWORD	dwFastestTime;
	DWORD	dwHightestDamage;
} TDungeonRanking;

typedef struct SDungeonRankItem
{
	char szName[CHARACTER_NAME_MAX_LEN + 1];
	DWORD dwValue;
} TDungeonRankItem;

typedef struct SDungeonRankSet
{
	BYTE bDungeonID;
	BYTE bType;
	TDungeonRankItem rankItems[DUNGEON_RANKING_MAX_NUM];
} TDungeonRankSet;
#endif

#ifdef __MULTI_LANGUAGE_SYSTEM__
typedef struct SRequestChangeLanguage
{
	DWORD dwAID;
	BYTE bLanguage;
} TRequestChangeLanguage;
#endif

#ifdef ENABLE_ITEMSHOP
enum
{
	ITEMSHOP_LOAD,
	ITEMSHOP_LOG,
	ITEMSHOP_BUY,
	ITEMSHOP_DRAGONCOIN,
	ITEMSHOP_RELOAD,
	ITEMSHOP_LOG_ADD,
	ITEMSHOP_UPDATE_ITEM,
};
typedef struct SIShopData
{
	DWORD	id;
	DWORD	itemVnum;
	long long	itemPrice;
	int		topSellingIndex;
	BYTE	discount;
	int		offerTime;
	int		addedTime;
	long long	sellCount;
	int	week_limit;
	int	month_limit;
	int maxSellCount;
} TIShopData;

typedef struct SIShopLogData
{
	DWORD	accountID;
	char	playerName[CHARACTER_NAME_MAX_LEN+1];
	char	buyDate[21];
	int		buyTime;
	char	ipAdress[16];
	DWORD	itemID;
	DWORD	itemVnum;
	int		itemCount;
	long long	itemPrice;
} TIShopLogData;
#endif

#ifdef ENABLE_TELEPORT_SYSTEM
typedef struct STeleportData
{
	WORD wIndex;
	WORD wSubIndex;
	char szType[64];
	long lX, lY;
	BYTE bMiniLevel;
	BYTE bMaxLevel;
	DWORD dwPrice;
} TTeleportData;
#endif

#ifdef ENABLE_EVENT_MANAGER
typedef struct event_struct_
{
	WORD	eventID;
	BYTE	eventIndex;
	int		startTime;
	int		endTime;
	BYTE	empireFlag;
	BYTE	channelFlag;
	DWORD	value[4];
	bool	eventStatus;
	bool	eventTypeOnlyStart;
	char	startTimeText[25];
	char	endTimeText[25];
}TEventManagerData;
enum
{
	EVENT_MANAGER_LOAD,
	EVENT_MANAGER_EVENT_STATUS,
	EVENT_MANAGER_REMOVE_EVENT,
	EVENT_MANAGER_UPDATE,

	BONUS_EVENT = 1,
	DOUBLE_BOSS_LOOT_EVENT,
	DOUBLE_METIN_LOOT_EVENT,
	MOONLIGHT_EVENT,
	HALLOWEEN_EVENT,
	EXP_EVENT,
	ITEM_DROP_EVENT,
	YANG_DROP_EVENT,
	EVENT_MINI_GAME_RUMI,
	EVENT_FISH_EVENT,
	EVENT_MINI_GAME_CATCHKING,
	EVENT_MINI_GAME_BNW,
};
#endif

#ifdef __FAKE_PLAYER__
//Game -> DB
typedef struct SPacketGDFakePlayer
{
	uint8_t	 bSubheader;
} TPacketGDFakePlayer;

enum EFakePlayerGDSubheaders
{
	FAKE_PLAYER_SUBHEADER_GD_LOGIN,
	FAKE_PLAYER_SUBHEADER_GD_LOGOUT,
};

typedef struct SFakePlayerLoginData
{
	char	szName[CHARACTER_NAME_MAX_LEN + 1];
	long 	lMapIndex;
	long 	lX;
	long 	lY;
	int32_t	iRotation;
} TFakePlayerLoginData;

typedef struct SFakePlayerLogoutData
{
	char	szName[CHARACTER_NAME_MAX_LEN + 1];
} TFakePlayerLogoutData;

//DB -> Game
typedef struct SPacketDGFakePlayer
{
	uint8_t	 bSubheader;
} TPacketDGFakePlayer;

enum EFakePlayerDGSubheaders
{
	FAKE_PLAYER_SUBHEADER_DG_LOGIN,
	FAKE_PLAYER_SUBHEADER_DG_LOGOUT,
	FAKE_PLAYER_SUBHEADER_DG_ALREADY_EXISTS,
	FAKE_PLAYER_SUBHEADER_DG_DONT_EXISTS,
};

typedef struct SFakePlayerItemData
{
	uint8_t bWearPos;
	uint32_t dwVnum;
	long alSockets[ITEM_SOCKET_MAX_NUM];		
	TPlayerItemAttribute aAttr[ITEM_ATTRIBUTE_MAX_NUM];
} TFakePlayerItemData;
#endif

#ifdef __SKILL_COLOR_SYSTEM__
typedef struct
{
	DWORD	player_id;
	DWORD	dwSkillColor[ESkillColorLength::MAX_SKILL_COUNT + ESkillColorLength::MAX_BUFF_COUNT][ESkillColorLength::MAX_EFFECT_COUNT];
} TSkillColor;
#endif

#ifdef ENABLE_MULTI_FARM_BLOCK
typedef struct SMultiFarm
{
	DWORD	playerID;
	bool	farmStatus;
	BYTE	affectType;
	int		affectTime;
	char	playerName[CHARACTER_NAME_MAX_LEN+1];
	SMultiFarm(DWORD id_, const char* playerName_, bool status_, BYTE type_, int time_) : playerID(id_), farmStatus(status_), affectType(type_), affectTime(time_){
		strlcpy(playerName, playerName_, sizeof(playerName));
	}
}TMultiFarm;
#endif

#pragma pack()
#endif
//martysama0134's 2022
