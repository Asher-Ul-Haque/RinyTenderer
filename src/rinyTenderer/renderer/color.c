#include <rinyTenderer/renderer/color.h>


// - - - Color - - -

JUST_API TerminalColor terminalColorFromRGB(uint8_t R, uint8_t G, uint8_t B)
{
  // - - - - Allow a small channel tolerance (+-3)
  uint8_t tolerance = 3;
  if (abs((int)R - (int)G) <= tolerance && abs((int)G - (int)B) <= tolerance)
  {
    if (R < 4)   return 16;  // - - - Black
    if (R > 243) return 231; // - - - Pure White

    // - - - Map R in [8, 238] to 24 steps, capped so 0xFF stays reserved for transparent
    int grayIdx = (R - 3) / 10;
    if (grayIdx < 0)  grayIdx = 0;
    if (grayIdx > 22) grayIdx = 22; // 232..254 
    return (uint8_t)(232 + grayIdx);
  }

  // - - - Rounding for 6x6x6 color cube levels [0..5]
  int ir = (R * 5 + 127) / 255;
  int ig = (G * 5 + 127) / 255;
  int ib = (B * 5 + 127) / 255;

  uint8_t code = (uint8_t)(16 + (36 * ir) + (6 * ig) + ib);
  return (code == (uint8_t)TERMINAL_COLOR_TRANSPARENT) ? 231 : code;
}

JUST_API TerminalColor terminalColorFromRGBA(uint8_t R, uint8_t G, uint8_t B, uint8_t A)
{
  if (A < 128)
  {
    return TERMINAL_COLOR_TRANSPARENT;
  }
  return terminalColorFromRGB(R, G, B);
}
