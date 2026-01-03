#ifndef __INC_METIN_II_MINI_GAME_H__
#define __INC_METIN_II_MINI_GAME_H__

#ifdef ENABLE_MINI_GAME
#include <unordered_map>

#ifdef ENABLE_MINI_GAME_BNW
# include "lua_incl.h"
# include "quest.h"
#endif

class CMiniGameManager : public singleton<CMiniGameManager>
{
public:
	CMiniGameManager();
	virtual ~CMiniGameManager();

	bool Initialize();
	void Destroy();

	void SpawnCardNpc(bool bSpawn);
	void SpawnCatchKingNpc(bool bSpawn);

#ifdef ENABLE_MINI_GAME_BNW
public:
	int MiniGameBNW(LPCHARACTER ch, const char* data, size_t uiBytes);

	void MiniGameBNWStartGame(LPCHARACTER pkChar);
	void MiniGameBNWCardClick(LPCHARACTER pkChar, BYTE bCardPos);
	void MiniGameBNWOpenShop(LPCHARACTER pkChar);
	void MiniGameBNWDonateRanking(LPCHARACTER pkChar);

	BYTE MiniGameBNWGetRandomPos(LPCHARACTER pkChar);
	bool IsGameEnd(LPCHARACTER pkChar);
#endif

};

#endif
#endif
