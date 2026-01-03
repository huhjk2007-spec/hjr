#pragma once

#define ENABLE_VERSION_CHECK
#ifdef ENABLE_VERSION_CHECK
	#define LOGIN_VERSION_KEY "16022172"
#endif
#define ENABLE_GUILD_WAR_BOARD
/*################################# SLAYERPRO ##########################*/
//#define ENABLE_NEW_DUEL									// ‰Ÿ«„ «·„»«—“«  «·„ÿÊ—
#define ENABLE_LOADING_PERFORMANCE						//  Õ”Ì‰ ÃÊœ… «·ﬂ·«Ì‰ 
#define ENABLE_RESIST_MONSTER							// œ›«⁄ ÷œ «·ÊÕÊ‘
#define ENABLE_ADMIN_BAN_MANAGER						// ‰Ÿ«„ «·ÕŸ— «·ÃœÌœ
#define ENABLE_CONFIG_MODULE							//  Õ”Ì‰«  ·«⁄œ«œ«  «··⁄»…
#define __ENABLE_WEATHER_SYSTEM__						// ‰Ÿ«„ «·ÿﬁ” ﬂ«„·
#define __ENABLE_EFFECT_HIDE__							// ‰Ÿ«„ ≈Œ›«¡ «· √ÀÌ—« 
#define ENABLE_HIDE_EFFECTS_BY_DISTANCE					// ≈Œ›«¡ «· √ÀÌ—« 
#define ENABLE_HIDE_ENTITY_BY_DISTANCE					// ≈Œ›«¡ «·‘Œ’Ì«  «·€Ì— ·«⁄»…
#define ENABLE_HIDE_NAME_BY_DISTANCE					// ≈Œ›«¡ «·√”„«¡
#define ENABLE_HIDE_SHOPNAME_BY_DISTANCE				// ≈Œ›«¡ √”„«¡ «·„ «Ã—
#define ENABLE_BUFFI_HIDE_SYSTEM						// ≈Œ›«¡ «·‘«„«‰ «·„”«⁄œ
#define ENABLE_MODELS_HIDE_SYSTEM						// ≈Œ›«¡ «·„Êœ·« 
#define ENABLE_HIDE_PC_OUTLINE							// ≈Œ›«¡ Ÿ· «”„ «··«⁄»
#define ENABLE_HIDE_NPC_OUTLINE							// ≈Œ›«¡ Ÿ· √”„«¡ «·‘Œ’Ì«  «·€Ì— ·«⁄»…
#define ENABLE_MAP_OBJECT_OPTIMIZATION					// ≈Œ›«¡ «· Terrain
//#define ENABLE_DUNGEON_COOL_TIME						//dungeon cooldown by slayer
#define __RENEWAL_NOTICE__								// ‘ﬂ· «·«⁄·«‰ «·„ÿÊ—
#define ENABLE_EFFECT_DAMAGE_CRITICAL_AND_PENETRATE
#define ENABLE_EFFECT_TARGET_CRITICAL_AND_PENETRATE
#define ENABLE_EFFECT_DAMAGE_CRITICAL
#define ENABLE_EFFECT_TARGET_CRITICAL
#define ENABLE_EFFECT_DAMAGE_PENETRATE
#define ENABLE_EFFECT_TARGET_PENETRATE
#define ENABLE_EFFECT_DAMAGE_POISON
#define ENABLE_EFFECT_DAMAGE_FIRE
#define ENABLE_EFFECT_DAMAGE_BLEEDING
#define __AUTO_QUQUE_ATTACK__							// ÕœÌœ «·„« Ì‰« 
#ifdef __AUTO_QUQUE_ATTACK__							// ÕœÌœ «·„« Ì‰« 
#define MAX_AUTO_FARM_QUQUE 10							// ÕœÌœ «·„« Ì‰« 
#endif													// ÕœÌœ «·„« Ì‰« 
#define ENABLE_ITEMSHOP									//„ Ã— «·»‰Êœ ﬂ«·—”„Ì
#define __INVENTORY_BUFFERING__
#define __BL_CLIP_MASK__
// #define ENABLE_ALIGNMENT_AFFECT							//„„Ì“«  «· ’‰Ì›
#define ENABLE_NPC_WITHOUT_COLLISIONS					// ŒÿÌ «·‘Œ’Ì«  «·€Ì— ·«⁄»…
#define ENABLE_MONSTER_WITHOUT_COLLISIONS				// ŒÿÌ «·ÊÕÊ‘
#define ENABLE_QUEST_WIDTH_EXPANSION					// „ﬁÌ«” ﬂÊÌ”  «·—”„Ì
/*################################# Anti-Cheats       #################################*/
#define ENCODE_ATTACK_CODE 96421
#define ENCODE_KEY_STATE 41287
#define ENCODE_POS_CODE 41285
#define ENCODE_FIND_CODE 96421
/*################################# Anti-Cheats           ################################*/
#define ENABLE_MULTI_FARM_BLOCK							//[„‰⁄  ⁄œœ «·“—«⁄…]
#define ENABLE_SLOT_COVER_TRAFFIC_LIGHTS
#define ENABLE_SKILL_COLOR_SYSTEM						//[√·Ê«‰ «·„Â«—« ]
//#define ENABLE_GUILD_WAR_BOARD						//[„ﬁÌ«” Õ—» «·—Ê«»ÿ]
/*################################# SLAYERPRO #########################*/
// ### Default Ymir Macros ###
#define LOCALE_SERVICE_EUROPE
#define ENABLE_COSTUME_SYSTEM
#define ENABLE_ENERGY_SYSTEM
#define ENABLE_DRAGON_SOUL_SYSTEM
#define ENABLE_NEW_EQUIPMENT_SYSTEM
#define ENABLE_PACK_GET_CHECK
/*################################# Default Ymir Macros #########################*/
/*################################# Character Features ##########################*/
#define ENABLE_PLAYER_PER_ACCOUNT5
#define ENABLE_WOLFMAN_CHARACTER
/*################################# Character Features #########################*/
/*################################# New Features ###############################*/
#define ENABLE_DISCORD_RPC
#define ENABLE_LEVEL_IN_TRADE
#define ENABLE_DICE_SYSTEM
#define ENABLE_EXTEND_INVEN_SYSTEM
#define ENABLE_LVL115_ARMOR_EFFECT
#define ENABLE_USE_COSTUME_ATTR
#define ENABLE_CANSEEHIDDENTHING_FOR_GM
#define WJ_SHOW_MOB_INFO
#ifdef WJ_SHOW_MOB_INFO
#define ENABLE_SHOW_MOBAIFLAG
#define ENABLE_SHOW_MOBLEVEL
#endif
#define ENABLE_RUN_MOUSE_WHEEL
#define ENABLE_HIGHLIGHT_NEW_ITEM			// if you want to see highlighted a new item when dropped or when exchanged.
#define ENABLE_EMOJI_SYSTEM					// it shows emojis in the textlines.
#define ENABLE_EXTRA_EVENT_FUNCTIONS		// New Event Function Used in Minigames .
#define WJ_ENABLE_TRADABLE_ICON				// Tradable icon it's a feature colored slots when Some Flags active.
#define ENABLE_QUEST_RENEWAL				// Quest Renewal it's a New gui with Category missions.
#define __BL__DETAILS_UI__					// Details UI it's a Gui for show your Point Bonuses .
#define ENABLE_PENDANT						// Pendent is new Item type.
#define ENABLE_FOV_OPTION					// M2 Field of View (FoV) Game Option.
#define ENABLE_REMOVE_LIMIT_GOLD			// Unlimited Yang.
#define ENABLE_NEW_EXCHANGE_WINDOW			// New Gui For Exchange Window.
#define ENABLE_MOB_SCALE_SYSTEM				// if you want to use scalling for mobs, You can add it to "locale/xx/Mob_scale.txt"
#define ENABLE_MOB_SPECULAR_SYSTEM			// Mob Specular system
#define ENABLE_ENTITY_PRELOADING			// Preload all npcs/mobs in map to prevent micro freezes when meeting a new entity.
#define ENABLE_CHATTING_WINDOW_RENEWAL		// Reworked chat window with settings.
#define ENABLE_ITEM_APPLY4					// Extended Apply Bonus (4).
#define ENABLE_SECOND_GUILDRENEWAL_SYSTEM	// Official guild gui.
#define ENABLE_ITEM_SOCKET5					// Extended Item Sockets (5).
#define ENABLE_SLOT_COVER_IMAGE_SYSTEM		// if you want to use small icons on item slots .
#define SKILL_COOLTIME_UPDATE				// Reset skill cooltime when player is dead.
#define ITEM_CHECKINOUT_UPDATE				// Checkout/in item by Mouse Right Click.
#define ENABLE_GLOVE_SYSTEM
#define ENABLE_MOVING_UI_CLASS
#define ENABLE_EFFECT_SYSTEM
#define WJ_MULTI_TEXTLINE
#define ENABLE_EXTENDED_PET_SYSTEM
#define ENABLE_DOTTED_DAMAGE
#define ENABLE_DS_GRADE_MYTH				// Dragon Soul Mythical Grade
#define ENABLE_DS_CHANGE_ATTR				// Dragon Soul Change Attribute
#define ENABLE_DESTROY_SYSTEM				// Drop Items Zerstˆren System
#define ENABLE_INBBUILD_ANIMATION				// Drop Items Zerstˆren System
#define  __BL_PARTY_POSITION__ 
#define  ENABLE_AFFECT_CHECKER 
#define BL_REMOTE_SHOP
#define ENABLE_ALPHA_GUI
#define ENABLE_NPC_WEAR_ITEM
#define ENABLE_HIDE_COSTUME_SYSTEM
#define ENABLE_ATLAS_MARK_INFO
#define ENABLE_GEM_SYSTEM
#ifdef ENABLE_GEM_SYSTEM
	#define ENABLE_GEM_SHOP
#endif
#define ENABLE_RT_EXTENSION
#define ENABLE_TELEPORT_SYSTEM
//#define ENABLE_HITBOX
#define ENABLE_WIKI
#define ENABLE_DS_REFINE_ALL
#define __DISABLE_LOD_LOADING__
#define IMPROVE_ENTITY_FREEZE
/*################################# New System	 ###############################*/
#define ENABLE_MAGIC_REDUCTION_SYSTEM
#define ENABLE_MOUNT_COSTUME_SYSTEM
#define ENABLE_WEAPON_COSTUME_SYSTEM
#define ENABLE_ACCE_COSTUME_SYSTEM			// if is define ENABLE_ACCE_COSTUME_SYSTEM the players can use shoulder sash.
#define ENABLE_OBJ_SCALLING					// if you want to use object scaling.
#define BL_OFFLINE_MESSAGE
// #define USE_ACCE_ABSORB_WITH_NO_NEGATIVE_BONUS
#define ENABLE_678TH_SKILL					// 
#define ENABLE_AURA_COSTUME_SYSTEM			// Can Player using Aura outfit.
// #define ENABLE_SPECIAL_INVENTORY			// Special Inventory is Extra Inventoryes (Defualt - Stone - Book - UpgradeItems).
#define ENABLE_ELEMENT_ADD					// Element it feature to show you Mob Element / And New Element Bonuses .
#define ENABLE_TARGET_HP_VIEW				// Target Hp View.
#define ENABLE_CUBE_RENEWAL					// Offical Cube system.
#define ENABLE_MOVE_CHANNEL					// Switch channel .
#define ENABLE_RENEWAL_SHOPEX				// New Methods For Shop .
#define ENABLE_SHINING_SYSTEM				// Effect Table from locale.
#define ENABLE_TARGET_INFORMATION_SYSTEM	// Filter picking item drop.
#define __BL_PICK_FILTER__					// You can Filter item from ground.
#define __BL_CHEST_DROP_INFO__				// You can see Chest Info.
#define ENABLE_DUNGEON_INFO_SYSTEM			// list all Avaible dungeon.
#define ENABLE_RENDER_TARGET				// Render target models.
#define ENABLE_QUIVER_SYSTEM				// Unlimited Arrows.
#define ENABLE_EVENT_MANAGER
#define ENABLE_PLAYER_RANK
#define ENABLE_SWITCHBOT
#define __ENABLE_NEW_OFFLINESHOP__			// New OfflineShop System 
#define __ENABLE_NEW_SHOP_IN_CITIES__
#define ENABLE_OFFLINESHOP_REWORK
#define ENABLE_OFFLINESHOP_DEBUG
#if defined(ENABLE_OFFLINESHOP_DEBUG) && (defined( _DEBUG ) || defined(ENABLE_LOG_CONSOLE))
	#define OFFSHOP_DEBUG(fmt , ...) Tracenf("%s:%d >> " fmt , __FUNCTION__ , __LINE__, __VA_ARGS__)
#else
	#define OFFSHOP_DEBUG(...)   
#endif
#define ENABLE_BIOLOG_SYSTEM
#define ENABLE_DUNGEON_RANKING
#define ENABLE_MULTILANGUAGE_SYSTEM
#define __ENABLE_SHAMAN_SYSTEM__
#ifdef __ENABLE_SHAMAN_SYSTEM__
#define SHAMAN_MOB_VNUM 34463
#endif
#define ENABLE_ITEM_TOGGLE_SYSTEM
#define ENABLE_TITLE_SYSTEM
/*################################# New System #################################*/
#define ENABLE_SPECIAL_COSTUME_ATTR
/*################################# EFFCET_KILL System #################################*/
/*################################# Dungeons   #################################*/
#define ENABLE_SHIP_DEFENSE					// Ship Defense (Hydra Dungeon).
#define ENABLE_EREBUS_DUNGEON				// Official Jatun.
#define ENABLE_GUILD_DRAGONLAIR_PARTY_SYSTEM	// Guild Dragon Lair Party.
#define ENABLE_GUILD_DRAGONLAIR_SYSTEM		// Guild Dragon Lair Dungeon.
#if defined(ENABLE_GUILD_DRAGONLAIR_SYSTEM)
#define GUILD_DRAGONLAIR_STONE 6118			// Guild Dragon Lair Statue VNum.
#endif
/*################################# Dungeons   #################################*/
/*################################# Mini-Game   #################################*/
#define ENABLE_EVENTS
#ifdef ENABLE_EVENTS
#define ENABLE_MINI_GAME_RUMI
#define ENABLE_FISH_EVENT								// Fischpuzzle
#define ENABLE_MINI_GAME_CATCH_KING
#define ENABLE_MINI_GAME_BNW							// Black 'n White
#endif
//#define ENABLE_REWARD_SYSTEM
/*################################# Mini-Game   #################################*/
/*################################# Fixes	   #################################*/
#define ENABLE_STEALTH_FIX					// Fix Effect When Ninja or GM using INVISIBILITY Mode (Affect).
#define ENABLE_FOG_FIX						// A new option about fog ingame from Gameforge..
#define ENABLE_RACE_HEIGHT_RENEWAL			// Fix race height renewal.
#define ENABLE_SLOT_WINDOW_EX
#define ENABLE_TEXT_LEVEL_REFRESH
#define ENABLE_FIX_MOBS_LAG
#define ENABLE_FIX_AFFECTS_LAG
/*################################# Fixes	   #################################*/
//#define __USE_CYTHON__
/*################################# Debugging  #################################*/
// #define ENABLE_PRINT_RECV_PACKET_DEBUG
/*################################# Debugging  #################################*/


// ‰Ÿ«„ √“Ì«¡ «·„Â«—« 
#define ENABLE_SKILL_COSTUME_SYSTEM		

#ifdef ENABLE_SKILL_COSTUME_SYSTEM
	#define SKILL_COSTUME_EFFECT_COUNT 1
#endif
