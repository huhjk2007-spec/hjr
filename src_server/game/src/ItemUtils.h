#pragma once
class CITEM;

bool CanModifyItem(const LPITEM item);
bool CanStack(const LPITEM from, const LPITEM to);

//
// Toggle items
//

bool ActivateToggleItem(LPCHARACTER ch, LPITEM item, bool bIsLoad = false);
void DeactivateToggleItem(LPCHARACTER ch, LPITEM item);

void OnCreateToggleItem(LPITEM item);
void OnLoadToggleItem(LPCHARACTER ch, LPITEM item);
void OnRemoveToggleItem(LPCHARACTER ch, LPITEM item);
bool OnUseToggleItem(LPCHARACTER ch, LPITEM item);

void	OnCreateItem(LPITEM item);
bool	OnUseItem(LPCHARACTER ch, LPITEM item);
void	OnLoadItem(LPCHARACTER ch, LPITEM item);
void	OnRemoveItem(LPCHARACTER ch, LPITEM item);

void	ProcessAutoRecoveryItem(LPCHARACTER ch, LPITEM item);

LPITEM FindToggleItem(LPCHARACTER ch, bool active, int32_t subType = -1, int32_t group = -1, LPITEM except = nullptr);
