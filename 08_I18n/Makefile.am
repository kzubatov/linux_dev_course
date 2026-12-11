AM_CFLAGS = -std=c11 -Wall -Wextra -Werror
AM_CPPFLAGS = -DLOCALEDIR=\"$(localedir)\"

SUBDIRS = po

bin_PROGRAMS=numguesser
numguesser_SOURCES=numguesser.c
numguesser_LDADD = $(LIBINTL)

TESTS = tests.sh
EXTRA_DIST = $(TESTS)

AM_TESTS_ENVIRONMENT = \
    export LC_ALL=C; \
    unset LANGUAGE;

.PHONY: maintainer-clean-local
maintainer-clean-local:
	rm -rf $(srcdir)/autom4te.cache
	rm -f $(srcdir)/aclocal.m4
	rm -f $(srcdir)/configure
	rm -f $(srcdir)/configure~
	rm -f $(srcdir)/config.h.in
	rm -f $(srcdir)/config.h.in~
	rm -f $(srcdir)/Makefile.in
	rm -f $(srcdir)/compile
	rm -f $(srcdir)/depcomp
	rm -f $(srcdir)/install-sh
	rm -f $(srcdir)/missing
	rm -f $(srcdir)/test-driver
	rm -f $(srcdir)/COPYING
	rm -f $(srcdir)/INSTALL
	rm -f $(srcdir)/config.*
	rm -rf $(srcdir)/.deps
	rm -rf $(srcdir)/*~

