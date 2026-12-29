#ifndef GUARD_RNG_TEXT_H
#define GUARD_RNG_TEXT_H

// Small 5x7 font shared by the RNG display and the RNG menu

#define RNG_CHAR_WIDTH 6
#define RNG_TEXT_COLUMNS (DISPLAY_WIDTH / RNG_CHAR_WIDTH)

// 'row' is a row of 4bpp tiles
void RngText_DrawChar(u32 *row, u32 column, u8 c, u32 color, u32 bgColor);

// These add text at 'dest' and return the new end. A space follows each, but no EOS.
u8 *RngText_AddString(u8 *dest, const u8 *string);
u8 *RngText_AddDecimal(u8 *dest, u32 value, u32 digits);
u8 *RngText_AddAdvances(u8 *dest, u32 advances); // 7 digits, or 10 if it's wide
bool32 RngText_IsWide(u32 advances);
u8 *RngText_AddHex(u8 *dest, u32 value, u32 digits);
u8 *RngText_AddTime(u8 *dest, u32 advances); // As hours, minutes and seconds, up to 99:59:59
u8 *RngText_AddIvs(u8 *dest, const u8 *ivs);
u8 *RngText_AddIvTotal(u8 *dest, const u8 *ivs);

#endif // GUARD_RNG_TEXT_H
