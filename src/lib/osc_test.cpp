// Regression tests for OSC framing, color replies and Linux console palettes.
#include "vterm.h"
#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#include <string>

u16 VTerm::init_history_lines() { return 0; }
bool VTerm::init_ambiguous_wide() { return false; }
u8 VTerm::init_default_color(bool foreground) { return foreground ? 7 : 0; }

class Terminal : public VTerm {
public:
	Terminal() : VTerm(40, 4), palette(0), resets(0), bells(0) {}
	std::string reply;
	u32 palette, resets, bells;

	void feed(const std::string &s, size_t chunk)
	{
		for (size_t i = 0; i < s.size(); i += chunk)
			input((const u8 *)s.data() + i, std::min(chunk, s.size() - i));
	}

private:
	void drawChars(CharAttr, u16, u16, u16, u16, u16 *, bool *) {}
	void sendBack(const s8 *s) { reply += s; }
	u32 paletteRgb(u8 index) const { return index * 0x010101u; }
	void request(RequestType type, u32 val)
	{
		if (type == PaletteSet) palette = val;
		if (type == PaletteClear) ++resets;
		if (type == Bell) ++bells;
	}
};

#define CHECK(expr) do { if (!(expr)) { \
	fprintf(stderr, "OSC test failed at line %d, chunk %u: %s\n", __LINE__, chunk, #expr); \
	exit(1); } } while (0)

int main()
{
	for (unsigned chunk = 1; chunk <= 32; ++chunk) {
		// Codex 검색창에서 Herdr가 보내는 커서 모양 지정과 각종 확장 명령.
		Terminal find;
		find.feed("Find: \033[6 q\033[?25h\033[6n", chunk);
		CHECK(find.reply == "\033[1;7R" && find.charCode(6, 0) == ' ');
		for (char final = '@'; final <= '~'; ++final) {
			for (char middle = ' '; middle <= '/'; ++middle)
				find.feed(std::string("\033[?2026") + middle + final, chunk);
		}
		find.feed("\033[ q\033[4:3m\033[?4D\033[?6n\033[!p\033[1;2$z"
		          "\033(B\033*B\033+0\033%/G\033 F\2336 q한", chunk);
		CHECK(find.reply == "\033[1;7R" && find.charCode(6, 0) == 0xd55c);

		Terminal strings;
		strings.feed("A\033P$q q\033\\\033_G한글일끝\033\\\033^P\r\nR\033\\"
		             "\033X10;?\033\\B\220long\234\230text\234\236msg\234\237G\234C", chunk);
		strings.feed("\033_G" + std::string(8192, 'x') + "\033\\D"
		             "\033Pcancel\030E\033_ignore\032F\033Pstop\033[32mG", chunk);
		for (unsigned i = 0; i < 7; ++i) CHECK(strings.charCode(i, 0) == 'A' + i);
		CHECK(strings.charAttr(6, 0).fcolor == 2 && strings.reply.empty());

		// Herdr의 Ctrl+B 진입과 탭 전환에서 키보드 모드가 바뀐다.
		Terminal keyboard;
		keyboard.feed("A\033[sB\033[<1u\033[>31uC\033[<1u\033[>7u\033[<uD", chunk);
		keyboard.feed("\033[?u\033[=8;3u\033[>u\033[6n", chunk);
		CHECK(keyboard.reply == "\033[1;5R");
		CHECK(keyboard.charCode(0, 0) == 'A' && keyboard.charCode(1, 0) == 'B');
		CHECK(keyboard.charCode(2, 0) == 'C' && keyboard.charCode(3, 0) == 'D');
		CHECK(keyboard.charCode(4, 0) == ' ');
		keyboard.feed("\033[u한\033[>31\033[32mZ\033[<2\030X", chunk);
		CHECK(keyboard.charCode(1, 0) == 0xd55c);
		CHECK(keyboard.charCode(3, 0) == 'Z' && keyboard.charAttr(3, 0).fcolor == 2);
		CHECK(keyboard.charCode(4, 0) == 'X');
		keyboard.feed("\033[>31글\0337Z\033[?u\0338Q", chunk);
		CHECK(keyboard.charCode(5, 0) == 0xae00 && keyboard.charCode(7, 0) == 'Q');

		Terminal t;
		t.feed("A\033]0;한글일한\007\033];title\033\\\033]ltext\007"
		       "\033]8;;https://example.org\033\\B\033]8;;\033\\"
		       "\2352;title\234\033]52;c;?\007\033]133;A\007C", chunk);
		CHECK(t.charCode(0, 0) == 'A' && t.charCode(1, 0) == 'B');
		CHECK(t.charCode(2, 0) == 'C' && t.charCode(3, 0) == ' ');
		CHECK(!t.bells && t.reply.empty());

		t.feed("\033]10;?\030\033]11;?\032\033]10;?\033[31mD"
		       "\033]0;missing\rE\033]0;missing\nF", chunk);
		CHECK(t.charCode(3, 0) == 'D' && t.charAttr(3, 0).fcolor == 1);
		CHECK(t.charCode(0, 0) == 'E' && t.charCode(1, 1) == 'F');
		CHECK(t.reply.empty());

		t.feed("\033]P1Ab12ef\033]R\033]4;255;?\007\033]10;?;?\033\\", chunk);
		CHECK(t.palette == 0x1ab12ef && t.resets == 1);
		CHECK(t.reply == "\033]4;255;rgb:ffff/ffff/ffff\007"
		                 "\033]10;rgb:0707/0707/0707\033\\"
		                 "\033]11;rgb:0000/0000/0000\033\\");
		t.reply.clear();
		t.feed("\033]4;256;?\007\033]4;;?\007\033]10;?extra\007"
		       "\033]10;?" + std::string(1, '\0') + "\007"
		       "\033]52;c;" + std::string(8192, 'x') + "\007G", chunk);
		CHECK(t.reply.empty() && !t.bells && t.charCode(2, 1) == 'G');
		t.feed("일한H", chunk);
		CHECK(t.charCode(3, 1) == 0xc77c && t.charCode(5, 1) == 0xd55c);
		CHECK(t.charCode(7, 1) == 'H');

		t.feed("\033[38;2;18;52;86m\033[8]\033]10;?\234\033]11;?\007", chunk);
		CHECK(t.reply == "\033]10;rgb:1212/3434/5656\033\\"
		                 "\033]11;rgb:0000/0000/0000\007");
	}
	puts("OSC tests passed");
}
