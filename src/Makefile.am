SUBDIRS = lib

bin_PROGRAMS = fbterm

fbterm_SOURCES = fbconfig.cpp fbconfig.h fbio.cpp fbio.h fbshell.cpp fbshell.h fbshellman.cpp fbshellman.h fbterm.cpp \
	fbterm.h font.cpp font.h input.cpp input.h input_key.h mouse.cpp mouse.h screen.cpp screen.h improxy.cpp improxy.h \
	screen_render.cpp fbdev.cpp fbdev.h vesadev.cpp vesadev.h vbe.h
EXTRA_fbterm_SOURCES = signalfd.h
EXTRA_DIST = sgr_test.cpp pixel.h
CLEANFILES = sgr_test

fbterm_CXXFLAGS = -fno-exceptions -fno-rtti -Ilib @FT2_CFLAGS@ @FC_CFLAGS@
fbterm_LDADD = lib/libshell.a @FT2_LIBS@ @FC_LIBS@ @X86_LIBS@ -lutil

check-local: lib/libshell.a
	$(CXXCOMPILE) $(fbterm_CXXFLAGS) $(LDFLAGS) -o sgr_test $(srcdir)/sgr_test.cpp lib/libshell.a $(LIBS)
	./sgr_test
