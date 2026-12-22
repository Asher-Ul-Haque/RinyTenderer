#pragma once
#include <justLibrary.h>
#include <rinyTenderer/_structs.h>

#define TERMINAL_COLOR_BLACK         16
#define TERMINAL_COLOR_WHITE         231
#define TERMINAL_COLOR_GRAY          244
#define TERMINAL_COLOR_DARK_GRAY     238
#define TERMINAL_COLOR_LIGHT_GRAY    252
#define TERMINAL_COLOR_SILVER        250
#define TERMINAL_COLOR_CHARCOAL      60
#define TERMINAL_COLOR_SNOW          231
#define TERMINAL_COLOR_IVORY         231
#define TERMINAL_COLOR_BEIGE         230
#define TERMINAL_COLOR_RED           196
#define TERMINAL_COLOR_DARK_RED      124
#define TERMINAL_COLOR_CRIMSON       161
#define TERMINAL_COLOR_MAROON        124
#define TERMINAL_COLOR_SCARLET       202
#define TERMINAL_COLOR_SALMON        216
#define TERMINAL_COLOR_CORAL         210
#define TERMINAL_COLOR_PINK          224
#define TERMINAL_COLOR_HOT_PINK      212
#define TERMINAL_COLOR_DEEP_PINK     199
#define TERMINAL_COLOR_ORANGE        214
#define TERMINAL_COLOR_DARK_ORANGE   214
#define TERMINAL_COLOR_ORANGE_RED    202
#define TERMINAL_COLOR_PEACH         224
#define TERMINAL_COLOR_BROWN         131
#define TERMINAL_COLOR_SADDLE_BROWN  130
#define TERMINAL_COLOR_CHOCOLATE     173
#define TERMINAL_COLOR_TAN           187
#define TERMINAL_COLOR_YELLOW        226
#define TERMINAL_COLOR_GOLD          220
#define TERMINAL_COLOR_AMBER         220
#define TERMINAL_COLOR_KHAKI         229
#define TERMINAL_COLOR_LEMON_CHIFFON 230
#define TERMINAL_COLOR_CREAM         230
#define TERMINAL_COLOR_WEB_GREEN     34
#define TERMINAL_COLOR_GREEN         46
#define TERMINAL_COLOR_DARK_GREEN    28
#define TERMINAL_COLOR_FOREST_GREEN  71
#define TERMINAL_COLOR_SEA_GREEN     72
#define TERMINAL_COLOR_EMERALD       114
#define TERMINAL_COLOR_MINT          194
#define TERMINAL_COLOR_OLIVE         142
#define TERMINAL_COLOR_YELLOW_GREEN  149
#define TERMINAL_COLOR_CHARTREUSE    118
#define TERMINAL_COLOR_CYAN          51
#define TERMINAL_COLOR_TEAL          37
#define TERMINAL_COLOR_TURQUOISE     80
#define TERMINAL_COLOR_SKY_BLUE      153
#define TERMINAL_COLOR_DEEP_SKY_BLUE 45
#define TERMINAL_COLOR_DODGER_BLUE   75
#define TERMINAL_COLOR_STEEL_BLUE    74
#define TERMINAL_COLOR_ROYAL_BLUE    68
#define TERMINAL_COLOR_BLUE          21
#define TERMINAL_COLOR_NAVY          19
#define TERMINAL_COLOR_MIDNIGHT_BLUE 18
#define TERMINAL_COLOR_MAGENTA       201
#define TERMINAL_COLOR_PURPLE        127
#define TERMINAL_COLOR_INDIGO        55
#define TERMINAL_COLOR_VIOLET        219
#define TERMINAL_COLOR_LAVENDER      231
#define TERMINAL_COLOR_ORCHID        176
#define TERMINAL_COLOR_PLUM          182
#define TERMINAL_COLOR_TRANSPARENT   0xFF


// - - - Color and light
/**
 * @brief : Converts a char and rgb color to terminal color space 
 * @param R : Red
 * @param G : Green
 * @param B : Blue
 * @param A : Alpha
 */
JUST_API TerminalColor terminalColorFromRGBA(uint8_t R, uint8_t G, uint8_t B, uint8_t A);

/**
 * @brief : Converts a char and rgb color to terminal color space 
 * @param R : Red
 * @param G : Green
 * @param B : Blue
 */
JUST_API TerminalColor terminalColorFromRGB(uint8_t R, uint8_t G, uint8_t B);
