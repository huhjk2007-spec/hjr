#include "stdafx.h"
#include "CharUtil.hpp"
#include "char.h"
#include "item.h"
#include "ItemUtils.h"
#if defined(__SHIP_DEFENSE__)
#	include "ShipDefense.h"
#endif
#if defined(__GUILD_DRAGONLAIR__)
#include "MeleyLair.h"
#endif

bool Unmount(CHARACTER *ch)
{
	if (!ch->IsPC())
		return false;

	// @checkMe -> Why do you use pointer to pointer?
	auto *mountItem = FindToggleItem(ch, true, TOGGLE_MOUNT);
	if (mountItem && mountItem->GetSocket(ITEM_SOCKET_TOGGLE_RIDING))
	{
		mountItem->SetSocket(ITEM_SOCKET_TOGGLE_RIDING, 0);
		ch->PointChange(POINT_ST, 0);
		ch->PointChange(POINT_DX, 0);
		ch->PointChange(POINT_HT, 0);
		ch->PointChange(POINT_IQ, 0);
		ch->ComputePoints();
		return true;
	}

	if (ch->IsHorseRiding())
	{
		ch->StopRiding();
		return true;
	}

	return false;
}


bool Mount(CHARACTER *ch)
{
	if (ch->GetHorse())
	{
		ch->StartRiding();
		return true;
	}

	LPITEM armor = ch->GetWear(WEAR_BODY);

	if (armor && (armor->GetVnum() >= 11901 && armor->GetVnum() <= 11904))
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("CANNOT_RIDE_WHILE_WEARING_DRESS"));
		return false;
	}

	if (!IsMountableZone(ch->GetMapIndex(), false))
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("CANNOT_RIDE_IN_THIS_MAP"));
		return false;
	}

	if (ch->IsPolymorphed())
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("CANNOT_RIDE_WHILE_POLYMORPHED"));
		return false;
	}
	
	// @checkMe -> Why do you use pointer to pointer?
	auto *item = FindToggleItem(ch, true, TOGGLE_MOUNT);
	if (item)
	{

		item->SetSocket(ITEM_SOCKET_TOGGLE_RIDING, 1);
		ch->ComputePoints();
		return true;
	}

	auto *newMountItem = FindToggleItem(ch, false, TOGGLE_MOUNT);

	if (newMountItem)
	{
		ActivateToggleItem(ch, newMountItem);
		newMountItem->SetSocket(ITEM_SOCKET_TOGGLE_RIDING, 1);
		ch->ComputePoints();
		return true;
	}

	return false;
}

bool IsMountableZone(int map_index, bool isHorse)
{
	// here mapy po indexie sprawdzamy ale no nie wiem moze co najwyzej ten ox
	if (map_index == 1 || map_index == 21 || map_index == 41 ||
		map_index == 401 || map_index == 410 || map_index == 110 || map_index == 113 || map_index == 201)
		return false;

#ifdef ENABLE_BLOCK_MOUNT_DUNGEON
	if (CShipDefenseManager::Instance().IsDungeon(map_index) || MeleyLair::CMgr::instance().IsMeleyMap(map_index))
		return false;
#endif

	return true;
}
