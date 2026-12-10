#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ([2.72])
AC_INIT([rhasher], [0.0.1], [zubatovks@mail.ru])
AC_CONFIG_SRCDIR([rhasher.c])
AC_CONFIG_HEADERS([config.h])

# getline support
AC_USE_SYSTEM_EXTENSIONS

# Checks for programs.
AC_PROG_CC
AM_INIT_AUTOMAKE

AC_ARG_WITH([readline],
  [AS_HELP_STRING([--without-readline],
    [Build without readline support])],
  [],
  [with_readline=auto]
)

# Checks for libraries.
AC_CHECK_LIB([rhash], [rhash_library_init], [], [
  AC_MSG_ERROR([Unable to find librhash])
])

# Checks for header files.
AC_CHECK_HEADERS([unistd.h])
AC_CHECK_HEADER([rhash.h], [], [
  AC_MSG_ERROR([Unable to find rhasher.h])
])

# Checks for typedefs, structures, and compiler characteristics.
AC_TYPE_SIZE_T
AC_TYPE_SSIZE_T

# Checks for library functions.
AC_FUNC_MALLOC
AC_CHECK_FUNCS([strstr])

# Maybe add readline
use_readline=0

AS_IF([test "x$with_readline" != "xno"], [
  AC_CHECK_HEADER([readline/readline.h], [
    AC_CHECK_LIB([readline], [readline], [
      use_readline=1
      LIBS="-lreadline $LIBS"
    ])
  ])

  AS_IF([test "x$with_readline" = "xyes" &&
         test "$use_readline" = "0"], [
    AC_MSG_ERROR([Readline requested but not found])
  ])
])

AC_DEFINE_UNQUOTED([USE_READLINE], [$use_readline],
  [Define to 1 if readline support is enabled, otherwise 0])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
