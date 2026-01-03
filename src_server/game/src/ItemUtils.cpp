#include "stdafx.h"
#include "../../common/tables.h"
#include "item.h"
#include "item_manager.h"
#include "char.h"
#include "ItemUtils.h"
#include "../../common/VnumHelper.h"
#include "../../common/PulseManager.h"
#include "skill.h"
#include "motion.h"
#include "PetSystem.h"
#include "utils.h"

#ifdef __ENABLE_SHAMAN_SYSTEM__
	#include "ShamanSystem.h"
#endif
#ifdef ENABLE_TITLE_SYSTEM
#include "TitleSystem.h"
#endif


bool CanModifyItem(const LPITEM item)
{
	if (!item)
		return false;

	if (item->IsExchanging())
	{
		return false;
	}

	if (item->isLocked())
	{
		return false;
	}

	return true;
}

bool CanStack(const LPITEM from, const LPITEM to)
{
	if (!from || !to)
		return false;

	if (from == to)
		return false;

	if (from->GetVnum() != to->GetVnum())
		return false;

	if (!to->IsStackable())
		return false;

	for (auto i = 0; i < ITEM_SOCKET_MAX_NUM; ++i)
		if (from->GetSocket(i) != to->GetSocket(i))
		{
			return false;
		}

	return true;
}

bool ActivateToggleItem(LPCHARACTER ch, LPITEM item, bool bIsLoad)
{
	if (!ch)
		return false;

	// Checks before activation:
	switch (item->GetSubType())
	{
		case TOGGLE_AUTO_RECOVERY_HP:
		case TOGGLE_AUTO_RECOVERY_SP:
		{
			if (!PulseManager::Instance().IncreaseClock(ch->GetPlayerID(), ePulse::AutoRecoveryToggleUse, std::chrono::milliseconds(10000))) {
				ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Remaining time: %.2f"), PULSEMANAGER_CLOCK_TO_SEC2(ch->GetPlayerID(), ePulse::AutoRecoveryToggleUse));
				return false;
			}
			if (ch->GetArena())
			{
				ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You can not use it in the arena."));
				return false;
			}
			break;
		}
		
		case TOGGLE_MOUNT:
		{
			if (ch->GetHorse())
			{
				ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot summon mount while horse is summoned."));
				return false;
			}
			break;
		}
		
		case TOGGLE_PET: 
		{
			if (!PulseManager::Instance().IncreaseClock(ch->GetPlayerID(), ePulse::PetNormalUse, std::chrono::milliseconds(10000))) {
				ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Remaining time: %.2f"), PULSEMANAGER_CLOCK_TO_SEC2(ch->GetPlayerID(), ePulse::PetNormalUse));
				return false;
			}
			break;
		}

		case TOGGLE_NEW_PET: 
		{
			if (!PulseManager::Instance().IncreaseClock(ch->GetPlayerID(), ePulse::PetNewUse, std::chrono::milliseconds(10000))) {
				ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Remaining time: %.2f"), PULSEMANAGER_CLOCK_TO_SEC2(ch->GetPlayerID(), ePulse::PetNewUse));
				return false;
			}
			break;
		}

		case TOGGLE_SHAMAN:
		{
			if (!PulseManager::Instance().IncreaseClock(ch->GetPlayerID(), ePulse::ShamanToggleUse, std::chrono::milliseconds(10000))) {
				ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Remaining time: %.2f"), PULSEMANAGER_CLOCK_TO_SEC2(ch->GetPlayerID(), ePulse::ShamanToggleUse));
				return false;
			}
			break;
		}
	}

	if (item->GetCount() > 1)
	{
		int pos = ch->GetEmptyInventory(item->GetSize());

		if (-1 == pos)
		{
			ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("Not enough space in your inventory"));
			return false;
		}

		item->SetCount(item->GetCount() - 1);

		const auto item2 = ITEM_MANAGER::instance().CreateItem(item->GetVnum());
		item2->AddToCharacter(ch, TItemPos(INVENTORY, pos));

		item = item2;
	}

	item->SetSocket(ITEM_SOCKET_TOGGLE_ACTIVE, true);

	item->Lock(true);

	if (item->FindLimit(LIMIT_TIMER_BASED_ON_WEAR))
	{
		item->StartTimerBasedOnWearExpireEvent();
	}

	switch (item->GetSubType())
	{
		case TOGGLE_AUTO_RECOVERY_HP:
		case TOGGLE_AUTO_RECOVERY_SP:
		{
			item->ModifyPoints(true);
			ch->StartAffectEvent();
			break;
		}

		case TOGGLE_PET: 
		{
			uint32_t petSkinVnum = item->GetValue(ITEM_VALUE_PET_VNUM);
			LPITEM pkPetSkin = ch->GetWear(WEAR_COSTUME_PET);
			if (pkPetSkin && pkPetSkin->GetValue(ITEM_VALUE_PET_VNUM))
				petSkinVnum = pkPetSkin->GetValue(ITEM_VALUE_PET_VNUM);

			ch->GetPetSystem()->SummonItem(petSkinVnum, item->GetID(), false);
			item->ModifyPoints(true);
			break;
		}
		
		case TOGGLE_NEW_PET: 
		{
			uint32_t petSkinVnum = item->GetValue(ITEM_VALUE_PET_VNUM);
			ch->GetPetSystem()->SummonItem(petSkinVnum, item->GetID(), false);
			item->ModifyPoints(true);
			break;
		}
		
		case TOGGLE_MOUNT:
		{
			if (!item->GetSocket(ITEM_SOCKET_TOGGLE_RIDING))
				ch->CreateToggleMount(item);
			break;
		}

#ifdef __ENABLE_SHAMAN_SYSTEM__
		case TOGGLE_SHAMAN:
		{
			if (ch->GetShamanSystem())
				ch->GetShamanSystem()->SummonItem(item->GetID(), false);
			
			item->ModifyPoints(true);
			break;
		}
#endif
		case TOGGLE_AFFECT:
		{
			item->ModifyPoints(true);
			break;
		}

#ifdef ENABLE_TITLE_SYSTEM
		case TOGGLE_TITLE:
		{
			CTitleSystem::Instance().UseTitleItem(true, item->GetValue(0));
			item->ModifyPoints(true);
			break;
		}
#endif

		case TOGGLE_ANTI_EXP: 
		{
			ch->SetRefuseExp(true);
			break;
		}

		case TOGGLE_AUTO_PICKUP: 
		{
			ch->SetCanPickup(true);
			break;
		}
	}

	ch->CheckMaximumPoints();
	ch->UpdatePacket();

	return true;
}

void DeactivateToggleItem(LPCHARACTER ch, LPITEM item)
{
	if (!ch)
		return;

	item->SetSocket(ITEM_SOCKET_TOGGLE_ACTIVE, false);

	switch (item->GetSubType())
	{
		 case TOGGLE_MOUNT: 
		 {
			if (item->GetSocket(ITEM_SOCKET_TOGGLE_RIDING)) 
			{
				item->SetSocket(ITEM_SOCKET_TOGGLE_RIDING, 0, true);
			}
			ch->DestroyToggleMount();
			break;
		}
		
		case TOGGLE_AUTO_RECOVERY_HP:
		case TOGGLE_AUTO_RECOVERY_SP:
		{
			item->ModifyPoints(false);
			break;
		}

		case TOGGLE_AFFECT:
		{
			item->ModifyPoints(false);
			break;
		}

#ifdef ENABLE_TITLE_SYSTEM
		case TOGGLE_TITLE:
		{
			CTitleSystem::Instance().UseTitleItem(false, item->GetValue(0));
			item->ModifyPoints(false);
			break;
		}
#endif

		case TOGGLE_PET: 
		{
			ch->GetPetSystem()->UnsummonItem(item->GetID());
			item->ModifyPoints(false);
			break;
		}
		
		case TOGGLE_NEW_PET: 
		{
			ch->GetPetSystem()->UnsummonItem(item->GetID());
			item->ModifyPoints(false);
			break;
		}
#ifdef __ENABLE_SHAMAN_SYSTEM__
		case TOGGLE_SHAMAN:
		{
			if (ch->GetShamanSystem())
				ch->GetShamanSystem()->UnsummonItem(item->GetID());
			
			item->ModifyPoints(false);
			break;
		}
#endif
		case TOGGLE_ANTI_EXP: 
		{
			ch->SetRefuseExp(false);
			break;
		}

		case TOGGLE_AUTO_PICKUP: 
		{
			ch->SetCanPickup(false);
			break;
		}
	}

	if (item->FindLimit(LIMIT_TIMER_BASED_ON_WEAR))
	{
		item->StopTimerBasedOnWearExpireEvent();
	}

	item->Lock(false);

	ch->CheckMaximumPoints();
	ch->UpdatePacket();
}

void OnCreateToggleItem(LPITEM item)
{
	switch (item->GetSubType())
	{
		case TOGGLE_AUTO_RECOVERY_HP:
		case TOGGLE_AUTO_RECOVERY_SP:
			item->SetSocket(ITEM_SOCKET_AUTORECOVERY_FULL, item->GetValue(ITEM_VALUE_AUTORECOVERY_AMOUNT), false);
			break;
		break;
	}
}

void OnLoadToggleItem(LPCHARACTER ch, LPITEM item)
{
	if (!ch)
		return;

	// Don't do anything if we're not active.
	if (!item->GetSocket(ITEM_SOCKET_TOGGLE_ACTIVE))
		return;

	// If our toggle item has an unique group, check if we already activated
	// another item of the same group.
	const auto group = item->GetValue(ITEM_VALUE_TOGGLE_GROUP);
	if (-1 != group && FindToggleItem(ch, true, item->GetSubType(), group, item))
	{
		item->SetSocket(ITEM_SOCKET_TOGGLE_ACTIVE, false);
		return;
	}

	if (item->GetSubType() == TOGGLE_MOUNT)
	{
		if (item->GetSocket(ITEM_SOCKET_TOGGLE_RIDING))
			item->ModifyPoints(true);
		item->HandleToggleMountSocketState(item->GetSocket(ITEM_SOCKET_TOGGLE_RIDING));
	}

	
	ActivateToggleItem(ch, item, true);
}

void OnRemoveToggleItem(LPCHARACTER ch, LPITEM item)
{
	if (!ch)
		return;

	// Don't do anything if we're not active.
	if (!item->GetSocket(ITEM_SOCKET_TOGGLE_ACTIVE))
		return;

	DeactivateToggleItem(ch, item);
}

bool OnUseToggleItem(LPCHARACTER ch, LPITEM item)
{
	if (!ch)
		return false;

	if (item->GetSocket(ITEM_SOCKET_TOGGLE_ACTIVE))
	{
		DeactivateToggleItem(ch, item);
		return true;
	}

	// If our toggle item has an unique group, check if we already activated
	// another item of the same group.
	const auto group = item->GetValue(ITEM_VALUE_TOGGLE_GROUP);
	if (-1 != group && FindToggleItem(ch, true, item->GetSubType(), group))
	{
		ch->ChatPacket(CHAT_TYPE_INFO, LC_TEXT("You cannot activate two items of this kind."));
		return false;
	}

	return ActivateToggleItem(ch, item);
}

void OnCreateItem(LPITEM item)
{
	switch (item->GetType())
	{
		case ITEM_TOGGLE:
			OnCreateToggleItem(item);
			break;
	}
}

void OnLoadItem(LPCHARACTER ch, LPITEM item)
{
	if (!ch)
		return;

	switch (item->GetType())
	{
		case ITEM_TOGGLE:
			OnLoadToggleItem(ch, item);
			break;
	}
}

void OnRemoveItem(LPCHARACTER ch, LPITEM item)
{
	if (!ch)
		return;

	switch (item->GetType())
	{
		case ITEM_TOGGLE:
			OnRemoveToggleItem(ch, item);
			break;
	}
}

bool OnUseItem(LPCHARACTER ch, LPITEM item)
{
	if (!ch)
		return false;

	switch (item->GetType())
	{
		case ITEM_TOGGLE:
			return OnUseToggleItem(ch, item);
	}

	return true;
}

void ProcessAutoRecoveryItem(LPCHARACTER ch, LPITEM item)
{
	if (!ch)
		return;

	if (ch->IsDead() || ch->IsStun())
	{
		return;
	}

	static const uint32_t kStunSkills[] = { AFFECT_STUN, SKILL_TANHWAN, SKILL_GEOMPUNG, SKILL_BYEURAK, SKILL_GIGUNG };
	for (auto & skill : kStunSkills)
	{
		if (ch->FindAffect(skill))
		{
			return;
		}
	}

	if (ch->GetArena())
	{
		DeactivateToggleItem(ch, item);
		return;
	}

	bool isPerma = item->GetValue(4) == 1;

	const int32_t amountUsed = item->GetSocket(ITEM_SOCKET_AUTORECOVERY_USED);
	const int32_t amountFull = item->GetSocket(ITEM_SOCKET_AUTORECOVERY_FULL);
	const int32_t avail = amountFull - amountUsed;

	int32_t amount = 0;

	if (TOGGLE_AUTO_RECOVERY_HP == item->GetSubType())
	{
		amount = ch->GetMaxHP() - (ch->GetHP() + ch->GetPoint(POINT_HP_RECOVERY));
	}
	else if (TOGGLE_AUTO_RECOVERY_SP == item->GetSubType())
	{
		amount = ch->GetMaxSP() - (ch->GetSP() + ch->GetPoint(POINT_SP_RECOVERY));
	}

	if (amount <= 0)
	{
		return;
	}

	if (!isPerma)
	{
		if (avail > amount)
		{
			const int pct_of_used = amountUsed * 100 / amountFull;
			const int pct_of_will_used = (amountUsed + amount) * 100 / amountFull;

			bool log = false;
			if ((pct_of_will_used / 10) - (pct_of_used / 10) >= 1)
			{
				log = true;
			}

			item->SetSocket(ITEM_SOCKET_AUTORECOVERY_USED, amountUsed + amount, log);
		}
		else
		{
			amount = avail;
		}
	}

	if (TOGGLE_AUTO_RECOVERY_HP == item->GetSubType())
	{
		ch->PointChange(POINT_HP_RECOVERY, amount);
		ch->EffectPacket(SE_AUTO_HPUP);
	}
	else if (TOGGLE_AUTO_RECOVERY_SP == item->GetSubType())
	{
		ch->PointChange(POINT_SP_RECOVERY, amount);
		ch->EffectPacket(SE_AUTO_SPUP);
	}

	if (amount == avail && !isPerma)
	{
		// RemoveItem() will deactivate |item|
		ITEM_MANAGER::instance().RemoveItem(item);
	}
}

LPITEM FindToggleItem(LPCHARACTER ch, bool active, int32_t subType, int32_t group, LPITEM except)
{
	for (int i = 0; i < INVENTORY_MAX_NUM; ++i)
	{
		const auto item = ch->GetInventoryItem(i);
		if (!item || item == except || item->GetType() != ITEM_TOGGLE)
			continue;

		if (subType != -1 && item->GetSubType() != subType)
			continue;

		if (active != static_cast<bool>(item->GetSocket(ITEM_SOCKET_TOGGLE_ACTIVE)))
			continue;

		// sys_err("exceptVnum : %d | Value: %d",item->GetVnum(), item->GetValue(ITEM_VALUE_TOGGLE_GROUP));

		if (group != -1 && group != item->GetValue(ITEM_VALUE_TOGGLE_GROUP))
			continue;

		return item;
	}

	return nullptr;
}
