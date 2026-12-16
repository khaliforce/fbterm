// Exercise the real parser without a console or framebuffer.
#include "lib/vterm.h"
#include <stdio.h>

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
	puts("SGR tests passed");
}
