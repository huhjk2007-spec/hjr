#include "stdafx.h"

#ifdef ENABLE_MINI_GAME
#include "minigame_manager.h"

#include "../../common/length.h"
#include "../../common/tables.h"
#include "config.h"
#include "desc.h"
#include "desc_manager.h"
#include "sectree_manager.h"
#include "char.h"
#include "char_manager.h"
#include "questmanager.h"
#include "../../common/VnumHelper.h"

CMiniGameManager::CMiniGameManager()
{
	//Initialize();
}

CMiniGameManager::~CMiniGameManager()
{
	//Destroy();
}

bool CMiniGameManager::Initialize()
{
	return true;
}

void CMiniGameManager::Destroy()
{
	return;
}

void CMiniGameManager::SpawnCardNpc(bool bSpawn)
{
	if (bSpawn == true)
	{
		CharacterVectorInteractor i;
		if (CHARACTER_MANAGER::instance().GetCharactersByRaceNum(EMonsterOkeyCardEvent::OKEY_CARD_NPC, i))
		{
			CharacterVectorInteractor::iterator it = i.begin();
			while (it != i.end())
				M2_DESTROY_CHARACTER(*it++);
		}

		struct SNPCOkeyCardNpcPosition
		{
			long lMapIndex;
			int x, y, z;
		}
		positions[] =
		{
			{	1,	608,	620,	3	},
			{	21,	596,	612,	3	},
			{	41,	354,	740,	4	},
			{	0,	0,		0,		0	},
		};

		SNPCOkeyCardNpcPosition* p = positions;
		while (p->lMapIndex)
		{
			if (map_allow_find(p->lMapIndex))
			{
				PIXEL_POSITION posBase;
				if (!SECTREE_MANAGER::instance().GetMapBasePositionByMapIndex(p->lMapIndex, posBase))
				{
					sys_err("cannot get map base position %d", p->lMapIndex);
					p++;
					continue;
				}

				CHARACTER_MANAGER::instance().SpawnMob(EMonsterOkeyCardEvent::OKEY_CARD_NPC, p->lMapIndex, posBase.x + p->x * 100, posBase.y + p->y * 100, p->z, false, -1);
			}
			p++;
		}
	}
	else
	{
		CharacterVectorInteractor i;
		if (CHARACTER_MANAGER::instance().GetCharactersByRaceNum(EMonsterOkeyCardEvent::OKEY_CARD_NPC, i))
		{
			CharacterVectorInteractor::iterator it = i.begin();

			while (it != i.end())
				M2_DESTROY_CHARACTER(*it++);
		}
	}
}

void CMiniGameManager::SpawnCatchKingNpc(bool bSpawn)
{
	if (bSpawn == true)
	{
		CharacterVectorInteractor i;
		if (CHARACTER_MANAGER::instance().GetCharactersByRaceNum(EMonsterCatchKingEvent::CATCH_KING_NPC, i))
		{
			CharacterVectorInteractor::iterator it = i.begin();
			while (it != i.end())
				M2_DESTROY_CHARACTER(*it++);
		}

		struct SNPCCatchKingNpcPosition
		{
			long lMapIndex;
			int x, y, z;
		}

		positions[] =
		{
			{	1,	608,	623,	3	},
			{	21,	596,	614,	3	},
			{	41,	350,	738,	4	},
			{	0,	0,		0,		0	},
		};

		SNPCCatchKingNpcPosition* p = positions;
		while (p->lMapIndex)
		{
			if (map_allow_find(p->lMapIndex))
			{
				PIXEL_POSITION posBase;
				if (!SECTREE_MANAGER::instance().GetMapBasePositionByMapIndex(p->lMapIndex, posBase))
				{
					sys_err("cannot get map base position %d", p->lMapIndex);
					p++;
					continue;
				}

				CHARACTER_MANAGER::instance().SpawnMob(EMonsterCatchKingEvent::CATCH_KING_NPC, p->lMapIndex, posBase.x + p->x * 100, posBase.y + p->y * 100, p->z, false, -1);
			}
			p++;
		}
	}
	else
	{
		CharacterVectorInteractor i;
		if (CHARACTER_MANAGER::instance().GetCharactersByRaceNum(EMonsterCatchKingEvent::CATCH_KING_NPC, i))
		{
			CharacterVectorInteractor::iterator it = i.begin();

			while (it != i.end())
				M2_DESTROY_CHARACTER(*it++);
		}
	}
}

#endif
