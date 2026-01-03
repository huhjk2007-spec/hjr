#include "stdafx.h"
#include "MeleyLair.h"

#if defined(__GUILD_DRAGONLAIR__)

#include "db.h"
#include "log.h"
#include "item.h"
#include "char.h"
#include "utils.h"
#include "party.h"
#include "regen.h"
#include "config.h"
#include "packet.h"
#include "motion.h"
#include "item_manager.h"
#include "guild_manager.h"
#include "start_position.h"
#include "locale_service.h"
#include <boost/lexical_cast.hpp>

namespace MeleyLair
{
	int stoneSpawnPos[MOBCOUNT_RESPAWN_STONE_STEP2][2] =
	{
		{ 140, 131 },
		{ 130, 122 },
		{ 121, 128 },
		{ 128, 140 }
	};

	int monsterSpawnPos[MOBCOUNT_RESPAWN_COMMON_STEP][2] =
	{
		{ 140, 131 },
		{ 130, 122 },
		{ 121, 128 },
		{ 128, 140 },
		{ 128, 142 },
		{ 128, 131 },
		{ 135, 130 },
		{ 141, 126 },
		{ 128, 122 },
		{ 117, 127 },
		{ 118, 136 },
		{ 126, 142 }
	};
	
	void RemoveStatueAffects(LPCHARACTER ch)
	{
		ch->RemoveAffect(AFFECT_STATUE_1);
		ch->RemoveAffect(AFFECT_STATUE_2);
		ch->RemoveAffect(AFFECT_STATUE_3);
		ch->RemoveAffect(AFFECT_STATUE_4);
	}

	struct FNotice
	{
		FNotice(const char* psz) : m_psz(psz) {}
		void operator() (LPENTITY ent)
		{
			if (ent->IsType(ENTITY_CHARACTER))
			{
				LPCHARACTER pkChar = (LPCHARACTER)ent;
				pkChar->ChatPacket(CHAT_TYPE_NOTICE, "%s", m_psz);
			}
		}

		const char* m_psz;
	};

	struct FExitAndGoTo
	{
		FExitAndGoTo() {};
		void operator()(LPENTITY ent)
		{
			if (ent->IsType(ENTITY_CHARACTER))
			{
				LPCHARACTER pkChar = (LPCHARACTER)ent;
				if (pkChar->IsPC())
				{
					PIXEL_POSITION posSub = CMgr::instance().GetSubXYZ();
					if (!posSub.x)
						pkChar->WarpSet(EMPIRE_START_X(pkChar->GetEmpire()), EMPIRE_START_Y(pkChar->GetEmpire()));
					else
						pkChar->WarpSet(posSub.x, posSub.y);
				}
			}
		}
	};

	struct FKillFinalMonsterSectree
	{
		void operator () (LPENTITY ent)
		{
			if (ent && ent->IsType(ENTITY_CHARACTER))
			{
				LPCHARACTER ch = dynamic_cast<LPCHARACTER>(ent);
				if (!ch)
					return;

				if (ch->GetRaceNum() == BOSS_VNUM)
					return;

				if (ch->IsMonster())
					ch->DeadNoReward();
			}
		}
	};

	EVENTINFO(r_meleystatues_info)
	{
		bool bFirst;
		CMgrMap* pMap;
	};

	EVENTFUNC(r_meleystatues_event)
	{
		r_meleystatues_info* pEventInfo = dynamic_cast<r_meleystatues_info*>(event->info);
		if (pEventInfo)
		{
			if (pEventInfo->bFirst)
			{
				CMgrMap* pMap = pEventInfo->pMap;
				if (pMap)
					pMap->DungeonResult();
			}
			else
			{
				pEventInfo->bFirst = true;
				return PASSES_PER_SEC((DWORD)(MeleyLair::TIME_LIMIT_TO_KILL_STATUE));
			}
		}

		return 0;
	}

	EVENTINFO(r_meleylimit_info)
	{
		bool bWarp;
		CMgrMap* pMap;
	};

	EVENTFUNC(r_meleylimit_event)
	{
		r_meleylimit_info* pEventInfo = dynamic_cast<r_meleylimit_info*>(event->info);
		if (pEventInfo)
		{
			CMgrMap* pMap = pEventInfo->pMap;
			if (pMap)
			{
				if (pEventInfo->bWarp)
					pMap->EndDungeonWarp();
				else
					pMap->EndDungeon(false, false);
			}
		}

		return 0;
	}

	EVENTINFO(r_meleyspawn_info)
	{
		CMgrMap* pMap;
		bool bFirst;
		BYTE bStep;
		DWORD dwTimeReload, dwMobVnum, dwMobCount;
	};

	EVENTFUNC(r_meleyspawn_event)
	{
		r_meleyspawn_info* pEventInfo = dynamic_cast<r_meleyspawn_info*>(event->info);
		if (!pEventInfo)
			return 0;

		CMgrMap* pMap = pEventInfo->pMap;
		if (!pMap)
			return 0;

		if (!pMap->GetMapSectree())
			return 0;

		DWORD dwTimeReload = pEventInfo->dwTimeReload, dwMobVnum = pEventInfo->dwMobVnum, dwMobCount = pEventInfo->dwMobCount;
		size_t mob_count = SECTREE_MANAGER::instance().GetMonsterCountInMap(pMap->GetMapIndex(), dwMobVnum, true);
		bool bRespawnCommon = dwMobCount > mob_count ? true : false;
		if (bRespawnCommon)
		{
			DWORD dwDiff = dwMobCount - mob_count;
			for (DWORD i = 0; i < dwDiff; ++i)
			{
				DWORD dwRandom = number(3, 10);
				pMap->Spawn(dwMobVnum, monsterSpawnPos[i][0], monsterSpawnPos[i][1] + dwRandom, 0);
			}
		}

		if ((pEventInfo->bStep == 2) || (pEventInfo->bStep == 3))
		{
			size_t stones_count = SECTREE_MANAGER::instance().GetMonsterCountInMap(pMap->GetMapIndex(), (DWORD)(MeleyLair::MOBVNUM_RESPAWN_STONE_STEP2), true);
			if (stones_count == 0)
			{
				DWORD dwTime = get_global_time();
				if (dwTime >= pMap->GetLastStoneKilledTime())
				{
					for (DWORD i = 0; i < MOBCOUNT_RESPAWN_STONE_STEP2; ++i)
					{
						DWORD dwRandom = number(3, 10);
						pMap->Spawn((DWORD)(MeleyLair::MOBVNUM_RESPAWN_STONE_STEP2), stoneSpawnPos[i][0], stoneSpawnPos[i][1] + dwRandom, 0);
					}

					if (pEventInfo->bStep == 3)
					{
						for (auto i = 0; i < 4; ++i)
						{
							if (!pMap->GetStatueChar(i)->FindAffect(AFFECT_STATUE_3))
							{
								RemoveStatueAffects(pMap->GetStatueChar(i));
								pMap->GetStatueChar(i)->AddAffect(AFFECT_STATUE_1, POINT_NONE, 0, AFF_STATUE1, INFINITE_AFFECT_DURATION, 0, true);
							}
						}
						pMap->SetKillCountStones(0);
					}
					else
					{
						for (auto i = 0; i < 4; ++i)
						{
							if (!pMap->GetStatueChar(i)->FindAffect(AFFECT_STATUE_2))
							{
								RemoveStatueAffects(pMap->GetStatueChar(i));
								pMap->GetStatueChar(i)->AddAffect(AFFECT_STATUE_1, POINT_NONE, 0, AFF_STATUE1, INFINITE_AFFECT_DURATION, 0, true);
							}
						}
					}
				}
			}

			if ((pEventInfo->bStep == 3) && (pEventInfo->bFirst))
			{
				for (DWORD i = 0; i < MOBCOUNT_RESPAWN_BOSS_STEP3; ++i)
				{
					DWORD dwRandom = number(3, 10);
					pMap->Spawn((DWORD)(MeleyLair::MOBVNUM_RESPAWN_BOSS_STEP3), stoneSpawnPos[i][0], stoneSpawnPos[i][1] + dwRandom, 0);
					pMap->Spawn((DWORD)(MeleyLair::MOBVNUM_RESPAWN_SUBBOSS_STEP3), stoneSpawnPos[i][0], stoneSpawnPos[i][1] + dwRandom, 0);
					pMap->Spawn((DWORD)(MeleyLair::MOBVNUM_RESPAWN_SUBBOSS_STEP3), stoneSpawnPos[i][0], stoneSpawnPos[i][1] + dwRandom, 0);
				}

				pEventInfo->bFirst = false;
			}
		}

		return PASSES_PER_SEC(dwTimeReload);
	}

	EVENTINFO(r_meleyeffect_info)
	{
		CMgrMap* pMap;
		BYTE bStep;
		BYTE bEffectStep;
	};

	EVENTFUNC(r_meleyeffect_event)
	{
		r_meleyeffect_info* pEventInfo = dynamic_cast<r_meleyeffect_info*>(event->info);
		if (!pEventInfo)
			return 0;

		CMgrMap* pMap = pEventInfo->pMap;
		if (!pMap)
			return 0;

		if ((!pMap->GetBossChar()) || !pMap->StatuesExist())
			return 0;

		BYTE bStep = pEventInfo->bStep, bEffectStep = pEventInfo->bEffectStep;
		if (bStep == 1)
		{
			if (bEffectStep == 1)
			{
#ifdef GUILD_DRAGONLAIR_LAZER_EFFECT_75HP
				time_t timeNow = static_cast<time_t>(get_dword_time());
				
				if (pMap->GetMapSectree())
				{
					PIXEL_POSITION pos = MeleyLair::CMgr::instance().GetXYZ();
					pos.x = pMap->GetMapSectree()->m_setting.iBaseX + 130 * 100;
					pos.y = pMap->GetMapSectree()->m_setting.iBaseY + 77 * 100;
					pos.z = 0;
					for (int i = 0; i < 4; ++i) { pMap->GetStatueChar(i)->SetRotationToXY(pos.x, pos.y); }
				}

				for (int i = 0; i < 4; ++i)
				{
					pMap->GetStatueChar(i)->SendMovePacket(FUNC_MOB_SKILL, 0, pMap->GetStatueChar(i)->GetX(), pMap->GetStatueChar(i)->GetY(), 0, timeNow);
				}

#endif

				pEventInfo->bEffectStep = 2;
			}
			else
			{
				pMap->StartDungeonStep(2);
				return 0;
			}
		}
		else if (bStep == 2)
		{
			if (bEffectStep == 1)
			{
#ifdef GUILD_DRAGONLAIR_LAZER_EFFECT_50HP
				time_t timeNow = static_cast<time_t>(get_dword_time());
				
				if (pMap->GetMapSectree())
				{
					PIXEL_POSITION pos = MeleyLair::CMgr::instance().GetXYZ();
					pos.x = pMap->GetMapSectree()->m_setting.iBaseX + 130 * 100;
					pos.y = pMap->GetMapSectree()->m_setting.iBaseY + 77 * 100;
					pos.z = 0;
					for (int i = 0; i < 4; ++i) { pMap->GetStatueChar(i)->SetRotationToXY(pos.x, pos.y); }
				}

				for (int i = 0; i < 4; ++i)
				{
					pMap->GetStatueChar(i)->SendMovePacket(FUNC_MOB_SKILL, 0, pMap->GetStatueChar(i)->GetX(), pMap->GetStatueChar(i)->GetY(), 0, timeNow);
				}
#endif

				pEventInfo->bEffectStep = 2;
			}
			else
			{
				pMap->StartDungeonStep(3);
				return 0;
			}
		}

		return PASSES_PER_SEC(5);
	}

	CMgrMap::CMgrMap(long lMapIndex, DWORD dwGuildID)
	{
		e_pEndEvent = NULL;
		e_pWarpEvent = NULL;
		e_SpawnEvent = NULL;
		e_SEffectEvent = NULL;
		e_DestroyStatues = NULL;
		v_Participants.clear();
		v_Already.clear();
		v_Rewards.clear();
		map_index = lMapIndex;
		guild_id = dwGuildID;
		dungeon_step = 0;
		reward = 0;
		pkSectreeMap = SECTREE_MANAGER::instance().GetMap(map_index);
		pkMainNPC = NULL, pkGate = NULL, pkBoss = NULL;
		memset(m_statues, 0, sizeof m_statues);
		Start();
	}

	CMgrMap::~CMgrMap()
	{
		if (e_pEndEvent != NULL)
			event_cancel(&e_pEndEvent);

		if (e_pWarpEvent != NULL)
			event_cancel(&e_pWarpEvent);

		if (e_SpawnEvent != NULL)
			event_cancel(&e_SpawnEvent);

		if (e_SEffectEvent != NULL)
			event_cancel(&e_SEffectEvent);

		if (e_DestroyStatues != NULL)
			event_cancel(&e_DestroyStatues);
	}

	void CMgrMap::Destroy()
	{
		if (e_pEndEvent != NULL)
			event_cancel(&e_pEndEvent);

		if (e_pWarpEvent != NULL)
			event_cancel(&e_pWarpEvent);

		if (e_SpawnEvent != NULL)
			event_cancel(&e_SpawnEvent);

		if (e_SEffectEvent != NULL)
			event_cancel(&e_SEffectEvent);

		if (e_DestroyStatues != NULL)
			event_cancel(&e_DestroyStatues);

		e_pEndEvent = NULL;
		e_pWarpEvent = NULL;
		e_SpawnEvent = NULL;
		e_SEffectEvent = NULL;
		e_DestroyStatues = NULL;
		v_Participants.clear();
		v_Already.clear();
		v_Rewards.clear();
		map_index = 0;
		guild_id = 0;
		dungeon_step = 0;
		reward = 0;
		pkSectreeMap = NULL;
		pkMainNPC = NULL, pkGate = NULL, pkBoss = NULL;

		memset(m_statues, 0, sizeof m_statues);
	}

	DWORD CMgrMap::GetParticipantsCount() const
	{
		return v_Participants.size();
	}

	void CMgrMap::Partecipant(bool bInsert, DWORD dwPlayerID)
	{
		if (bInsert)
		{
			bool bCheck = std::find(v_Participants.begin(), v_Participants.end(), dwPlayerID) != v_Participants.end();
			if (!bCheck)
				v_Participants.push_back(dwPlayerID);
		}
		else
			v_Participants.erase(std::remove(v_Participants.begin(), v_Participants.end(), dwPlayerID), v_Participants.end());
	}

	bool CMgrMap::IsPartecipant(DWORD dwPlayerID)
	{
		bool bCheck = false;
		if (!v_Participants.empty())
			bCheck = std::find(v_Participants.begin(), v_Participants.end(), dwPlayerID) != v_Participants.end();

		return bCheck;
	}

	LPCHARACTER CMgrMap::Spawn(DWORD dwVnum, int iX, int iY, int iDir, bool bSpawnMotion)
	{
		if (!pkSectreeMap)
			return NULL;

		LPCHARACTER pkMob = CHARACTER_MANAGER::instance().SpawnMob(dwVnum, GetMapIndex(), pkSectreeMap->m_setting.iBaseX + iX * 100, pkSectreeMap->m_setting.iBaseY + iY * 100, 0, bSpawnMotion, iDir == 0 ? -1 : (iDir - 1) * 45);
		if (pkMob)
			sys_log(0, "<MeleyLair> Spawn: %s (map index: %d).", pkMob->GetName(), GetMapIndex());
		else
			sys_log(0, "<MeleyLair> Failed to Spawn Mob.");

		return pkMob;
	}

	void CMgrMap::SetDungeonStep(BYTE bStep)
	{
		if (bStep == dungeon_step)
			return;

		dungeon_step = bStep;

		if (e_SpawnEvent != NULL)
			event_cancel(&e_SpawnEvent);

		e_SpawnEvent = NULL;

		if (bStep == 1)
		{
			SetDungeonTimeStart(get_global_time());
			SetKillCountStones(0);
			r_meleyspawn_info* pEventInfo = AllocEventInfo<r_meleyspawn_info>();
			pEventInfo->pMap = this;
			pEventInfo->bFirst = false;
			pEventInfo->bStep = bStep;
			pEventInfo->dwTimeReload = (DWORD)(TIME_RESPAWN_COMMON_STEP1);
			pEventInfo->dwMobVnum = (DWORD)(MOBVNUM_RESPAWN_COMMON_STEP1);
			pEventInfo->dwMobCount = (DWORD)(MOBCOUNT_RESPAWN_COMMON_STEP);
			e_SpawnEvent = event_create(r_meleyspawn_event, pEventInfo, PASSES_PER_SEC(1));
		}
		else if (bStep == 2)
		{
			if (!pkBoss || !StatuesExist())
				EndDungeon(false, true);

			if (e_SEffectEvent != NULL)
				event_cancel(&e_SEffectEvent);

			e_SEffectEvent = NULL;

			r_meleyeffect_info* pEventInfo = AllocEventInfo<r_meleyeffect_info>();
			pEventInfo->pMap = this;
			pEventInfo->bStep = 1;
			pEventInfo->bEffectStep = 1;
			e_SEffectEvent = event_create(r_meleyeffect_event, pEventInfo, PASSES_PER_SEC(5));
		}
		else if (bStep == 3)
		{
			if (!pkBoss || !StatuesExist())
				EndDungeon(false, true);

			if (e_SEffectEvent != NULL)
				event_cancel(&e_SEffectEvent);

			e_SEffectEvent = NULL;

			r_meleyeffect_info* pEventInfo = AllocEventInfo<r_meleyeffect_info>();
			pEventInfo->pMap = this;
			pEventInfo->bStep = 2;
			pEventInfo->bEffectStep = 1;
			e_SEffectEvent = event_create(r_meleyeffect_event, pEventInfo, PASSES_PER_SEC(5));
		}
		else if (bStep == 4)
		{
			if (!pkBoss || !StatuesExist())
				EndDungeon(false, true);

			if (e_SEffectEvent != NULL)
				event_cancel(&e_SEffectEvent);

			if (e_DestroyStatues != NULL)
				event_cancel(&e_DestroyStatues);

			e_SEffectEvent = NULL;
			e_DestroyStatues = NULL;

			v_Already.clear();

			FKillFinalMonsterSectree fKillFinalMonsterSectree;
			GetMapSectree()->for_each(fKillFinalMonsterSectree);

			for (auto &statue : m_statues) { statue->SetArmada(); }

			char szBuf[512];
			snprintf(szBuf, sizeof(szBuf), LC_TEXT("You have %d second(s) to destroy the statues, hurry up!"), TIME_LIMIT_TO_KILL_STATUE);

			FNotice f(szBuf);
			GetMapSectree()->for_each(f);

			r_meleystatues_info* pEventInfo = AllocEventInfo<r_meleystatues_info>();
			pEventInfo->bFirst = false;
			pEventInfo->pMap = this;
			e_DestroyStatues = event_create(r_meleystatues_event, pEventInfo, PASSES_PER_SEC(3));
		}
	}

	void CMgrMap::StartDungeonStep(BYTE bStep)
	{
		if (e_SpawnEvent != NULL)
			event_cancel(&e_SpawnEvent);

		if (e_SEffectEvent != NULL)
			event_cancel(&e_SEffectEvent);

		e_SpawnEvent = NULL;
		e_SEffectEvent = NULL;

		if (bStep == 2)
		{
			SetLastStoneKilledTime(0);
			r_meleyspawn_info* pEventInfo = AllocEventInfo<r_meleyspawn_info>();
			pEventInfo->pMap = this;
			pEventInfo->bFirst = false;
			pEventInfo->bStep = bStep;
			pEventInfo->dwTimeReload = (DWORD)(TIME_RESPAWN_COMMON_STEP2);
			pEventInfo->dwMobVnum = (DWORD)(MOBVNUM_RESPAWN_COMMON_STEP2);
			pEventInfo->dwMobCount = (DWORD)(MOBCOUNT_RESPAWN_COMMON_STEP);
			e_SpawnEvent = event_create(r_meleyspawn_event, pEventInfo, PASSES_PER_SEC(1));
		}
		else if (bStep == 3)
		{
			SetLastStoneKilledTime(0);
			SetKillCountStones(0);
			SetKillCountBosses(0);
			r_meleyspawn_info* pEventInfo = AllocEventInfo<r_meleyspawn_info>();
			pEventInfo->pMap = this;
			pEventInfo->bFirst = true;
			pEventInfo->bStep = bStep;
			pEventInfo->dwTimeReload = (DWORD)(TIME_RESPAWN_COMMON_STEP3);
			pEventInfo->dwMobVnum = (DWORD)(MOBVNUM_RESPAWN_COMMON_STEP3);
			pEventInfo->dwMobCount = (DWORD)(MOBCOUNT_RESPAWN_COMMON_STEP);
			e_SpawnEvent = event_create(r_meleyspawn_event, pEventInfo, PASSES_PER_SEC(1));
		}
	}

	void CMgrMap::Start()
	{
		if (!pkSectreeMap)
		{
			sys_log(0, "StartDungeon: no sectree");
			EndDungeon(false, true);
		}
		else
		{
			pkMainNPC = Spawn((DWORD)(NPC_VNUM), 135, 179, 8);
			pkGate = Spawn((DWORD)(GATE_VNUM), 129, 175, 5);
			pkBoss = Spawn((DWORD)(BOSS_VNUM), 130, 77, 1);
			m_statues[0] = Spawn((DWORD)(STATUE_VNUM), 123, 137, 5, true);
			m_statues[1] = Spawn((DWORD)(STATUE_VNUM), 123, 124, 1, true);
			m_statues[2] = Spawn((DWORD)(STATUE_VNUM), 136, 123, 1, true);
			m_statues[3] = Spawn((DWORD)(STATUE_VNUM), 137, 137, 5, true);
		}
	}

	void CMgrMap::StartDungeon(LPCHARACTER pkChar)
	{
		if (!IsPartecipant(pkChar->GetPlayerID()))
			return;
		else if (e_pEndEvent != NULL)
		{
			EndDungeon(false, true);
			return;
		}
		else if ((!pkMainNPC) || (!pkGate) || (!pkBoss) || !StatuesExist())
		{
			EndDungeon(false, true);
			return;
		}

		CGuild* pkGuild = CGuildManager::instance().FindGuild(GetGuildID());
		if (!pkGuild)
			return;

		char szBuf1[512], szBuf2[512];
		snprintf(szBuf1, sizeof(szBuf1), LC_TEXT("<Guild> The fight against %s just start."), pkBoss->GetName());
		snprintf(szBuf2, sizeof(szBuf2), LC_TEXT("<Guild> The shelter's doors are now opened. The time limit is %d hour(s)."), (int)(TIME_LIMIT_DUNGEON / 3600));

		pkGuild->Chat(szBuf1);
		pkGuild->Chat(szBuf2);

		pkChar->SetQuestNPCID(0);
		pkGate->Dead();
		pkGate = NULL;

		SetDungeonStep(1);
		if (e_pEndEvent != NULL)
			event_cancel(&e_pEndEvent);

		r_meleylimit_info* pEventInfo = AllocEventInfo<r_meleylimit_info>();
		pEventInfo->pMap = this;
		pEventInfo->bWarp = false;
		e_pEndEvent = event_create(r_meleylimit_event, pEventInfo, PASSES_PER_SEC(TIME_LIMIT_DUNGEON));
	}

	void CMgrMap::EndDungeon(bool bSuccess, bool bGiveBack)
	{
		int iWarpTime = 0, iReturn = 0;
		CGuild* pkGuild = CGuildManager::instance().FindGuild(GetGuildID());
		if (pkGuild)
		{
			char szBuf1[512], szBuf2[512];
			if (bGiveBack)
			{
				if (bSuccess)
				{
					std::string time;
					DWORD dwNecessaryTime = get_global_time() - GetDungeonTimeStart();
					LogManager::instance().MeleyLog(GetGuildID(), GetParticipantsCount(), dwNecessaryTime);
					int iM = (dwNecessaryTime / 60) % 60, iS = dwNecessaryTime % 60;
					if (iM > 0)
						time.append(boost::lexical_cast<std::string>(iM) + LC_TEXT(" minute(s)"));

					if (iS > 0)
					{
						if (iM > 0)
							time.append(", ");

						time.append(boost::lexical_cast<std::string>(iS) + LC_TEXT(" second(s)"));
					}

					DWORD dwCoolDownTime = get_global_time() + COOLDOWN_DUNGEON + 5;
					pkGuild->SetDungeonCooldown(dwCoolDownTime);

					iWarpTime = MELEY_END_WARP_TIME;
					iReturn = (int)(LADDER_POINTS_COST);

					snprintf(szBuf1, sizeof(szBuf1), LC_TEXT("<Guild> Compliments, you defeat Meley."));
					snprintf(szBuf2, sizeof(szBuf2), LC_TEXT("<Guild> Necessary time: %s."), time.c_str());
				}
				else
				{
					iWarpTime = MELEY_EXPIRE_WARP_TIME;
					iReturn = (int)(LADDER_POINTS_COST);
					snprintf(szBuf1, sizeof(szBuf1), LC_TEXT("<Guild> The dungeon can't be started, please contact our staff."));
					snprintf(szBuf2, sizeof(szBuf2), LC_TEXT("<Guild> %d ladder points will be returned."), iReturn);
				}
			}
			else
			{
				DWORD dwCoolDownTime = get_global_time() + COOLDOWN_DUNGEON + 5;
				pkGuild->SetDungeonCooldown(dwCoolDownTime);

				iWarpTime = MELEY_EXPIRE_WARP_TIME;
				iReturn = (int)(LADDER_POINTS_RETURN);

				snprintf(szBuf1, sizeof(szBuf1), LC_TEXT("<Guild> The time limit to fight %s has ended."), pkBoss->GetName());
				snprintf(szBuf2, sizeof(szBuf2), ".");
			}

			pkGuild->Chat(szBuf1);
			if (strlen(szBuf2) > 1)
				pkGuild->Chat(szBuf2);

			if (pkSectreeMap)
			{
				char szBuf[512];
				if (iWarpTime == MELEY_END_WARP_TIME)
					snprintf(szBuf, sizeof(szBuf), LC_TEXT("<Guild> For your safety, you will be teleported out of the refuge in %d second(s)."), iWarpTime);
				else
					snprintf(szBuf, sizeof(szBuf), LC_TEXT("<Guild> All the participants will be teleported out in %d seconds."), iWarpTime);

				pkGuild->Chat(szBuf);
			}

			if (iReturn)
			{
				DWORD dwCost = iReturn;
				pkGuild->ChangeLadderPoint(+dwCost);
				pkGuild->SetLadderPoint(pkGuild->GetLadderPoint() + dwCost);
			}

			pkGuild->RequestDungeon(0, 0);
			pkGuild->SetDungeonStart(0);
		}

		if (!iWarpTime)
		{
			EndDungeonWarp();
			pkGuild->SetDungeonStart(0);
		}
		else
		{
			if (e_pEndEvent != NULL)
				event_cancel(&e_pEndEvent);

			e_pEndEvent = NULL;

			if (e_pWarpEvent != NULL)
				event_cancel(&e_pWarpEvent);

			r_meleylimit_info* pEventInfo = AllocEventInfo<r_meleylimit_info>();
			pEventInfo->pMap = this;
			pEventInfo->bWarp = true;
			e_pWarpEvent = event_create(r_meleylimit_event, pEventInfo, PASSES_PER_SEC(iWarpTime));
		}
	}

	void CMgrMap::EndDungeonWarp()
	{
		if (pkSectreeMap)
		{
			FExitAndGoTo f;
			pkSectreeMap->for_each(f);
		}

		CMgr::instance().Remove(GetGuildID());
		SECTREE_MANAGER::instance().DestroyPrivateMap(GetMapIndex());
		Destroy();
		M2_DELETE(this);
	}
	
	bool CMgrMap::AllStatuesHaveAffect(DWORD affect)
	{
		for (auto &statue : m_statues)
		{
			if (!statue->FindAffect(affect))
				return false;
		}

		return true;
	}

	void CMgrMap::NextDungeonStep(LPCHARACTER pkStatue, DWORD dwType, DWORD dwAff, DWORD nextStep)
	{
		if (!pkStatue->FindAffect(dwType))
			pkStatue->AddAffect(dwType, POINT_NONE, 0, dwAff, INFINITE_AFFECT_DURATION, 0, true);

		if (AllStatuesHaveAffect(dwType))
			SetDungeonStep(nextStep);
	}

	bool CMgrMap::IsExistingStatue(LPCHARACTER checkStatue)
	{
		for (auto &statue : m_statues)
		{
			if (statue == checkStatue)
				return true;
		}
		return false;
	}
	
	bool CMgrMap::StatuesExist()
	{
		for (auto &statue : m_statues)
		{
			if (!statue)
				return false;
		}

		return true;
	}


	// bool CMgrMap::Damage(LPCHARACTER pkStatue)
	bool CMgrMap::Damage(LPCHARACTER pkStatue, LPCHARACTER pkAttacker, DWORD damage)
	{
		BYTE bStep = GetDungeonStep();
		if (!bStep || !IsExistingStatue(pkStatue))
			return false;

		if (pkStatue->FindAffect(AFFECT_STATUE_1) || pkStatue->FindAffect(AFFECT_STATUE_2) || pkStatue->FindAffect(AFFECT_STATUE_3) || pkStatue->FindAffect(AFFECT_STATUE_4))
		{
			pkStatue->SendDamagePacket(pkAttacker, 0, DAMAGE_BLOCK);
			return false;
		}

		const auto prevHp = pkStatue->GetHP();
		if (prevHp <= 0) { sys_err("The statue has zero or less HP"); }

		int64_t newHp;
		switch (bStep)
		{
			case 1:
				newHp = std::clamp<int64_t>(prevHp - damage, pkStatue->GetMaxHP() * 75 / 100, pkStatue->GetMaxHP());
				break;
			case 2:
				newHp = std::clamp<int64_t>(prevHp - damage, pkStatue->GetMaxHP() * 50 / 100, pkStatue->GetMaxHP());
				break;
			case 3:
				newHp = std::clamp<int64_t>(prevHp - damage, pkStatue->GetMaxHP() * 1 / 100, pkStatue->GetMaxHP());
				break;
			default:
				newHp = std::clamp<int64_t>(prevHp - damage, pkStatue->GetMaxHP() * 1 / 100, pkStatue->GetMaxHP());
				break;
		}

		pkStatue->SetHP(newHp);
		pkStatue->BroadcastTargetPacket();
		pkStatue->SendDamagePacket(pkAttacker, prevHp - newHp, DAMAGE_NORMAL);

		const auto hpPercentage = pkStatue->GetHPPct();

		BYTE reqHpPercentage;
		switch (bStep)
		{
		case 1:
			reqHpPercentage = 75;
			break;
		case 2:
			reqHpPercentage = 50;
			break;
		case 3:
			reqHpPercentage = 1;
			break;
		default:
			reqHpPercentage = 75;
			break;
		}

		if (hpPercentage <= reqHpPercentage)
		{
			switch (bStep)
			{
			case 1:
				NextDungeonStep(pkStatue, AFFECT_STATUE_1, AFF_STATUE1, 2);
				break;
			case 2:
				NextDungeonStep(pkStatue, AFFECT_STATUE_2, AFF_STATUE2, 3);
				break;
			case 3:
				NextDungeonStep(pkStatue, AFFECT_STATUE_3, AFF_STATUE3, 4);
				break;
			default:
				break;
			}
		}

		return false;
	}

	void CMgrMap::OnKill(DWORD dwVnum)
	{
		BYTE bStep = GetDungeonStep();
		if (!bStep || !StatuesExist())
			return;

		if (((bStep == 2) || (bStep == 3)) && (dwVnum == (DWORD)(MOBVNUM_RESPAWN_STONE_STEP2)))
		{
			DWORD dwLimit = (DWORD)(MOBCOUNT_RESPAWN_STONE_STEP2)-1;
			if (GetKillCountStones() >= dwLimit)
			{
				if (bStep == 2)
					SetKillCountStones(0);
				else
					SetKillCountStones(GetKillCountStones() + 1);

				SetLastStoneKilledTime(get_global_time() + 60);

				bool bDoAff = true;
				if (bStep == 3)
				{
					DWORD dwLimit2 = (DWORD)(MOBCOUNT_RESPAWN_BOSS_STEP3);
					if (GetKillCountBosses() >= dwLimit2)
						SetKillCountStones(0);
					else
						bDoAff = false;
				}

				if (bDoAff)
				{
					for (auto statue : m_statues)
					{
						if (statue->FindAffect(AFFECT_STATUE_1) ||
							(bStep == 3 && 
								(statue->FindAffect(AFFECT_STATUE_2) ||
								 statue->FindAffect(AFFECT_STATUE_1)))
							)
						{
							statue->RemoveAffect(AFFECT_STATUE_1);
							statue->RemoveAffect(AFFECT_STATUE_2);
						}
					}
				}
			}
			else
				SetKillCountStones(GetKillCountStones() + 1);
		}
		else if ((bStep == 3) && (dwVnum == (DWORD)(MOBVNUM_RESPAWN_BOSS_STEP3)))
		{
			DWORD dwLimit = (DWORD)(MOBCOUNT_RESPAWN_BOSS_STEP3)-1;
			if (GetKillCountBosses() >= dwLimit)
			{
				SetKillCountBosses(GetKillCountBosses() + 1);

				bool bDoAff = true;
				DWORD dwLimit2 = (DWORD)(MOBCOUNT_RESPAWN_STONE_STEP2);
				if (GetKillCountStones() >= dwLimit2)
					SetKillCountStones(0);
				else
					bDoAff = false;

				if (bDoAff)
				{
					for (auto statue : m_statues)
					{
						if (statue->FindAffect(AFFECT_STATUE_2) || statue->FindAffect(AFFECT_STATUE_1))
						{
							statue->RemoveAffect(AFFECT_STATUE_1);
							statue->RemoveAffect(AFFECT_STATUE_2);
						}
					}
				}
			}
			else
				SetKillCountBosses(GetKillCountBosses() + 1);
		}
	}

	void CMgrMap::OnKillStatue(LPITEM pkItem, LPCHARACTER pkChar, LPCHARACTER pkStatue)
	{
		BYTE bStep = GetDungeonStep();
		if (!pkItem || !pkChar || !pkStatue || bStep != 4 || !pkBoss || !StatuesExist())
			return;
		
		if (!pkStatue->FindAffect(AFFECT_STATUE_3))
			return;

		if (pkStatue->FindAffect(AFFECT_STATUE_4))
			return;

		DWORD dwPlayerID = pkChar->GetPlayerID();
		bool bCheck = std::find(v_Already.begin(), v_Already.end(), dwPlayerID) != v_Already.end();
#ifdef GUILD_DRAGONLAIR_DESTROY_STATUE_GM
		if ((bCheck) && (pkChar->GetGMLevel() <= GM_PLAYER))
#else
		if (bCheck)
#endif
			return;
		else
		{
#ifdef GUILD_DRAGONLAIR_DESTROY_STATUE_GM
			if (!bCheck)
				v_Already.push_back(dwPlayerID);
#else
			v_Already.push_back(dwPlayerID);
#endif
		}
		
		ITEM_MANAGER::instance().RemoveItem(pkItem);
		pkStatue->RemoveAffect(AFFECT_STATUE_1);
		pkStatue->RemoveAffect(AFFECT_STATUE_2);
		pkStatue->RemoveAffect(AFFECT_STATUE_3);
		pkStatue->RemoveAffect(AFFECT_STATUE_4);

		pkStatue->AddAffect(AFFECT_STATUE_4, POINT_NONE, 0, AFF_STATUE4, INFINITE_AFFECT_DURATION, 0, true);

		if (AllStatuesHaveAffect(AFFECT_STATUE_4))
			DungeonResult();
	}

	void CMgrMap::DungeonResult()
	{
		if (e_DestroyStatues != NULL)
			event_cancel(&e_DestroyStatues);

		e_DestroyStatues = NULL;
		if (const auto bNextStep = AllStatuesHaveAffect(AFFECT_STATUE_4); !bNextStep)
		{
			EndDungeon(false, false);
		}
		else
		{
			v_Rewards.clear();
			SetRewardTime(get_global_time() + 10);
			for (auto &statue : m_statues) { statue->Dead(); }
			pkBoss->Dead();

			Spawn(CHEST_VNUM, 130, 130, 1);

			EndDungeon(true, true);
		}
	}

	bool CMgrMap::CheckRewarder(DWORD dwPlayerID)
	{
		bool bCheck = std::find(v_Rewards.begin(), v_Rewards.end(), dwPlayerID) != v_Rewards.end();
		return bCheck;
	}

	void CMgrMap::GiveReward(LPCHARACTER pkChar, BYTE bReward)
	{
		DWORD dwPlayerID = pkChar->GetPlayerID();
		if (!IsPartecipant(dwPlayerID))
			return;
		else if (CheckRewarder(dwPlayerID))
			return;

		v_Rewards.push_back(dwPlayerID);
		DWORD dwVnumReward = bReward == 1 ? REWARD_ITEMCHEST_VNUM_1 : REWARD_ITEMCHEST_VNUM_2;
		pkChar->AutoGiveItem(dwVnumReward, 1);
	}

	void CMgr::Initialize()
	{
		m_RegGuilds.clear();
		SetXYZ(0, 0, 0);
		SetSubXYZ(0, 0, 0);
	}

	void CMgr::Destroy()
	{
		RegGuildsMap::const_iterator iter = m_RegGuilds.begin();
		for (; iter != m_RegGuilds.end(); ++iter)
		{
			CMgrMap* pMap = iter->second;
			SECTREE_MANAGER::instance().DestroyPrivateMap(pMap->GetMapIndex());
			pMap->Destroy();
			M2_DELETE(pMap);
		}

		m_RegGuilds.clear();
		SetXYZ(0, 0, 0);
		SetSubXYZ(0, 0, 0);
	}

	bool CMgr::isRegistered(CGuild* pkGuild, int& iCH)
	{
		iCH = 0;
		if (pkGuild)
		{
			long lMinIndex = MAP_INDEX * 10000, lMaxIndex = MAP_INDEX * 10000 + 10000;
			if ((pkGuild->GetDungeonMapIndex() >= lMinIndex) && (pkGuild->GetDungeonMapIndex() <= lMaxIndex))
			{
				iCH = pkGuild->GetDungeonCH();
				return true;
			}
		}

		return false;
	}

	void CMgr::Register(LPCHARACTER pkChar, int& iRes1, int& iRes2)
	{
		iRes1 = 0;
		iRes2 = 0;
		if (!pkChar)
			return;

		CGuild* pkGuild = pkChar->GetGuild();
		if (!pkGuild)
			return;
		else if (pkGuild->GetMasterPID() != pkChar->GetPlayerID())
			return;

		int iCH;
		if (isRegistered(pkGuild, iCH))
		{
			iRes1 = 1;
			iRes2 = iCH;
			return;
		}
		else if (pkGuild->GetDungeonCH())
		{
			iRes1 = 2;
			iRes2 = 0;
			return;
		}
		else if (pkGuild->GetLevel() < MIN_LVL)
		{
			iRes1 = 3;
			iRes2 = (int)(MIN_LVL);
			return;
		}
		else if (pkGuild->GetLadderPoint() < LADDER_POINTS_COST)
		{
			iRes1 = 4;
			iRes2 = (int)(LADDER_POINTS_COST);
			return;
		}

		DWORD dwTimeNow = get_global_time();
		if ((pkGuild->GetDungeonCooldown() > dwTimeNow) && (!pkGuild->GetDungeonCH()))
		{
			int iDif = pkGuild->GetDungeonCooldown() - dwTimeNow;
			iRes1 = 7;
			iRes2 = iDif;
			return;
		}

		long lNormalMapIndex = (long)(MAP_INDEX);
		long lMapIndex = SECTREE_MANAGER::instance().CreatePrivateMap(lNormalMapIndex);
		if (!lMapIndex)
		{
			iRes1 = 5;
			return;
		}

		DWORD dwCost = (DWORD)(LADDER_POINTS_COST);
		pkGuild->ChangeLadderPoint(-dwCost);
		pkGuild->SetLadderPoint(pkGuild->GetLadderPoint() - dwCost);

		PIXEL_POSITION pos = GetXYZ(), posSub = GetSubXYZ();
		if (!pos.x)
		{
			LPSECTREE_MAP pkSectreeMap = SECTREE_MANAGER::instance().GetMap((long)(MeleyLair::MAP_INDEX));
			if (pkSectreeMap)
				SetXYZ(pkSectreeMap->m_setting.iBaseX + 130 * 100, pkSectreeMap->m_setting.iBaseY + 130 * 100, 0);
		}

		if (!posSub.x)
		{
			LPSECTREE_MAP pkSectreeMap = SECTREE_MANAGER::instance().GetMap((long)(MeleyLair::SUBMAP_INDEX));
			if (pkSectreeMap)
				SetSubXYZ(pkSectreeMap->m_setting.iBaseX + 87 * 100, pkSectreeMap->m_setting.iBaseY + 853 * 100, 0);
		}

		pkGuild->RequestDungeon(g_bChannel, lMapIndex);
		pkGuild->SetDungeonCooldown(0);
		m_RegGuilds.insert(std::make_pair(pkGuild->GetID(), M2_NEW CMgrMap(lMapIndex, pkGuild->GetID())));

		iRes1 = 6;
		iRes2 = (int)(LADDER_POINTS_RETURN);
	}

	bool CMgr::Enter(CGuild* pkGuild, LPCHARACTER pkChar, int& iLimit)
	{
		iLimit = 0;
		if ((pkGuild) && (pkChar))
		{
			DWORD dwGuildID = pkGuild->GetID();
			if (m_RegGuilds.find(dwGuildID) == m_RegGuilds.end())
			{
				BYTE bCH = pkGuild->GetDungeonCH();
				if ((bCH) && (g_bChannel != bCH))
				{
					iLimit = pkGuild->GetDungeonCH();
					return false;
				}
				else if (g_bChannel != pkGuild->GetDungeonCH())
					return false;

				long lNormalMapIndex = (long)(MAP_INDEX);
				long lMapIndex = SECTREE_MANAGER::instance().CreatePrivateMap(lNormalMapIndex);
				if (!lMapIndex)
				{
					DWORD dwCost = (DWORD)(LADDER_POINTS_COST);
					pkGuild->ChangeLadderPoint(+dwCost);
					pkGuild->SetLadderPoint(pkGuild->GetLadderPoint() + dwCost);
					return false;
				}

				PIXEL_POSITION pos = GetXYZ(), posSub = GetSubXYZ();
				if (!pos.x)
				{
					LPSECTREE_MAP pkSectreeMap = SECTREE_MANAGER::instance().GetMap((long)(MeleyLair::MAP_INDEX));
					if (pkSectreeMap)
						SetXYZ(pkSectreeMap->m_setting.iBaseX + 130 * 100, pkSectreeMap->m_setting.iBaseY + 130 * 100, 0);
				}

				if (!posSub.x)
				{
					LPSECTREE_MAP pkSectreeMap = SECTREE_MANAGER::instance().GetMap((long)(MeleyLair::SUBMAP_INDEX));
					if (pkSectreeMap)
						SetSubXYZ(pkSectreeMap->m_setting.iBaseX + 87 * 100, pkSectreeMap->m_setting.iBaseY + 853 * 100, 0);
				}

				pkGuild->RequestDungeon(g_bChannel, lMapIndex);
				m_RegGuilds.insert(std::make_pair(dwGuildID, M2_NEW CMgrMap(lMapIndex, dwGuildID)));
			}

			CMgrMap* pMap = m_RegGuilds.find(dwGuildID)->second;
			if (!pMap)
				return false;
			else if (pMap->GetParticipantsCount() >= PARTICIPANTS_LIMIT)
			{
				iLimit = 1;
				return true;
			}
			else if (pMap->GetDungeonStep() >= 4)
			{
				iLimit = 3;
				return true;
			}

			PIXEL_POSITION mPos;
			if (!SECTREE_MANAGER::instance().GetRecallPositionByEmpire((int)(MAP_INDEX), 0, mPos))
			{
				iLimit = 2;
				return true;
			}

			pMap->Partecipant(true, pkChar->GetPlayerID());
			pkChar->SaveExitLocation();

			if (pkGuild->GetDungeonStart() != 1)
				pkGuild->SetDungeonStart(1);

			pkChar->WarpSet(mPos.x, mPos.y, pMap->GetMapIndex());
			return true;
		}

		return false;
	}

	void CMgr::Leave(CGuild* pkGuild, LPCHARACTER pkChar, bool bSendOut)
	{
		if (!pkChar)
			return;

		if (pkGuild)
		{
			DWORD dwGuildID = pkGuild->GetID();
			if (m_RegGuilds.find(dwGuildID) != m_RegGuilds.end())
			{
				CMgrMap* pMap = m_RegGuilds.find(dwGuildID)->second;
				if (pMap)
				{
					if (!bSendOut)
					{
						if (pkChar->GetMapIndex() == pMap->GetMapIndex())
							pMap->Partecipant(false, pkChar->GetPlayerID());
					}
					else if (!pMap->IsPartecipant(pkChar->GetPlayerID()))
						WarpOut(pkChar);
				}
				else
					WarpOut(pkChar);
			}
			else
				WarpOut(pkChar);
		}
		else if (bSendOut)
			WarpOut(pkChar);
	}

	void CMgr::LeaveRequest(CGuild* pkGuild, LPCHARACTER pkChar)
	{
		if (!pkChar)
			return;

		if (pkGuild)
		{
			DWORD dwGuildID = pkGuild->GetID();
			if (m_RegGuilds.find(dwGuildID) != m_RegGuilds.end())
			{
				CMgrMap* pMap = m_RegGuilds.find(dwGuildID)->second;
				if (pMap)
				{
					if (pMap->IsPartecipant(pkChar->GetPlayerID()))
						pMap->Partecipant(false, pkChar->GetPlayerID());

					WarpOut(pkChar);
				}
				else
					WarpOut(pkChar);
			}
			else
				WarpOut(pkChar);
		}
		else
			WarpOut(pkChar);
	}

	bool CMgr::IsMeleyMap(long lMapIndex)
	{
		long lMinIndex = (long)(MAP_INDEX) * 10000, lMaxIndex = (long)(MAP_INDEX) * 10000 + 10000;
		if (((lMapIndex >= lMinIndex) && (lMapIndex <= lMaxIndex)) || (lMapIndex == (long)(MAP_INDEX)))
			return true;

		return false;
	}

	void CMgr::Check(CGuild* pkGuild, LPCHARACTER pkChar)
	{
		if (!pkChar)
			return;

		if (pkGuild)
		{
			DWORD dwGuildID = pkGuild->GetID();
			if (m_RegGuilds.find(dwGuildID) != m_RegGuilds.end())
			{
				CMgrMap* pMap = m_RegGuilds.find(dwGuildID)->second;
				if (pMap)
				{
					if (!pMap->IsPartecipant(pkChar->GetPlayerID()))
						WarpOut(pkChar);
				}
				else
					WarpOut(pkChar);
			}
			else
				WarpOut(pkChar);
		}
		else
			WarpOut(pkChar);
	}

	void CMgr::WarpOut(LPCHARACTER pkChar)
	{
		if (!pkChar)
			return;

		PIXEL_POSITION posSub = GetSubXYZ();
		if (!posSub.x)
			pkChar->WarpSet(EMPIRE_START_X(pkChar->GetEmpire()), EMPIRE_START_Y(pkChar->GetEmpire()));
		else
			pkChar->WarpSet(posSub.x, posSub.y);
	}

	void CMgr::Start(LPCHARACTER pkChar, CGuild* pkGuild)
	{
		if ((!pkChar) || (!pkGuild))
			return;

		CMgrMap* pMap = m_RegGuilds.find(pkGuild->GetID())->second;
		if (pMap)
			pMap->StartDungeon(pkChar);
	}

	// bool CMgr::Damage(LPCHARACTER pkStatue, CGuild* pkGuild)
	bool CMgr::Damage(LPCHARACTER pkStatue, LPCHARACTER pkAttacker, DWORD damage, CGuild* pkGuild)
	{
		if ((!pkStatue) || (!pkGuild))
			return false;
		
		const auto guild = pkAttacker->GetGuild();
		if (!guild)
			return false;

		CMgrMap* pMap = m_RegGuilds.find(pkGuild->GetID())->second;
		if (!pMap)
			return false;

		return pMap->Damage(pkStatue, pkAttacker, damage);
	}

	void CMgr::Remove(DWORD dwGuildID)
	{
		RegGuildsMap::const_iterator iter = m_RegGuilds.find(dwGuildID), iterEnd = m_RegGuilds.end();
		if (iter != iterEnd)
			m_RegGuilds.erase(iter, iterEnd);
	}

	void CMgr::OnKill(DWORD dwVnum, CGuild* pkGuild)
	{
		if ((!dwVnum) || (!pkGuild))
			return;

		CMgrMap* pMap = m_RegGuilds.find(pkGuild->GetID())->second;
		if (!pMap)
			return;

		pMap->OnKill(dwVnum);
	}

	void CMgr::OnKillStatue(LPITEM pkItem, LPCHARACTER pkChar, LPCHARACTER pkStatue, CGuild* pkGuild)
	{
		if ((!pkItem) || (!pkChar) || (!pkStatue) || (!pkGuild))
			return;

		if (pkItem->GetOriginalVnum() != (DWORD)(SEAL_VNUM_KILL_STATUE))
			return;

		CMgrMap* pMap = m_RegGuilds.find(pkGuild->GetID())->second;
		if (!pMap)
			return;
		else if (!pMap->IsPartecipant(pkChar->GetPlayerID()))
			return;

		pMap->OnKillStatue(pkItem, pkChar, pkStatue);
	}

	void CMgr::OnKillCommon(LPCHARACTER pkMonster, LPCHARACTER pkChar, CGuild* pkGuild)
	{
		if ((!pkMonster) || (!pkChar) || (!pkGuild))
			return;

		CMgrMap* pMap = m_RegGuilds.find(pkGuild->GetID())->second;
		if (!pMap)
			return;
		else if (!pMap->IsPartecipant(pkChar->GetPlayerID()))
			return;
		else if (pMap->GetDungeonStep() < 3)
			return;

		int iChance = number(1, 100);
		if (iChance > 70)
		{
			LPITEM pkItem = ITEM_MANAGER::instance().CreateItem(SEAL_VNUM_KILL_STATUE);
			if (!pkItem)
				return;

			PIXEL_POSITION mPos;
			mPos.x = pkMonster->GetX();
			mPos.y = pkMonster->GetY();

			pkItem->AddToGround(pMap->GetMapIndex(), mPos);
			pkItem->StartDestroyEvent();
			pkItem->SetOwnership(pkChar, 60);
		}
	}

	bool CMgr::CanGetReward(LPCHARACTER pkChar, CGuild* pkGuild)
	{
		if ((!pkChar) || (!pkGuild))
			return false;

		CMgrMap* pMap = m_RegGuilds.find(pkGuild->GetID())->second;
		if (!pMap)
			return false;
		else if (!pMap->IsPartecipant(pkChar->GetPlayerID()))
			return false;
		else if (pMap->GetDungeonStep() != 4)
			return false;

		DWORD dwTime = get_global_time();
		if (pMap->GetRewardTime() > dwTime)
			return false;
		else if (pMap->CheckRewarder(pkChar->GetPlayerID()))
			return false;

		return true;
	}

	void CMgr::Reward(LPCHARACTER pkChar, CGuild* pkGuild, BYTE bReward)
	{
		if ((!pkChar) || (!pkGuild))
			return;

		CMgrMap* pMap = m_RegGuilds.find(pkGuild->GetID())->second;
		if (!pMap)
			return;

		pMap->GiveReward(pkChar, bReward);
	}

	void CMgr::OpenRanking(LPCHARACTER pkChar)
	{
		if (!pkChar)
			return;
	}

	void CMgr::MemberRemoved(LPCHARACTER pkChar, CGuild* pkGuild)
	{
		if ((!pkChar) || (!pkGuild))
			return;

		if (!MeleyLair::CMgr::instance().IsMeleyMap(pkChar->GetMapIndex()))
			return;

		DWORD dwGuildID = pkGuild->GetID();
		if (m_RegGuilds.find(dwGuildID) != m_RegGuilds.end())
		{
			CMgrMap* pMap = m_RegGuilds.find(dwGuildID)->second;
			if (pMap)
			{
				if (pMap->IsPartecipant(pkChar->GetPlayerID()))
					pMap->Partecipant(false, pkChar->GetPlayerID());

				WarpOut(pkChar);
			}
		}
	}

	void CMgr::GuildRemoved(CGuild* pkGuild)
	{
		if (!pkGuild)
			return;

		DWORD dwGuildID = pkGuild->GetID();
		if (m_RegGuilds.find(dwGuildID) != m_RegGuilds.end())
		{
			CMgrMap* pMap = m_RegGuilds.find(dwGuildID)->second;
			if (pMap)
				pMap->EndDungeonWarp();
		}
	}
};
#endif
