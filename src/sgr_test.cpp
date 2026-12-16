// Exercise the real parser without a console or framebuffer.
#include "lib/vterm.h"
#include <stdio.h>
#include "pixel.h"

u16 VTerm::init_history_lines() { return 0; }
bool VTerm::init_ambiguous_wide() { return false; }
u8 VTerm::init_default_color(bool foreground) { return foreground ? 7 : 0; }

class Terminal : public VTerm {
public:
	Terminal() : VTerm(40, 4) {}
	void feed(const char *s) {
		for (; *s; ++s) input((const u8 *)s, 1);
	}
private:
	void drawChars(CharAttr, u16, u16, u16, u16, u16 *, bool *) {}
	u32 paletteRgb(u8) const { return 0; }
};

#define CHECK(expr) do { if (!(expr)) { \
	fprintf(stderr, "SGR test failed at line %d: %s\n", __LINE__, #expr); \
	return 1; } } while (0)

int main()
{
	Terminal t;
	t.feed("\033[31mA\033[38mB\033[39mC\033[38;1mD");
	CHECK(t.charAttr(0, 0).fcolor == 1);
	CHECK(t.charAttr(1, 0).fcolor == 7 && t.charAttr(1, 0).underline);
	CHECK(!t.charAttr(2, 0).underline);
	CHECK(t.charAttr(3, 0).underline && t.charAttr(3, 0).intensity == 2);

	t.feed("\033[0;97;100mE\033[38;5;11;48;5;255;1mF\033[38;5;256;48;5mG");
	CHECK(t.charAttr(4, 0).fcolor == 15 && t.charAttr(4, 0).bcolor == 8);
	CHECK(t.charAttr(5, 0).fcolor == 11 && t.charAttr(5, 0).bcolor == 255);
	CHECK(!t.charAttr(5, 0).underline && t.charAttr(5, 0).intensity == 2);
	CHECK(t.charAttr(6, 0).fcolor == 11 && t.charAttr(6, 0).bcolor == 255);
	t.feed("\033[38;5;0;48;5;1mH\033[39;49mI");
	CHECK(t.charAttr(7, 0).fcolor == 0 && t.charAttr(7, 0).bcolor == 1);
	CHECK(t.charAttr(8, 0).fcolor == 7 && t.charAttr(8, 0).bcolor == 0);
	t.feed("\033[0;38;2;11;12;255;48;2;0;0;0mJ\033[38;2;256;0;0mK");
	CHECK(t.charAttr(9, 0).fcolor == 0x10b0cff && t.charAttr(9, 0).bcolor == 0x1000000);
	CHECK(t.charAttr(10, 0).fcolor == 0x10b0cff && t.charAttr(10, 0).intensity == 1);
	t.feed("\033[38;2;255;255;255;48;2;1;2;3;1;3;4;5;7mL");
	VTerm::CharAttr attr = t.charAttr(11, 0);
	CHECK(attr.fcolor == 0x1ffffff && attr.bcolor == 0x1010203);
	CHECK(attr.intensity == 2 && attr.italic && attr.underline && attr.blink && attr.reverse);
	CHECK(sizeof(attr) <= 8);
	printf("%u bytes per cell including text\n", unsigned(sizeof(attr) + sizeof(u16)));

	CHECK(packRgb(0x1000000, 8) == 0x10101010u);
	CHECK(packRgb(0x1ffffff, 8) == 0xe7e7e7e7u);
	CHECK(packRgb(0x15f87af, 8) == 0x43434343u);
	CHECK(packRgb(0x1ff0000, 15) == 0x7c007c00u);
	CHECK(packRgb(0x100ff00, 15) == 0x03e003e0u);
	CHECK(packRgb(0x100ff00, 16) == 0x07e007e0u);
	CHECK(packRgb(0x10000ff, 16) == 0x001f001fu);
	CHECK(packRgb(0x1123456, 32) == 0x123456u);
	puts("SGR tests passed");
}
