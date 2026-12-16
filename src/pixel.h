#ifndef FBTERM_PIXEL_H
#define FBTERM_PIXEL_H

#include "screen.h"

static inline Color rgbValue(const Color *palette, u32 c)
{
	if (c < NR_COLORS) return palette[c];
	Color color = {u8(c >> 16), u8(c >> 8), u8(c)};
	return color;
}

// Nearest level of the default 6x6x6 cube (0, 95, 135, 175, 215, 255).
static inline u32 cubeLevel(u32 value)
{
	return value < 48 ? 0 : value < 115 ? 1 : (value - 35) / 40;
}

// Replicate narrow pixels so the fill loop can write a word at a time.
static inline u32 packRgb(u32 c, u32 bits)
{
	if (bits == 32) return c & 0xffffff;
	const u32 r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255;
	if (bits == 8) {
		u32 index = 16 + 36 * cubeLevel(r) + 6 * cubeLevel(g) + cubeLevel(b);
		return index * 0x01010101u;
	}
	u32 pixel = bits == 16 ? ((r>>3)<<11) | ((g>>2)<<5) | (b>>3)
	                       : ((r>>3)<<10) | ((g>>3)<<5) | (b>>3);
	return pixel | (pixel << 16);
}

#endif
