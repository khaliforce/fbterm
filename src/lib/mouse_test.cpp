// Check wire bytes without GPM, a child process or a physical pointer.
#include "shell.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>

u16 VTerm::init_history_lines() { return 0; }
bool VTerm::init_ambiguous_wide() { return false; }
u8 VTerm::init_default_color(bool foreground) { return foreground ? 7 : 0; }
void Shell::initWordChars(s8 *, u32) {}
IoDispatcher *IoDispatcher::createInstance() { return 0; }

class TestShell : public Shell {
public:
	TestShell() { VTerm::resize(300, 10); }
	void feed(const char *s) { input((const u8 *)s, strlen(s)); }
	void expect(int line, int type, int buttons, const char *expected, u16 x = 0)
	{
		reply.clear();
		mouseInput(x, 1, type, buttons);
		if (reply != expected) {
			fprintf(stderr, "Mouse report mismatch at line %d\n", line);
			exit(1);
		}
	}
private:
	std::string reply;
	void drawChars(CharAttr, u16, u16, u16, u16, u16 *, bool *) {}
	void sendBack(const s8 *s) { reply += s; }
	u32 paletteRgb(u8) const { return 0; }
};

int main()
{
	TestShell t;
	t.expect(__LINE__, Wheel, WheelDown, "");
	t.feed("\033[?9h");
	t.expect(__LINE__, Press, LeftButton | ControlButton, "\033[M !\"");
	t.expect(__LINE__, Release, LeftButton, "");
	t.expect(__LINE__, Wheel, WheelUp, "");
	t.feed("\033[?1000h");
	t.expect(__LINE__, Press, RightButton, "\033[M\"!\"");
	t.expect(__LINE__, Release, RightButton, "\033[M#!\"");
	t.expect(__LINE__, Wheel, WheelDown, "\033[Ma!\"");
	t.expect(__LINE__, Move, LeftButton, "");
	t.expect(__LINE__, Press, LeftButton, "", 223);
	t.feed("\033[?1002;1006h");
	t.expect(__LINE__, Press, LeftButton, "\033[<0;1;2M");
	t.expect(__LINE__, Release, LeftButton, "\033[<0;1;2m");
	t.expect(__LINE__, Move, NoButton, "");
	t.expect(__LINE__, Move, MidButton, "\033[<33;1;2M");
	t.expect(__LINE__, Wheel, WheelUp | ControlButton | AltButton, "\033[<88;300;2M", 299);
	t.expect(__LINE__, Wheel, WheelDown | ShiftButton, "");
	t.feed("\033[?1003h\033[?1002l");
	t.expect(__LINE__, Move, NoButton, "\033[<35;1;2M");
	t.feed("\033[?1006l");
	t.expect(__LINE__, Move, LeftButton, "\033[M@!\"");
	t.feed("\033[?1003l\033[?1006h");
	t.expect(__LINE__, Wheel, WheelUp, "");
	t.feed("\033[?1000h\033c");
	t.expect(__LINE__, Wheel, WheelDown, "");
	puts("Mouse tests passed");
}
