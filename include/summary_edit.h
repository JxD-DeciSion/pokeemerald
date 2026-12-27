#ifndef GUARD_SUMMARY_EDIT_H
#define GUARD_SUMMARY_EDIT_H

#include "main.h"

bool32 SummaryEdit_IsAllowed(void);
bool32 SummaryEdit_CanRename(u8 partyId);
void SummaryEdit_SetReturn(MainCallback callback, u8 page);
void CB2_SummaryEdit_Rename(void);
const u8 *SummaryEdit_GetCantRememberText(u8 partyId);
void CB2_SummaryEdit_Remember(void);
const u8 *SummaryEdit_GetCantForgetText(u8 partyId, u8 moveSlot);
void SummaryEdit_Forget(u8 partyId, u8 moveSlot);
void CB2_SummaryEdit_Reopen(void);

#endif // GUARD_SUMMARY_EDIT_H
