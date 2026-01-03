#include "stdafx.h"
#ifdef ENABLE_TELEPORT_SYSTEM
#include "TeleportManager.h"
#include "char.h"

CTeleportManager::CTeleportManager()
{
	m_mapTeleportTypeValue.clear();
	BoostTypeValueMap();
}

CTeleportManager::~CTeleportManager()
{
	m_mapTeleport_data.clear();
}

void CTeleportManager::Initialize(TTeleportData* pData, size_t size)
{
	for (size_t i{ 0 }; i < size; ++i, ++pData)
	{
		m_mapTeleport_data[std::make_tuple(pData->wIndex, pData->wSubIndex, pData->szType)] = *pData;
	}
}

TTeleportData* CTeleportManager::GetTeleportData(WORD wIndex, WORD wSubIndex, const std::string& szType)
{
	if (GetTeleportTypeValue(szType) >= TELEPORT_TYPE_NUM)
		return nullptr;

	const TTeleportDataMap::iterator it = m_mapTeleport_data.find(std::make_tuple(wIndex, wSubIndex, szType));
	if (it == m_mapTeleport_data.end())
		return nullptr;

	return &it->second;
}

int CTeleportManager::GetTeleportTypeValue(const std::string strTypeName)
{
	if (m_mapTeleportTypeValue.find(strTypeName) != m_mapTeleportTypeValue.end())
		return m_mapTeleportTypeValue[strTypeName];

	return TELEPORT_TYPE_VILLAGE;
}

std::string CTeleportManager::GetTeleportTypeString(BYTE bType)
{
	for (auto it : m_mapTeleportTypeValue)
	{
		if (it.second == bType)
			return it.first;
	}

	return "TELEPORT_TYPE_VILLAGE";
}

void CTeleportManager::BoostTypeValueMap()
{
	m_mapTeleportTypeValue["TELEPORT_TYPE_VILLAGE"] = TELEPORT_TYPE_VILLAGE;
	m_mapTeleportTypeValue["TELEPORT_TYPE_NETURAL"] = TELEPORT_TYPE_NETURAL;
}

void CTeleportManager::WarpTeleport(LPCHARACTER ch, const TPacketCGTeleportInfo* p)
{
	if (!ch)
		return;

	TTeleportData* pTeleportData = GetTeleportData(p->wIndex, p->wSubIndex, GetTeleportTypeString(p->bType));
	if (!pTeleportData)
	{
		sys_err("Failed to find teleport data for wIndex: %d, wSubIndex: %d, bType : %d", p->wIndex, p->wSubIndex, p->bType);
		return;
	}

	uint64_t dwPrice = pTeleportData->dwPrice;
	if (ch->GetGold() < dwPrice)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You do not have enough Yang."));
		return;
	}

	if (ch->GetLevel() < pTeleportData->bMiniLevel)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your level is too low, Require : %d"), pTeleportData->bMiniLevel);
		return;
	}
	
	if (ch->GetLevel() > pTeleportData->bMaxLevel)
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Your level is too high, Require : %d"), pTeleportData->bMaxLevel);
		return;
	}
	if (ch->GetHP() < (ch->GetMaxHP() * 0.7))
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("cant_do_teleport"));
		return;
	}

	ch->ChangeGold(-dwPrice);
	long lX = pTeleportData->lX;
	long lY = pTeleportData->lY;
	ch->WarpSet(lX, lY);
}

#endif