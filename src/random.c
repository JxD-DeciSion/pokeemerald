#include "global.h"
#include "random.h"

EWRAM_DATA static u8 sUnknown = 0;
EWRAM_DATA static u32 sRandCount = 0;
EWRAM_DATA u16 gRngSeed = 0;
EWRAM_DATA static vbool8 sVBlankLocked = FALSE;
EWRAM_DATA static vu8 sLockedVBlanks = 0;

// IWRAM common
COMMON_DATA u32 gRngValue = 0;
COMMON_DATA u32 gRng2Value = 0;

u16 Random(void)
{
    gRngValue = ISO_RANDOMIZE1(gRngValue);
    sRandCount++;
    return gRngValue >> 16;
}

void SeedRng(u16 seed)
{
    gRngValue = seed;
    gRngSeed = seed;
    sUnknown = 0;
}

// The original calls Random directly on every VBlank. If that happens while a Pokémon is being
// generated, it takes one of the numbers away and the Pokémon turns out differently.
// While the RNG is locked, this is made up for afterwards instead.
void AdvanceRngOnVBlank(void)
{
    if (sVBlankLocked)
        sLockedVBlanks++;
    else
        Random();
}

void LockRngFromVBlank(void)
{
    sVBlankLocked = TRUE;
}

void UnlockRngFromVBlank(void)
{
    u16 savedIme = REG_IME;

    REG_IME = 0;
    for (; sLockedVBlanks != 0; sLockedVBlanks--)
        Random();
    sVBlankLocked = FALSE;
    REG_IME = savedIme;
}

void SeedRng2(u16 seed)
{
    gRng2Value = seed;
}

u16 Random2(void)
{
    gRng2Value = ISO_RANDOMIZE1(gRng2Value);
    return gRng2Value >> 16;
}
