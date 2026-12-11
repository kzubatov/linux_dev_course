#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.


AC_PREREQ([2.72])
AC_INIT([numguesser], [0.0.1], [zubatovks@mail.ru])
AC_CONFIG_SRCDIR([numguesser.c])
AC_CONFIG_HEADERS([config.h])
AC_CONFIG_MACRO_DIRS([m4])

# Checks for programs.
AC_PROG_CC
AM_INIT_AUTOMAKE

# Checks for libraries.

# Checks for header files.

# Checks for typedefs, structures, and compiler characteristics.

# GNU Gettext
AM_GNU_GETTEXT([external])
AM_GNU_GETTEXT_VERSION([0.21])

AC_CHECK_FUNCS([strchr strtol])

AC_CONFIG_FILES([
    Makefile
    po/Makefile.in
])

AC_OUTPUT
