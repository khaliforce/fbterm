noinst_LIBRARIES = libshell.a

libshell_a_SOURCES = io.cpp io.h shell.cpp shell.h vterm_action.cpp vterm.cpp vterm_states.cpp vterm.h type.h instance.h wcwidth.cpp charsetmap.cpp
libshell_a_CXXFLAGS = -fno-exceptions -fno-rtti

EXTRA_DIST = osc_test.cpp mouse_test.cpp
CLEANFILES = osc_test mouse_test

check-local: libshell.a
	$(CXXCOMPILE) $(libshell_a_CXXFLAGS) $(LDFLAGS) -o osc_test $(srcdir)/osc_test.cpp libshell.a $(LIBS)
	./osc_test
	$(CXXCOMPILE) $(libshell_a_CXXFLAGS) $(LDFLAGS) -o mouse_test $(srcdir)/mouse_test.cpp libshell.a -lutil $(LIBS)
	./mouse_test
