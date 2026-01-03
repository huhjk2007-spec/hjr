#ifndef __INC_METIN2_COMMON_DEFINES_H__
#define __INC_METIN2_COMMON_DEFINES_H__
#pragma once
//////////////////////////////////////////////////////////////////////////
// ### Standard Features ###
//#define ENABLE_NEW_DUEL
//#define NEW_DUEL_MAP1 63
//#define NEW_DUEL_MAP2 61
//#define NEW_DUEL_MAP3 27
//#define NEW_DUEL_MAP4 362
//#define NEW_DUEL_MAP5 363
//#define NEW_DUEL_MAP6 401
#define _IMPROVED_PACKET_ENCRYPTION_
#define __PET_SYSTEM__
#define __UDP_BLOCK__
#define ENABLE_FULL_GUILD									// [لفل 20 عند انشاء الرابطة]
//#define ENABLE_REWARD_SYSTEM
// #define __BL_KILL_BAR__ 
#define pvp_manger
//#define ENABLE_QUEST_CATEGORY
//#define DISABLE_EMPIRE_DAMAGE_BONUS
/******************* CONTROL SYSTEM *******************/
#define PARTY_WAR_MAP 410											// ماب حرب المجموعات
#define ENABLE_PARTY_WAR
#define ENABLE_ADMIN_BAN_MANAGER/**
	0: حظر/فك شات
	1: حظر/فك لاعب
	2: حظر/فك مؤقت
	3: حظر/فك جميع الحسابات
	4: حظر/فك نهائي
	5: حظر ملفات نهائي
**/
#define ENABLE_ATTACK_OPTIMAIZATION
/******************* CONTROL SYSTEM *******************/
#define ENABLE_VERSION_CHECK
#ifdef ENABLE_VERSION_CHECK
	#define LOGIN_VERSION_KEY "16022172"
#endif
// Constant elements
enum eCommonDefines {
	MAP_ALLOW_LIMIT = 32, // 32 default
	//---------------------//
	// Map index
	METIN2_MAP_N_FLAME_DRAGON = 356,
	METIN2_MAP_DEFENSEWAVE = 358,

	// ENABLE_GOLD_REWARD_RENEWAL
	GetGoldMultipler = 3,
};
// ### END Standard Features ###
/*################################# Character Features #########################*/
#define ENABLE_WOLFMAN_CHARACTER
#ifdef ENABLE_WOLFMAN_CHARACTER
#define USE_MOB_BLEEDING_AS_POISON
#define USE_MOB_CLAW_AS_DAGGER
#define USE_ITEM_BLEEDING_AS_POISON
#define USE_ITEM_CLAW_AS_DAGGER
#define USE_WOLFMAN_STONES
#define USE_WOLFMAN_BOOKS
#endif
/*################################# Character Features #########################*/
/*################################# New Features ###############################*/
#define ENABLE_D_NJGUILD
#define ENABLE_FULL_NOTICE
#define ENABLE_NEWSTUFF
#define ENABLE_PORT_SECURITY
#define ENABLE_BELT_INVENTORY_EX
#define ENABLE_CMD_WARP_IN_DUNGEON
#define ENABLE_ITEM_ATTR_COSTUME
// #define ENABLE_SEQUENCE_SYSTEM
#define ENABLE_PLAYER_PER_ACCOUNT5
#define ENABLE_DICE_SYSTEM
#define ENABLE_EXTEND_INVEN_SYSTEM
#define DISABLE_STOP_RIDING_WHEN_DIE //	if DISABLE_TOP_RIDING_WHEN_DIE is defined, the player doesn't lose the horse after dying
#define ENABLE_QUEST_DIE_EVENT
#define ENABLE_QUEST_BOOT_EVENT
#define ENABLE_QUEST_DND_EVENT
#define ENABLE_HIGHLIGHT_NEW_ITEM //if you want to see highlighted a new item when dropped or when exchanged
#define WJ_ENABLE_TRADABLE_ICON
#define __QUEST_RENEWAL__ // Quest Page Renewal
#define __PENDANT_SYSTEM__ // Talisman Elements
#define ENABLE_EXTENDED_PET_SYSTEM
#define ENABLE_REMOVE_LIMIT_GOLD
#define __NEW_EXCHANGE_WINDOW__
#define ENABLE_RENEWAL_SHOPEX
#define ENABLE_ENTITY_PRELOADING // Preload all npcs/mobs in map to prevent micro freezes when meeting a new entity
#define __CHATTING_WINDOW_RENEWAL__ // Reworked chat window with settings.
#define __ITEM_APPLY4__ // Extended Apply Bonus (4)
//#define ENABLE_BLOCK_MOUNT_DUNGEON
#define __ITEM_SOCKET5__ // Extended Item Sockets (5)
#define __BLEND_AFFECT__ // Blend Affects w/ Icon
#define __EXTENDED_BLEND_AFFECT__ // Extended Blend Item Affect
#define SKILL_COOLTIME_UPDATE
#define ENABLE_FLUSH_AT_SHUTDOWN
#define ITEM_CHECKINOUT_UPDATE
#define ENABLE_GLOVE_SYSTEM
#define __GACHA_SYSTEM__
//#define ENABLE_CHANGE_STONE_SHAPE
#define __EFFECT_SYSTEM__
#define __EXTENDED_ITEM_AWARD__ // Extended Item Award
#define __DS_GRADE_MYTH__ 
#define __DS_CHANGE_ATTR__ // Dragon Soul Change Attribute
#define ENABLE_RESEARCHER_ELIXIR_FIX				// ENABLE_BIOLOG_SYSTEM
#define ENABLE_DESTROY_SYSTEM						// Drop Items Zerstِren System
#define ENABLE_SELL_SYSTEM
#define __BL_PARTY_POSITION__
#define BL_AUTOMATIC_OXEVENT
#define BL_REMOTE_SHOP
#define ENABLE_CASH_MONEY
#define ENABLE_GOLD_REWARD_RENEWAL					// RewardGold Function Renewal
#define ENABLE_STATUS_UP_RENEWAL									// Fast status up system
#define __HIDE_COSTUME_SYSTEM__ // < Hide costume parts
#define __BINARY_ATLAS_MARK_INFO__
#define ENABLE_COSTUME_PET_SKIN
#define ENABLE_STARTING_ITEMS
#define ENABLE_ITEMSHOP
#define ENABLE_ITEMSHOP_TO_INVENTORY//buying item directly from inventory
#define __INVENTORY_BUFFERING__
#define ENABLE_UNIQUE_POINT
#define __ALIGNMENT_AFFECT__
#define ENABLE_TELEPORT_SYSTEM
#define __ENABLE_DS_REFINE_ALL__
#define __AUTO_QUQUE_ATTACK__
#define ENABLE_TITLE_SYSTEM
//#define ENABLE_EXPRESSING_EMOTION
//#define __RENEWAL_DISPEL_EFFECT__
/*################################# New Features ###############################*/
/*################################# New System	 ###############################*/
#define ENABLE_ACCE_COSTUME_SYSTEM //fixed version
// #define USE_ACCE_ABSORB_WITH_NO_NEGATIVE_BONUS //enable only positive bonus in acce absorb
//#define ENABLE_SHADOW_BONUS
#define ENABLE_MOUNT_COSTUME_SYSTEM
#define ENABLE_WEAPON_COSTUME_SYSTEM
#define __AURA_SYSTEM__
#define ENABLE_MAGIC_REDUCTION_SYSTEM
#ifdef ENABLE_MAGIC_REDUCTION_SYSTEM
#define USE_MAGIC_REDUCTION_STONES
#endif
// #define ENABLE_SPECIAL_INVENTORY
#define __ELEMENT_SYSTEM__ // Element System
#define ENABLE_TARGET_HP_VIEW
#define ENABLE_QUIVER_SYSTEM
#define ENABLE_TARGET_INFORMATION_SYSTEM				// Target Mob Info
#define __MOVE_CHANNEL__ // Move Game Channel
#define ENABLE_CUBE_RENEWAL	// Official Cube system
#define ENABLE_DUNGEON_INFO_SYSTEM // List of all avaiable dungeons.
#define ENABLE_PLAYER_RANK
#define ENABLE_SWITCHBOT		// Switchbot System
/*offline shop system*/
#define ENABLE_IRA_REWORK
#define __ENABLE_NEW_OFFLINESHOP__
#ifdef __ENABLE_NEW_OFFLINESHOP__
	#define ENABLE_NEW_OFFLINESHOP_RENEWAL
	#define __ENABLE_NEW_SHOP_IN_CITIES__
	#define ENABLE_NEW_OFFLINESHOP_LOGS
	#ifdef ENABLE_OFFLINESHOP_DEBUG
		#ifdef __WIN32__
			#define OFFSHOP_DEBUG(fmt , ...) sys_log(0,"%s:%d >> " fmt , __FUNCTION__ , __LINE__, __VA_ARGS__)
		#else
			#define OFFSHOP_DEBUG(fmt , args...) sys_log(0,"%s:%d >> " fmt , __FUNCTION__ , __LINE__, ##args)
		#endif
	#else
		#define OFFSHOP_DEBUG(...)   
	#endif
#endif
#define ENABLE_BIOLOG_SYSTEM						// BioLog System
#define ENABLE_DUNGEON_RANKING
/*offline shop system*/
#define __MULTI_LANGUAGE_SYSTEM__
#define __ENABLE_SHAMAN_SYSTEM__
#define ENABLE_ITEM_TOGGLE
#ifdef ENABLE_ITEM_TOGGLE
	#define ENABLE_TOGGLE_MOUNT
#endif
#define ENABLE_GEM_SYSTEM							// Gaya
#ifdef ENABLE_GEM_SYSTEM
	#define ENABLE_GEM_SHOP
#endif
#define ENABLE_EVENT_MANAGER
//#define ENABLE_REWARD_SYSTEM
/*################################# New System	 ###############################*/
#define ENABLE_SPECIAL_COSTUME_ATTR
#define ENABLE_GLOBAL_CHAT // AKTIVIERT DEN GLOBAL CHAT
#define BL_OFFLINE_MESSAGE
/*################KILL_EFFECT&&BAR#################*/
//#define KILL_EFFECT_SYSTEM
//#define GM_NEW_AFFECTS
/*################################# Dungeons   #################################*/
#define __SHIP_DEFENSE__ // Ship Defense (Hydra Dungeon)
#define __TEMPLE_OCHAO__ // Temple of the Ochao
#define __EREBUS_DUNGEON__ // Erebus Dungeon
#define __GUILD_DRAGONLAIR_PARTY_SYSTEM__ // Guild Dragon Lair Party
#if defined(__GUILD_DRAGONLAIR_PARTY_SYSTEM__)
	#define __GUILD_DRAGONLAIR__ // Guild Dragon Lair Dungeon
	#if defined(__GUILD_DRAGONLAIR__)
		#define GUILD_DRAGONLAIR_DESTROY_STATUE_GM
		#define GUILD_DRAGONLAIR_LAZER_EFFECT_75HP
		#define GUILD_DRAGONLAIR_LAZER_EFFECT_50HP
	#endif
#endif
/*################################# Dungeons   #################################*/
#define ENABLE_SKILL_COLOR_TICKET // Skill color system
#define __SKILL_COLOR_SYSTEM__ // Skill color system
/*################################# Mini-Games   #################################*/
#define ENABLE_EVENTS
#ifdef ENABLE_EVENTS
	#define ENABLE_MINI_GAME								// Header of MiniEvents
	#define __MINI_GAME_RUMI__
	#define ENABLE_FISH_EVENT								// Fischpuzzle
	#define ENABLE_MINI_GAME_CATCH_KING						// Schnapp den Kِnig
	#define ENABLE_MINI_GAME_BNW							// Black 'n White
#endif
/*################################# Mini-Games   #################################*/
#define ENABLE_MULTI_FARM_BLOCK		//[منع تعدد الزراعة]
/*################################# Fixes	   #################################*/
#define __ENABLE_KILL_EVENT_FIX__ //if you want to fix the 0 exp problem about the when kill lua event (recommended)
#define ENABLE_CUBE_ATTR_SOCKET		// Official Cube system fix
#define ENABLE_FORCE2MASTERSKILL	// When add 17 points to skill force master
#define ENABLE_PARTY_EXP_FIX		// implementation of party exp
#define ENABLE_STACKABLES_STONES
#define __IMPROVED_HANDSHAKE_PROCESS__
#define ENABLE_FIX_AFFECTS_LAG
/*################################# Fixes	   #################################*/
/*################################# Debugging  #################################*/
// #define ENABLE_SYSLOG_PACKET_SENT // debug purposes
/*################################# Debugging  #################################*/


// نظام أزياء المهارات
#define __SKILL_COSTUME__


#endif
//martysama0134's 2022
