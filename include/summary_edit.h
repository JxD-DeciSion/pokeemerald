#ifndef GUARD_SUMMARY_EDIT_H
#define GUARD_SUMMARY_EDIT_H

#include "main.h"

bool32 SummaryEdit_IsAllowed(void);
bool32 SummaryEdit_CanRename(u8 partyId);
void SummaryEdit_SetReturn(MainCallback callback, u8 page);
void CB2_SummaryEdit_Rename(void);

#endif // GUARD_SUMMARY_EDIT_H
