#include "stdafx.h"

#ifdef ENABLE_MINI_GAME_BNW
#include "config.h"

#include <random>
#include <iterator>
#include <iostream>
#include <algorithm>
#include <ctime>

#include "../../common/length.h"
#include "../../common/tables.h"
#include "p2p.h"
#include "locale_service.h"
#include "char.h"
#include "utils.h"
#include "desc_client.h"
#include "desc_manager.h"
#include "buffer_manager.h"
#include "packet.h"
#include "questmanager.h"
#include "questlua.h"
#include "start_position.h"
#include "char_manager.h"
#include "item_manager.h"
#include "sectree_manager.h"
#include "regen.h"
#include "log.h"
#include "db.h"
#include "target.h"
#include "party.h"
#include "shop.h"
#include "shop_manager.h"

#ifdef ENABLE_PLAYER_RANK
#include "RankPlayer.h"
#endif
#include "minigame_manager.h"

int CMiniGameManager::MiniGameBNW(LPCHARACTER ch, const char* data, size_t uiBytes)
{
	if (!ch)
		return -1;

	const TPacketCGMiniGameBNW* p = (TPacketCGMiniGameBNW*)data;

	if (uiBytes < sizeof(TPacketCGMiniGameBNW))
		return -1;

	uiBytes -= sizeof(TPacketCGMiniGameBNW);

	sys_log(0, "CMiniGameManager::MiniGameBNW : Subheader %d - SubArgument %d", p->bSubheader, p->bSubArgument);

	switch (p->bSubheader)
	{
		case SUBHEADER_GC_BNW_START:
			MiniGameBNWStartGame(ch);
			return 0;

		case SUBHEADER_GC_BNW_COMPARE:
			MiniGameBNWCardClick(ch, p->bSubArgument);
			return 0;
			
		case SUBHEADER_GC_BNW_UPDATE_RANKING:
			MiniGameBNWDonateRanking(ch);
			return 0;

		case SUBHEADER_GC_BNW_OPEN_SHOP:
			MiniGameBNWOpenShop(ch);
			return 0;

		default:
			sys_err("CMiniGameManager::MiniGameBNW : Unknown subheader %d : %s", p->bSubheader, ch->GetName());
			break;
	}

	return 0;
}

void CMiniGameManager::MiniGameBNWStartGame(LPCHARACTER pkChar)
{
	if (pkChar == nullptr)
		return;

	if (!pkChar->GetDesc())
		return;

	if (pkChar->MiniGameBNWGetGameStatus() == true)
		return;

	const auto event = CHARACTER_MANAGER::Instance().CheckEventIsActive(EVENT_MINI_GAME_BNW, 0);
	if(event == NULL)
	{
		pkChar->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This event is not currently active."));
		return;
	}

	if (pkChar->GetGold() < BNW_PLAY_YANG)
	{
		pkChar->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You don't have enough Yang."));
		return;
	}

	if (pkChar->CountSpecifyItem(BNW_PLAY_ITEM) < 1)
	{
		pkChar->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You dont have any cardsets."));
		return;
	}

	pkChar->RemoveSpecifyItem(BNW_PLAY_ITEM, 1);
	pkChar->ChangeGold(-BNW_PLAY_YANG);
	// pkChar->PointChange(POINT_GOLD, -BNW_PLAY_YANG);

	pkChar->m_vecBNWPlayerCards.clear();
	pkChar->m_vecBNWOpponentCards.clear();

	for (BYTE i = 0; i < BNW_CARD_MAX_NUM; i++)
	{
		pkChar->m_vecBNWPlayerCards.push_back(TBNWCard(i, false));
		pkChar->m_vecBNWOpponentCards.push_back(TBNWCard(i, false));
	}

	// Shuffle the cards set
	// std::random_device rd;
	// std::mt19937 mt(rd());
	// std::shuffle(pkChar->m_vecBNWOpponentCards.begin(), pkChar->m_vecBNWOpponentCards.end(), mt);

	// Player: Index = card number
	// Opponent: Index != card number

	pkChar->MiniGameBNWSetGameStatus(true);

	TPacketGCMiniGameBNW packet{};
	packet.bHeader = HEADER_GC_MINI_GAME_BNW;
	packet.bSubheader = SUBHEADER_GC_BNW_START;
	packet.wSize = sizeof(packet);
	pkChar->GetDesc()->Packet(&packet, sizeof(TPacketGCMiniGameBNW));
}

BYTE CMiniGameManager::MiniGameBNWGetRandomPos(LPCHARACTER pkChar)
{
	std::vector<BYTE> bPositions;

	for (size_t i = 0; i < pkChar->m_vecBNWOpponentCards.size(); i++)
	{
		if (!pkChar->m_vecBNWOpponentCards[i].bIsUsed)
			bPositions.emplace_back(i);
	}

	const BYTE randomPos = static_cast<BYTE>(number(0, bPositions.size() - 1));
	return bPositions[randomPos];
}

bool CMiniGameManager::IsGameEnd(LPCHARACTER pkChar)
{
	bool isEnd = true;

	for (size_t i = 0; i < pkChar->m_vecBNWPlayerCards.size(); i++)
	{
		if (!pkChar->m_vecBNWPlayerCards[i].bIsUsed)
		{
			isEnd = false;
		}
	}

	for (size_t i = 0; i < pkChar->m_vecBNWOpponentCards.size(); i++)
	{
		if (!pkChar->m_vecBNWOpponentCards[i].bIsUsed)
		{
			isEnd = false;
		}
	}

	return isEnd;
}

void CMiniGameManager::MiniGameBNWCardClick(LPCHARACTER pkChar, BYTE bCardPos)
{
	if (pkChar == nullptr)
		return;

	if (!pkChar->GetDesc())
		return;

	if (pkChar->MiniGameBNWGetGameStatus() == false)
		return;

	const auto event = CHARACTER_MANAGER::Instance().CheckEventIsActive(EVENT_MINI_GAME_BNW, 0);
	if(event == NULL)
	{
		pkChar->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This event is not currently active."));
		return;
	}

	if (bCardPos >= BNW_CARD_MAX_NUM)
		return;

	const TBNWCard clickedCard = pkChar->m_vecBNWPlayerCards[bCardPos];

	if (clickedCard.bIsUsed)
		return;

	const BYTE bOpponentPos = MiniGameBNWGetRandomPos(pkChar);

	if (bOpponentPos >= BNW_CARD_MAX_NUM)
		return;

	const TBNWCard opponentCard = pkChar->m_vecBNWOpponentCards[bOpponentPos];

	if (opponentCard.bIsUsed)
		return;

	pkChar->m_vecBNWPlayerCards[bCardPos].bIsUsed = true;
	pkChar->m_vecBNWOpponentCards[bOpponentPos].bIsUsed = true;

	char cWinIndex = -1;
	if (clickedCard.bIndex < opponentCard.bIndex)
	{
		cWinIndex = 0;
		pkChar->MiniGameBNWSetOpponentScore(pkChar->MiniGameBNWGetOpponentScore() + 1);
	}
	else if (clickedCard.bIndex > opponentCard.bIndex)
	{
		cWinIndex = 1;
		pkChar->MiniGameBNWSetPlayerScore(pkChar->MiniGameBNWGetPlayerScore() + 1);
	}
	else
	{
		cWinIndex = 2;
	}

	const bool bIsGameEnd = IsGameEnd(pkChar);
	if (bIsGameEnd)
	{
		{
			if (pkChar->MiniGameBNWGetOpponentScore() < pkChar->MiniGameBNWGetPlayerScore())
				cWinIndex = 3;
			else if (pkChar->MiniGameBNWGetOpponentScore() > pkChar->MiniGameBNWGetPlayerScore())
				cWinIndex = 4;
			else
				cWinIndex = 5;
		}

		pkChar->AutoGiveItem(BNW_REWARD_VNUM, pkChar->MiniGameBNWGetPlayerScore());
	}

	TPacketGCMiniGameBNW packet{};
	packet.bHeader = HEADER_GC_MINI_GAME_BNW;
	packet.bSubheader = SUBHEADER_GC_BNW_COMPARE;

	TPacketGCMiniGameBNWCompare packetSecond{};
	packetSecond.cWinIndex = cWinIndex;
	packetSecond.bClickedIndex = bCardPos;
	packetSecond.bOpponentIndex = opponentCard.bIndex;
	packetSecond.bMyScore = pkChar->MiniGameBNWGetPlayerScore();

	packet.wSize = sizeof(packet) + sizeof(packetSecond);

	pkChar->GetDesc()->BufferedPacket(&packet, sizeof(TPacketGCMiniGameBNW));
	pkChar->GetDesc()->Packet(&packetSecond, sizeof(TPacketGCMiniGameBNWCompare));

	if (bIsGameEnd)
	{
		// Clear data for the next game
		pkChar->MiniGameBNWSetGameStatus(false);
		pkChar->MiniGameBNWSetPlayerScore(0);
		pkChar->MiniGameBNWSetOpponentScore(0);
		pkChar->m_vecBNWPlayerCards.clear();
		pkChar->m_vecBNWOpponentCards.clear();
	}
}
void CMiniGameManager::MiniGameBNWOpenShop(LPCHARACTER pkChar)
{
	if (pkChar == nullptr)
		return;

	if (!pkChar->GetDesc())
		return;

	const auto event = CHARACTER_MANAGER::Instance().CheckEventIsActive(EVENT_MINI_GAME_BNW, 0);
	if(event == NULL)
	{
		pkChar->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This event is not currently active."));
		return;
	}

	if (pkChar->GetExchange() || pkChar->GetMyShop() || pkChar->GetShopOwner() || pkChar->IsOpenSafebox() || pkChar->IsCubeOpen()
#ifdef ENABLE_AURA_SYSTEM
		|| pkChar->IsAuraRefineWindowOpen()
#endif
		|| pkChar->IsStun() || pkChar->IsDead())
	{
		return;
	}

	LPSHOP pkShop = CShopManager::Instance().Get(103);
	if (!pkShop)
		return;

	pkShop->AddGuest(pkChar, 0, false);
	pkChar->SetShopOwner(pkChar);
}

void CMiniGameManager::MiniGameBNWDonateRanking(LPCHARACTER pkChar)
{
	if (pkChar == nullptr)
		return;

	if (!pkChar->GetDesc())
		return;


	const auto event = CHARACTER_MANAGER::Instance().CheckEventIsActive(EVENT_MINI_GAME_BNW, 0);
	if(event == NULL)
	{
		pkChar->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("This event is not currently active."));
		return;
	}

	if (pkChar->CountSpecifyItem(BNW_REWARD_VNUM) < BNW_DONATION_PRICE)
	{
		pkChar->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You need %d Seer Coins to be able to make a donation."), BNW_DONATION_PRICE);
		return;
	}

	pkChar->RemoveSpecifyItem(BNW_REWARD_VNUM, BNW_DONATION_PRICE);

#ifdef ENABLE_PLAYER_RANK
	RankPlayer::instance().SendInfoPlayer(pkChar, RANK_BY_MINIGANE_BNW, 1);
	pkChar->SetQuestFlag("rankplayer.bnw", pkChar->GetQuestFlag("rankplayer.bnw") + 1);
#endif
}
#endif
