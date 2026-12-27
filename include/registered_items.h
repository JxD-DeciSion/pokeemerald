#ifndef GUARD_REGISTERED_ITEMS_H
#define GUARD_REGISTERED_ITEMS_H

bool32 IsItemRegistered(u16 itemId);
bool32 ToggleRegisteredItem(u16 itemId);
u32 UpdateRegisteredItems(void);
void SwapRegisteredBikes(void);
void ShowRegisteredItemsMenu(void);

#endif // GUARD_REGISTERED_ITEMS_H
