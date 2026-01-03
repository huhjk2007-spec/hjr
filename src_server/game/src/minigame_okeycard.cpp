#include "stdafx.h"

#ifdef __MINI_GAME_RUMI__
#include "minigame_manager.h"

#include "../../common/length.h"
#include "../../common/tables.h"

#include "char.h"
#include "desc_client.h"
#include "log.h"
#include "db.h"
#include "item.h"
#ifdef ENABLE_PLAYER_RANK
#include "RankPlayer.h"
#endif


void CHARACTER::MiniGameRumiStart()
{
	if (GetExchange() || GetMyShop() || GetShopOwner() || IsOpenSafebox() || IsCubeOpen()
#ifdef __AURA_SYSTEM__
		|| IsAuraRefineWindowOpen()
#endif
	)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot use a Scroll of the Location while another window is open."));
		return;
	}

	if (GetGold() < EMonsterOkeyCardEvent::RUMI_PLAY_YANG)
	{
		ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You don't have enough Yang."));
		return;
	}

	if (CountSpecifyItem(EMonsterOkeyCardEvent::RUMI_PLAY_ITEM) < 1)
	{
		ChatPacket(CHAT_TYPE_INFO, "You dont have any cardsets.");
		return;
	}

	if (m_MiniGameRumiCardDeckCount <= 0)
	{
		TPacketGCMiniGameRumi pack;
		pack.header = HEADER_GC_MINI_GAME_RUMI;
		pack.subheader = MINI_GAME_RUMI_SUBHEADER_GC_START;

		ChangeGold(-EMonsterOkeyCardEvent::RUMI_PLAY_YANG);
		RemoveSpecifyItem(EMonsterOkeyCardEvent::RUMI_PLAY_ITEM, 1);
		MiniGameRumiClean();
		MiniGameRumiRandomDeck();
		GetDesc()->Packet(&pack, sizeof(pack));
	}
	else
		ChatPacket(CHAT_TYPE_INFO, "Error");
}

void CHARACTER::MiniGameRumiClean()
{
	m_MiniGameRumiCardDeckCount = 0;
	m_MiniGameRumiPoints = 0;
	memset(&m_MiniGameRumiHandCards, 0, sizeof(m_MiniGameRumiHandCards));
	memset(&m_MiniGameRumiFieldCards, 0, sizeof(m_MiniGameRumiFieldCards));
	memset(&m_MiniGameRumiDeckCards, 0, sizeof(m_MiniGameRumiDeckCards));
}

void CHARACTER::MiniGameRumiExit()
{
	if (m_MiniGameRumiPoints >= EMonsterOkeyCardEvent::MID_TOTAL_SCORE)
		AutoGiveItem(EMonsterOkeyCardEvent::RUMI_REWARD_S); //Golden box
	else if (m_MiniGameRumiPoints < EMonsterOkeyCardEvent::MID_TOTAL_SCORE && m_MiniGameRumiPoints >= EMonsterOkeyCardEvent::LOW_TOTAL_SCORE)
		AutoGiveItem(EMonsterOkeyCardEvent::RUMI_REWARD_M); //Silver box
	else if (m_MiniGameRumiPoints > 0)
		AutoGiveItem(EMonsterOkeyCardEvent::RUMI_REWARD_L); //Bronze box

#ifdef ENABLE_PLAYER_RANK
	RankPlayer::instance().SendInfoPlayer(this, RANK_BY_MINIGANE_OKEYCARD, m_MiniGameRumiPoints);
	SetQuestFlag("rankplayer.okeycard", GetQuestFlag("rankplayer.okeycard") + m_MiniGameRumiPoints);
#endif

	MiniGameRumiClean();

	TPacketGCMiniGameRumi pack;
	pack.header = HEADER_GC_MINI_GAME_RUMI;
	pack.subheader = MINI_GAME_RUMI_SUBHEADER_GC_EXIT;

	GetDesc()->Packet(&pack, sizeof(pack));
}

void CHARACTER::MiniGameRumiHandCardClick(bool bAdd, BYTE bIndex)
{
	if (bIndex + 1 > MINI_GAME_RUMI_HAND_SLOTS_MAX_NUM)
		return;

	if (m_MiniGameRumiHandCards[bIndex].bNumber == 0)
		return;

	if (MiniGameRumiGetFieldSpace() == -1)
		return;

	TPacketGCMiniGameRumi pack;
	pack.header = HEADER_GC_MINI_GAME_RUMI;
	pack.subheader = MINI_GAME_RUMI_SUBHEADER_GC_HAND_CARD_CLICK;
	TEMP_BUFFER buf;

	if (bAdd == true)
	{
		TMiniGameRumiMoveCard src, dst;

		src.bPos = MINI_GAME_RUMI_HAND_CARD;
		src.bIndex = bIndex;
		src.bColor = m_MiniGameRumiHandCards[bIndex].bColor;
		src.bNumber = m_MiniGameRumiHandCards[bIndex].bNumber;

		dst.bPos = MINI_GAME_RUMI_FIELD_CARD;
		dst.bIndex = MiniGameRumiGetFieldSpace();
		dst.bColor = m_MiniGameRumiHandCards[bIndex].bColor;
		dst.bNumber = m_MiniGameRumiHandCards[bIndex].bNumber;

		TMiniGameRumiMove table;
		table.src = src;
		table.dst = dst;

		buf.write(&table, sizeof(table));

		pack.size = sizeof(pack) + buf.size();

		GetDesc()->BufferedPacket(&pack, sizeof(pack));
		GetDesc()->Packet(buf.read_peek(), buf.size());

		m_MiniGameRumiFieldCards[MiniGameRumiGetFieldSpace()].bColor = m_MiniGameRumiHandCards[bIndex].bColor;
		m_MiniGameRumiHandCards[bIndex].bColor = 0;
		m_MiniGameRumiFieldCards[MiniGameRumiGetFieldSpace()].bNumber = m_MiniGameRumiHandCards[bIndex].bNumber;
		m_MiniGameRumiHandCards[bIndex].bNumber = 0;
	}
	else
	{
		TMiniGameRumiMoveCard src, dst;

		src.bPos = MINI_GAME_RUMI_HAND_CARD;
		src.bIndex = bIndex;
		src.bColor = m_MiniGameRumiHandCards[bIndex].bColor;
		src.bNumber = m_MiniGameRumiHandCards[bIndex].bNumber;

		dst.bPos = MINI_GAME_RUMI_NONE_POS;
		dst.bIndex = 0;
		dst.bColor = 0;
		dst.bNumber = 0;

		TMiniGameRumiMove table;
		table.src = src;
		table.dst = dst;

		buf.write(&table, sizeof(table));

		pack.size = sizeof(pack) + buf.size();

		GetDesc()->BufferedPacket(&pack, sizeof(pack));
		GetDesc()->Packet(buf.read_peek(), buf.size());
		m_MiniGameRumiHandCards[bIndex].bNumber = 0;
		m_MiniGameRumiHandCards[bIndex].bColor = 0;
	}

	if (MiniGameRumiGetFieldSpace() == -1)
	{
		if (MiniGameRumiCheckFieldCards())
			MiniGameRumiResetField();
		else
			for (BYTE i = 0; i < MINI_GAME_RUMI_FIELD_SLOTS_MAX_NUM; ++i)
				MiniGameRumiFieldCardClick(i);
	}
}

int CHARACTER::MiniGameRumiGetHandSpace()
{
	for (int i = 0; i < MINI_GAME_RUMI_HAND_SLOTS_MAX_NUM; ++i)
		if (m_MiniGameRumiHandCards[i].bNumber == 0)
			return i;

	return -1;
}

BYTE CHARACTER::MiniGameRumiHandCardSpaceCount()
{
	BYTE bCount = 0;
	for (int i = 0; i < MINI_GAME_RUMI_HAND_SLOTS_MAX_NUM; ++i)
		if (m_MiniGameRumiHandCards[i].bNumber == 0)
			bCount++;

	return bCount;
}

BYTE CHARACTER::MiniGameRumiGetDeckSpace(BYTE number, BYTE color)
{
	for (int i = 0; i < MINI_GAME_RUMI_DECK_CARDS_MAX_NUM; ++i)
		if (m_MiniGameRumiDeckCards[i].bNumber == number && m_MiniGameRumiDeckCards[i].bColor == color)
			return 0;

	return 1;
}

void CHARACTER::MiniGameRumiRandomDeck()
{
	for (int i = 0; i < MINI_GAME_RUMI_DECK_CARDS_MAX_NUM; ++i)
	{
	bas:
		BYTE number = number(1, EMonsterOkeyCardEvent::CARD_NUMBER_END);
		BYTE color = number(1, EMonsterOkeyCardEvent::CARD_COLOR_MAX);
		if (MiniGameRumiGetDeckSpace(number, color))
		{
			m_MiniGameRumiDeckCards[i].bNumber = number;
			m_MiniGameRumiDeckCards[i].bColor = color;
		}
		else
			goto bas;
	}

	m_MiniGameRumiCardDeckCount = MINI_GAME_RUMI_DECK_CARDS_MAX_NUM;
}

void CHARACTER::MiniGameRumiDeckCardClick()
{
	if (MiniGameRumiGetHandSpace() == -1 || MiniGameRumiFieldCardSpaceCount() < 3)
		return;

	if (m_MiniGameRumiCardDeckCount < 1)
		return;

	BYTE bC = MiniGameRumiHandCardSpaceCount();
	for (int i = 0; i < bC; ++i)
	{
		if (m_MiniGameRumiCardDeckCount < 1)
			return;

		TPacketGCMiniGameRumi pack;
		pack.header = HEADER_GC_MINI_GAME_RUMI;
		pack.subheader = MINI_GAME_RUMI_SUBHEADER_GC_DECK_CARD_CLICK;

		TMiniGameRumiMoveCard src, dst;

		src.bPos = MINI_GAME_RUMI_DECK_CARD;
		src.bIndex = m_MiniGameRumiCardDeckCount;
		src.bColor = m_MiniGameRumiDeckCards[m_MiniGameRumiCardDeckCount - 1].bColor;
		src.bNumber = m_MiniGameRumiDeckCards[m_MiniGameRumiCardDeckCount - 1].bNumber;

		dst.bPos = MINI_GAME_RUMI_HAND_CARD;
		dst.bIndex = MiniGameRumiGetHandSpace();
		dst.bColor = m_MiniGameRumiDeckCards[m_MiniGameRumiCardDeckCount - 1].bColor;
		dst.bNumber = m_MiniGameRumiDeckCards[m_MiniGameRumiCardDeckCount - 1].bNumber;

		TMiniGameRumiMove table;
		table.src = src;
		table.dst = dst;

		TEMP_BUFFER buf;
		buf.write(&table, sizeof(table));

		pack.size = sizeof(pack) + buf.size();

		m_MiniGameRumiHandCards[MiniGameRumiGetHandSpace()].bColor = m_MiniGameRumiDeckCards[m_MiniGameRumiCardDeckCount - 1].bColor;
		m_MiniGameRumiHandCards[MiniGameRumiGetHandSpace()].bNumber = m_MiniGameRumiDeckCards[m_MiniGameRumiCardDeckCount - 1].bNumber;

		GetDesc()->BufferedPacket(&pack, sizeof(pack));
		GetDesc()->Packet(buf.read_peek(), buf.size());

		m_MiniGameRumiCardDeckCount--;
	}
}

void CHARACTER::MiniGameRumiFieldCardClick(BYTE bIndex)
{
	if (m_MiniGameRumiFieldCards[bIndex].bColor == 0 && m_MiniGameRumiFieldCards[bIndex].bNumber == 0)
		return;

	TPacketGCMiniGameRumi pack;
	pack.header = HEADER_GC_MINI_GAME_RUMI;
	pack.subheader = MINI_GAME_RUMI_SUBHEADER_GC_FIELD_CARD_CLICK;

	TEMP_BUFFER buf;

	TMiniGameRumiMoveCard src, dst;

	src.bPos = MINI_GAME_RUMI_FIELD_CARD;
	src.bIndex = bIndex;
	src.bColor = m_MiniGameRumiFieldCards[bIndex].bColor;
	src.bNumber = m_MiniGameRumiFieldCards[bIndex].bNumber;

	dst.bPos = MINI_GAME_RUMI_HAND_CARD;
	dst.bIndex = MiniGameRumiGetHandSpace();
	dst.bColor = m_MiniGameRumiFieldCards[bIndex].bColor;
	dst.bNumber = m_MiniGameRumiFieldCards[bIndex].bNumber;

	TMiniGameRumiMove table;
	table.src = src;
	table.dst = dst;

	buf.write(&table, sizeof(table));

	pack.size = sizeof(pack) + buf.size();

	GetDesc()->BufferedPacket(&pack, sizeof(pack));
	GetDesc()->Packet(buf.read_peek(), buf.size());

	m_MiniGameRumiHandCards[MiniGameRumiGetHandSpace()].bColor = m_MiniGameRumiFieldCards[bIndex].bColor;
	m_MiniGameRumiFieldCards[bIndex].bColor = 0;

	m_MiniGameRumiHandCards[MiniGameRumiGetHandSpace()].bNumber = m_MiniGameRumiFieldCards[bIndex].bNumber;
	m_MiniGameRumiFieldCards[bIndex].bNumber = 0;
}

bool CHARACTER::MiniGameRumiFieldCardsMatch()
{
	if (m_MiniGameRumiFieldCards[0].bNumber == m_MiniGameRumiFieldCards[1].bNumber - 1 && m_MiniGameRumiFieldCards[1].bNumber == m_MiniGameRumiFieldCards[2].bNumber - 1)
		return true;
	if (m_MiniGameRumiFieldCards[0].bNumber == m_MiniGameRumiFieldCards[2].bNumber - 1 && m_MiniGameRumiFieldCards[2].bNumber == m_MiniGameRumiFieldCards[1].bNumber - 1)
		return true;
	if (m_MiniGameRumiFieldCards[1].bNumber == m_MiniGameRumiFieldCards[0].bNumber - 1 && m_MiniGameRumiFieldCards[0].bNumber == m_MiniGameRumiFieldCards[2].bNumber - 1)
		return true;
	if (m_MiniGameRumiFieldCards[0].bNumber == m_MiniGameRumiFieldCards[1].bNumber - 1 && m_MiniGameRumiFieldCards[2].bNumber == m_MiniGameRumiFieldCards[0].bNumber - 1)
		return true;
	if (m_MiniGameRumiFieldCards[1].bNumber == m_MiniGameRumiFieldCards[0].bNumber - 1 && m_MiniGameRumiFieldCards[2].bNumber == m_MiniGameRumiFieldCards[1].bNumber - 1)
		return true;
	if (m_MiniGameRumiFieldCards[1].bNumber == m_MiniGameRumiFieldCards[2].bNumber - 1 && m_MiniGameRumiFieldCards[2].bNumber == m_MiniGameRumiFieldCards[0].bNumber - 1)
		return true;
	if (m_MiniGameRumiFieldCards[0].bNumber == m_MiniGameRumiFieldCards[1].bNumber && m_MiniGameRumiFieldCards[1].bNumber == m_MiniGameRumiFieldCards[2].bNumber)
		return true;

	return false;
}

void CHARACTER::MiniGameRumiResetField()
{
	for (BYTE i = 0; i < MINI_GAME_RUMI_FIELD_SLOTS_MAX_NUM; ++i)
	{
		m_MiniGameRumiFieldCards[i].bColor = 0;
		m_MiniGameRumiFieldCards[i].bNumber = 0;
	}
}

int CHARACTER::MiniGameRumiGetFieldSpace()
{
	for (int i = 0; i < MINI_GAME_RUMI_FIELD_SLOTS_MAX_NUM; ++i)
		if (m_MiniGameRumiFieldCards[i].bNumber == 0)
			return i;

	return -1;
}

BYTE CHARACTER::MiniGameRumiFieldCardSpaceCount()
{
	BYTE bCount = 0;
	for (int i = 0; i < MINI_GAME_RUMI_FIELD_SLOTS_MAX_NUM; ++i)
		if (m_MiniGameRumiFieldCards[i].bNumber == 0)
			bCount++;

	return bCount;
}

bool CHARACTER::MiniGameRumiCheckFieldCards()
{
	BYTE bScore;

	if ((m_MiniGameRumiFieldCards[0].bColor == m_MiniGameRumiFieldCards[1].bColor && m_MiniGameRumiFieldCards[1].bColor == m_MiniGameRumiFieldCards[2].bColor) && (m_MiniGameRumiFieldCards[0].bNumber == m_MiniGameRumiFieldCards[1].bNumber && m_MiniGameRumiFieldCards[1].bNumber == m_MiniGameRumiFieldCards[2].bNumber))
	{
		m_MiniGameRumiPoints += 150;
		bScore = 150;
	}
	else if ((m_MiniGameRumiFieldCards[0].bColor == m_MiniGameRumiFieldCards[1].bColor && m_MiniGameRumiFieldCards[1].bColor == m_MiniGameRumiFieldCards[2].bColor) && MiniGameRumiFieldCardsMatch())
	{
		m_MiniGameRumiPoints += 100;
		bScore = 100;
	}
	else if (m_MiniGameRumiFieldCards[0].bColor == m_MiniGameRumiFieldCards[1].bColor && m_MiniGameRumiFieldCards[1].bColor == m_MiniGameRumiFieldCards[2].bColor)
	{
		m_MiniGameRumiPoints += MIN(m_MiniGameRumiFieldCards[0].bNumber, MIN(m_MiniGameRumiFieldCards[1].bNumber, m_MiniGameRumiFieldCards[2].bNumber)) * 10 + 10;
		bScore = MIN(m_MiniGameRumiFieldCards[0].bNumber, MIN(m_MiniGameRumiFieldCards[1].bNumber, m_MiniGameRumiFieldCards[2].bNumber)) * 10 + 10;
	}
	else if (MiniGameRumiFieldCardsMatch())
	{
		m_MiniGameRumiPoints += MIN(m_MiniGameRumiFieldCards[0].bNumber, MIN(m_MiniGameRumiFieldCards[1].bNumber, m_MiniGameRumiFieldCards[2].bNumber)) * 10;
		bScore = MIN(m_MiniGameRumiFieldCards[0].bNumber, MIN(m_MiniGameRumiFieldCards[1].bNumber, m_MiniGameRumiFieldCards[2].bNumber)) * 10;
	}
	else
		bScore = 0;

	if (bScore)
	{
		TPacketGCMiniGameRumi pack;
		pack.header = HEADER_GC_MINI_GAME_RUMI;
		pack.subheader = MINI_GAME_RUMI_SUBHEADER_GC_SCORE_INCREASE;
		TMiniGameRumiScore table;
		table.bScore = bScore;
		table.sTotalScore = m_MiniGameRumiPoints;

		TEMP_BUFFER buf;
		buf.write(&table, sizeof(table));

		pack.size = sizeof(pack) + buf.size();

		GetDesc()->BufferedPacket(&pack, sizeof(pack));
		GetDesc()->Packet(buf.read_peek(), buf.size());

		return true;
	}

	return false;
}
#endif