AM_CFLAGS = -std=c99 -Wall -Wextra

lib_LTLIBRARIES = libbuf.la
libbuf_la_SOURCES = buf.c
libbuf_la_LDFLAGS = -version-info 0:0:0

include_HEADERS = buf.h

check_PROGRAMS = tests
TESTS = $(check_PROGRAMS)

tests_SOURCES = tests.c
tests_CFLAGS = $(AM_CFLAGS) $(CHECK_CFLAGS)
tests_LDADD = libbuf.la $(CHECK_LIBS)

.PHONY: coverage

coverage:
	$(MAKE) clean
	$(MAKE) CFLAGS="-O0 -g --coverage" LDFLAGS="--coverage" check
	gcov -o .libs buf.c

CLEANFILES = *.gcno *.gcda *.gcov .libs/*.gcno .libs/*.gcda

