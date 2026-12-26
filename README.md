# FbTerm with True Color, SGR mouse support and Hangul key mappings

[한국어](README.ko.md) · [Original FbTerm documentation](README)

This fork brings 24-bit color, mouse tracking and optional Korean input shortcuts to the Linux framebuffer console. It builds on Debian's FbTerm 1.7-5. The default branch, `feat/tty-korean-color-mouse`, contains the changes below.

## What changes on screen

- **Color** — Display bright ANSI colors, 256-color palettes and 24-bit RGB in terminal applications. The framebuffer depth limits the colors you see. Legacy Linux SGR 38 still works.
- **Mouse** — Use clicks, drag, release and wheel events in applications that request SGR mouse reports. Older mouse protocols remain available through GPM.
- **Keyboard** — Map the Hangul key, Right Alt or both to Ctrl+Space. Each mapping is off by default, so AltGr remains available.
- **Terminal control** — Answer supported OSC color queries and consume unsupported control strings. Switching shortcuts in Herdr or opening search in Codex no longer leaves fragments such as `1u` or `q` on screen.
- **Intel graphics** — Flush framebuffer writes on `i915drmfb` so the display reflects updates.

## Korean input

To set up FbTerm with the Byeoru input method on Debian 13, follow the [tty-ko installation guide](https://github.com/khaliforce/tty-ko). For an existing input method that accepts Ctrl+Space, enable the desired mappings in `~/.fbtermrc` and restart FbTerm.

```ini
hangul-ctrl-space=yes
right-alt-ctrl-space=yes
```

Key remapping requires permission to configure the Linux console. Leave the second option off if you use AltGr. The input method handles Hangul composition.

## Terminal capabilities

With the bundled terminfo entry installed, child shells use `TERM=fbterm` and report 256 colors. On a 24-bit or deeper framebuffer they also export `COLORTERM=truecolor`. Linux function key sequences stay unchanged. A missing entry selects `linux`. Run `FBTERM_TERM=linux ./src/fbterm` to request that mode explicitly. For a remote host without this entry, use `TERM=linux ssh host`.

## Build and test on Debian 13 amd64

Run these commands from a fresh checkout. The patch loop applies the Debian build fixes once.

```sh
sudo apt-get install build-essential autoconf automake pkg-config patch libfontconfig-dev libfreetype-dev libgpm-dev libx86-dev ncurses-bin
while read -r p; do patch -p1 --fuzz=0 < "debian/patches/$p" || exit 1; done < debian/patches/series
autoreconf -fi
./configure --enable-gpm
make
make check
tic -x -o "$HOME/.terminfo" terminfo/fbterm
```

Run `./src/fbterm` from a local Linux virtual console with read/write access to `/dev/fb0`. Mouse support requires a running GPM service. See the [original README](README) for the upstream features and shortcuts.
