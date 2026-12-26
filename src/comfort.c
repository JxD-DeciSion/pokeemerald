#include "global.h"
#include "comfort.h"

bool32 Comfort_IsOn(enum ComfortOption option)
{
    return (gSaveBlock2Ptr->comfort.options >> option) & 1;
}
