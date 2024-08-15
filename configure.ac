AC_PREREQ([2.71])
AC_INIT([destruct], [0.6.1], [benni@stuerz.xyz])

AC_CONFIG_AUX_DIR([build-aux])
AM_INIT_AUTOMAKE([1.16 foreign -Wall])
AC_CONFIG_SRCDIR([main.c])
AC_CONFIG_HEADERS([config.h])

# Checks for programs.
AC_PROG_CC
AC_PROG_LEX([noyywrap])
AC_PROG_YACC
AC_PROG_SED

# Checks for libraries.

# Checks for header files.
AC_CHECK_INCLUDES_DEFAULT
AC_CHECK_HEADERS([ctype.h err.h fcntl.h])

# Checks for typedefs, structures, and compiler characteristics.
AC_TYPE_SIZE_T
AC_TYPE_UINT16_T
AC_TYPE_UINT32_T
AC_TYPE_UINT64_T
AC_TYPE_UINT8_T

# Checks for library functions.
AC_CHECK_FUNCS([err errx getopt strchr strdup strrchr strtol])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT
